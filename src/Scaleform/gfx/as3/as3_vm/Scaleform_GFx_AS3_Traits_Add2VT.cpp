// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_All.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// Note: __forceinline is the library's own SF_INLINE (Kernel/SF_Types.h:388) on Release (GFx/AS3/AS3_Value.h:1549).
// src: PC_PDB_2019 0x1420797a0
// SlotInfo carries no Name (PC_PDB_2019 SlotInfo is 0x28 bytes, slot element stride 0x38): SF_AS3_NAME_IN_SLOTINFO is off in
// the game (Src/GFx/AS3/AS3_Slot.h), so Add2VT builds its SlotInfo without the name argument (AS3_Traits.cpp:1143-1148).
// src: Scaleform GFx 4.3.28 Src/Kernel/SF_Array.h, SF_Hash.h, SF_Allocator.h (ArrayData::PushBack, HashSetBase/Hash Find/Add,
//      ConstructorMov::Construct), Src/GFx/AS3/AS3_Object.cpp:116-158 and AS3_Object.h:981-992 (Value::AddRef*),
//      AS3_Slot.h:294-301, Abc/AS3_Abc_Type.h:153-157 (SPtr copy), AS3_Index.h:139, Obj/AS3_Obj_Namespace.h:158-180.
// src: Scaleform GFx 4.3.28 Src/Kernel/SF_Hash.h:735-803 (HashSetBase::add, the game's out-of-line 0x142057240), 1142-1144
//      (HashNode copy/NodeRef ctors, operator=), 1188-1201 (HashsetNodeEntry ctors, SetCachedHash), SF_RefCount.h:442-448 (Ptr::operator=).
#include <windows.h>
#include <new>
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef char                SInt8;
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned short      UInt16;
typedef long                SInt32;
typedef unsigned long       UInt32;
}
namespace Scaleform {
	typedef double  Double;
}
namespace Scaleform {
enum StatBasicValues {
	StatGroup_Default              = 0, StatGroup_Core                 = 16, Stat_Mem                       = StatGroup_Default + 1, Stat_Default_Mem               = Stat_Mem + 1,
	StatHeap_Start                 =  StatGroup_Core, Stat_MaxId         = 64 << 6, Stat_EntryCount    = 512,
	HeapId_Default     = 1
};
enum StatGroup {
	StatGroup_Renderer             = 1 << 6, StatGroup_RenderGen            = 2 << 6, StatGroup_GFxFontCache         = 3 << 6, StatGroup_GFxMovieData         = 4 << 6,
	StatGroup_GFxMovieView         = 5 << 6, StatGroup_GFxRenderCache       = 6 << 6, StatGroup_GFxPlayer            = 7 << 6, StatGroup_GFxIME               = 8 << 6,
	StatGroup_GFxAmp               = 9 << 6, Stat_Image_Mem = Stat_Default_Mem + 1, Stat_String_Mem, Stat_Debug_Mem,
		Stat_DebugHUD_Mem, Stat_DebugTracker_Mem, Stat_StatBag_Mem,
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
class MemoryHeap : public ListNode<MemoryHeap> { public:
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
class Memory { public:
	static MemoryHeap *Scaleform_Memory_pGlobalHeap;
	static void         __stdcall Free(void *p)                    { return Scaleform_Memory_pGlobalHeap->Free(p); }
};
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase { public:
	void operator delete(void *p) { Scaleform::Memory::Free(p); }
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
class ConstructorMov { public:
	static void Construct(void* p, const T& source) { ::new(p) T(source); }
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
	typedef T                                           ValueType;
	typedef ArrayDataBase<T, Allocator, SizePolicy>     BaseType;
	void PushBack(const ValueType& val) {
		BaseType::ResizeNoConstruct(this, this->Size + 1);
		Allocator::Construct(this->Data + this->Size - 1, val);
	}
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
ArrayDataBase<T, Allocator, SizePolicy> { const MemoryHeap* pHeap; };
template<class ArrayData> class ArrayBase { public:
	typedef typename ArrayData::ValueType       ValueType;
	UPInt   GetSize()       const       { return Data.Size;  }
	ValueType& operator [] (UPInt index) { return Data.Data[index]; }
	const ValueType& operator [] (UPInt index) const { return Data.Data[index]; }
	void    PushBack(const ValueType& val) { Data.PushBack(val); }
	ValueType& PushDefault();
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
class ArrayPagedBase : public Allocator { public:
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
inline UPInt __cdecl SFstrlen(const char* str) { return strlen(str); }
}
namespace Scaleform { namespace Alg {
}}
namespace Scaleform {
class String { public:
	String(const char* data);
	operator const char*() const        ;
};
}
namespace Scaleform {
template<class C, class HashF>
class HashsetEntry {
};
template<class C, class HashF = FixedSizeHash<C>,
		 class AltHashF = HashF,
		 class Allocator = AllocatorGH<C>,
		 class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase { public:
	template<class K>
	const C* GetAlt(const K& key) const {
		SPInt   index = findIndexAlt(key);
		if (index >= 0)
			return &E(index).Value;
		return 0;
	}
	typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry> SelfType;
	template<class CRef>
	inline void Add(void* pmemAddr, const CRef& key) {
		UPInt hashValue = HashF()(key);
		add(pmemAddr, key, hashValue);
	}
	struct ConstIterator {
		bool    IsEnd() const {
			return (pHash == 0) ||
				(pHash->pTable == 0) ||
				(Index > (SPInt)pHash->pTable->SizeMask);
		}
		ConstIterator(const SelfType* h, SPInt index)
			: pHash(h), Index(index)
		{ }
	protected:
		const SelfType* pHash;
		SPInt           Index;
	};
	friend struct ConstIterator;
	struct Iterator : public ConstIterator {
		C&  operator*() const { return const_cast<SelfType*>(ConstIterator::pHash)->E(ConstIterator::Index).Value; }
		C*  operator->() const { return &(operator*()); }
		Iterator(const SelfType* h, SPInt index)
			: ConstIterator(h, index)
		{ }
	};
	friend struct Iterator;
	template<class K>
	Iterator FindAlt(const K& key) {
		SPInt index = findIndexAlt(key);
		if (index >= 0)
			return Iterator(this, index);
		return Iterator(0, 0);
	}
private:
	template<class K>
	SPInt findIndexAlt(const K& key) const {
		if (pTable == 0)
			return -1;
		UPInt hashValue = AltHashF()(key) & pTable->SizeMask;
		return findIndexCore(key, hashValue);
	}
	template<class K>
	SPInt findIndexCore(const K& key, UPInt hashValue) const {
		UPInt           index = hashValue;
		const Entry*    e     = &E(index);
		if (e->IsEmpty() || (e->GetCachedHash(pTable->SizeMask) != index))
			return -1;
		while(1) {
			if (e->GetCachedHash(pTable->SizeMask) == hashValue && e->Value == key) { return index; }
			index = e->NextInChain;
			if (index == (UPInt)-1)
				break;
			e = &E(index);
		}
		return -1;
	}
	void CheckExpand(void* pmemAddr);
	template<class CRef>
	void add(void* pmemAddr, const CRef& key, UPInt hashValue) {
		CheckExpand(pmemAddr);
		hashValue &= pTable->SizeMask;
		pTable->EntryCount++;
		SPInt   index        = hashValue;
		Entry*  naturalEntry = &(E(index));
		if (naturalEntry->IsEmpty()) {
			new (naturalEntry) Entry(key, -1);
		} else {
			SPInt blankIndex = index;
			do {
				blankIndex = (blankIndex + 1) & pTable->SizeMask;
			} while(!E(blankIndex).IsEmpty());
			Entry*  blankEntry = &E(blankIndex);
			if (naturalEntry->GetCachedHash(pTable->SizeMask) == (UPInt)index) {
				new (blankEntry) Entry(*naturalEntry);
				naturalEntry->Value       = key;
				naturalEntry->NextInChain = blankIndex;
			} else {
				SPInt collidedIndex = naturalEntry->GetCachedHash(pTable->SizeMask);
				for (;;) {
					Entry*  e = &E(collidedIndex);
					if (e->NextInChain == index) {
						new (blankEntry) Entry(*naturalEntry);
						e->NextInChain = blankIndex;
						break;
					}
					collidedIndex = e->NextInChain;
				}
				naturalEntry->Value       = key;
				naturalEntry->NextInChain = -1;
			}
		}
		naturalEntry->SetCachedHash(hashValue);
	}
	Entry& E(UPInt index) { return *(((Entry*) (pTable + 1)) + index); }
	const Entry& E(UPInt index) const { return *(((Entry*) (pTable + 1)) + index); }
	struct TableType {
		UPInt EntryCount;
		UPInt SizeMask;
	};
	TableType*  pTable;
};
template<class C, class HashF = FixedSizeHash<C>,
		 class AltHashF = HashF,
		 class Allocator = AllocatorGH<C>,
		 class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry> { public:
	typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry> BaseType;
	template<class CRef>
	inline void Add(const CRef& key) { BaseType::Add(this, key); }
};
template<class C, class HashF = FixedSizeHash<C>,
		 class AltHashF = HashF,
		 int SID = Stat_Default_Mem,
		 class Entry = HashsetCachedEntry<C, HashF> >
class HashSetDH : public HashSetBase<C, HashF, AltHashF, AllocatorDH<C, SID>, Entry> {
};
template<class C, class U, class HashF>
struct HashNode {
	C   First;
	U   Second;
	struct NodeRef {
		const C*   pFirst;
		const U*   pSecond;
		NodeRef(const C& f, const U& s) : pFirst(&f), pSecond(&s) { }
		NodeRef(const NodeRef& src)     : pFirst(src.pFirst), pSecond(src.pSecond) { }
		inline UPInt GetHash() const            { return HashF()(*pFirst); }
		operator const C& () const              { return *pFirst; }
	};
	HashNode(const HashNode& src) : First(src.First), Second(src.Second)    { }
	HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond)  { }
	void operator = (const NodeRef& src)  { First  = *src.pFirst; Second = *src.pSecond; }
	template<class K>
	bool operator == (const K& src) const   { return (First == src); }
	template<class K>
	static UPInt CalcHash(const K& data)   { return HashF()(data); }
	inline UPInt GetHash() const           { return HashF()(First); }
	struct NodeHashF {
		template<class K>
		UPInt operator()(const K& data) const { return data.GetHash(); }
	};
	struct NodeAltHashF {
		template<class K>
		UPInt operator()(const K& data) const { return HashNode<C,U,HashF>::CalcHash(data); }
	};
};
template<class C, class HashF>
class HashsetNodeEntry { public:
	SPInt NextInChain;
	C     Value;
	HashsetNodeEntry(const HashsetNodeEntry& e)
		: NextInChain(e.NextInChain), Value(e.Value) { }
	HashsetNodeEntry(const typename C::NodeRef& keyRef, SPInt next)
		: NextInChain(next), Value(keyRef) { }
	bool    IsEmpty() const             { return NextInChain == -2;  }
	UPInt   GetCachedHash(UPInt maskValue) const  { return HashF()(Value) & maskValue; }
	void    SetCachedHash(UPInt hashValue)        { (void)hashValue; }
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
class Hash { public:
	typedef U                                                           ValueType;
	Container   mHash;
public:
	inline void    Add(const C& key, const U& value) {
		typename HashNode::NodeRef e(key, value);
		mHash.Add(e);
	}
	inline const U* Get(const C& key) const {
		const HashNode* p = mHash.GetAlt(key);
		return p ? &p->Second : 0;
	}
	typedef typename Container::Iterator        Iterator;
	Iterator        Find(const C& key)          { return mHash.FindAlt(key);  }
};
template<class C, class U,
		 class HashF = FixedSizeHash<C>,
		 int SID = Stat_Default_Mem,
		 class HashNode = Scaleform::HashNode<C,U,HashF>,
		 class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class HashLH
	: public Hash<C, U, HashF, AllocatorLH<C, SID>, HashNode, Entry> {
};
template<class C, class U,
		 class HashF = FixedSizeHash<C>,
		 int SID = Stat_Default_Mem,
		 class HashNode = Scaleform::HashNode<C,U,HashF>,
		 class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class HashDH
	: public Hash<C, U, HashF, AllocatorDH<C, SID>, HashNode, Entry,
				HashSetDH<HashNode, typename HashNode::NodeHashF,
					typename HashNode::NodeAltHashF, SID, Entry> > {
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
class RefCountImpl : public RefCountImplCore { public:
	 void    Release();
};
class RefCountVImpl : public RefCountImplCore {
};
class RefCountNTSImpl : public RefCountNTSImplCore { public:
	 void    Release() const;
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
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat> {
};
template<class C, int Stat>
class RefCountBaseWeakSupport : public RefCountBaseStatImpl<RefCountWeakSupportImpl, Stat> {
};
enum PickType { PickValue };
template <typename T>
class Pickable { public:
	Pickable() : pV(0) {}
	Pickable(T* p, PickType) : pV(p) {
		if (pV)
			pV->AddRef();
	}
	template <typename OT>
	Pickable(const Pickable<OT>& other) : pV(other.GetPtr()) {}
public:
	T* GetPtr() const { return pV; }
private:
	T* pV;
};
template<class C>
class Ptr { protected:
	C   *pObject;
public:
	inline Ptr() ;
	inline Ptr(C &robj) ;
	inline Ptr(C *pobj) {
		if (pobj) pobj->AddRef();
		pObject = pobj;
	}
	inline const Ptr<C>& operator = (const Ptr<C> &src) {
		if (src) src->AddRef();
		if (pObject) pObject->Release();
		pObject = src;
		return *this;
	}
	inline Ptr(const Ptr<C> &src) {
		if (src.pObject) src.pObject->AddRef();
		pObject = src.pObject;
	}
	inline ~Ptr() { if (pObject) pObject->Release(); }
	inline C* GetPtr() const               ;
	inline C* operator -> ()  const        { return pObject; }
	inline operator C* () const            { return pObject; }
};
}
namespace Scaleform { namespace GFx {
enum StatMovieData {
	StatMD_Default = StatGroup_GFxMovieData, StatMD_Mem,
	  StatMD_CharDefs_Mem, StatMD_ShapeData_Mem, StatMD_Tags_Mem, StatMD_Fonts_Mem,
	  StatMD_Images_Mem, StatMD_ASBinaryData_Mem, StatMD_Other_Mem,
	StatMD_Time,
	  StatMD_Load_Tks,
	  StatMD_Bind_Tks
};
enum StatMovieView {
	StatMV_Default = StatGroup_GFxMovieView, StatMV_Mem,
	  StatMV_MovieClip_Mem, StatMV_ActionScript_Mem,
		  StatMV_ASString_Mem,
	  StatMV_Text_Mem, StatMV_XML_Mem, StatMV_Other_Mem, StatMV_VM,
		StatMV_VM_VM_Mem, StatMV_VM_CallFrame_Mem, StatMV_VM_VTable_Mem, StatMV_VM_SlotInfo_Mem,
			StatMV_VM_SlotInfoHash_Mem,
		StatMV_VM_CTraits_Mem, StatMV_VM_Class_Mem, StatMV_VM_ITraits_Mem, StatMV_VM_Instance_Mem,
		StatMV_VM_AbcFile_Mem, StatMV_VM_AbcConstPool_Mem, StatMV_VM_VMAbcFile_Mem, StatMV_VM_Tracer_Mem,
	StatMV_Tks,
	  StatMV_Advance_Tks,
		StatMV_Action_Tks,
		  StatMV_Seek_Tks,
		StatMV_Timeline_Tks, StatMV_Input_Tks,
			StatMV_Mouse_Tks,
	  StatMV_ScriptCommunication_Tks,
		StatMV_GetVariable_Tks, StatMV_SetVariable_Tks, StatMV_Invoke_Tks,
		  StatMV_InvokeAction_Tks,
	  StatMV_Display_Tks,
		StatMV_FontThrash_Tks, StatMV_GradientGen_Tks, StatMV_FontMiss_Tks,
	StatMV_Counters,
	  StatMV_Invoke_Cnt, StatMV_MCAdvance_Cnt,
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
		ASStringNode*   pNextAlloc;
	};
	UInt32              RefCount;
	UInt32              HashFlags;
	unsigned            Size;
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
class ASConstString : protected ASStringNodeHolder { public:
	explicit ASConstString(ASStringNode *pnode)
	: ASStringNodeHolder(pnode) {
	}
public:
	bool        IsEmpty() const         { return pNode->Size == 0; }
	ASStringNode*       GetNode() const    { return pNode; }
};
class ASString : public ASConstString { public:
	explicit ASString(ASStringNode *pnode)
	: ASConstString(pnode) { pNode->AddRef(); }
	~ASString() { pNode->Release(); }
	bool        operator == (const ASString& str) const { return pNode == str.pNode; }
};
class ASStringManager : public RefCountBase<ASStringManager, StatMV_ASString_Mem> { public:
	ASString   CreateString(const char *pstr) { return ASString(CreateStringNode(pstr)); }
	ASString   CreateConstString(const char *pstr) { return ASString(CreateConstStringNode(pstr, SFstrlen(pstr), 0)); }
	ASStringNode*  CreateConstStringNode(const char* pstr, UPInt length, UInt32 stringFlags);
	ASStringNode*  CreateStringNode(const char* pstr);
};
template<class Builtin_Type, unsigned Builtin_Count>
class ASStringBuiltinManagerT {
	ASStringNodeHolder  Builtins[Builtin_Count];
	ASStringManager*    pStringManager;
public:
	ASString        CreateConstString(const char *pstr) const       { return pStringManager->CreateConstString(pstr); }
	ASString        CreateString(const char *pstr) const            { return pStringManager->CreateString(pstr); }
};
}}
namespace Scaleform { namespace GFx { namespace AS3 {
enum BuiltinType {
	AS3Builtin_empty_, AS3Builtin_undefined, AS3Builtin_null, AS3Builtin_void,
	AS3Builtin_true, AS3Builtin_false, AS3Builtin_boolean, AS3Builtin_number,
	AS3Builtin_string, AS3Builtin_function, AS3Builtin_object, AS3Builtin_xml,
	AS3Builtin_unknown, AS3Builtin_hitArea, AS3Builtin_comma, AS3Builtin_zero,
	AS3Builtin_NaN, AS3Builtin_Infinity, AS3Builtin_minusInfinity_, AS3Builtin_objPrefix,
	AS3Builtin_squareBracketClose, AS3Builtin_namespace, AS3Builtin_global, AS3Builtin_length,
	AS3Builtin_toString, AS3Builtin_valueOf, AS3Builtin_Class, AS3Builtin_Date,
	AS3Builtin_activate, AS3Builtin_added, AS3Builtin_addedToStage, AS3Builtin_removed,
	AS3Builtin_removedFromStage, AS3Builtin_deactivate, AS3Builtin_enterFrame, AS3Builtin_frameConstructed,
	AS3Builtin_exitFrame, AS3Builtin_timer, AS3Builtin_timerComplete, AS3Builtin_complete,
	AS3Builtin_progress, AS3Builtin_socketData, AS3Builtin_open, AS3Builtin_init,
	AS3Builtin_render, AS3Builtin_resize, AS3Builtin_mouseCursorChange, AS3Builtin_click,
	AS3Builtin_doubleClick, AS3Builtin_mouseDown, AS3Builtin_mouseMove, AS3Builtin_mouseOut,
	AS3Builtin_mouseOver, AS3Builtin_mouseUp, AS3Builtin_mouseWheel, AS3Builtin_rollOut,
	AS3Builtin_rollOver, AS3Builtin_keyDown, AS3Builtin_keyUp, AS3Builtin_gamePadAnalogChange,
	AS3Builtin_update, AS3Builtin_status, AS3Builtin_textInput, AS3Builtin_change,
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
class SPtr { public:
	friend class Value;
	typedef T       ObjType;
public:
	SPtr(ObjType* v = 0)
		: pObject(v) { AddRef(); }
	SPtr(const SPtr<ObjType>& other)
		: pObject(other.pObject) { AddRef(); }
	~SPtr() { Release(); }
public:
	SPtr(Pickable<ObjType> v)
		: pObject(v.GetPtr()) {
	}
public:
	ObjType* operator->() const;
	ObjType*  GetPtr() const { return pObject; }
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
			else {
				pObject->Release();
			}
		}
	}
private:
	mutable ObjType* pObject;
};
namespace ClassTraits {
	class Traits;
}
struct TypeInfo {
	const char* GetName() const { return Name; }
	const char* GetPkgName() const { return PkgName; }
	UInt32              Flags;
	UInt16              InstanceSize;
	UInt16              ClassMethodNum;
	UInt16              ClassMemberNum;
	const char*         Name;
	const char*         PkgName;
};
struct ClassInfo {
	const TypeInfo*     Type;
	const char* GetName() const { return Type->GetName(); }
	const char* GetPkgName() const { return Type->GetPkgName(); }
};
namespace Abc {
	enum NamespaceKind {
		NS_Undefined = -1, NS_Public, NS_Protected, NS_StaticProtected,
		NS_Private, NS_Explicit,
		NS_PackageInternal
	};
	class MbiInd {
	};
}
}}}
namespace Scaleform { namespace GFx {
class InteractiveObject;
class KeyboardState : public RefCountBase<KeyboardState, Stat_Default_Mem> { public:
	class IListener {
	};
};
}}
namespace Scaleform { namespace SIMD {
namespace SSE {
class InstructionSet { public:
	static void Prefetch(const void * p, int offset) { return _mm_prefetch( (const char*)p + offset, 2 ); }
	template<class T>
	static void PrefetchObj( const T * obj ) {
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
template <class T>
class Point { public:
	T   x;
	T   y;
};
template <class T>
class RectData {
};
template <class T>
class Rect : public RectData<T> {
};
typedef Point<float> PointF;
typedef Rect<float>  RectF;
}}
namespace Scaleform { namespace Render {
class Color { public:
	inline const Color&   operator =  (const Color &c)        ;
};
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data {
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T> {
};
typedef Matrix2x4<float> Matrix2F;
}}
namespace Scaleform {
enum GStatRenderer {
	StatRender_Default = StatGroup_Renderer, StatRender_Mem,
		StatRender_MeshStaging_Mem, StatRender_RenderPipeline_Mem, StatRender_MeshCacheMgmt_Mem, StatRender_Context_Mem,
		StatRender_NodeData_Mem, StatRender_TreeCache_Mem, StatRender_TextureManager_Mem, StatRender_MatrixPool_Mem,
		StatRender_Text_Mem,
		StatRender_Font_Mem
};
}
namespace Scaleform { namespace Render {
class Cxform { public:
};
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
namespace InstanceTraits {
	class Traits;
}
class CheckResult { public:
	CheckResult(bool r)
		: Result(r) {
	}
public:
	operator bool() const { return Result; }
private:
	bool Result;
};
enum TCodeType {
	CT_Method = 0U, CT_Get = 1U,
	CT_Set = 2U
};
struct ThunkInfo {
	typedef void (*TThunkFunc)(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
	TThunkFunc Method;
	const TypeInfo** ArgType;
	const char* Name;
	const char* NamespaceName;
	UPInt   NsKind:4;
	UPInt   CodeType_:2;
	Abc::NamespaceKind GetNsKind() const { return static_cast<Abc::NamespaceKind>(NsKind); }
	TCodeType GetCodeType() const { return static_cast<TCodeType>(CodeType_); }
};
class Value { public:
	typedef Double Number;
	enum KindType {
		kUndefined = 0, kBoolean, kInt, kUInt,
		kNumber, kThunk, kMethodInd, kVTableInd,
		kInstanceTraits, kClassTraits, kString, kNamespace,
		kObject, kClass, kFunction, kThunkFunction,
		kThunkClosure, kVTableIndClosure,
	};
public:
	inline
	Value() : Flags(kUndefined) {
	}
	inline
	Value(SInt32 v, const Traits& tr, KindType k)
	: Flags(k)
	, value(v, tr) {
	}
	inline
	explicit Value(bool v);
	inline
	Value(const ThunkInfo& v)
	: Flags(kThunk)
	, value(v) {
	}
	Value(const ASString& v);
	explicit Value(Object* v);
	~Value() { Release(); }
public:
	void Assign(const Value& other);
public:
	Value& operator =(const Value& other) { Assign(other); return *this; }
public:
	inline
	void SetWeakRef(bool v = true) { Flags = (Flags & ~weakRefMask) | (-static_cast<SInt32>(v) & weakRefMask); }
public:
	SInt32 AsInt() const { return value; }
public:
	static const Value& GetUndefined();
public:
	bool IsWeakRef() const { return (Flags & weakRefMask) != 0; }
public:
	enum { kindMask = 0x1F, valueTypeMask = 0x60, valueTypeOffset = 5, withMask = 0x100, weakRefMask = 0x200, artClassMask = 0x400, superCallMask = 0x800 };
	inline
	KindType GetKind() const { return static_cast<KindType>(Flags & kindMask); }
public:
	static bool IsRefCounted(const KindType k) { return k > kClassTraits; }
	bool IsRefCounted() const { return IsRefCounted(GetKind()); }
private:
	inline
	void AddRefString() const { value.VS._1.VStr->AddRef(); }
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
	inline
	void SetKind(KindType v) { Flags = (Flags & ~kindMask) | (static_cast<UInt32>(v)); }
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
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
class AbsoluteIndex { public:
	explicit AbsoluteIndex(SPInt ind)
	: Index(ind) {
	}
public:
	bool operator <(UPInt other) { return Index < 0 ? true : (UPInt)Index < other; }
public:
	UInt32 Get() const { return static_cast<UInt32>(Index); }
	SPInt GetRaw() const { return Index; }
	bool IsValid() const { return Index >= 0; }
protected:
	SPInt Index;
};
}}}
namespace Scaleform {
namespace GFx {
	class MovieImpl;
	class LoadProcess;
}
}
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat = Stat_Default_Mem>
class RefCountBaseGC : public NewOverrideBase<Stat> {
	friend class Value;
	template <typename T> friend class SPtr;
	template <typename T> friend class Scaleform::Pickable;
public:
	typedef class RefCountCollector<Stat> Collector;
	typedef void (*GcOp)(Collector* prcc, const RefCountBaseGC<Stat>** pchild );
private:
	enum {
		Flag_InRootList     = 0x80000000u, Mask_State          = 0x7, Shift_State         = 28, Flag_DeleteLast     = 0x8000000,
		Flag_HasWeakRef     = 0x4000000, Flag_HasFinalize    = 0x2000000, Flag_InList         = 0x1000000, Flag_DelayedRelease = 0x0800000,
		Flag_ToBeFinalized  = 0x0400000,
		Mask_RefCount       = 0x03FFFFF
	};
	enum States {
		State_InUse     = 0, State_InCycle   = 1, State_Garbage   = 2, State_Root      = 3,
		State_Removed   = 4,
		State_TempInUse = 5
	};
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
template <int Stat = Stat_Default_Mem>
class RefCountCollector : public RefCountBase<RefCountCollector<Stat>, Stat> {
};
// src: Scaleform GFx 4.3.28 Src/GFx/AS3/AS3_GC.h:576-578
template <int Stat>
inline
void RefCountBaseGC<Stat>::Release() const {
	if (IsRefCntZero())
		return;
	Decrement();
	ReleaseInternal();
}
typedef RefCountBaseGC<Mem_Stat> GASRefCountBaseType;
class WeakProxy : public NewOverrideBase<Mem_Stat> { public:
	void AddRef() const { ++RefCount; }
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
namespace Scaleform { namespace GFx { namespace AS3 {
	class VMAbcFile;
}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc {
	typedef ArrayLH_POD<UPInt, StatMV_VM_AbcFile_Mem>  TOpCode;
typedef const TOpCode::ValueType*   TOpCodeVTP;
class TraitInfo : public NewOverrideBase<StatMV_VM_AbcFile_Mem> {
};
class HasTraits : public NewOverrideBase<StatMV_VM_AbcFile_Mem> {
};
}}}}
namespace Scaleform { namespace GFx { namespace AS3 {
class VTable;
class SlotInfo {
	friend class Traits;
public:
	enum {
		aReadOnlyOffset     = 0, aDontEnumOffset     = 1, aDontDeleteOffset   = 2, aInternalOffset     = 3,
		aCppBindingOffset   = 4, aBindingTypeOffset  = 5,
		aValueIndOffset     = 9
	};
	enum Attribute {
		aNone       = 0, aReadOnly   = 1 << aReadOnlyOffset, aDontEnum   = 1 << aDontEnumOffset, aDontDelete = 1 << aDontDeleteOffset,
		aInternal   = 1 << aInternalOffset,
		aCppBinding = 1 << aCppBindingOffset
	};
public:
	enum BindingType {
		BT_Unknown = 0, BT_ValueArray, BT_Value, BT_ObjectAS,
		BT_ObjectCpp, BT_Boolean, BT_Int, BT_UInt,
		BT_Number, BT_String, BT_ConstChar, BT_Code,
		BT_Get, BT_Set,
		BT_GetSet
	};
public:
	SlotInfo(
		Pickable<const Instances::fl::Namespace> ns,
		const ClassTraits::Traits* ctraits,
		int a = aDontEnum
		);
	SlotInfo(const SlotInfo& other);
	~SlotInfo();
public:
	static
	bool IsValidCodeBT(SlotInfo::BindingType bt) { return bt == BT_Unknown || bt >= BT_Code; }
private:
	void Bind(BindingType dt, AbsoluteIndex offset) {
		SetBindingType(dt);
		SetValueInd(offset);
	}
public:
	const Instances::fl::Namespace& GetNamespace() const { return *pNs; }
	BindingType GetBindingType() const { return static_cast<BindingType>(BindType); }
	AbsoluteIndex GetAValueInd() const { return AbsoluteIndex(ValueInd); }
private:
	void SetBindingType(BindingType bt) { BindType = bt; }
	void SetValueInd(AbsoluteIndex offset) { ValueInd = offset.GetRaw(); }
	void SetFlagsFromInt(int a);
private:
	SInt32  ReadOnly:2;
	SInt32  DontEnum:2;
	SInt32  DontDelete:2;
	SInt32  Internal:2;
	SInt32  CppBinding:2;
	SInt32  BindType:5;
	SInt32  ValueInd:17;
	SInt32  Padding01;
	SPtr<const Instances::fl::Namespace>    pNs;
	mutable SPtr<const ClassTraits::Traits> CTraits;
	SPtr<VMAbcFile>                         File;
	const Abc::TraitInfo*                   TI;
};
}}}
namespace Scaleform {
template<class T> class AutoPtr { private:
	T*   pObject;
	bool Owner;
};
}
namespace Scaleform { namespace GFx { namespace AS3 {
class Multiname { public:
	Multiname(Instances::fl::Namespace& ns, const Value& name = Value::GetUndefined());
};
enum BuiltinTraitsType {
	Traits_Unknown, Traits_Boolean, Traits_SInt, Traits_UInt,
	Traits_Number, Traits_String, Traits_Namespace, Traits_Array,
	Traits_ByteArray, Traits_Date, Traits_Function, Traits_Dictionary,
	Traits_Vector_int, Traits_Vector_uint, Traits_Vector_double, Traits_Vector_String,
	Traits_Vector_object, Traits_QName, Traits_XML, Traits_XMLList,
	Traits_Activation, Traits_Catch, Traits_DisplayObject_Begin, Traits_DisplayObject = Traits_DisplayObject_Begin,
	Traits_InteractiveObject, Traits_Shape, Traits_MorphShape, Traits_AVM1Movie,
	Traits_Bitmap, Traits_SimpleButton, Traits_DisplayObjectContainer, Traits_Sprite,
	Traits_MovieClip, Traits_Stage, Traits_Loader,
	Traits_DisplayObject_End
};
class Object : public GASRefCountBase { public:
	virtual CheckResult SetProperty(const Multiname& prop_name, const Value& value);
	virtual CheckResult GetProperty(const Multiname& prop_name, Value& value);
};
class Class : public Object {
};
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
class ASStringNodePtrHashFunc { public:
	UPInt operator()(const Ptr<ASStringNode>& data) const
	{ return (UPInt) data->HashFlags; }
};
class Slots { public:
	typedef SlotInfo ValueType;
	typedef HashUncachedLH<Ptr<ASStringNode>, UInt32, ASStringNodePtrHashFunc, StatMV_VM_SlotInfoHash_Mem> SetType;
public:
	const SlotInfo& GetSlotInfo(AbsoluteIndex ind) const {
		if (ind < FirstOwnSlotNum) { return Parent->GetSlotInfo(ind); }
		return VArray[ind.Get() - FirstOwnSlotNum].Value;
	}
public:
	const SetType::ValueType* FindSlotValues(const ASString& name) const { return Set.Get(name.GetNode()); }
	SPInt GetPrevSlotIndex(SPInt ind) const {
		if (static_cast<UPInt>(ind) < FirstOwnSlotNum) { return Parent->GetPrevSlotIndex(ind); }
		return VArray[ind - FirstOwnSlotNum].Prev;
	}
protected:
	AbsoluteIndex FindSlotInfoIndex(const ASString& name, const Instances::fl::Namespace& ns) const;
	SlotInfo& GetOwnSlotInfo(AbsoluteIndex ind) { return VArray[ind.Get() - FirstOwnSlotNum].Value; }
protected:
	AbsoluteIndex Add(const ASString& k, const ValueType& v);
private:
	struct Pair {
		Pair(const ValueType& _1, const Ptr<ASStringNode>& _2)
			: Key(_2)
			, Prev(-1)
			, Value(_1) {
		}
		Ptr<ASStringNode>   Key;
		SPInt               Prev;
		ValueType           Value;
	};
	typedef ArrayLH<Pair, StatMV_VM_SlotInfo_Mem> VArrayType;
	UPInt           FirstOwnSlotNum;
	const Slots*    Parent;
	VArrayType      VArray;
	SetType         Set;
};
class Traits : public GASRefCountBase, public Slots { public:
	VM& GetVM() const { return *pVM; }
	VTable& GetVT() const;
	StringManager& GetStringManager() const;
protected:
	CheckResult RegisterWithVT(const ASString& mn_name, const SlotInfo& nsi, const Value& v, SlotInfo::BindingType bt);
	void Add2VT(const ClassInfo& ci, const ThunkInfo& func);
private:
	void Add2VT(
		SlotInfo& si,
		const Value& v,
		SlotInfo::BindingType new_bt
		);
	void Add2VT(
		const ASString& mn_name,
		const Instances::fl::Namespace& mn_ns,
		const SlotInfo& nsi,
		const Value& v,
		SlotInfo::BindingType bt
		);
	void UpdateVT(
		const SlotInfo& si,
		const Value& v,
		SlotInfo::BindingType new_bt
		);
	void UpdateVT4IM(
		const ASString& mn_name,
		const Instances::fl::Namespace& mn_ns,
		const Value& v,
		SlotInfo::BindingType bt
		);
	static SlotInfo::BindingType GetNewBT(SlotInfo::BindingType bt, SlotInfo::BindingType new_bt);
protected:
	AbsoluteIndex       FirstOwnSlotInd;
	UPInt               FixedValueSlotNumber;
private:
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
	class Traits : public AS3::Traits { public:
		InstanceTraits::Traits& GetInstanceTraits() const { return *ITraits; }
	private:
		SPtr<InstanceTraits::Traits> ITraits;
	};
}
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
extern const char* Scaleform_GFx_AS3_NS_AS3;
namespace InstanceTraits {
	class Traits : public AS3::Traits {
	};
	class CTraits : public Traits {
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
namespace InstanceTraits { namespace fl {
	class Object : public CTraits {
	};
}}
namespace ClassTraits { namespace fl {
	class Object : public Traits {
	};
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
namespace Instances { namespace fl {
	class Namespace : public GASRefCountBase { public:
		const ASString& GetUri() const      { return Uri; }
		Abc::NamespaceKind GetKind() const      { return static_cast<Abc::NamespaceKind>(Kind); }
		bool GetIsInterface() const { return IsInterface; }
	private:
		SPInt                           Kind:4;
		UPInt                           IsInterface:1;
		VM&                             VMRef;
		ASString                        Uri;
	};
}}
namespace InstanceTraits { namespace fl {
	class Namespace : public fl::Object { public:
		Pickable<Instances::fl::Namespace> MakeInternedInstance(Abc::NamespaceKind kind, const ASString& uri,
			const Value& prefix = Value::GetUndefined());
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
};
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
class VSBase { public:
	typedef Value ValueType;
protected:
	ValueType*  pCurrent;
	ValueType*  pStack;
};
class ValueStack : public VSBase { public:
	struct Page {
	};
private:
	Page*   pCurrentPage;
	Page*   pReserved;
};
class VRFBase { public:
	typedef Value ValueType;
protected:
	UInt16      ReservedNum;
	ValueType*  pRF;
};
class ValueRegisterFile : public VRFBase { public:
	struct Page {
	};
private:
	UInt16      MaxReservedPageSize;
	Page*       pCurrentPage;
	Page*       pReserved;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
class VMFile : public GASRefCountBase {
};
class VMAbcFile : public VMFile {
};
typedef ValueRegisterFile RegistersType;
class CallFrame : public NewOverrideBase<StatMV_VM_CallFrame_Mem> { private:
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
class VM : public NewOverrideBase<StatMV_VM_VM_Mem> {
	friend class MovieRoot;
public:
	virtual ~VM();
public:
	enum ErrorID {
		eIllegalOverrideError                           = 1053,
	};
public:
	class Error { public:
		Error(VM::ErrorID id, VM& vm);
	private:
		VM::ErrorID ID;
		ASString Message;
	};
public:
	typedef ValueStack OpStackType;
	typedef ArrayPagedCC<CallFrame, 6, 64, StatMV_VM_VM_Mem> CallStackType;
public:
	StringManager& GetStringManager() const { return StringManagerRef; }
public:
	const ClassTraits::fl::Namespace& GetClassTraitsNamespace() const { return *TraitsNamespace; }
public:
	void ThrowVerifyError(const Error& e);
public:
	Pickable<Instances::fl::Namespace> MakeInternedNamespace(Abc::NamespaceKind kind, const char* name) const;
	Pickable<Instances::fl::Namespace> MakeInternedNamespace(Abc::NamespaceKind kind, const ASString& uri) const;
	Instances::fl::Namespace& GetPublicNamespace() const { return *PublicNamespace; }
	Pickable<Instances::fl::Namespace> MakePublicNamespace() const {
		return Pickable<Instances::fl::Namespace>(PublicNamespace.GetPtr(), PickValue);
	}
	Instances::fl::Namespace& GetAS3Namespace() const { return *AS3Namespace; }
private:
	void ThrowErrorInternal(const Error& e, const TypeInfo& ti);
private:
	class GCGuard {
	};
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
	SPtr<Instances::fl::Namespace>          AS3Namespace;
	SPtr<Instances::fl::Namespace>          VectorNamespace;
	SPtr<Instances::fl::Namespace>          ProxyNamespace;
	SPtr<Instances::fl::Namespace>          XMLNamespace;
	SPtr<ClassTraits::ClassClass>               TraitsClassClass;
	SPtr<ClassTraits::fl::Object>               TraitsObject;
	SPtr<ClassTraits::fl::Namespace>            TraitsNamespace;
};
inline
StringManager& Traits::GetStringManager() const { return GetVM().GetStringManager(); }
}}}
namespace Scaleform {
struct MemPoolImmediateFree {
};
template <UPInt N = 512, UPInt A = sizeof(void*), class AFP = MemPoolImmediateFree>
class StackMemPool : AFP {
};
}
namespace Scaleform {
class FmtResource {
};
}
namespace Scaleform { namespace GFx { namespace AS3 {
class VTable : public NewOverrideBase<StatMV_VM_VTable_Mem> {
	friend class Traits;
public:
	Traits& GetTraits() const { return *pTraits; }
private:
	void SetMethod(
		AbsoluteIndex ind,
		const Value& m,
		SlotInfo::BindingType dt
		);
	AbsoluteIndex AddMethod(
		const Value& m,
		SlotInfo::BindingType dt
		);
private:
	typedef ArrayLH<Value, StatMV_VM_VTable_Mem>    MethodsT;
	Traits*         pTraits;
	MethodsT        VTMethods;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
// @f4-second-body 0x1420c6b30
void Value::ReleaseWeakRef() {
	Bonus.pWeakProxy->Release();
	Bonus.pWeakProxy = 0;
	value.VS._1.VObj = 0;
	value.VS._2.VObj = 0;
	SetWeakRef(false);
	SetKind(kUndefined);
}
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
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
// @f4-second-body 0x1420634f0
SlotInfo::SlotInfo(
	Pickable<const Instances::fl::Namespace> ns,
	const ClassTraits::Traits* ctraits,
	int a
	)
: ReadOnly(false)
, DontEnum(false)
, DontDelete(false)
, Internal(false)
, CppBinding(false)
, BindType(BT_Unknown)
, ValueInd(-1)
, Padding01(0)
, pNs(ns)
, CTraits(ctraits)
, File(0)
, TI(0) { SetFlagsFromInt(a); }
// @f4-second-body 0x142063420
SlotInfo::SlotInfo(const SlotInfo& other)
: ReadOnly(other.ReadOnly)
, DontEnum(other.DontEnum)
, DontDelete(other.DontDelete)
, Internal(other.Internal)
, CppBinding(other.CppBinding)
, BindType(other.BindType)
, ValueInd(other.ValueInd)
, Padding01(0)
, pNs(other.pNs)
, CTraits(other.CTraits)
, File(other.File)
, TI(other.TI) {
}
// @f4-second-body 0x14206dde0
SlotInfo::~SlotInfo() {
}
// @f4-second-body 0x1420cfc70
void SlotInfo::SetFlagsFromInt(int a) {
	ReadOnly = (a & aReadOnly) != 0;
	DontEnum = (a & aDontEnum) != 0;
	DontDelete = (a & aDontDelete) != 0;
	Internal = (a & aInternal) != 0;
	CppBinding = (a & aCppBinding) != 0;
}
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
inline
SlotInfo::BindingType GetDataType(TCodeType ct) {
	SlotInfo::BindingType dt = SlotInfo::BT_Code;
	switch (ct) {
	case CT_Method:
		dt = SlotInfo::BT_Code;
		break;
	case CT_Get:
		dt = SlotInfo::BT_Get;
		break;
	case CT_Set:
		dt = SlotInfo::BT_Set;
		break;
	}
	return dt;
}
// @f4-second-body 0x14207a930
Scaleform::GFx::AS3::AbsoluteIndex Slots::Add(const ASString& k, const ValueType& v) {
	UPInt result;
	result = VArray.GetSize();
	VArray.PushBack(VArrayType::ValueType(v, k.GetNode()));
	ASStringNode* node = k.GetNode();
	const SPInt index = static_cast<SPInt>(result);
	SetType::Iterator it = Set.Find(node);
	if (it.IsEnd()) {
		Set.Add(node, static_cast<UInt32>(index + FirstOwnSlotNum));
		VArray[index].Prev = -1;
	} else {
		const SPInt cur_ind = it->Second;
		VArray[index].Prev = cur_ind;
		it->Second = static_cast<UInt32>(index + FirstOwnSlotNum);
	}
	return AbsoluteIndex(result + FirstOwnSlotNum);
}
// @f4-second-body 0x14209c580
AbsoluteIndex Slots::FindSlotInfoIndex(const ASString& name, const Instances::fl::Namespace& ns) const {
	const SetType::ValueType *values = FindSlotValues(name);
	if (values) {
		for (SPInt ind = *values; ind >= 0; ind = GetPrevSlotIndex(ind)) {
			const AbsoluteIndex index(ind);
			const SlotInfo& si = GetSlotInfo(index);
			const Instances::fl::Namespace& cur_ns = si.GetNamespace();
			if (cur_ns.GetKind() == ns.GetKind()) {
				switch (ns.GetKind()) {
				case Abc::NS_Protected:
					return index;
				case Abc::NS_Private:
					if (&ns == &cur_ns)
						return index;
					break;
				default:
					if (cur_ns.GetUri() == ns.GetUri())
						return index;
					break;
				}
			}
		}
	}
	return AbsoluteIndex(-1);
}
// @f4-second-body 0x1420a8f50
SlotInfo::BindingType Traits::GetNewBT(SlotInfo::BindingType bt, SlotInfo::BindingType new_bt) {
	if ((bt == SlotInfo::BT_Get && new_bt == SlotInfo::BT_Set) || (bt == SlotInfo::BT_Set && new_bt == SlotInfo::BT_Get))
		bt = SlotInfo::BT_GetSet;
	return bt;
}
// @f4-second-body 0x142079630
void Traits::Add2VT(SlotInfo& si, const Value& v, SlotInfo::BindingType new_bt) {
	VTable& vt = GetVT();
	AbsoluteIndex method_ind = si.GetAValueInd();
	si.CppBinding = true;
	if (method_ind.IsValid()) {
		const SlotInfo::BindingType bt = si.GetBindingType();
		if (bt == SlotInfo::BT_Code && new_bt != bt) {
			return;
		} else if ((bt == SlotInfo::BT_GetSet || bt == SlotInfo::BT_Get || bt == SlotInfo::BT_Set) && new_bt == SlotInfo::BT_Code) {
		}
		vt.SetMethod(method_ind, v, new_bt );
		new_bt = GetNewBT(bt, new_bt);
		if (new_bt != bt)
			si.Bind(new_bt, method_ind);
	} else { si.Bind(new_bt, vt.AddMethod(v, new_bt )); }
}
// @f4-second-body 0x1420dacb0
void Traits::UpdateVT(const SlotInfo& si, const Value& v, SlotInfo::BindingType new_bt) {
	VTable& vt = GetVT();
	AbsoluteIndex method_ind = si.GetAValueInd();
	const SlotInfo::BindingType bt = si.GetBindingType();
	if (bt == SlotInfo::BT_Code && new_bt != bt) {
		return;
	} else if ((bt == SlotInfo::BT_GetSet || bt == SlotInfo::BT_Get || bt == SlotInfo::BT_Set) && new_bt == SlotInfo::BT_Code) {
	}
	vt.SetMethod(method_ind, v, new_bt );
}
void Traits::Add2VT(const ClassInfo& ci, const ThunkInfo& func) {
	ASString method_name = GetStringManager().CreateConstString(func.Name);
	Pickable<Instances::fl::Namespace> ns;
	VM& vm = GetVM();
	{
		const bool empty_ns_name = func.NamespaceName == 0 || *func.NamespaceName == 0;
		if (!empty_ns_name) {
			if (func.NamespaceName == Scaleform_GFx_AS3_NS_AS3 || strcmp(func.NamespaceName, Scaleform_GFx_AS3_NS_AS3) == 0)
				ns = Pickable<Instances::fl::Namespace>(&vm.GetAS3Namespace(), PickValue);
			else
				ns = vm.MakeInternedNamespace(func.GetNsKind(), func.NamespaceName);
		} else {
			const bool empty_class_name = ci.GetName() == 0 || *ci.GetName() == 0;
			const bool empty_pkg_name = ci.GetPkgName() == 0 || *ci.GetPkgName() == 0;
			if (empty_class_name && !empty_pkg_name)
				ns = vm.MakeInternedNamespace(func.GetNsKind(), ci.GetPkgName());
			else
				ns = vm.MakePublicNamespace();
		}
	}
	if (!RegisterWithVT(
		method_name,
		SlotInfo(
			ns,
			0,
			SlotInfo::aDontEnum
			),
		func,
		GetDataType(func.GetCodeType())
		)) {
		vm.ThrowVerifyError(VM::Error(VM::eIllegalOverrideError, vm
			));
	}
}
// @f4-second-body 0x1420daba0
void Traits::UpdateVT4IM(const ASString& mn_name, const Instances::fl::Namespace& mn_ns, const Value& v, SlotInfo::BindingType bt) {
	VM& vm = GetVM();
	if (&mn_ns == &vm.GetPublicNamespace()) {
		const SetType::ValueType *values = FindSlotValues(mn_name);
		for (SPInt ind = *values; ind >= 0; ind = GetPrevSlotIndex(ind)) {
			const AbsoluteIndex index(ind);
			const SlotInfo& si = GetSlotInfo(index);
			const Instances::fl::Namespace& ns = si.GetNamespace();
			if (ns.GetIsInterface()) {
				UpdateVT(si, v, bt);
				break;
			}
		}
	}
}
// @f4-second-body 0x142079710
void Traits::Add2VT(const ASString& mn_name, const Instances::fl::Namespace& mn_ns, const SlotInfo& nsi, const Value& v, SlotInfo::BindingType bt) {
	const AbsoluteIndex ind = Add(mn_name, nsi);
	SlotInfo& si = GetOwnSlotInfo(ind);
	UpdateVT4IM(mn_name, mn_ns, v, bt);
	Add2VT(si, v, bt);
}
// @f4-second-body 0x1420c5860
CheckResult Traits::RegisterWithVT(const ASString& mn_name, const SlotInfo& nsi, const Value& v, SlotInfo::BindingType bt) {
	bool result = false;
	const Instances::fl::Namespace& mn_ns = nsi.GetNamespace();
	AbsoluteIndex ind = FindSlotInfoIndex(mn_name, mn_ns);
	if (ind.IsValid()) {
		const SlotInfo& si = GetSlotInfo(ind);
		const SlotInfo::BindingType cur_bt = si.GetBindingType();
		if (SlotInfo::IsValidCodeBT(cur_bt)) {
			const SlotInfo::BindingType new_bt = GetNewBT(cur_bt, bt);
			if (new_bt != bt)
				Add2VT(mn_name, mn_ns, si, v, bt);
			else {
				UpdateVT4IM(mn_name, mn_ns, v, bt);
				UpdateVT(si, v, bt);
			}
			result = true;
		}
	} else {
		Add2VT(mn_name, mn_ns, nsi, v, bt);
		result = true;
	}
	return result;
}
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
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
// @f4-second-body 0x14207dae0
void Value::AddRefInternal() const {
	KindType k = GetKind();
	switch(k) {
	case kString:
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
// @f4-second-body 0x14207db50
void Value::AddRefWeakRef() const { Bonus.pWeakProxy->AddRef(); }
// @f4-second-body 0x142080fd0
void Value::Assign(const Value& other) {
	if (&other != this) {
		Release();
		SIMD::IS::PrefetchObj(&other);
		memcpy(this, &other, sizeof(Value));
		AddRef();
	}
}
// @f4-second-body 0x1420ae1d0
const Value& Value::GetUndefined() {
	static Value v;
	return v;
}
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
namespace fl {
	extern const TypeInfo Scaleform_GFx_AS3_fl_VerifyErrorTI;
}
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
// @f4-second-body 0x1420b72a0
Pickable<Instances::fl::Namespace> VM::MakeInternedNamespace(Abc::NamespaceKind kind,
											   const ASString& uri) const {
	if (uri.IsEmpty() && kind == Abc::NS_Public)
		return Pickable<Instances::fl::Namespace>(&GetPublicNamespace(), PickValue);
	InstanceTraits::fl::Namespace& nsInstanceTraits = static_cast<InstanceTraits::fl::Namespace&>(GetClassTraitsNamespace().GetInstanceTraits());
	return nsInstanceTraits.MakeInternedInstance(kind, uri, Value::GetUndefined());
}
// @f4-second-body 0x1420b73e0
Pickable<Instances::fl::Namespace> VM::MakeInternedNamespace(Abc::NamespaceKind kind,
											   const char* name) const {
	if (!name) name = "";
	return MakeInternedNamespace(kind, GetStringManager().CreateString(name));
}
// @f4-second-body 0x1420d8830
void VM::ThrowVerifyError(const Error& e) { ThrowErrorInternal(e, fl::Scaleform_GFx_AS3_fl_VerifyErrorTI); }
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
// @f4-second-body 0x1420d0b10
void VTable::SetMethod(AbsoluteIndex ind, const Value& m, SlotInfo::BindingType dt ) {
	Value* vt_value = 0;
	switch(dt) {
	case SlotInfo::BT_Code:
	case SlotInfo::BT_Get:
		vt_value = &VTMethods[ind.Get()];
		break;
	case SlotInfo::BT_Set:
		vt_value = &VTMethods[ind.Get() + 1];
		break;
	default:
		((void)0);
		break;
	}
	if (m.GetKind() == Value::kInt) {
		*vt_value = Value(m.AsInt(), GetTraits(), Value::kMethodInd);
	} else
		*vt_value = m;
}
// @f4-second-body 0x14207d190
AbsoluteIndex VTable::AddMethod(const Value& m, SlotInfo::BindingType dt ) {
	UPInt ind;
	switch(dt) {
	case SlotInfo::BT_Code:
		ind = VTMethods.GetSize();
		VTMethods.PushDefault();
		break;
	case SlotInfo::BT_Get:
		ind = VTMethods.GetSize();
		VTMethods.PushDefault();
		VTMethods.PushDefault();
		break;
	case SlotInfo::BT_Set:
		VTMethods.PushDefault();
		ind = VTMethods.GetSize();
		VTMethods.PushDefault();
		break;
	default:
		((void)0);
		ind = 0;
		break;
	}
	if (m.GetKind() == Value::kInt) {
		VTMethods[ind] = Value(m.AsInt(), GetTraits(), Value::kMethodInd);
	} else
		VTMethods[ind] = m;
	return AbsoluteIndex(VTMethods.GetSize() - (dt == SlotInfo::BT_Code ? 1 : 2));
}
}}}
