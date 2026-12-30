// Functions of Scaleform/gfx/as3/obj/as3_obj_xml in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <atomic>
#include <new>
#include <string.h>
#include <intrin.h>
#include <windows.h>
#include <math.h>
#include <cmath>
#include "shared/AllocInfo.h"
#include "shared/FirstBase.h"
#include "shared/SecondBase.h"
#include "shared/ASStringNode.h"

// @f4 0x14219ae30  Scaleform/gfx/as3/obj/as3_obj_function.cpp:316
namespace ns_Scaleform_GFx_AS3_Instances_FunctionBase_PushResult {
struct Record;
void Scaleform_GFx_AS3_Value_AddRefWeakRef(Record*);

namespace Scaleform { namespace GFx { namespace AS3 {

// src: PC_PDB_2019 Scaleform::GFx::AS3::Value
class Value
{
public:
    struct LocalVU
    {
        unsigned __int64 first;
        unsigned __int64 second;
    };

    // src: PC_PDB_2019 Scaleform::GFx::AS3::Value
    Value(const Value& other) throw()
        : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if ((int)(other.Flags & 0x1f) > 9)
            other.AddRef();
    }

    // src: PC_PDB_2019 0x1420b5ef0
    bool IsWeakRef() const
    {
        return ((Flags >> 9) & 1) != 0;
    }

    unsigned long Flags;
    void* Bonus;
    LocalVU value;

private:
    // src: PC_PDB_2019 0x14207da40
    void AddRef() const
    {
        if (IsWeakRef())
            Scaleform_GFx_AS3_Value_AddRefWeakRef((Record*)this);
        else
            AddRefInternal();
    }

    // src: PC_PDB_2019 0x14207dae0
    void AddRefInternal() const;
};

struct ValueStack
{
    char pad00[0x40];
    Value* pCurrent;

    void Push(const Value& v)
    {
        ++pCurrent;
        ::new(pCurrent) Value(v);
    }
};

struct LocalVM
{
    char pad00[0x80];
    ValueStack* stack;
};

namespace Instances {

// src: PC_PDB_2019 Scaleform::GFx::AS3::Instances::FunctionBase
class FunctionBase
{
protected:
    void PushResult(Value& value) const;

private:
    char pad00[0x28];
    LocalVM* vm;
};

// src: PC_PDB_2019 0x14219ae30
void FunctionBase::PushResult(Value& value) const
{
    vm->stack->Push(value);
}

}
}}}
}   // namespace ns_Scaleform_GFx_AS3_Instances_FunctionBase_PushResult

// @f4 0x14219ae90  Scaleform/gfx/as3/as3_vm.h:2479
namespace ns_Scaleform_GFx_AS3_VM_PushResult {
struct Value {
    uint32_t flags;
    uint32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct VM {
    uint8_t unk00[0x40];
    Value* writePos;
    void PushResult(Value* record);
};

void Scaleform_GFx_AS3_Value_AddRefWeakRef(Value* record);
void Scaleform_GFx_AS3_Value_AddRefInternal(Value* record);

void VM::PushResult(Value* value)
{
    ++writePos;
    Value* dest = writePos;
    if (dest == 0)
        return;

    dest->flags = value->flags;
    dest->unk08 = value->unk08;
    dest->unk10 = value->unk10;
    dest->unk18 = value->unk18;

    uint32_t flags = value->flags;
    int32_t kind = (int32_t)(flags & 0x1f);
    if (kind > 9) {
        uint8_t upper = (uint8_t)(flags >> 9);
        if (upper & 1)
            return Scaleform_GFx_AS3_Value_AddRefWeakRef(value);
        return Scaleform_GFx_AS3_Value_AddRefInternal(value);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_VM_PushResult

// @f4 0x14219aee0  Scaleform/kernel/SF_File.h:315
namespace ns_Scaleform_DelegatedFile_Read {
struct Object;
struct File;

struct Object
{
    uint8_t pad0[0x10];
    File* m10; // +0x10
};

struct File
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
};


void Scaleform_DelegatedFile_Read(Object* apArg1)
{
    apArg1->m10->vf10();
}
}   // namespace ns_Scaleform_DelegatedFile_Read

// @f4 0x14219aef0  Scaleform/kernel/sf_allocator.h:158
namespace ns_Scaleform_AllocatorBaseLH_328_Realloc {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern int64_t * Scaleform_Memory_pGlobalHeap;

void Scaleform_AllocatorBaseLH_328_Realloc(uint64_t p,uint64_t newSize)
{
                     ((Callback3V)(*(uint64_t *)(*Scaleform_Memory_pGlobalHeap + 0x58)))((uint64_t)(Scaleform_Memory_pGlobalHeap), (uint64_t)(p), (uint64_t)(newSize));
  return;
}
}   // namespace ns_Scaleform_AllocatorBaseLH_328_Realloc

// @f4 0x14219af10  Scaleform/gfx/as3/obj/as3_obj_global.cpp:499
namespace ns_Scaleform_GFx_AS3_Instances_fl_GlobalObjectCPP_RegisterClassInfoTable {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/AS3_Obj_All.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14219af10
typedef __int64 ptrdiff_t;
extern "C" size_t strlen(const char* text);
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
inline void*   operator new        (Scaleform::UPInt n, void *ptr)   ;
inline void    operator delete     (void *ptr, void *ptr2)           ;
namespace Scaleform {
struct AtomicOpsRawBase
{
};
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
};
template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
template<class T>
class AtomicValueBase
{
};
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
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
struct ListNode
{
};
}
namespace Scaleform {
class SysAllocBase
{
};
}
namespace Scaleform {
struct AllocInfo
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH     : AllocatorBaseGH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
template<typename T>
class ConstructorPagedMovCC : public ConstructorMov<T>
{
};
}
namespace Scaleform {
class String
{
public:
    static UPInt __stdcall BernsteinHashFunction(const void* pdataIn, UPInt size, UPInt seed = 5381);
};
class StringDataPtr
{
};
}
namespace Scaleform {
template<class C, class HashF>
class HashsetEntry
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
public:
    template<class CRef>
    inline void Add(void* pmemAddr, const CRef& key)
    {
        UPInt hashValue = HashF()(key);
        add(pmemAddr, key, hashValue);
    }
    void CheckExpand(void* pmemAddr);
private:
    template<class CRef>
    void add(void* pmemAddr, const CRef& key, UPInt hashValue)
    {
        CheckExpand(pmemAddr);
        hashValue &= pTable->SizeMask;
        pTable->EntryCount++;
        SPInt   index        = hashValue;
        Entry*  naturalEntry = &(E(index));
        if (naturalEntry->IsEmpty())
        {
            new (naturalEntry) Entry(key, -1);
        }
        else
        {
            SPInt blankIndex = index;
            do {
                blankIndex = (blankIndex + 1) & pTable->SizeMask;
            } while(!E(blankIndex).IsEmpty());
            Entry*  blankEntry = &E(blankIndex);
            if (naturalEntry->GetCachedHash(pTable->SizeMask) == (UPInt)index)
            {
                new (blankEntry) Entry(*naturalEntry);
                naturalEntry->Value       = key;
                naturalEntry->NextInChain = blankIndex;
            }
            else
            {
                SPInt collidedIndex = naturalEntry->GetCachedHash(pTable->SizeMask);
                for (;;)
                {
                    Entry*  e = &E(collidedIndex);
                    if (e->NextInChain == index)
                    {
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
    Entry& E(UPInt index);
    struct TableType
    {
        UPInt EntryCount;
        UPInt SizeMask;
    };
    TableType*  pTable;
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
public:
    typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry> BaseType;
    template<class CRef>
    inline void Add(const CRef& key)
    {
        BaseType::Add(this, key);
    }
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         int SID = Stat_Default_Mem,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetDH : public HashSetBase<C, HashF, AltHashF, AllocatorDH<C, SID>, Entry>
{
};
template<class C, class U, class HashF>
struct HashNode
{
    C   First;
    U   Second;
    struct NodeRef
    {
        const C*   pFirst;
        const U*   pSecond;
        NodeRef(const C& f, const U& s) : pFirst(&f), pSecond(&s) { }
        inline UPInt GetHash() const            { return HashF()(*pFirst); }
    };
     HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond)  { }
    struct NodeHashF
    {
        template<class K>
        UPInt operator()(const K& data) const { return data.GetHash(); }
    };
    struct NodeAltHashF
    {
    };
};
template<class C, class HashF>
class HashsetNodeEntry
{
};
template<class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    SPInt NextInChain;
    C     Value;
    HashsetCachedNodeEntry(const C& key, SPInt next);
    bool    IsEmpty() const            ;
    UPInt   GetCachedHash(UPInt maskValue) const  ;
    void    SetCachedHash(UPInt hashValue)        ;
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         class Allocator = AllocatorGH<C>,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF>,
         class Container =  HashSet<HashNode, typename HashNode::NodeHashF,
             typename HashNode::NodeAltHashF, Allocator,
             Entry> >
class Hash
{
public:
    Container   mHash;
public:
    inline void    Add(const C& key, const U& value)
    {
        typename HashNode::NodeRef e(key, value);
        mHash.Add(e);
    }
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         int SID = Stat_Default_Mem,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class HashLH
    : public Hash<C, U, HashF, AllocatorLH<C, SID>, HashNode, Entry>
{
};
}
namespace Scaleform {
class RefCountImplCore
{
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountVImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
class RefCountWeakSupportImpl : public RefCountNTSImpl
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
enum PickType { PickValue };
template <typename T>
class Pickable
{
};
}
namespace Scaleform { namespace GFx {
enum StatMovieView
{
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
struct ASStringNode
{
};
struct ASStringNodeHolder
{
};
class ASConstString : protected ASStringNodeHolder
{
};
class ASString : public ASConstString
{
};
}}
namespace Scaleform
{
enum { Mem_Stat = GFx::StatMV_VM };
}
namespace Scaleform { namespace GFx { namespace AS3
{
class Object;
class Class;
class VM;
template <typename T>
class SPtr
{
};
namespace ClassTraits
{
    class Traits;
}
struct TypeInfo
{
    const char* GetName() const { return Name; }
    UInt32              Flags;
    UInt16              InstanceSize;
    UInt16              ClassMethodNum;
    UInt16              ClassMemberNum;
    const char*         Name;
};
struct ThunkInfo;
struct ClassInfo
{
    const TypeInfo*     Type;
    const char* GetName() const { return Type->GetName(); }
};
namespace Abc
{
    typedef SInt32 SInd;
    class MiInd
    {
    };
}
}}}
namespace Scaleform { namespace Render {
template <class T>
class Point
{
};
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
{
};
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
};
}}
namespace Scaleform { namespace Render {
    template <typename T>
    class Matrix4x4;
    template <typename T>
    class Matrix3x4Data
    {
    };
    template <typename T>
    class Matrix3x4 : public Matrix3x4Data<T>
    {
    };
    typedef Matrix3x4<float> Matrix3F;
}}
namespace Scaleform {
namespace GFx {
    typedef Scaleform::Double Double;
}}
namespace Scaleform { namespace GFx { namespace AS3
{
class Traits;
class WeakProxy;
namespace Instances
{
    class Function;
    class ThunkFunction;
}
namespace Instances {
    namespace fl
    {
        class Namespace;
    }
}
namespace InstanceTraits
{
    class Traits;
}
class Value
{
};
template <int Stat> class RefCountCollector;
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat = Stat_Default_Mem>
class RefCountBaseGC : public NewOverrideBase<Stat>
{
public:
    typedef class RefCountCollector<Stat> Collector;
    typedef void (*GcOp)(Collector* prcc, const RefCountBaseGC<Stat>** pchild );
private:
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
        mutable Collector*            _pRCC;
        mutable UPInt                 pRCCRaw;
    };
    union
    {
        mutable const RefCountBaseGC* pNext;
        mutable const RefCountBaseGC* pNextRoot;
    };
    union
    {
        mutable const RefCountBaseGC* pPrev;
        mutable const RefCountBaseGC* pPrevRoot;
    };
    mutable UInt32                    RefCount;
private:
    virtual void ForEachChild_GC(Collector* prcc, GcOp op) const = 0;
};
template <int Stat = Stat_Default_Mem>
class RefCountCollector : public RefCountBase<RefCountCollector<Stat>, Stat>
{
};
typedef RefCountBaseGC<Mem_Stat> GASRefCountBaseType;
class GASRefCountBase : public GASRefCountBaseType
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc
{
class NamespaceInfo
{
};
class NamespaceSetInfo
{
};
enum MultinameKindBits
{
    MN_NS_Mask      = 0x03,
    MN_NS_Qualified = 0x00,
    MN_NS_Runtime   = 0x01,
    MN_NS_Multi     = 0x02,
    MN_NameLate     = 0x04,
    MN_Attr         = 0x08
};
class Multiname
{
};
class StringView
{
};
}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc
{
class MethodInfo : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
};
class HasTraits : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
};
class HasCode : public HasTraits
{
};
}}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class SlotInfo
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class Object : public GASRefCountBase
{
public:
    struct DynAttrsKey
    {
        struct HashFunctor
        {
        };
    };
    typedef HashLH<DynAttrsKey, Value, DynAttrsKey::HashFunctor> DynAttrsType;
protected:
    struct UserDataHolder : public NewOverrideBase<StatMV_VM_Instance_Mem>
    {
    };
private:
    SPtr<Traits>    pTraits;
    DynAttrsType    DynAttrs;
    UserDataHolder* pUserDataHolder;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class Slots
{
};
class Traits : public GASRefCountBase, public Slots
{
};
namespace ClassTraits
{
    class Traits : public AS3::Traits
    {
    };
}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace InstanceTraits
{
    class Traits : public AS3::Traits
    {
    };
    class CTraits : public Traits
    {
    };
}
class Instance : public AS3::Object
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    class Object : public Instance
    {
    };
}}
namespace InstanceTraits { namespace fl
{
    class Object : public CTraits
    {
    };
}}
namespace ClassTraits { namespace fl
{
    class Object : public Traits
    {
    };
}}
}}}
namespace Scaleform {
struct MemPoolImmediateFree
{
};
template <UPInt N = 512, UPInt A = sizeof(void*), class AFP = MemPoolImmediateFree>
class StackMemPool : AFP
{
};
}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    class GlobalObject : public Instances::fl::Object
    {
    };
    struct ConstStringKey
    {
        const char *pChar;
        ConstStringKey(const char *pc)
        {
            pChar = pc;
        }
    };
    class ConstStringHashFn
    {
    public:
        size_t  operator()(const ConstStringKey& data) const
        {
            size_t  size = strlen(data.pChar);
            return String::BernsteinHashFunction(data.pChar, size);
        }
    };
    template <class U>
    class ConstStringHash : public Hash<ConstStringKey, U, ConstStringHashFn, AllocatorGH<ConstStringKey, Mem_Stat> > {};
    class GlobalObjectCPP : public GlobalObject
    {
    public:
        void RegisterClassInfoTable(const ClassInfo* table[]);
    private:
        ConstStringHash<const ClassInfo*> CIRegistrationHash;
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    void GlobalObjectCPP::RegisterClassInfoTable(const ClassInfo* table[])
    {
        for (unsigned i = 0; table[i] != 0; ++i)
            CIRegistrationHash.Add(table[i]->GetName(), table[i]);
    }
}}
}}}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_GlobalObjectCPP_RegisterClassInfoTable

// @f4 0x14219afa0  Scaleform/gfx/as3/obj/as3_obj_function.cpp:787
namespace ns_Scaleform_GFx_AS3_InstanceTraits_Function_RegisterSlots {
namespace Scaleform {

template <class T>
class Pickable {
public:
    T* pV;
    Pickable(T* p) : pV(p) {
        if (pV) {
            pV->AddRef();
        }
    }
};

namespace GFx {

struct ASStringManager;

struct ASStringNode {
    const char* pData;
    ASStringManager* pManager;
    ASStringNode* pLower;
    unsigned int RefCount;
    unsigned int HashFlags;
    unsigned int Size;

    void ReleaseNode() throw();
    void Release() throw() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }
};

class ASString {
public:
    ASStringNode* pNode;
    ASString(ASStringNode* node) throw() : pNode(node) {
        ++pNode->RefCount;
    }
    ~ASString() throw() {
        pNode->Release();
    }
};

struct ASStringManager {
    ASStringNode* CreateConstStringNode(const char* pchar, unsigned __int64 length, unsigned long flags) throw();
};

namespace AS3 {

class StringManager {
public:
    char pad00[0x208];
    ASStringManager* pASStringManager;
};

class AbsoluteIndex {
public:
    __int64 Index;
    explicit AbsoluteIndex(__int64 idx) : Index(idx) {}
};

class SlotInfo {
public:
    enum BindingType {
        BT_Unknown = 0,
        BT_Object = 4
    };
};

struct ClassInfo {
    char pad[0x40];
};

struct ThunkInfo {
    void* Method;
    void* ResultType;
    const char* Name;
    const char* NamespaceName;
    unsigned __int64 ArgInfo1;
    unsigned __int64 ArgInfo2;
};

namespace ClassTraits {
class Traits;
}

namespace Instances {
namespace fl {

class Namespace {
public:
    char pad00[0x20];
    mutable unsigned int RefCount;
    void AddRef() const {
        RefCount = (RefCount + 1) & 0x8fbfffff;
    }
};

} // namespace fl
} // namespace Instances

class VM {
public:
    char pad00[0x10];
    StringManager* pStringManager;
    char pad18[0x1a8 - 0x18];
    const Instances::fl::Namespace* PublicNamespace;
    char pad1b0[0x1d8 - 0x1b0];
    const ClassTraits::Traits* TraitsObject;

    StringManager& GetStringManager() const { return *pStringManager; }
    const Instances::fl::Namespace& GetPublicNamespace() const { return *PublicNamespace; }
    const ClassTraits::Traits* GetClassTraitsObject() const { return TraitsObject; }
};

class Traits {
public:
    char pad00[0x80];
    VM* pVM;

    VM& GetVM() const { return *pVM; }

protected:
    void AddSlotCPP(
        const ASString& name,
        Pickable<const Instances::fl::Namespace> ns,
        const ClassTraits::Traits* tr,
        SlotInfo::BindingType bt,
        AbsoluteIndex idx,
        bool isConst) throw();

    void Add2VT(const ClassInfo& ci, const ThunkInfo& func) throw();
};

namespace InstanceTraits {

class Traits : public AS3::Traits {
};

class CTraits : public Traits {
};

class Function : public CTraits {
private:
    void RegisterSlots();
};

} // namespace InstanceTraits
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

extern "C" {
extern const Scaleform::GFx::AS3::ClassInfo Scaleform_GFx_AS3_fl_FunctionCI;
extern const Scaleform::GFx::AS3::ThunkInfo Scaleform_GFx_AS3_InstanceTraits_Function_f[3];
}

// src: PC_PDB_2019 0x14219afa0
void Scaleform::GFx::AS3::InstanceTraits::Function::RegisterSlots()
{
    const ClassTraits::Traits* tr = GetVM().GetClassTraitsObject();
    Pickable<const Instances::fl::Namespace> ns(&GetVM().GetPublicNamespace());
    AddSlotCPP(
        ASString(GetVM().GetStringManager().pASStringManager->CreateConstStringNode("prototype", 9, 0)),
        ns,
        tr,
        SlotInfo::BT_Object,
        AbsoluteIndex(0x40),
        false);

    for (unsigned __int64 i = 0; i < 3; ++i) {
        Add2VT(Scaleform_GFx_AS3_fl_FunctionCI, Scaleform_GFx_AS3_InstanceTraits_Function_f[i]);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_Function_RegisterSlots

// @f4 0x14219b080  Scaleform/gfx/as3/obj/as3_obj_userdefined.cpp:135
namespace ns_Scaleform_GFx_AS3_ClassTraits_UserDefined_RegisterSlots {
namespace Scaleform { namespace GFx { namespace AS3 {

class CheckResult
{
public:
    CheckResult(bool r) : Result(r) {}
    bool Result;
};

class VMAbcFile;

template <class T>
class SPtr
{
public:
    T* operator->() const { return pObject; }
    T& operator*() const { return *pObject; }
    T* GetPtr() const { return pObject; }
    T* pObject;
};

namespace Abc {
class HasTraits
{
public:
    char pad[0x10];
};
class StaticInfo : public HasTraits
{
};
class ClassInfo
{
public:
    const StaticInfo& GetStaticInfo() const { return static_info; }
    char inst_info[0x48];
    StaticInfo static_info;   // 0x48
};
}

class Traits
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual unsigned int GetFirstOwnSlotNumber() const;   // slot 6

    CheckResult AddSlots(const Abc::HasTraits& traits, VMAbcFile& file, unsigned int firstSlot);

    char pad08[0xd0 - 0x08];
};

namespace ClassTraits {

class UserDefined : public Traits
{
public:
    CheckResult RegisterSlots();

    VMAbcFile& GetFile() const { return *File; }
    const Abc::ClassInfo& GetClassInfo() const { return class_info; }

    SPtr<VMAbcFile> File;              // 0xd0
    const Abc::ClassInfo& class_info;  // 0xd8
};

// src: PC_PDB_2019 0x14219b080
CheckResult UserDefined::RegisterSlots()
{
    if (!AddSlots(class_info.GetStaticInfo(), *File, GetFirstOwnSlotNumber()).Result)
        return CheckResult(false);
    return CheckResult(true);
}

} } } }
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_UserDefined_RegisterSlots

// @f4 0x14219b340  Scaleform/kernel/sf_array.h:578
namespace ns_Scaleform_ArrayBase_RemoveAt_Namespace {
// src: PC_PDB_2019 0x14219b340 (declaration types; members are read and written at byte offsets)

void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(uint8_t*);
void Scaleform_ArrayDataBase_ResizeNoConstruct_GFx_AS3_SPtr_Instances_fl_Namespace_AllocatorLH(uint8_t*, uint8_t*, uint64_t);
void memmove_2(uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayBase_RemoveAt_Namespace(uint8_t* self, uint64_t index)
{
    uint64_t t0;
    uint64_t t1;
    if ((*(uint64_t*)(self + 0x8) == (uint64_t)1)) {
        Scaleform_ArrayDataBase_ResizeNoConstruct_GFx_AS3_SPtr_Instances_fl_Namespace_AllocatorLH(self, self, (uint64_t)0);
        return;
    } else {
        t0 = *(uint64_t*)(self);
        t1 = *(uint64_t*)(((uint8_t*)(uint8_t*)t0 + index * 8));
        if ((t1 != (uint64_t)0)) {
            if (((uint8_t)((uint8_t)t1 & (uint8_t)0x1) != (uint8_t)0x0)) {
                *(uint64_t*)((uint8_t*)(uint8_t*)(t0 + (index * (uint64_t)8))) = (t1 + 0xffffffffffffffffull);
            } else {
                if (((*(uint32_t*)((uint8_t*)(uint8_t*)t1 + 0x20) & 0x3fffff) != 0)) {
                    *(uint32_t*)((uint8_t*)(uint8_t*)t1 + 0x20) = (*(uint32_t*)((uint8_t*)(uint8_t*)t1 + 0x20) - 1);
                    Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal((uint8_t*)t1);
                }
            }
        }
        memmove_2((*(uint64_t*)(self) + (index * (uint64_t)8)), ((*(uint64_t*)(self) + (index * (uint64_t)8)) + (uint64_t)8), (((*(uint64_t*)(self + 0x8) - index) * (uint64_t)8) + 0xfffffffffffffff8ull));
        *(uint64_t*)(self + 0x8) = (*(uint64_t*)(self + 0x8) - (uint64_t)1);
        return;
    }
}
}   // namespace ns_Scaleform_ArrayBase_RemoveAt_Namespace

// @f4 0x14219b3d0  Scaleform/kernel/sf_array.h:578
// src: PC_PDB_2019 0x14219b3d0 (declaration types; members are read and written at byte offsets)

void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(uint8_t*);
void Scaleform_ArrayDataBase_ResizeNoConstruct_SPtr_Instances_fl_XML(uint8_t*, uint8_t*, uint64_t);
void memmove_2(uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayBase_RemoveAt_XML(uint8_t* self, uint64_t index)
{
    uint64_t t0;
    uint64_t t1;
    if ((*(uint64_t*)(self + 0x8) == (uint64_t)1)) {
        Scaleform_ArrayDataBase_ResizeNoConstruct_SPtr_Instances_fl_XML(self, self, (uint64_t)0);
        return;
    } else {
        t0 = *(uint64_t*)(self);
        t1 = *(uint64_t*)(((uint8_t*)(uint8_t*)t0 + index * 8));
        if ((t1 != (uint64_t)0)) {
            if (((uint8_t)((uint8_t)t1 & (uint8_t)0x1) != (uint8_t)0x0)) {
                *(uint64_t*)((uint8_t*)(uint8_t*)(t0 + (index * (uint64_t)8))) = (t1 + 0xffffffffffffffffull);
            } else {
                if (((*(uint32_t*)((uint8_t*)(uint8_t*)t1 + 0x20) & 0x3fffff) != 0)) {
                    *(uint32_t*)((uint8_t*)(uint8_t*)t1 + 0x20) = (*(uint32_t*)((uint8_t*)(uint8_t*)t1 + 0x20) - 1);
                    Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal((uint8_t*)t1);
                }
            }
        }
        memmove_2((*(uint64_t*)(self) + (index * (uint64_t)8)), ((*(uint64_t*)(self) + (index * (uint64_t)8)) + (uint64_t)8), (((*(uint64_t*)(self + 0x8) - index) * (uint64_t)8) + 0xfffffffffffffff8ull));
        *(uint64_t*)(self + 0x8) = (*(uint64_t*)(self + 0x8) - (uint64_t)1);
        return;
    }
}

// @f4 0x14219b460  Scaleform/kernel/sf_array.h:578
namespace ns_Scaleform_ArrayBase_RemoveAt_XMLAttr {
namespace Scaleform
{
template<class T>
struct ArrayData;

template<class T>
struct ArrayBase;

namespace GFx
{
namespace AS3
{
template<class T>
struct SPtr;

namespace Instances
{
namespace fl
{
struct XMLAttr;
}
}
}
}

template<class T, class A, int N>
struct AllocatorLH;

struct ArrayDefaultPolicy;

template<>
struct ArrayData<GFx::AS3::SPtr<GFx::AS3::Instances::fl::XMLAttr>>
{
    void** data;
    uint64_t count;
};

template<>
struct ArrayBase<ArrayData<GFx::AS3::SPtr<GFx::AS3::Instances::fl::XMLAttr>>>
{
    ArrayData<GFx::AS3::SPtr<GFx::AS3::Instances::fl::XMLAttr>> Data;
};
}

extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* obj);
extern "C" void Scaleform_ArrayDataBase_ResizeNoConstruct_XMLAttr(void* self, const void* data, uint64_t count);
extern "C" void memmove_2(void* destination, const void* source, uint64_t count);

typedef Scaleform::ArrayBase<
    Scaleform::ArrayData<
        Scaleform::GFx::AS3::SPtr<
            Scaleform::GFx::AS3::Instances::fl::XMLAttr>
    >
> XMLArray;

// src: PC_PDB_2019 0x14219b460
void XMLArrayRemoveAt(XMLArray* self, uint64_t index)
{
    if (self->Data.count == 1)
    {
        Scaleform_ArrayDataBase_ResizeNoConstruct_XMLAttr(self, self, 0);
        return;
    }

    void** data = self->Data.data;
    void* value = data[index];
    void** slot = data + index;

    if (value)
    {
        if ((reinterpret_cast<uint64_t>(value) & 1) != 0)
        {
            *slot = reinterpret_cast<void*>(reinterpret_cast<uint64_t>(value) - 1);
        }
        else
        {
            uint32_t refCount = *reinterpret_cast<uint32_t*>(
                reinterpret_cast<uint8_t*>(value) + 0x20);
            if ((refCount & 0x3fffff) != 0)
            {
                *reinterpret_cast<uint32_t*>(
                    reinterpret_cast<uint8_t*>(value) + 0x20) = refCount - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value);
            }
        }
    }

    void** destination = self->Data.data + index;
    memmove_2(destination, destination + 1, (self->Data.count - index) * 8 - 8);
    --self->Data.count;
}
}   // namespace ns_Scaleform_ArrayBase_RemoveAt_XMLAttr

// @f4 0x14219b4f0  Scaleform/kernel/sf_array.h:578
namespace ns_Scaleform_ArrayBase_RemoveAt_Value {
extern "C" void* memmove_2(void* dst, const void* src, size_t n);   // memmove (local CRT thunk)

namespace Scaleform {
namespace GFx { namespace AS3 {
class Value {
public:
    enum KindType { kUndefined, kBoolean, kInt, kUInt, kNumber, kString, kVTableInd, kInstanceTraits, kClassTraits, kFunction, kObject };
    ~Value() { Release(); }
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsRefCounted() const { return GetKind() > kFunction; }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    void Release() {
        if (IsRefCounted()) {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal();
        }
    }
private:
    void ReleaseWeakRef();
    void Scaleform_GFx_AS3_Value_ReleaseInternal();   // ReleaseInternal
public:
    uint32_t Flags;
    void* Bonus;
    void* value[2];
};
}}
struct ArrayDefaultPolicy { size_t Capacity; };
template <class T, int SID>
struct AllocatorDH {
    static void Destruct(T* p) { p->~T(); }
};
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    void ResizeNoConstruct(const void* pheapAddr, size_t newSize);
    T* Data;
    size_t Size;
    SizePolicy Policy;
};
template <class T, class Allocator = AllocatorDH<T, 2>, class SizePolicy = ArrayDefaultPolicy>
struct ArrayDataDH : ArrayDataBase<T, Allocator, SizePolicy> {
    void Resize(size_t newSize) { this->ResizeNoConstruct(pHeap, newSize); }
    const void* pHeap;   // 18
};
template <class ArrayData>
class ArrayBase {
public:
    void Clear() { Data.Resize(0); }
    void RemoveAt(size_t index);
    ArrayData Data;
};
}

using namespace Scaleform;

// src: PC_PDB_2019 0x14219b4f0
template <>
void ArrayBase<ArrayDataDH<GFx::AS3::Value, AllocatorDH<GFx::AS3::Value, 2>, ArrayDefaultPolicy> >::RemoveAt(size_t index) {
    if (Data.Size == 1) {
        Clear();
    } else {
        AllocatorDH<GFx::AS3::Value, 2>::Destruct(Data.Data + index);
        memmove_2(Data.Data + index, Data.Data + index + 1, sizeof(GFx::AS3::Value) * (Data.Size - 1 - index));
        --Data.Size;
    }
}
}   // namespace ns_Scaleform_ArrayBase_RemoveAt_Value

// @f4 0x14219b5b0  Scaleform/gfx/as3/obj/as3_obj_array.cpp:235
namespace ns_Scaleform_GFx_AS3_Impl_SparseArray_RemoveHash {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/AS3_Obj_All.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14219b5b0
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef long                SInt32;
typedef unsigned long       UInt32;
}
namespace Scaleform {
    typedef double  Double;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
    typedef LONG T;
};
template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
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
struct ListNode
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
ArrayDataBase<T, Allocator, SizePolicy>
{
    const MemoryHeap* pHeap;
};
template<class ArrayData> class ArrayBase
{
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, SID>, SizePolicy> >
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
template<class C>
class FixedSizeHash
{
public:
    static inline UPInt SDBM_Hash(const void* data_in, UPInt size, UPInt seed = 5381)
    {
        const UByte* data = (const UByte*) data_in;
        UPInt        h = seed;
        while (size > 0)
        {
            size--;
            h = (h << 16) + (h << 6) - h + (UPInt)data[size];
        }
        return h;
    }
    UPInt operator()(const C& data) const
    {
        unsigned char*  p = (unsigned char*) &data;
        int size = sizeof(C);
        return SDBM_Hash(p, size);
    }
};
template<class C, class HashF>
class HashsetEntry
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
public:
    template<class K>
    void RemoveAlt(const K& key);
    template<class K>
    const C* GetAlt(const K& key) const
    {
        SPInt   index = findIndexAlt(key);
        if (index >= 0)
            return &E(index).Value;
        return 0;
    }
private:
    template<class K>
    SPInt findIndexAlt(const K& key) const
    {
        if (pTable == 0)
            return -1;
        UPInt hashValue = AltHashF()(key) & pTable->SizeMask;
        return findIndexCore(key, hashValue);
    }
    template<class K>
    SPInt findIndexCore(const K& key, UPInt hashValue) const
    {
        UPInt           index = hashValue;
        const Entry*    e     = &E(index);
        if (e->IsEmpty() || (e->GetCachedHash(pTable->SizeMask) != index))
            return -1;
        while(1)
        {
            if (e->GetCachedHash(pTable->SizeMask) == hashValue && e->Value == key)
            {
                return index;
            }
            index = e->NextInChain;
            if (index == (UPInt)-1)
                break;
            e = &E(index);
        }
        return -1;
    }
    const Entry& E(UPInt index) const
    {
        return *(((Entry*) (pTable + 1)) + index);
    }
    struct TableType
    {
        UPInt EntryCount;
        UPInt SizeMask;
    };
    TableType*  pTable;
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         int SID = Stat_Default_Mem,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetDH : public HashSetBase<C, HashF, AltHashF, AllocatorDH<C, SID>, Entry>
{
};
template<class C, class U, class HashF>
struct HashNode
{
    C   First;
    U   Second;
    template<class K>
    bool operator == (const K& src) const   { return (First == src); }
    template<class K>
    static UPInt CalcHash(const K& data)   { return HashF()(data); }
    struct NodeHashF
    {
    };
    struct NodeAltHashF
    {
        template<class K>
        UPInt operator()(const K& data) const { return HashNode<C,U,HashF>::CalcHash(data); }
    };
};
template<class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    SPInt NextInChain;
    UPInt HashValue;
    C     Value;
    bool    IsEmpty() const            { return NextInChain == -2;  }
    UPInt   GetCachedHash(UPInt maskValue) const  { (maskValue); return HashValue; }
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         class Allocator = AllocatorGH<C>,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF>,
         class Container =  HashSet<HashNode, typename HashNode::NodeHashF,
             typename HashNode::NodeAltHashF, Allocator,
             Entry> >
class Hash
{
public:
    Container   mHash;
public:
    inline void     Remove(const C& key)
    {
        mHash.RemoveAlt(key);
    }
    bool    Get(const C& key, U* pvalue) const
    {
        const HashNode* p = mHash.GetAlt(key);
        if (p)
        {
            if (pvalue)
                *pvalue = p->Second;
            return true;
        }
        return false;
    }
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         int SID = Stat_Default_Mem,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class HashDH
    : public Hash<C, U, HashF, AllocatorDH<C, SID>, HashNode, Entry,
                HashSetDH<HashNode, typename HashNode::NodeHashF,
                    typename HashNode::NodeAltHashF, SID, Entry> >
{
};
}
namespace Scaleform {
class RefCountImplCore
{
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template <typename T>
class Pickable
{
};
}
namespace Scaleform { namespace GFx {
enum StatMovieView
{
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
struct ASStringNode
{
};
struct ASStringNodeHolder
{
};
class ASConstString : protected ASStringNodeHolder
{
};
class ASString : public ASConstString
{
};
}}
namespace Scaleform
{
enum { Mem_Stat = GFx::StatMV_VM };
}
namespace Scaleform { namespace GFx { namespace AS3
{
class Object;
class Class;
class VM;
namespace ClassTraits
{
    class Traits;
}
struct TypeInfo
{
};
struct ThunkInfo;
namespace Abc
{
    typedef SInt32 SInd;
}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class Traits;
class WeakProxy;
namespace Instances
{
    class Function;
    class ThunkFunction;
}
namespace Instances {
    namespace fl
    {
        class Namespace;
    }
}
namespace InstanceTraits
{
    class Traits;
}
class Value
{
public:
    typedef Double Number;
private:
    union Extra
    {
        Extra() : pWeakProxy(0) {}
        Extra(WeakProxy* v) : pWeakProxy(v) {}
        WeakProxy* pWeakProxy;
    };
    union V1U
    {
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
        VU(Object* p, const ThunkInfo& f)
        {
            VS._2.VObj = p;
            VS._1.VThunk = &f;
        }
        VU(Object* p, SInt32 v)
        {
            VS._2.VObj = p;
            VS._1.VInt = v;
        }
        VU(SInt32 v, const Traits& tr)
        {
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
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat = Stat_Default_Mem>
class RefCountBaseGC : public NewOverrideBase<Stat>
{
};
template <int Stat = Stat_Default_Mem>
class RefCountCollector : public RefCountBase<RefCountCollector<Stat>, Stat>
{
};
typedef RefCountBaseGC<Mem_Stat> GASRefCountBaseType;
class GASRefCountBase : public GASRefCountBaseType
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc
{
class HasTraits : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
};
class HasCode : public HasTraits
{
};
}}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class SlotInfo
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class Object : public GASRefCountBase
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class Slots
{
};
class Traits : public GASRefCountBase, public Slots
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace InstanceTraits
{
    class Traits : public AS3::Traits
    {
    };
    class CTraits : public Traits
    {
    };
}
class Instance : public AS3::Object
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace InstanceTraits { namespace fl
{
    class Object : public CTraits
    {
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Impl
{
class SparseArray
{
private:
    void RemoveHash(UPInt first_ind, UPInt num);
private:
    typedef HashDH<UPInt, Value> ValueHashDH;
    UPInt           Length;
    UPInt           ValueHLowInd;
    UPInt           ValueHHighInd;
    const Value     DefaultValue;
    ValueArrayDH    ValueA;
    ValueHashDH     ValueH;
};
}
}}}
namespace Scaleform {
struct MemPoolImmediateFree
{
};
template <UPInt N = 512, UPInt A = sizeof(void*), class AFP = MemPoolImmediateFree>
class StackMemPool : AFP
{
};
}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Impl
{
void SparseArray::RemoveHash(UPInt first_ind, UPInt num)
{
    for (UInt32 i = 0; i < num; ++i)
    {
        const UPInt ind = i + first_ind;
        if (ValueH.Get(ind, 0))
            ValueH.Remove(ind);
    }
}
}
}}}
}   // namespace ns_Scaleform_GFx_AS3_Impl_SparseArray_RemoveHash

// @f4 0x14219b6b0  Scaleform/kernel/sf_array.h:558
namespace ns_Scaleform_ArrayBase_RemoveMultipleAt_AS3 {
struct Value
{
    unsigned int Flags;
    unsigned char pad[0x1c];
};

struct AS3ArrayData
{
    Value* Data;
    unsigned __int64 Size;
    unsigned __int64 Capacity;
    void* pHeap;
};

struct AS3ArrayBase
{
    AS3ArrayData Data;
};

extern void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* value);
extern void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Value* value);
extern void Scaleform_ArrayDataBase_ResizeNoConstruct_Value_AllocatorDH(AS3ArrayBase* self, const void* heap, unsigned __int64 count);
extern void memmove_2(void* dest, const void* src, unsigned __int64 count);

void Scaleform_ArrayBase_RemoveMultipleAt_GFx(AS3ArrayBase* self, unsigned __int64 index, unsigned __int64 num)
{
    if (self->Data.Size == num)
    {
        Scaleform_ArrayDataBase_ResizeNoConstruct_Value_AllocatorDH(self, self->Data.pHeap, 0);
        return;
    }

    unsigned __int64 end = index + num;
    Value* removed = &self->Data.Data[end - 1];
    if (num != 0)
    {
        for (unsigned __int64 i = num; i != 0; --i)
        {
            int flags = (int)removed->Flags;
            if ((flags & 0x1f) > 9)
            {
                if (((unsigned char)((unsigned int)flags >> 9) & 1) != 0)
                    Scaleform_GFx_AS3_Value_ReleaseWeakRef(removed);
                else
                    Scaleform_GFx_AS3_Value_ReleaseInternal(removed);
            }
            --removed;
        }
    }

    memmove_2(&self->Data.Data[index], &self->Data.Data[end],
                  (self->Data.Size - index - num) * sizeof(Value));
    self->Data.Size -= num;
}
}   // namespace ns_Scaleform_ArrayBase_RemoveMultipleAt_AS3

// @f4 0x14219b770  Scaleform/gfx/as3/obj/as3_obj_array.cpp:502
namespace ns_Scaleform_GFx_AS3_Impl_SparseArray_RemoveMultipleAt {
// src: PC_PDB_2019 0x14219b770 (function name, class names)
// src: PDB 1.10.155 (member, parameter, local and helper names, layouts, template arguments, enum values)
namespace Scaleform
{
    namespace Alg
    {
        // src: PDB 1.10.155 (Max)
        template <class T>
        inline T Max(T a, T b)
        {
            return (b < a) ? a : b;
        }
    }

    // src: PDB 1.10.155 (member)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    template <class T, int Id>
    struct AllocatorDH
    {
    };

    // src: PDB 1.10.155 (members)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataBase
    {
        T* Data;
        unsigned __int64 Size;
        Sizing Policy;
    };

    // src: PDB 1.10.155 (base, member)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataDH : public ArrayDataBase<T, Allocation, Sizing>
    {
        void* pHeap;
    };

    template <class Storage> class ArrayBase;

    // src: PDB 1.10.155 (member, GetSize, operator[], RemoveMultipleAt)
    template <class T, class Allocation, class Sizing>
    class ArrayBase<ArrayDataDH<T, Allocation, Sizing> >
    {
    public:
        unsigned __int64 GetSize() const { return Data.Size; }
        T& operator[](unsigned __int64 index) { return Data.Data[index]; }
        void RemoveMultipleAt(unsigned __int64 index, unsigned __int64 num);

        ArrayDataDH<T, Allocation, Sizing> Data;
    };

    template <class T, int Id, class Sizing>
    class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, Id>, Sizing> >
    {
    };

    // src: PDB 1.10.155 (SDBM_Hash, operator())
    template <class T>
    class FixedSizeHash
    {
    public:
        static unsigned __int64 SDBM_Hash(const void* data_in, unsigned __int64 size, unsigned __int64 seed = 5381)
        {
            // the bytes from last to first, each step hash * 65599 + byte
            const unsigned char* bytes = static_cast<const unsigned char*>(data_in);
            unsigned __int64 hash = seed;
            while (size > 0)
            {
                size--;
                hash = hash * 65599 + bytes[size];
            }
            return hash;
        }

        unsigned __int64 operator()(const T& data) const { return SDBM_Hash(&data, sizeof(T)); }
    };

    // src: PDB 1.10.155 (members, NodeRef with its members, constructors, GetHash and conversion, NodeHashF, NodeAltHashF,
    // constructors, the assignment from a NodeRef)
    template <class Key, class Item, class Hashing>
    struct HashNode
    {
        struct NodeRef
        {
            NodeRef(const Key& f, const Item& s) : pFirst(&f), pSecond(&s) {}
            NodeRef(const NodeRef& other) : pFirst(other.pFirst), pSecond(other.pSecond) {}

            unsigned __int64 GetHash() const { return Hashing()(*pFirst); }
            operator const Key&() const { return *pFirst; }

            const Key* pFirst;
            const Item* pSecond;
        };

        struct NodeHashF
        {
            template <class Arg>
            unsigned __int64 operator()(const Arg& data) const { return data.GetHash(); }
        };

        struct NodeAltHashF
        {
        };

        HashNode(const NodeRef& other) : First(*other.pFirst), Second(*other.pSecond) {}
        HashNode(const HashNode& other) : First(other.First), Second(other.Second) {}

        void operator=(const NodeRef& other)
        {
            First = *other.pFirst;
            Second = *other.pSecond;
        }

        template <class Arg>
        bool operator==(const Arg& other) const { return First == other; }

        Key First;
        Item Second;
    };

    // src: PDB 1.10.155 (members, constructors, IsEmpty, GetCachedHash, SetCachedHash)
    template <class Node, class Hashing>
    class HashsetCachedNodeEntry
    {
    public:
        HashsetCachedNodeEntry(const typename Node::NodeRef& key, __int64 next) : NextInChain(next), Value(key) {}
        HashsetCachedNodeEntry(const HashsetCachedNodeEntry& other)
            : NextInChain(other.NextInChain), HashValue(other.HashValue), Value(other.Value)
        {
        }

        bool IsEmpty() const { return NextInChain == -2; }
        unsigned __int64 GetCachedHash(unsigned __int64) const { return HashValue; }
        void SetCachedHash(unsigned __int64 hashValue) { HashValue = hashValue; }

        __int64 NextInChain;
        unsigned __int64 HashValue;
        Node Value;
    };

    // src: PDB 1.10.155 (member, TableType, IsEmpty, Set and its parameters, E, findIndexCore, add, CheckExpand)
    template <class T, class Hasher, class AltHasher, class Allocation, class EntryType>
    class HashSetBase
    {
    public:
        struct TableType
        {
            unsigned __int64 EntryCount;
            unsigned __int64 SizeMask;
        };

        bool IsEmpty() const { return pTable == 0 || pTable->EntryCount == 0; }
        void Clear();

        template <class Ref>
        void Set(void* pmemAddr, const Ref& key)
        {
            const unsigned __int64 hashValue = Hasher()(key);
            __int64 index = -1;

            if (pTable != 0)
            {
                index = findIndexCore(key, hashValue & pTable->SizeMask);
            }

            if (index >= 0)
            {
                // the key is there already: it takes the new value
                E(index).Value = key;
            }
            else
            {
                add(pmemAddr, key, hashValue);
            }
        }

        TableType* pTable;

    private:
        // the entries follow the table's header
        EntryType& E(unsigned __int64 index) { return reinterpret_cast<EntryType*>(pTable + 1)[index]; }
        const EntryType& E(unsigned __int64 index) const { return reinterpret_cast<const EntryType*>(pTable + 1)[index]; }

        template <class Arg>
        __int64 findIndexCore(const Arg& key, unsigned __int64 hashValue) const
        {
            unsigned __int64 index = hashValue;
            const EntryType* entry = &E(index);

            // an empty slot, or one taken by another chain, means the key is not there
            if (entry->IsEmpty() || entry->GetCachedHash(pTable->SizeMask) != index)
            {
                return -1;
            }

            for (;;)
            {
                if (entry->GetCachedHash(pTable->SizeMask) == hashValue && entry->Value == key)
                {
                    return index;
                }

                index = entry->NextInChain;
                if (index == (unsigned __int64)-1)
                {
                    break;
                }

                entry = &E(index);
            }
            return -1;
        }

        void CheckExpand(void* pmemAddr);

        template <class Ref>
        void add(void* pmemAddr, const Ref& key, unsigned __int64 hashValue)
        {
            CheckExpand(pmemAddr);
            hashValue &= pTable->SizeMask;

            pTable->EntryCount++;

            const __int64 index = hashValue;
            EntryType* home = &E(index);

            if (home->IsEmpty())
            {
                ::new (home) EntryType(key, -1);
            }
            else
            {
                // the next free slot after the natural one
                __int64 freeIndex = index;
                do
                {
                    freeIndex = (freeIndex + 1) & pTable->SizeMask;
                } while (!E(freeIndex).IsEmpty());

                EntryType* freeEntry = &E(freeIndex);

                if (home->GetCachedHash(pTable->SizeMask) == (unsigned __int64)index)
                {
                    // the slot heads this key's own chain: its entry moves to the free slot and the new one goes first
                    ::new (freeEntry) EntryType(*home);
                    home->Value = key;
                    home->NextInChain = freeIndex;
                }
                else
                {
                    // the slot holds an entry of another chain: that entry moves to the free slot, its chain relinked
                    __int64 chainIndex = home->GetCachedHash(pTable->SizeMask);
                    for (;;)
                    {
                        EntryType* link = &E(chainIndex);
                        if (link->NextInChain == index)
                        {
                            ::new (freeEntry) EntryType(*home);
                            link->NextInChain = freeIndex;
                            break;
                        }
                        chainIndex = link->NextInChain;
                    }

                    home->Value = key;
                    home->NextInChain = -1;
                }
            }

            home->SetCachedHash(hashValue);
        }
    };

    // src: PDB 1.10.155 (base, member, Set)
    template <class T, class Hasher, class AltHasher, int Id, class EntryType>
    class HashSetDH : public HashSetBase<T, Hasher, AltHasher, AllocatorDH<T, Id>, EntryType>
    {
    public:
        template <class Ref>
        void Set(const Ref& key)
        {
            HashSetBase<T, Hasher, AltHasher, AllocatorDH<T, Id>, EntryType>::Set(pHeap, key);
        }

        void* pHeap;
    };

    // src: PDB 1.10.155 (member, Set, IsEmpty, Clear)
    template <class Key, class Item, class Hashing, class Allocation, class Node, class EntryType, class Container>
    class Hash
    {
    public:
        void Set(const Key& key, const Item& value)
        {
            typename Node::NodeRef entry(key, value);
            mHash.Set(entry);
        }
        bool IsEmpty() const { return mHash.IsEmpty(); }
        void Clear() { mHash.Clear(); }

        Container mHash;
    };

    // src: PDB 1.10.155 (base)
    template <class Key, class Item, class Hashing, int Id>
    class HashDH
        : public Hash<Key, Item, Hashing, AllocatorDH<Key, Id>, HashNode<Key, Item, Hashing>,
                      HashsetCachedNodeEntry<HashNode<Key, Item, Hashing>, typename HashNode<Key, Item, Hashing>::NodeHashF>,
                      HashSetDH<HashNode<Key, Item, Hashing>, typename HashNode<Key, Item, Hashing>::NodeHashF,
                                typename HashNode<Key, Item, Hashing>::NodeAltHashF, Id,
                                HashsetCachedNodeEntry<HashNode<Key, Item, Hashing>, typename HashNode<Key, Item, Hashing>::NodeHashF> > >
    {
    };

    namespace GFx
    {
        namespace AS3
        {
            // src: PDB 1.10.155 (layout, copy constructor, Assign, assignment)
            class Value
            {
            public:
                Value(const Value& other);

                void Assign(const Value& other);
                Value& operator=(const Value& other)
                {
                    Assign(other);
                    return *this;
                }

                uint8_t unknown000[0x20];
            };

            namespace Impl
            {
                // src: PDB 1.10.155 (members, OP values, GetValueHLowInd, GetValueHHighInd, RemoveHash, GetLeftEqualInd,
                // GetRightEqualInd, RemoveMultipleAt)
                class SparseArray
                {
                public:
                    enum OP
                    {
                        opCut = 0,
                        opRemove = 1
                    };

                    unsigned __int64 GetValueHLowInd() const { return ValueHLowInd; }
                    unsigned __int64 GetValueHHighInd() const { return ValueHHighInd; }

                    void RemoveMultipleAt(unsigned __int64 pos, unsigned __int64 count, OP op);

                    unsigned __int64 Length;
                    unsigned __int64 ValueHLowInd;
                    unsigned __int64 ValueHHighInd;
                    uint8_t unknown018[0x20];
                    ArrayDH<Value, 2, ArrayDefaultPolicy> ValueA;
                    HashDH<unsigned __int64, Value, FixedSizeHash<unsigned __int64>, 2> ValueH;

                private:
                    void RemoveHash(unsigned __int64 pos, unsigned __int64 count);
                    unsigned __int64 GetLeftEqualInd(unsigned __int64 ind) const;
                    unsigned __int64 GetRightEqualInd(unsigned __int64 ind, unsigned __int64 maxInd) const;
                };

                void SparseArray::RemoveMultipleAt(unsigned __int64 pos, unsigned __int64 count, OP op)
                {
                    if (count == 0)
                    {
                        return;
                    }

                    if (pos < ValueA.GetSize())
                    {
                        // the dense part ends at pos; what followed the removed range moves into the hash
                        const unsigned __int64 removed = ValueA.GetSize() - pos;

                        if (pos + count < ValueA.GetSize())
                        {
                            const unsigned __int64 size = ValueA.GetSize();
                            for (unsigned __int64 i = pos + count; i < size; ++i)
                            {
                                if (ValueHLowInd == 0)
                                {
                                    ValueHLowInd = i;
                                }

                                ValueH.Set(i, ValueA[i]);

                                if (ValueHHighInd < i)
                                {
                                    ValueHHighInd = i;
                                }
                            }
                        }

                        ValueA.RemoveMultipleAt(pos, removed);
                    }

                    // the hash's index range overlaps the removed range
                    if (!ValueH.IsEmpty() && (GetValueHLowInd() < pos + count && GetValueHHighInd() >= pos))
                    {
                        if (GetValueHLowInd() >= pos && GetValueHHighInd() < pos + count)
                        {
                            // all of the hash lies inside the range
                            ValueH.Clear();
                            ValueHLowInd = 0;
                            ValueHHighInd = 0;
                        }
                        else
                        {
                            RemoveHash(Alg::Max(pos, GetValueHLowInd()), count);

                            if (GetValueHHighInd() < pos + count)
                            {
                                ValueHHighInd = GetLeftEqualInd(pos);
                            }

                            if (GetValueHLowInd() >= pos)
                            {
                                ValueHLowInd = GetRightEqualInd(pos + count, GetValueHHighInd());
                            }
                        }
                    }

                    if (op == opCut)
                    {
                        if (Length <= pos + count)
                        {
                            Length = pos;
                        }
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_SparseArray_RemoveMultipleAt

// @f4 0x14219b8d0  Scaleform/gfx/as3/obj/as3_obj_namespace.cpp:156
extern void Scaleform_HashSetBase_RemoveAlt_Instances(uint64_t, uint64_t);

void Scaleform_GFx_AS3_NamespaceInstanceFactory_RemoveNamespace(int64_t self,uint64_t ns)
{

  Scaleform_HashSetBase_RemoveAlt_Instances((uint64_t)(self + 0x10), (uint64_t)(&ns));
  return;
}

// @f4 0x14219b8f0  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:4389
namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_RemoveNamespace {
// src: PC_PDB_2019 0x14219b8f0
namespace Scaleform { namespace GFx { namespace AS3 { class Value; } } }
namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl {
class XML {
public:
    virtual class Scaleform::GFx::AS3::Instances::fl::XML * RemoveNamespace(class Scaleform::GFx::AS3::Value const &);
};
}
}
}
}
}

class Scaleform::GFx::AS3::Instances::fl::XML * Scaleform::GFx::AS3::Instances::fl::XML::RemoveNamespace(class Scaleform::GFx::AS3::Value const &)
{
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_RemoveNamespace

// @f4 0x14219bb20  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:4395
struct ScaleformMultiname
{
    int m_kind;        // 0x00
    void* m_object;    // 0x08
    void* m_name[3];   // 0x10
};

struct ScaleformValue
{
    unsigned long m_flags;  // 0x00
    void* m_bonus;          // 0x08
    void* m_value;          // 0x10
};

struct ScaleformCheckResult
{
    ScaleformCheckResult() : m_bResult(false) {}
    ScaleformCheckResult(bool bResult) : m_bResult(bResult) {}
    ScaleformCheckResult(const ScaleformCheckResult& other) : m_bResult(other.m_bResult) {}

    bool m_bResult; // 0x00
};

class ScaleformXML
{
public:
    // src: PC_PDB_2019 0x14219bb20
    ScaleformCheckResult Replace(const ScaleformMultiname& arName, const ScaleformValue& arValue);
};

ScaleformCheckResult ScaleformXML::Replace(const ScaleformMultiname& arName, const ScaleformValue& arValue)
{
    return ScaleformCheckResult(true);
}

// @f4 0x14219be40  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:2730
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_Replace_Multiname {
struct Object;
struct XMLElement;
struct Traits;
struct Object4;
struct Object5;

struct Object
{
    bool m0;
};

struct XMLElement
{
    bool pad0[0x28];
    Traits* m28;
    void* Scaleform_GFx_AS3_Instances_fl_XMLElement_Replace_Multiname(Object5* __restrict apArg2, void* __restrict apArg3, void* __restrict apArg4) throw();
};

struct Traits
{
    uint8_t pad0[0x80];
    void* m80;
};

struct Object4
{
    uint8_t pad0[0x18];
    unsigned int m18;
};

struct Object5
{
    bool m0;
};

struct StackObj28
{
    uint8_t pad0[0x8];
    Object4* __restrict m8;
};

void* Scaleform_GFx_AS3_VM_Error_ctor(void*, int, void*) throw();
Object* Scaleform_GFx_AS3_GetVectorInd_Multiname(void*, void*, void*, void*) throw();
void Scaleform_GFx_AS3_VM_ThrowTypeError(void*, void*) throw();
void Scaleform_GFx_AS3_Instances_fl_XMLElement_Replace_uint64(void*, void*, unsigned int, void*) throw();
void Scaleform_GFx_ASStringNode_ReleaseNode(void*) throw();
void* XMLElement::Scaleform_GFx_AS3_Instances_fl_XMLElement_Replace_Multiname(Object5* __restrict apArg2, void* prop_name, void* __restrict value)
{
    unsigned int ind;
    char tmp2[2];
    StackObj28 tmp3;
    if (0 != ((Object*)(Scaleform_GFx_AS3_GetVectorInd_Multiname(tmp2, prop_name, &ind, value)))->m0)
    {
        Scaleform_GFx_AS3_Instances_fl_XMLElement_Replace_uint64(this, apArg2, ind, value);
        return apArg2;
    }
    void* __restrict value3 = (&this->m28->m80)[0];
    Scaleform_GFx_AS3_VM_ThrowTypeError(value3, (Scaleform_GFx_AS3_VM_Error_ctor(&tmp3, 0x43f, value3)));
    Object4* node = tmp3.m8;
    if (--node->m18 == 0)
    {
        Scaleform_GFx_ASStringNode_ReleaseNode(node);
    }
    (&apArg2->m0)[0] = 0;
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_Replace_Multiname

// @f4 0x14219bf90  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_AS3_Obj_All {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorDH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return ((MemoryHeap*)pheapAddr)->Alloc(size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};
}

namespace Scaleform {
// src: PC_PDB_2019 0x14219bf90
template <>
void ArrayDataBase<unsigned long, AllocatorDH<unsigned long, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorDH<unsigned long, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (unsigned long*)Allocator::Realloc(Data, sizeof(unsigned long) * newCapacity);
        } else {
            Data = (unsigned long*)Allocator::Alloc(pheapAddr, sizeof(unsigned long) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_AS3_Obj_All

// @f4 0x14219c040  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_Pair_Value {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorDH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return ((MemoryHeap*)pheapAddr)->Alloc(size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
class Value;
}
}
}

namespace Scaleform {
template <class F, class S>
struct Pair
{
    F First;
    S Second;
};
}

namespace Scaleform {
// src: PC_PDB_2019 0x14219c040
template <>
void ArrayDataBase<Scaleform::Pair<const Scaleform::GFx::AS3::Value*, unsigned long>, AllocatorDH<Scaleform::Pair<const Scaleform::GFx::AS3::Value*, unsigned long>, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorDH<Scaleform::Pair<const Scaleform::GFx::AS3::Value*, unsigned long>, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::Pair<const Scaleform::GFx::AS3::Value*, unsigned long>*)Allocator::Realloc(Data, sizeof(Scaleform::Pair<const Scaleform::GFx::AS3::Value*, unsigned long>) * newCapacity);
        } else {
            Data = (Scaleform::Pair<const Scaleform::GFx::AS3::Value*, unsigned long>*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::Pair<const Scaleform::GFx::AS3::Value*, unsigned long>) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_Pair_Value

// @f4 0x14219c0e0  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_Triple_double {
namespace Scaleform {

typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId = 0) : StatId(statId) {}
    unsigned StatId;
};

class MemoryHeap
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void* AllocAligned(UPInt size, UPInt align, const AllocInfo* info = 0);
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info = 0);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

class Memory
{
public:
    static void* AllocAutoHeap(const void* p, UPInt size, const AllocInfo& info)
    {
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(p, size, &info);
    }
    static void* Alloc(UPInt size, const AllocInfo& info) { return Scaleform_Memory_pGlobalHeap->Alloc(size, &info); }
    static void* AllocInHeap(MemoryHeap* heap, UPInt size, const AllocInfo& info) { return heap->Alloc(size, &info); }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

template <class T, int SID = 2>
struct AllocatorGH
{
    static void* Alloc(const void*, UPInt size) { return Memory::Alloc(size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

template <class T, int SID = 2>
struct AllocatorDH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        return Memory::AllocInHeap((MemoryHeap*)pheapAddr, size, AllocInfo(SID));
    }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

template <class T, int SID = 2>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size) { return Memory::AllocAutoHeap(pheapAddr, size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    UPInt GetGranularity() const { return 4; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return 0; }

    UPInt Capacity;
};

template <int MinCapacity = 0, int Granularity = 4, int NeverShrink = 0>
struct ArrayConstPolicy
{
    ArrayConstPolicy() : Capacity(0) {}
    UPInt GetGranularity() const { return Granularity; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return NeverShrink != 0; }

    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity)
    {
        if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
            return;

        if (newCapacity == 0)
        {
            if (Data)
            {
                Allocator::Free(Data);
                Data = 0;
            }
            Policy.SetCapacity(0);
        }
        else
        {
            UPInt gran = Policy.GetGranularity();
            newCapacity = (newCapacity + gran - 1) / gran * gran;
            if (Data)
            {
                Data = (T*)Allocator::Realloc(Data, sizeof(T) * newCapacity);
            }
            else
            {
                Data = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity);
            }
            Policy.SetCapacity(newCapacity);
        }
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

}

namespace Scaleform { namespace GFx { namespace AS3 { class Value; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Impl {
template <class P0, class P1, class P2>
class Triple
{
public:
    char pad[24];
};
}}}}
namespace Scaleform {

// src: PC_PDB_2019 0x14219c0e0
template void ArrayDataBase<GFx::AS3::Impl::Triple<double, const GFx::AS3::Value*, unsigned long>, AllocatorDH<GFx::AS3::Impl::Triple<double, const GFx::AS3::Value*, unsigned long>, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity);

}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_Triple_double

// @f4 0x14219c190  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_Triple_ASString {
namespace Scaleform {

typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId = 0) : StatId(statId) {}
    unsigned StatId;
};

class MemoryHeap
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void* AllocAligned(UPInt size, UPInt align, const AllocInfo* info = 0);
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info = 0);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

class Memory
{
public:
    static void* AllocAutoHeap(const void* p, UPInt size, const AllocInfo& info)
    {
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(p, size, &info);
    }
    static void* Alloc(UPInt size, const AllocInfo& info) { return Scaleform_Memory_pGlobalHeap->Alloc(size, &info); }
    static void* AllocInHeap(MemoryHeap* heap, UPInt size, const AllocInfo& info) { return heap->Alloc(size, &info); }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

template <class T, int SID = 2>
struct AllocatorGH
{
    static void* Alloc(const void*, UPInt size) { return Memory::Alloc(size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

template <class T, int SID = 2>
struct AllocatorDH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        return Memory::AllocInHeap((MemoryHeap*)pheapAddr, size, AllocInfo(SID));
    }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

template <class T, int SID = 2>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size) { return Memory::AllocAutoHeap(pheapAddr, size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    UPInt GetGranularity() const { return 4; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return 0; }

    UPInt Capacity;
};

template <int MinCapacity = 0, int Granularity = 4, int NeverShrink = 0>
struct ArrayConstPolicy
{
    ArrayConstPolicy() : Capacity(0) {}
    UPInt GetGranularity() const { return Granularity; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return NeverShrink != 0; }

    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity)
    {
        if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
            return;

        if (newCapacity == 0)
        {
            if (Data)
            {
                Allocator::Free(Data);
                Data = 0;
            }
            Policy.SetCapacity(0);
        }
        else
        {
            UPInt gran = Policy.GetGranularity();
            newCapacity = (newCapacity + gran - 1) / gran * gran;
            if (Data)
            {
                Data = (T*)Allocator::Realloc(Data, sizeof(T) * newCapacity);
            }
            else
            {
                Data = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity);
            }
            Policy.SetCapacity(newCapacity);
        }
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

}

namespace Scaleform { namespace GFx { class ASString; }}
namespace Scaleform { namespace GFx { namespace AS3 { class Value; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Impl {
template <class P0, class P1, class P2>
class Triple
{
public:
    char pad[24];
};
}}}}
namespace Scaleform {

// src: PC_PDB_2019 0x14219c190
template void ArrayDataBase<GFx::AS3::Impl::Triple<GFx::ASString, const GFx::AS3::Value*, unsigned long>, AllocatorDH<GFx::AS3::Impl::Triple<GFx::ASString, const GFx::AS3::Value*, unsigned long>, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity);

}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_Triple_ASString

// @f4 0x14219c240  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_GFx_AS3_SPtr_Instances_fl_Namespace_AllocatorDH {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorDH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return ((MemoryHeap*)pheapAddr)->Alloc(size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <class T>
class SPtr
{
    T* pObject;
};

namespace Instances {
namespace fl {
class Namespace;
}
}
}
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x14219c240
template <>
void ArrayDataBase<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Namespace>, AllocatorDH<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Namespace>, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorDH<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Namespace>, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Namespace>*)Allocator::Realloc(Data, sizeof(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Namespace>) * newCapacity);
        } else {
            Data = (Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Namespace>*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Namespace>) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_GFx_AS3_SPtr_Instances_fl_Namespace_AllocatorDH

// @f4 0x14219c2f0  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_SPtr_ClassTraits_Traits {
namespace Scaleform {
	typedef unsigned __int64 UPInt;

	struct AllocInfo {
		unsigned StatId;
		AllocInfo(unsigned statId = 0) : StatId(statId) {}
	};

	class MemoryHeap {
	public:
		virtual void v0();
		virtual void v1();
		virtual void v2();
		virtual void v3();
		virtual void v4();
		virtual void v5();
		virtual void v6();
		virtual void v7();
		virtual void v8();
		virtual void v9();
		virtual void v10();
		virtual void* Realloc(void* oldPtr, UPInt newSize);
		virtual void Free(void* ptr);
		virtual void v13();
		virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
	};
}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap; // Scaleform::Memory::pGlobalHeap

namespace Scaleform {
	class Memory {
	public:
		static void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo& info) { return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(thisPtr, size, &info); }
		static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
		static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
	};

	template <int Stat>
	class AllocatorBaseLH {
	public:
		static void* Alloc(const void* pheapAddr, UPInt size) { return Memory::AllocAutoHeap(pheapAddr, size, AllocInfo(Stat)); }
		static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
		static void Free(void* p) { Memory::Free(p); }
	};

	namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; } template <class T> class SPtr { public: T* pObject; }; } }

	template <class T, int Stat>
	struct AllocatorLH : AllocatorBaseLH<Stat> {
		static bool IsMovable() { return true; }
	};

	struct ArrayDefaultPolicy {
		UPInt Capacity;
		UPInt GetMinCapacity() const { return 0; }
		UPInt GetGranularity() const { return 4; }
		bool NeverShrinking() const { return false; }
		UPInt GetCapacity() const { return Capacity; }
		void SetCapacity(UPInt capacity) { Capacity = capacity; }
	};

	template <class T, class Allocator, class SizePolicy>
	struct ArrayDataBase {
		T* Data;
		UPInt Size;
		SizePolicy Policy;

		void Reserve(const void* pheapAddr, UPInt newCapacity);
	};

	// src: PC_PDB_2019 0x14219c2f0
	template <>
	void ArrayDataBase<GFx::AS3::SPtr<GFx::AS3::ClassTraits::Traits>, AllocatorLH<GFx::AS3::SPtr<GFx::AS3::ClassTraits::Traits>, 2>, ArrayDefaultPolicy >::Reserve(const void* pheapAddr, UPInt newCapacity)
	{
		typedef AllocatorLH<GFx::AS3::SPtr<GFx::AS3::ClassTraits::Traits>, 2> Alloc;
		if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
			return;
		if (newCapacity < Policy.GetMinCapacity())
			newCapacity = Policy.GetMinCapacity();
		if (newCapacity == 0) {
			if (Data) {
				Alloc::Free(Data);
				Data = 0;
			}
			Policy.SetCapacity(0);
		} else {
			UPInt gran = Policy.GetGranularity();
			UPInt capacity = (newCapacity + gran - 1) / gran * gran;
			if (Data)
				Data = (GFx::AS3::SPtr<GFx::AS3::ClassTraits::Traits>*)Alloc::Realloc(Data, sizeof(GFx::AS3::SPtr<GFx::AS3::ClassTraits::Traits>) * capacity);
			else
				Data = (GFx::AS3::SPtr<GFx::AS3::ClassTraits::Traits>*)Alloc::Alloc(pheapAddr, sizeof(GFx::AS3::SPtr<GFx::AS3::ClassTraits::Traits>) * capacity);
			Policy.SetCapacity(capacity);
		}
	}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_SPtr_ClassTraits_Traits

// @f4 0x14219c390  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_GFx_AS3_SPtr_Instances_fl_XML_AllocatorDH {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorDH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return ((MemoryHeap*)pheapAddr)->Alloc(size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <class T>
class SPtr
{
    T* pObject;
};

namespace Instances {
namespace fl {
class XML;
}
}
}
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x14219c390
template <>
void ArrayDataBase<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XML>, AllocatorDH<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XML>, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorDH<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XML>, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XML>*)Allocator::Realloc(Data, sizeof(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XML>) * newCapacity);
        } else {
            Data = (Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XML>*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XML>) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_GFx_AS3_SPtr_Instances_fl_XML_AllocatorDH

// @f4 0x14219c440  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_XMLAttr {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void Virtual10();
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl {
class XMLAttr;
}
}
}
}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <class T>
class SPtr
{
    T* pObject;
};
}
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x14219c440
template <>
void ArrayDataBase<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XMLAttr>, AllocatorLH<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XMLAttr>, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XMLAttr>, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XMLAttr>*)Allocator::Realloc(Data, sizeof(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XMLAttr>) * newCapacity);
        } else {
            Data = (Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XMLAttr>*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XMLAttr>) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_XMLAttr

// @f4 0x14219c4e0  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_XMLParser {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorDH_POD
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return ((MemoryHeap*)pheapAddr)->Alloc(size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
class XMLParser
{
public:
    enum Kind : int;
};
}
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x14219c4e0
template <>
void ArrayDataBase<Scaleform::GFx::AS3::XMLParser::Kind, AllocatorDH_POD<Scaleform::GFx::AS3::XMLParser::Kind, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorDH_POD<Scaleform::GFx::AS3::XMLParser::Kind, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::GFx::AS3::XMLParser::Kind*)Allocator::Realloc(Data, sizeof(Scaleform::GFx::AS3::XMLParser::Kind) * newCapacity);
        } else {
            Data = (Scaleform::GFx::AS3::XMLParser::Kind*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::GFx::AS3::XMLParser::Kind) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_XMLParser

// @f4 0x14219c5a0  Scaleform/kernel/sf_array.h:458
namespace ns_Scaleform_ArrayBase_Resize_Instances {
struct Object
{
    void** elements;
    uint64_t count;
};

void Scaleform_ArrayDataBase_ResizeNoConstruct_SPtr_Instances_fl_XML(Object* object, Object* other, uint64_t count);

void Scaleform_ArrayBase_Resize_Instances(Object* object, uint64_t newSize)
{
    uint64_t oldCount = object->count;
    Scaleform_ArrayDataBase_ResizeNoConstruct_SPtr_Instances_fl_XML(object, object, newSize);
    if (newSize > oldCount)
    {
        void** element = object->elements + oldCount;
        uint64_t remaining = newSize - oldCount;
        for (; remaining != 0; --remaining)
        {
            if (element)
                *element = nullptr;
            ++element;
        }
    }
}
}   // namespace ns_Scaleform_ArrayBase_Resize_Instances

// @f4 0x14219c690  Scaleform/kernel/sf_array.h:234
namespace ns_Scaleform_ArrayData_Resize_Namespace {
struct Object
{
    void** elements;
    uint64_t count;
};

void Scaleform_ArrayDataBase_ResizeNoConstruct_GFx_AS3_SPtr_Instances_fl_Namespace_AllocatorLH(Object* object, Object* other, uint64_t count);

void Scaleform_ArrayData_Resize_Namespace(Object* object, uint64_t newSize)
{
    uint64_t oldCount = object->count;
    Scaleform_ArrayDataBase_ResizeNoConstruct_GFx_AS3_SPtr_Instances_fl_Namespace_AllocatorLH(object, object, newSize);
    if (newSize > oldCount)
    {
        void** element = object->elements + oldCount;
        uint64_t remaining = newSize - oldCount;
        for (; remaining != 0; --remaining)
        {
            if (element)
                *element = nullptr;
            ++element;
        }
    }
}
}   // namespace ns_Scaleform_ArrayData_Resize_Namespace

// @f4 0x14219c6f0  Scaleform/kernel/sf_array.h:234
namespace ns_Scaleform_ArrayData_Resize_XML {
struct Object
{
    void** elements;
    uint64_t count;
};

void Scaleform_ArrayDataBase_ResizeNoConstruct_SPtr_Instances_fl_XML(Object* object, Object* other, uint64_t count);

void Scaleform_ArrayData_Resize_XML(Object* object, uint64_t newSize)
{
    uint64_t oldCount = object->count;
    Scaleform_ArrayDataBase_ResizeNoConstruct_SPtr_Instances_fl_XML(object, object, newSize);
    if (newSize > oldCount)
    {
        void** element = object->elements + oldCount;
        uint64_t remaining = newSize - oldCount;
        for (; remaining != 0; --remaining)
        {
            if (element)
                *element = nullptr;
            ++element;
        }
    }
}
}   // namespace ns_Scaleform_ArrayData_Resize_XML

// @f4 0x14219c750  Scaleform/kernel/sf_array.h:234
namespace ns_Scaleform_ArrayData_Resize_XMLAttr {
struct Object
{
    void** elements;
    uint64_t count;
};

void Scaleform_ArrayDataBase_ResizeNoConstruct_XMLAttr(Object* object, Object* other, uint64_t count);

void Scaleform_ArrayData_Resize_XMLAttr(Object* object, uint64_t newSize)
{
    uint64_t oldCount = object->count;
    Scaleform_ArrayDataBase_ResizeNoConstruct_XMLAttr(object, object, newSize);
    if (newSize > oldCount)
    {
        void** element = object->elements + oldCount;
        uint64_t remaining = newSize - oldCount;
        for (; remaining != 0; --remaining)
        {
            if (element)
                *element = nullptr;
            ++element;
        }
    }
}
}   // namespace ns_Scaleform_ArrayData_Resize_XMLAttr

// @f4 0x14219c7b0  Scaleform/kernel/sf_array.h:298
namespace ns_Scaleform_ArrayDataDH_Resize_ulong {
namespace Scaleform
{
    typedef size_t UPInt;

    class MemoryHeap;


    template<class T, int SID>
    struct AllocatorDH
    {
        static void Construct(void* p, const T& source)
        {
            ::new (p) T(source);
        }

        static void ConstructArray(void* p, UPInt count)
        {
            T* pdata = static_cast<T*>(p);
            for (UPInt i = 0; i < count; ++i)
                ::new (pdata + i) T;
        }
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;

        UPInt GetCapacity() const { return Capacity; }
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, UPInt newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
        {
            UPInt oldSize = Size;
            if (newSize < oldSize)
            {
                if (newSize < (Policy.GetCapacity() >> 1))
                {
                    Reserve(pheapAddr, newSize);
                }
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataDH : ArrayDataBase<T, Allocator, SizePolicy>
    {
        typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

        // src: PC_PDB_2019 0x14219c7b0
        void Resize(UPInt newSize)
        {
            UPInt oldSize = this->Size;
            BaseType::ResizeNoConstruct(pHeap, newSize);
            if (newSize > oldSize)
                Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
        }

        const MemoryHeap* pHeap;
    };

    template void ArrayDataDH<unsigned long, AllocatorDH<unsigned long, 2>, ArrayDefaultPolicy>::Resize(UPInt newSize);
}
}   // namespace ns_Scaleform_ArrayDataDH_Resize_ulong

// @f4 0x14219c820  Scaleform/kernel/sf_array.h:298
namespace ns_Scaleform_ArrayDataDH_Resize_XMLParser {
namespace Scaleform
{
    typedef size_t UPInt;

    class MemoryHeap;

    namespace GFx { namespace AS3 { namespace XMLParser { enum Kind {}; } } }

    template<class T, int SID>
    struct AllocatorDH_POD
    {
        static void Construct(void* p, const T& source)
        {
            *p = source;
        }

        static void ConstructArray(void*, UPInt)
        {
        }
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;

        UPInt GetCapacity() const { return Capacity; }
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, UPInt newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
        {
            UPInt oldSize = Size;
            if (newSize < oldSize)
            {
                if (newSize < (Policy.GetCapacity() >> 1))
                {
                    Reserve(pheapAddr, newSize);
                }
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataDH : ArrayDataBase<T, Allocator, SizePolicy>
    {
        typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

        // src: PC_PDB_2019 0x14219c820
        void Resize(UPInt newSize)
        {
            UPInt oldSize = this->Size;
            BaseType::ResizeNoConstruct(pHeap, newSize);
            if (newSize > oldSize)
                Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
        }

        const MemoryHeap* pHeap;
    };

    template void ArrayDataDH<GFx::AS3::XMLParser::Kind, AllocatorDH_POD<GFx::AS3::XMLParser::Kind, 2>, ArrayDefaultPolicy>::Resize(UPInt newSize);
}
}   // namespace ns_Scaleform_ArrayDataDH_Resize_XMLParser

// @f4 0x14219c890  Scaleform/gfx/as3/obj/as3_obj_array.cpp:246
namespace ns_Scaleform_GFx_AS3_Impl_SparseArray_Resize {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/AS3_Obj_All.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14219c890
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef long                SInt32;
typedef unsigned long       UInt32;
}
namespace Scaleform {
    typedef double  Double;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
};
template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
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
struct ListNode
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
public:
    static void ConstructArray(void* p, UPInt count);
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy>     BaseType;
    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(pHeap, newSize);
        if(newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }
    const MemoryHeap* pHeap;
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    UPInt   GetSize()       const       { return Data.Size;  }
    void    Clear()                     { Data.Resize(0); }
    void    Resize(UPInt newSize)       ;
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, SID>, SizePolicy> >
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
template<class C>
class FixedSizeHash
{
};
template<class C, class HashF>
class HashsetEntry
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
public:
    void Clear();
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         int SID = Stat_Default_Mem,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetDH : public HashSetBase<C, HashF, AltHashF, AllocatorDH<C, SID>, Entry>
{
};
template<class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF
    {
    };
    struct NodeAltHashF
    {
    };
};
template<class C, class HashF>
class HashsetCachedNodeEntry
{
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         class Allocator = AllocatorGH<C>,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF>,
         class Container =  HashSet<HashNode, typename HashNode::NodeHashF,
             typename HashNode::NodeAltHashF, Allocator,
             Entry> >
class Hash
{
public:
    Container   mHash;
public:
    inline void    Clear() { mHash.Clear(); }
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         int SID = Stat_Default_Mem,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class HashDH
    : public Hash<C, U, HashF, AllocatorDH<C, SID>, HashNode, Entry,
                HashSetDH<HashNode, typename HashNode::NodeHashF,
                    typename HashNode::NodeAltHashF, SID, Entry> >
{
};
}
namespace Scaleform {
class RefCountImplCore
{
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template <typename T>
class Pickable
{
};
}
namespace Scaleform { namespace GFx {
enum StatMovieView
{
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
struct ASStringNode
{
};
struct ASStringNodeHolder
{
};
class ASConstString : protected ASStringNodeHolder
{
};
class ASString : public ASConstString
{
};
}}
namespace Scaleform
{
enum { Mem_Stat = GFx::StatMV_VM };
}
namespace Scaleform { namespace GFx { namespace AS3
{
class Object;
class Class;
class VM;
namespace ClassTraits
{
    class Traits;
}
namespace Abc
{
    typedef SInt32 SInd;
    class MiInd
    {
    };
    class MbiInd
    {
    };
}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class Traits;
class WeakProxy;
namespace Instances
{
    class Function;
    class ThunkFunction;
}
namespace Instances {
    namespace fl
    {
        class Namespace;
    }
}
namespace InstanceTraits
{
    class Traits;
}
struct ThunkInfo
{
};
class Value
{
public:
    typedef Double Number;
private:
    union Extra
    {
        Extra() : pWeakProxy(0) {}
        Extra(WeakProxy* v) : pWeakProxy(v) {}
        WeakProxy* pWeakProxy;
    };
    union V1U
    {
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
        VU(Object* p, const ThunkInfo& f)
        {
            VS._2.VObj = p;
            VS._1.VThunk = &f;
        }
        VU(Object* p, SInt32 v)
        {
            VS._2.VObj = p;
            VS._1.VInt = v;
        }
        VU(SInt32 v, const Traits& tr)
        {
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
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat = Stat_Default_Mem>
class RefCountBaseGC : public NewOverrideBase<Stat>
{
};
template <int Stat = Stat_Default_Mem>
class RefCountCollector : public RefCountBase<RefCountCollector<Stat>, Stat>
{
};
typedef RefCountBaseGC<Mem_Stat> GASRefCountBaseType;
class GASRefCountBase : public GASRefCountBaseType
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc
{
class MethodInfo : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
};
class TraitInfo : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
};
class HasTraits : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
};
class HasCode : public HasTraits
{
};
}}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class SlotInfo
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class Object : public GASRefCountBase
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class Slots
{
};
class Traits : public GASRefCountBase, public Slots
{
};
namespace ClassTraits
{
    class Traits : public AS3::Traits
    {
    };
}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace InstanceTraits
{
    class Traits : public AS3::Traits
    {
    };
    class CTraits : public Traits
    {
    };
}
class Instance : public AS3::Object
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    class Object : public Instance
    {
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Impl
{
class SparseArray
{
public:
    void Resize(UPInt newLength);
private:
    void CutHash(UPInt pos, UPInt del_num, SparseArray* deleted = 0);
    UPInt GetValueHLowInd() const
    {
        return ValueHLowInd;
    }
    UPInt GetValueHHighInd() const
    {
        return ValueHHighInd;
    }
private:
    typedef HashDH<UPInt, Value> ValueHashDH;
    UPInt           Length;
    UPInt           ValueHLowInd;
    UPInt           ValueHHighInd;
    const Value     DefaultValue;
    ValueArrayDH    ValueA;
    ValueHashDH     ValueH;
};
}
}}}
namespace Scaleform {
struct MemPoolImmediateFree
{
};
template <UPInt N = 512, UPInt A = sizeof(void*), class AFP = MemPoolImmediateFree>
class StackMemPool : AFP
{
};
}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Impl
{
void SparseArray::Resize(UPInt newLength)
{
    if (newLength == 0)
    {
        ValueA.Clear();
        ValueH.Clear();
        ValueHLowInd = 0;
        ValueHHighInd = 0;
    }
    else if (newLength <= ValueA.GetSize() && ValueA.GetSize() != 0)
    {
        ValueA.Resize(newLength);
        ValueH.Clear();
        ValueHLowInd = 0;
        ValueHHighInd = 0;
    }
    else if (newLength < GetValueHLowInd())
    {
        ValueH.Clear();
        ValueHLowInd = 0;
        ValueHHighInd = 0;
    }
    else if (newLength < GetValueHHighInd())
    {
        CutHash(newLength, GetValueHHighInd() - newLength + 1, 0);
    }
    Length = newLength;
}
}
}}}
}   // namespace ns_Scaleform_GFx_AS3_Impl_SparseArray_Resize

// @f4 0x14219c9a0  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_AS3_Obj_All {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorDH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return ((MemoryHeap*)pheapAddr)->Alloc(size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};
}

namespace Scaleform {
// src: PC_PDB_2019 0x14219c9a0
template <>
void ArrayDataBase<unsigned long, AllocatorDH<unsigned long, 2>, ArrayDefaultPolicy>::ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
{
    typedef AllocatorDH<unsigned long, 2> Allocator;
    UPInt oldSize = Size;
    if (newSize < oldSize) {
        Allocator::DestructArray(Data + newSize, oldSize - newSize);
        if (newSize < (Policy.GetCapacity() >> 1))
            Reserve(pheapAddr, newSize);
    } else if (newSize > Policy.GetCapacity()) {
        Reserve(pheapAddr, newSize + (newSize >> 2));
    }
    Size = newSize;
}
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_AS3_Obj_All

// @f4 0x14219ca00  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_Pair_Value {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorDH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return ((MemoryHeap*)pheapAddr)->Alloc(size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
class Value;
}
}
}

namespace Scaleform {
template <class F, class S>
struct Pair
{
    F First;
    S Second;
};
}

namespace Scaleform {
// src: PC_PDB_2019 0x14219ca00
template <>
void ArrayDataBase<Scaleform::Pair<const Scaleform::GFx::AS3::Value*, unsigned long>, AllocatorDH<Scaleform::Pair<const Scaleform::GFx::AS3::Value*, unsigned long>, 2>, ArrayDefaultPolicy>::ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
{
    typedef AllocatorDH<Scaleform::Pair<const Scaleform::GFx::AS3::Value*, unsigned long>, 2> Allocator;
    UPInt oldSize = Size;
    if (newSize < oldSize) {
        Allocator::DestructArray(Data + newSize, oldSize - newSize);
        if (newSize < (Policy.GetCapacity() >> 1))
            Reserve(pheapAddr, newSize);
    } else if (newSize > Policy.GetCapacity()) {
        Reserve(pheapAddr, newSize + (newSize >> 2));
    }
    Size = newSize;
}
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_Pair_Value

// @f4 0x14219ca60  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_Triple_double {
// src: PC_PDB_2019 0x14219ca60
// void Scaleform::ArrayDataBase<Triple<double,const Value*,unsigned long>, AllocatorDH<..., 2>, ArrayDefaultPolicy>::ResizeNoConstruct
// (Scaleform SDK SF_Array.h, instantiated in AS3_Obj_All.cpp)

namespace Scaleform {

typedef unsigned __int64 UPInt;

template <class T, int SID>
struct AllocatorDH
{
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }

    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

    T* Data;              // 00
    UPInt Size;           // 08
    SizePolicy Policy;    // 10
};

template <class T, class Allocator, class SizePolicy>
void ArrayDataBase<T, Allocator, SizePolicy>::ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
{
    UPInt oldSize = Size;

    if (newSize < oldSize) {
        Allocator::DestructArray(Data + newSize, oldSize - newSize);
        if (newSize < (Policy.GetCapacity() >> 1))
            Reserve(pheapAddr, newSize);
    } else if (newSize > Policy.GetCapacity()) {
        Reserve(pheapAddr, newSize + (newSize >> 2));
    }
    Size = newSize;
}

namespace GFx {
namespace AS3 {

class Value;

namespace Impl {

template <typename T1, typename T2, typename T3>
struct Triple
{
    T1 First;
    T2 Second;
    T3 Third;
};

}
}
}

template void ArrayDataBase<GFx::AS3::Impl::Triple<double, const GFx::AS3::Value*, unsigned long>,
                            AllocatorDH<GFx::AS3::Impl::Triple<double, const GFx::AS3::Value*, unsigned long>, 2>,
                            ArrayDefaultPolicy>::ResizeNoConstruct(const void*, UPInt);

}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_Triple_double

// @f4 0x14219cac0  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_Triple_ASString {
// Scaleform array storage (SF_Array.h): resizing an array without constructing new elements; shrinking destroys
// the dropped elements (last first) and may release memory, growing reserves 25% extra.

namespace Scaleform {

typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId = 0) : StatId(statId) {}
    unsigned StatId;
};

class MemoryHeap
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void* AllocAligned(UPInt size, UPInt align, const AllocInfo* info = 0);
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info = 0);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

class Memory
{
public:
    static void* AllocAutoHeap(const void* p, UPInt size, const AllocInfo& info)
    {
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(p, size, &info);
    }
    static void* Alloc(UPInt size, const AllocInfo& info) { return Scaleform_Memory_pGlobalHeap->Alloc(size, &info); }
    static void* AllocInHeap(MemoryHeap* heap, UPInt size, const AllocInfo& info) { return heap->Alloc(size, &info); }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

class RefCountNTSImpl
{
public:
    void Release() const;
};

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }

    C* pObject;
};

template <class T, int SID = 2>
struct AllocatorGH
{
    static void* Alloc(const void*, UPInt size) { return Memory::Alloc(size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
    static void Destruct(T* p) { p->~T(); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};

template <class T, int SID = 2>
struct AllocatorDH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        return Memory::AllocInHeap((MemoryHeap*)pheapAddr, size, AllocInfo(SID));
    }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
    static void Destruct(T* p) { p->~T(); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};

template <class T, int SID = 2>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size) { return Memory::AllocAutoHeap(pheapAddr, size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
    static void Destruct(T* p) { p->~T(); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};

struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    UPInt GetGranularity() const { return 4; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return 0; }

    UPInt Capacity;
};

template <int MinCapacity = 0, int Granularity = 4, int NeverShrink = 0>
struct ArrayConstPolicy
{
    ArrayConstPolicy() : Capacity(0) {}
    UPInt GetGranularity() const { return Granularity; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return NeverShrink != 0; }

    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity)
    {
        if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
            return;

        if (newCapacity == 0)
        {
            if (Data)
            {
                Allocator::Free(Data);
                Data = 0;
            }
            Policy.SetCapacity(0);
        }
        else
        {
            UPInt gran = Policy.GetGranularity();
            newCapacity = (newCapacity + gran - 1) / gran * gran;
            if (Data)
            {
                Data = (T*)Allocator::Realloc(Data, sizeof(T) * newCapacity);
            }
            else
            {
                Data = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity);
            }
            Policy.SetCapacity(newCapacity);
        }
    }

    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize)
        {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        }
        else if (newSize > Policy.GetCapacity())
        {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

namespace GFx {
class ASStringNode
{
public:
    void ReleaseNode();
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }

    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    unsigned RefCount;
    unsigned HashFlags;
    unsigned Size;
};

class ASString
{
public:
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};
}
namespace GFx { namespace AS3 {
class Value;
namespace Impl {
template <class T1, class T2, class T3>
struct Triple
{
    T1 First;
    T2 Second;
    T3 Third;
};
} } }

// src: PC_PDB_2019 0x14219cac0
template void ArrayDataBase<GFx::AS3::Impl::Triple<GFx::ASString, const GFx::AS3::Value*, unsigned long>, AllocatorDH<GFx::AS3::Impl::Triple<GFx::ASString, const GFx::AS3::Value*, unsigned long>, 2>, ArrayDefaultPolicy>::ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_Triple_ASString

// @f4 0x14219cb80  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_GFx_AS3_SPtr_Instances_fl_Namespace_AllocatorDH {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorDH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return ((MemoryHeap*)pheapAddr)->Alloc(size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <class T>
class SPtr
{
public:
    ~SPtr()
    {
        if (pObject) {
            if ((UPInt)pObject & 1)
                pObject = (T*)((UPInt)pObject - 1);
            else
                pObject->Release();
        }
    }

private:
    T* pObject;
};

template <int Stat>
class RefCountCollector;

template <int Stat>
class RefCountBaseGC
{
public:
    enum { Mask = 0x3FFFFF };

    virtual ~RefCountBaseGC();
    void Release() const
    {
        if ((RefCount & Mask) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

private:
    void ReleaseInternal() const;

    union {
        RefCountCollector<Stat>* _pRCC;
        UPInt pRCCRaw;
    };
    union {
        const RefCountBaseGC* pNext;
        const RefCountBaseGC* pNextRoot;
    };
    union {
        const RefCountBaseGC* pPrev;
        const RefCountBaseGC* pPrevRoot;
    };
    mutable unsigned long RefCount;
};

// Only the base this function needs.
class GASRefCountBase : public Scaleform::GFx::AS3::RefCountBaseGC<328>
{
};
}
}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl {
// Only the base this function needs.
class Namespace : public Scaleform::GFx::AS3::GASRefCountBase
{
};
}
}
}
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x14219cb80
template <>
void ArrayDataBase<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Namespace>, AllocatorDH<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Namespace>, 2>, ArrayDefaultPolicy>::ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
{
    typedef AllocatorDH<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Namespace>, 2> Allocator;
    UPInt oldSize = Size;
    if (newSize < oldSize) {
        Allocator::DestructArray(Data + newSize, oldSize - newSize);
        if (newSize < (Policy.GetCapacity() >> 1))
            Reserve(pheapAddr, newSize);
    } else if (newSize > Policy.GetCapacity()) {
        Reserve(pheapAddr, newSize + (newSize >> 2));
    }
    Size = newSize;
}
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_GFx_AS3_SPtr_Instances_fl_Namespace_AllocatorDH

// @f4 0x14219cc50  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_SPtr_ClassTraits_Traits {
// Scaleform::ArrayDataBase<GFx::AS3::SPtr<GFx::AS3::ClassTraits::Traits>, AllocatorLH<..., 2>, ArrayDefaultPolicy>::ResizeNoConstruct
// src: PC_PDB_2019 0x14219cc50 (Scaleform/GFx/AS3/Obj/AS3_Obj_All.cpp); body as in the Scaleform SDK (SF_ArrayBase.h).

namespace Scaleform
{
    typedef size_t UPInt;

    namespace GFx
    {
        namespace AS3
        {
            // src: Scaleform SDK (garbage-collected ref count: count in the low 22 bits)
            template <int Stat>
            class RefCountBaseGC
            {
            public:
                void Release()
                {
                    if ((RefCount & 0x3fffff) == 0)
                        return;
                    --RefCount;
                    ReleaseInternal();
                }

            private:
                void ReleaseInternal() const throw();

                char m_pad[0x20];
                unsigned int RefCount;  // +0x20
            };

            // src: Scaleform SDK (AS3 strong pointer; a set low bit marks a pointer that holds no reference)
            template <class T>
            class SPtr
            {
            public:
                ~SPtr()
                {
                    if (pObject)
                    {
                        if ((size_t)pObject & 1)
                            pObject = (T*)((size_t)pObject - 1);
                        else
                            pObject->Release();
                    }
                }

                T* pObject;
            };

            namespace ClassTraits
            {
                // src: RTTI
                class Traits : public RefCountBaseGC<328>
                {
                };
            }
        }
    }

    // src: Scaleform SDK (AllocatorBaseLH / AllocatorLH, reduced)
    template <class T, int SID>
    struct AllocatorLH
    {
        static void DestructArray(T* p, UPInt count)
        {
            p += count - 1;
            for (UPInt i = 0; i < count; ++i, --p)
                p->~T();
        }
    };

    // src: Scaleform SDK (ArrayDefaultPolicy)
    struct ArrayDefaultPolicy
    {
        UPInt GetCapacity() const { return Capacity; }

        UPInt Capacity;
    };

    // src: Scaleform SDK (ArrayDataBase, reduced)
    template <class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, UPInt newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
        {
            UPInt oldSize = Size;

            if (newSize < oldSize)
            {
                Allocator::DestructArray(Data + newSize, oldSize - newSize);
                if (newSize < (Policy.GetCapacity() >> 1))
                {
                    Reserve(pheapAddr, newSize);
                }
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        T* Data;             // 00
        UPInt Size;          // 08
        SizePolicy Policy;   // 10
    };

    template void ArrayDataBase<GFx::AS3::SPtr<GFx::AS3::ClassTraits::Traits>, AllocatorLH<GFx::AS3::SPtr<GFx::AS3::ClassTraits::Traits>, 2>, ArrayDefaultPolicy>::ResizeNoConstruct(const void*, UPInt);
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_SPtr_ClassTraits_Traits

// @f4 0x14219cd20  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_GFx_AS3_SPtr_Instances_fl_XML_AllocatorDH {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorDH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return (pheapAddr)->Alloc(size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <class T>
class SPtr
{
public:
    ~SPtr()
    {
        if (pObject) {
            if ((UPInt)pObject & 1)
                pObject = (T*)((UPInt)pObject - 1);
            else
                pObject->Release();
        }
    }

private:
    T* pObject;
};

template <int Stat>
class RefCountCollector;

template <int Stat>
class RefCountBaseGC
{
public:
    enum { Mask = 0x3FFFFF };

    virtual ~RefCountBaseGC();
    void Release() const
    {
        if ((RefCount & Mask) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

private:
    void ReleaseInternal() const;

    union {
        RefCountCollector<Stat>* _pRCC;
        UPInt pRCCRaw;
    };
    union {
        const RefCountBaseGC* pNext;
        const RefCountBaseGC* pNextRoot;
    };
    union {
        const RefCountBaseGC* pPrev;
        const RefCountBaseGC* pPrevRoot;
    };
    mutable unsigned long RefCount;
};

// Only the base this function needs.
class GASRefCountBase : public Scaleform::GFx::AS3::RefCountBaseGC<328>
{
};

// Only the base this function needs.
class Object : public Scaleform::GFx::AS3::GASRefCountBase
{
};

// Only the base this function needs.
class Instance : public Scaleform::GFx::AS3::Object
{
};
}
}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl {
// Only the base this function needs.
class Object : public Scaleform::GFx::AS3::Instance
{
};

// Only the base this function needs.
class XML : public Scaleform::GFx::AS3::Instances::fl::Object
{
};
}
}
}
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x14219cd20
template <>
void ArrayDataBase<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XML>, AllocatorDH<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XML>, 2>, ArrayDefaultPolicy>::ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
{
    typedef AllocatorDH<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XML>, 2> Allocator;
    UPInt oldSize = Size;
    if (newSize < oldSize) {
        Allocator::DestructArray(Data + newSize, oldSize - newSize);
        if (newSize < (Policy.GetCapacity() >> 1))
            Reserve(pheapAddr, newSize);
    } else if (newSize > Policy.GetCapacity()) {
        Reserve(pheapAddr, newSize + (newSize >> 2));
    }
    Size = newSize;
}
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_GFx_AS3_SPtr_Instances_fl_XML_AllocatorDH

// @f4 0x14219cdf0  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_XMLAttr {
namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			template <int Stat>
			class RefCountBaseGC
			{
			public:
				void AddRef() { RefCount = (RefCount + 1) & 0x8FBFFFFF; }
				void Release()
				{
					if ((RefCount & 0x3FFFFF) != 0) {
						--RefCount;
						ReleaseInternal();
					}
				}
				uint8_t unk00[0x20];
				uint32_t RefCount;  // 20

			private:
				void ReleaseInternal() const;
			};

			namespace Instances
			{
				namespace fl { class Object : public RefCountBaseGC<328> {}; }
				namespace fl { class XMLAttr : public Object {}; }
			}

			template <class T>
			class SPtr
			{
			public:
				SPtr(const SPtr& other) : pObject(other.pObject)
				{
					if (pObject)
						pObject->AddRef();
				}
				~SPtr()
				{
					if (pObject) {
						if (reinterpret_cast<uintptr_t>(pObject) & 1)
							pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
						else
							pObject->Release();
					}
				}
				T* GetPtr() const { return pObject; }
				T* pObject;
			};

		}
	}
}

namespace Scaleform
{
	struct ArrayDefaultPolicy
	{
		size_t GetCapacity() const { return Capacity; }
		size_t Capacity;
	};

	template <class T, int SID>
	struct AllocatorLH
	{
		static void DestructArray(T* p, size_t count)
		{
			p += count - 1;
			for (size_t i = 0; i < count; ++i, --p)
				p->~T();
		}
	};

	template <class T, class Allocator, class SizePolicy>
	struct ArrayDataBase
	{
		void Reserve(const void* pheapAddr, size_t newCapacity);
		void ResizeNoConstruct(const void* pheapAddr, size_t newSize);

		T* Data;            // 00
		size_t Size;        // 08
		SizePolicy Policy;  // 10
	};

	typedef GFx::AS3::SPtr<GFx::AS3::Instances::fl::XMLAttr> AttrPtr;

	// src: PC_PDB_2019 0x14219cdf0
	template <>
	void ArrayDataBase<AttrPtr, AllocatorLH<AttrPtr, 2>, ArrayDefaultPolicy>::ResizeNoConstruct(const void* pheapAddr, size_t newSize)
	{
		const size_t oldSize = Size;
		if (newSize < oldSize) {
			AllocatorLH<AttrPtr, 2>::DestructArray(Data + newSize, oldSize - newSize);
			if (newSize < (Policy.GetCapacity() >> 1))
				Reserve(pheapAddr, newSize);
		} else if (newSize > Policy.GetCapacity()) {
			Reserve(pheapAddr, newSize + (newSize >> 2));
		}
		Size = newSize;
	}
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_XMLAttr

// @f4 0x14219cec0  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_XMLParser {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorDH_POD
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return ((MemoryHeap*)pheapAddr)->Alloc(size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    static void DestructArray(T*, UPInt) {}
};
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
class XMLParser
{
public:
    enum Kind : int;
};
}
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x14219cec0
template <>
void ArrayDataBase<Scaleform::GFx::AS3::XMLParser::Kind, AllocatorDH_POD<Scaleform::GFx::AS3::XMLParser::Kind, 2>, ArrayDefaultPolicy>::ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
{
    typedef AllocatorDH_POD<Scaleform::GFx::AS3::XMLParser::Kind, 2> Allocator;
    UPInt oldSize = Size;
    if (newSize < oldSize) {
        Allocator::DestructArray(Data + newSize, oldSize - newSize);
        if (newSize < (Policy.GetCapacity() >> 1))
            Reserve(pheapAddr, newSize);
    } else if (newSize > Policy.GetCapacity()) {
        Reserve(pheapAddr, newSize + (newSize >> 2));
    }
    Size = newSize;
}
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_XMLParser

// @f4 0x14219cf20  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:4384
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_AS3_Instances_fl_XML_ResolveNamespaces() {
}

// @f4 0x14219d4b0  Scaleform/gfx/as3/obj/as3_obj_function.cpp:326
namespace ns_Scaleform_GFx_AS3_Instances_FunctionBase_RetrieveResult {

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value
{
public:
    struct Extra
    {
        int* pWeak;                         // +0x00
    };

    union VU
    {
        void* pObject;
        unsigned int uiValue;
        double dValue;
        char m_bytes[16];
    };

    Value& operator=(const Value& arOther)
    {
        Flags = arOther.Flags;
        Bonus = arOther.Bonus;
        value = arOther.value;
        return *this;
    }

    int Flags;                              // +0x00
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};

struct ResultStack
{
    unsigned char m_pad_0000[0x40];         // +0x00
    Value* pCurrent;                        // +0x40
};

struct FunctionOwner
{
    unsigned char m_pad_0000[0x80];         // +0x00
    ResultStack* m_pResultStack;            // +0x80
};

namespace Instances
{
class FunctionBase
{
public:
    void RetrieveResult(Value& result) const;

    unsigned char m_pad_0000[0x28];         // +0x00
    FunctionOwner* m_pOwner;                // +0x28
};
}
}
}
}

extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* apValue);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Scaleform::GFx::AS3::Value* apValue);

// src: PC_PDB_2019 0x14219d4b0
void Scaleform::GFx::AS3::Instances::FunctionBase::RetrieveResult(Scaleform::GFx::AS3::Value& result) const
{
    Scaleform::GFx::AS3::ResultStack* pStack = m_pOwner->m_pResultStack;
    if ((result.Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(result.Flags) >> 9) & 1;
        if (bWeak)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(&result);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(&result);
    }
    Value* pValue = pStack->pCurrent;
    result = *pValue;
    pStack->pCurrent--;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_FunctionBase_RetrieveResult

// @f4 0x14219db40  Scaleform/gfx/as3/obj/as3_obj_date.cpp:858
namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_SecFromTime {
extern double real_404e000000000000;
extern double real_408f400000000000;

double floor_2(double value);
double fmod_2(double value, double divisor);

double Scaleform_GFx_AS3_Instances_fl_Date_SecFromTime(double time)
{
    double result = fmod_2(floor_2(time / real_408f400000000000), real_404e000000000000);

    if (0.0 > result)
        result += real_404e000000000000;

    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_SecFromTime

// @f4 0x14219db80  Scaleform/kernel/sf_hash.h:1295
namespace ns_Scaleform_Hash_Set_uint64 {
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

void Scaleform_HashSetBase_Set_uint64(Object*, void*, void*);

void Scaleform_Hash_Set_uint64(Object* apArg1, void* key, void* apArg3)
{
    StackObj20 e;
    e.m0 = key;
    void* value = apArg1->m8;
    e.m8 = apArg3;
    Scaleform_HashSetBase_Set_uint64(apArg1, value, &e);
}
}   // namespace ns_Scaleform_Hash_Set_uint64

// @f4 0x14219dbb0  Scaleform/gfx/as3/abc/as3_abc_type.h:265
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_QName_Set {
struct Object;
struct Object2;
struct Object3;
struct QName;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object3
{
    QName* m0; // +0x0
};

struct QName
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*, Object*);

void* Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_QName_Set(Object3* apArg1, Object* other)
{
    if (other != (void*)apArg1)
    {
        if (other->m0 != 0)
        {
            other->m0->m20 = (other->m0->m20 + 1) & 0x8fbfffff;
        }
        if (apArg1->m0 != 0)
        {
            if ((((unsigned __int64)apArg1->m0) & 1) != 0)
            {
                apArg1->m0 = (QName*)((uint8_t*)apArg1->m0 - 1);
            }
            else
            {
                if ((apArg1->m0->m20 & 0x3fffff) != 0)
                {
                    void* value3 = apArg1->m0;
                    apArg1->m0->m20 = apArg1->m0->m20 - 1;
                    Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value3, other);
                }
            }
        }
        apArg1->m0 = (QName*)other->m0;
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_QName_Set

// @f4 0x14219dc20  Scaleform/gfx/as3/abc/as3_abc_type.h:265
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_VMAppDomain_Set {
struct Object;
struct Object2;
struct Object3;
struct VMAppDomain;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object3
{
    VMAppDomain* m0; // +0x0
};

struct VMAppDomain
{
    uint8_t pad0[0x20];
    int RefCount; // +0x20
};

void* Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*, Object*);

void* Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_VMAppDomain_Set(Object3* apArg1, Object* other)
{
    if (other != (void*)apArg1)
    {
        if (other->m0 != 0)
        {
            other->m0->m20 = (other->m0->m20 + 1) & 0x8fbfffff;
        }
        if (apArg1->m0 != 0)
        {
            if ((((unsigned __int64)apArg1->m0) & 1) != 0)
            {
                apArg1->m0 = (VMAppDomain*)((uint8_t*)apArg1->m0 - 1);
            }
            else
            {
                if ((apArg1->m0->RefCount & 0x3fffff) != 0)
                {
                    void* value3 = apArg1->m0;
                    apArg1->m0->RefCount = apArg1->m0->RefCount - 1;
                    Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value3, other);
                }
            }
        }
        apArg1->m0 = (VMAppDomain*)other->m0;
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_VMAppDomain_Set

// @f4 0x14219dc90  Scaleform/gfx/as3/abc/as3_abc_type.h:265
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_XML_Set {
struct Object;
struct Object2;
struct Object3;
struct XML;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object3
{
    XML* m0; // +0x0
};

struct XML
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*, Object*);

void* Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_XML_Set(Object3* apArg1, Object* other)
{
    if (other != (void*)apArg1)
    {
        if (other->m0 != 0)
        {
            other->m0->m20 = (other->m0->m20 + 1) & 0x8fbfffff;
        }
        if (apArg1->m0 != 0)
        {
            if ((((unsigned __int64)apArg1->m0) & 1) != 0)
            {
                apArg1->m0 = (XML*)((uint8_t*)apArg1->m0 - 1);
            }
            else
            {
                if ((apArg1->m0->m20 & 0x3fffff) != 0)
                {
                    void* value3 = apArg1->m0;
                    apArg1->m0->m20 = apArg1->m0->m20 - 1;
                    Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value3, other);
                }
            }
        }
        apArg1->m0 = (XML*)other->m0;
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_XML_Set

// @f4 0x14219dd00  Scaleform/gfx/as3/abc/as3_abc_type.h:265
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_XMLAttr_Set {
struct Object;
struct Object2;
struct Object3;
struct XMLAttr;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object3
{
    XMLAttr* m0; // +0x0
};

struct XMLAttr
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*, Object*);

void* Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_XMLAttr_Set(Object3* apArg1, Object* other)
{
    if ((void*)other != apArg1)
    {
        if (other->m0 != 0)
        {
            other->m0->m20 = (other->m0->m20 + 1) & 0x8fbfffff;
        }
        if (apArg1->m0 != 0)
        {
            if ((((unsigned __int64)apArg1->m0) & 1) != 0)
            {
                apArg1->m0 = (XMLAttr*)((uint8_t*)apArg1->m0 - 1);
            }
            else
            {
                if ((apArg1->m0->m20 & 0x3fffff) != 0)
                {
                    void* value3 = apArg1->m0;
                    apArg1->m0->m20 = apArg1->m0->m20 - 1;
                    Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value3, other);
                }
            }
        }
        apArg1->m0 = (XMLAttr*)other->m0;
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_XMLAttr_Set

// @f4 0x14219dd70  Scaleform/gfx/as3/obj/as3_obj_array.cpp:644
namespace ns_Scaleform_GFx_AS3_Impl_SparseArray_Set {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value {
public:
    void Assign(const Value& other);

    uint32_t Flags;
    uint64_t Bonus;
    uint64_t valueLow;
    uint64_t valueHigh;
};

namespace Impl {

struct SparseValueArray {
    Value* data;
    uint64_t size;
    uint64_t capacity;
    uint64_t allocatorState;
};

struct SparseValueTable {
    uint64_t entryCount;
};

struct SparseValueHash {
    SparseValueTable* table;
    void* heap;
};

struct SparseHashNodeRef {
    const uint64_t* key;
    const Value* value;
};

class SparseArray {
public:
    void Set(uint64_t ind, const Value& v);
    void Resize(uint64_t count);

private:
    void Optimize();

    uint64_t Length;
    uint64_t ValueHLowInd;
    uint64_t ValueHHighInd;
    Value DefaultValue;
    SparseValueArray ValueA;
    SparseValueHash ValueH;
};

void Scaleform_ArrayDataDH_PushBack_AS3_Value(SparseValueArray* self, const Value& v);
void Scaleform_HashSetBase_Set_uint64(SparseValueHash* self, void* heap, const SparseHashNodeRef* ref);

// src: PC_PDB_2019 0x14219dd70
void SparseArray::Set(uint64_t ind, const Value& v)
{
    if (ind >= Length)
        Resize(ind + 1);

    if (ind < ValueA.size) {
        ValueA.data[ind].Assign(v);
    } else if (ind == ValueA.size) {
        Scaleform_ArrayDataDH_PushBack_AS3_Value(&ValueA, v);
        Optimize();
    } else {
        SparseHashNodeRef ref = { &ind, &v };
        Scaleform_HashSetBase_Set_uint64(&ValueH, ValueH.heap, &ref);
        if (ind < ValueHLowInd || (ValueH.table && ValueH.table->entryCount == 1))
            ValueHLowInd = ind;
        if (ind > ValueHHighInd)
            ValueHHighInd = ind;
    }
}

} // namespace Impl
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Impl_SparseArray_Set

// @f4 0x14219dea0  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:4406
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_AS3_Instances_fl_XML_SetChildren() {
}

// @f4 0x14219e1d0  Scaleform/gfx/as3/obj/as3_obj_xml.h:724
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLAttr_SetData {
struct ASStringNode {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int32_t refCount;
};

struct ASString {
    ASStringNode* ptr;
};

struct XMLAttr {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    ASStringNode* target;
    void SetData(ASString* source);
};

void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* target);

void XMLAttr::SetData(ASString* v)
{
    ASStringNode* incoming = v->ptr;
    ++incoming->refCount;

    ASStringNode* previous = target;
    if (--previous->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(previous);

    target = incoming;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLAttr_SetData

// @f4 0x14219e250  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:4611
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_AS3_Instances_fl_XML_SetNamespace2() {
}

// @f4 0x14219e260  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:2984
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLAttr_SetNamespace2 {
struct XMLAttr;

struct XMLAttr
{
    uint8_t pad0[0x50];
    unsigned char m50; // +0x50
};

void Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Namespace_SetPtr_AS3_All_2(void*);

void Scaleform_GFx_AS3_Instances_fl_XMLAttr_SetNamespace2(XMLAttr* apArg1)
{
    Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Namespace_SetPtr_AS3_All_2(&apArg1->m50);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLAttr_SetNamespace2

// @f4 0x14219e270  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:2249
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_SetNamespace2 {
struct XMLElement;

struct XMLElement
{
    uint8_t pad0[0x50];
    unsigned char m50; // +0x50
};

void Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Namespace_SetPtr_AS3_All_2(void*);

void Scaleform_GFx_AS3_Instances_fl_XMLElement_SetNamespace2(XMLElement* apArg1)
{
    Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Namespace_SetPtr_AS3_All_2(&apArg1->m50);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_SetNamespace2

// @f4 0x14219e280  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:4606
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_AS3_Instances_fl_XML_SetNamespace() {
}

// @f4 0x14219e290  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:2975
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLAttr_SetNamespace {
struct XMLAttr;

struct XMLAttr
{
    uint8_t pad0[0x50];
    unsigned char m50; // +0x50
};

void Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Namespace_SetPtr_AS3_All_2(void*);

void Scaleform_GFx_AS3_Instances_fl_XMLAttr_SetNamespace(XMLAttr* apArg1)
{
    Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Namespace_SetPtr_AS3_All_2(&apArg1->m50);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLAttr_SetNamespace

// @f4 0x14219e2a0  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:2232
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_SetNamespace {
namespace Scaleform
{
    typedef size_t UPInt;

    template <class T, int SID, class Policy>
    class ArrayLH
    {
    public:
        UPInt GetSize() const { return Size; }
        T& operator[](UPInt aIndex) { return Data[aIndex]; }

        T* Data;
        UPInt Size;
        UPInt Capacity;
    };

    class ArrayDefaultPolicy
    {
    };

    namespace GFx
    {
        namespace AS3
        {
            template <class T>
            class SPtr
            {
            public:
                SPtr& SetPtr(T* apObject);

                SPtr& operator=(T* apObject) { return SetPtr(apObject); }
                T* operator->() const { return pObject; }

                T* pObject;
            };

            namespace Instances
            {
                namespace fl
                {
                    class Namespace;

                    class XML
                    {
                    public:
                        virtual ~XML();
                        virtual void v01();
                        virtual void v02();
                        virtual void v03();
                        virtual void v04();
                        virtual void v05();
                        virtual void v06();
                        virtual void v07();
                        virtual void v08();
                        virtual void v09();
                        virtual void v0A();
                        virtual void v0B();
                        virtual void v0C();
                        virtual void v0D();
                        virtual void v0E();
                        virtual void v0F();
                        virtual void v10();
                        virtual void v11();
                        virtual void v12();
                        virtual void v13();
                        virtual void v14();
                        virtual void v15();
                        virtual void v16();
                        virtual void v17();
                        virtual void v18();
                        virtual void v19();
                        virtual void v1A();
                        virtual void v1B();
                        virtual void v1C();
                        virtual void v1D();
                        virtual void v1E();
                        virtual void v1F();
                        virtual void SetNamespace(Namespace& ns);

                        uint64_t unk08;
                        uint64_t unk10;
                        uint64_t unk18;
                        uint64_t unk20;
                        uint64_t unk28;
                        uint64_t unk30;
                        uint64_t unk38;
                        uint64_t unk40;
                        uint64_t unk48;
                    };

                    class XMLAttr : public XML
                    {
                    };

                    class XMLElement : public XML
                    {
                    public:
                        virtual void SetNamespace(Namespace& ns);

                        SPtr<Namespace> Ns;
                        ArrayLH<SPtr<Namespace>, 2, ArrayDefaultPolicy> Namespaces;
                        ArrayLH<SPtr<XMLAttr>, 2, ArrayDefaultPolicy> Attrs;
                        ArrayLH<SPtr<XML>, 2, ArrayDefaultPolicy> Children;
                    };
                }
            }
        }
    }
}

// src: PC_PDB_2019 0x14219e2a0
void Scaleform::GFx::AS3::Instances::fl::XMLElement::SetNamespace(Namespace& ns)
{
    Ns = &ns;
    const UPInt size = Attrs.GetSize();
    for (UPInt i = 0; i < size; ++i)
        Attrs[i]->SetNamespace(ns);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_SetNamespace

// @f4 0x14219e4c0  Scaleform/gfx/GFx_ASString.h:862
namespace ns_Scaleform_GFx_ASString_SetNull {
struct RefTarget;

struct ASStringManager;

struct ASStringNode
{
    uint64_t unk00;
    ASStringManager* owner;
    uint64_t unk10;
    int32_t refCount;
};

struct ASStringManager
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    ASStringNode embedded;
};

struct ASString
{
    ASStringNode* object;
    void SetNull();
};
void Scaleform_GFx_ASStringNode_ReleaseNode(RefTarget*);

void ASString::SetNull()
{
    ASStringNode* newObject = &object->owner->embedded;
    ++newObject->refCount;
    ASStringNode* oldObject = object;
    if (--oldObject->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode((RefTarget*)oldObject);
    object = newObject;
}
}   // namespace ns_Scaleform_GFx_ASString_SetNull

// @f4 0x14219e550  Scaleform/gfx/as3/obj/as3_obj_array.cpp:1959
namespace ns_Scaleform_GFx_AS3_Instances_fl_Array_SetProperty {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class CheckResult {
public:
    bool Result;
    CheckResult() : Result(false) {}
    explicit CheckResult(bool r) : Result(r) {}
    CheckResult(const CheckResult& other) : Result(other.Result) {}
};

class Value {
public:
    char opaque[32];
};

class Multiname {
public:
    char opaque[48];
};

CheckResult GetArrayInd(const Multiname& prop_name, unsigned long& ind);

class Object {
public:
    virtual CheckResult SetProperty(const Multiname& prop_name, const Value& value);
};

namespace Impl {
class SparseArray {
public:
    void Set(unsigned __int64 idx, const Value& value);
};
}

namespace Instances {
namespace fl {
class Array : public Scaleform::GFx::AS3::Object {
public:
    char pad[56];
    Impl::SparseArray SA;
    virtual CheckResult SetProperty(const Multiname& prop_name, const Value& value);
};
}
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x14219e550
Scaleform::GFx::AS3::CheckResult Scaleform::GFx::AS3::Instances::fl::Array::SetProperty(
    const Multiname& prop_name, const Value& value)
{
    unsigned long ind;
    if (GetArrayInd(prop_name, ind).Result) {
        SA.Set(ind, value);
        return CheckResult(true);
    }
    return Object::SetProperty(prop_name, value);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Array_SetProperty

// @f4 0x14219ffc0  Scaleform/gfx/as3/as3_object.h:1224
namespace ns_Scaleform_GFx_AS3_Class_SetPrototype {
typedef unsigned __int64 UPInt;

namespace Scaleform {

// src: PC_PDB_2019
template <typename C>
class Pickable
{
public:
    C* GetPtr() const { return pV; }

private:
    C* pV;
};

namespace GFx {
namespace AS3 {

// src: PC_PDB_2019
template <int Stat>
class RefCountBaseGC
{
public:
    enum { Mask_RefCount = 0x3fffff };

    // src: PC_PDB_2019 0x1420c5aa0
    void Release() const
    {
        if ((RefCount & Mask_RefCount) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

private:
    // src: PC_PDB_2019 0x1420c6790
    void ReleaseInternal() const;

    char Pad00[0x20];
    mutable unsigned RefCount;
};

class Object : public RefCountBaseGC<328>
{
    char Pad24[0x1c];
};

// src: PC_PDB_2019 0x1420716a0
template <typename T>
class SPtr
{
public:
    // src: PC_PDB_2019 0x1420716a0
    SPtr& operator=(Pickable<T> other)
    {
        if (other.GetPtr() != pObject)
        {
            Release();
            pObject = other.GetPtr();
        }
        return *this;
    }

private:
    void Release()
    {
        if (pObject)
        {
            if ((UPInt)pObject & 1)
                pObject = (T*)((UPInt)pObject - 1);
            else
                pObject->Release();
        }
    }

    T* pObject;
};

class Class : public Object
{
protected:
    void SetPrototype(Pickable<Object> p);

    SPtr<Class> ParentClass;
    SPtr<Object> pPrototype;
};

// src: PC_PDB_2019 0x14219ffc0
void Class::SetPrototype(Pickable<Object> p)
{
    pPrototype = p;
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Class_SetPrototype

// @f4 0x1421a0020  Scaleform/gfx/as3/abc/as3_abc_type.h:250
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Domain_SetPtr {
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*);

uint64_t* Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Domain_SetPtr(uint64_t* self, uint64_t p)
{
    uint64_t value1;
    if (p != *self) {
        if (p != 0) {
            *(uint32_t*)(p + 0x20) = *(int*)(p + 0x20) + 1U & 0x8fbfffff;
        }
        value1 = *self;
        if (value1 != 0) {
            if ((value1 & 1) != 0) {
                *self = value1 - 1;
            } else if ((*(uint32_t*)(value1 + 0x20) & 0x3fffff) != 0) {
                *(uint32_t*)(value1 + 0x20) = *(uint32_t*)(value1 + 0x20) - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal((void*)value1);
            }
        }
        *self = p;
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Domain_SetPtr

// @f4 0x1421a00a0  Scaleform/gfx/as3/abc/as3_abc_type.h:250
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*);

uint64_t* Scaleform_GFx_AS3_SPtr_SetPtr_GlobalObjectScript(uint64_t* self, uint64_t p)
{
    uint64_t value1;
    if (p != *self) {
        if (p != 0) {
            *(uint32_t*)(p + 0x20) = *(int*)(p + 0x20) + 1U & 0x8fbfffff;
        }
        value1 = *self;
        if (value1 != 0) {
            if ((value1 & 1) != 0) {
                *self = value1 - 1;
            } else if ((*(uint32_t*)(value1 + 0x20) & 0x3fffff) != 0) {
                *(uint32_t*)(value1 + 0x20) = *(uint32_t*)(value1 + 0x20) - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal((void*)value1);
            }
        }
        *self = p;
    }
    return self;
}

// @f4 0x1421a0120  Scaleform/gfx/as3/abc/as3_abc_type.h:250
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_QName_SetPtr {
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*);

uint64_t* Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_QName_SetPtr(uint64_t* self, uint64_t p)
{
    uint64_t value1;
    if (p != *self) {
        if (p != 0) {
            *(uint32_t*)(p + 0x20) = *(int*)(p + 0x20) + 1U & 0x8fbfffff;
        }
        value1 = *self;
        if (value1 != 0) {
            if ((value1 & 1) != 0) {
                *self = value1 - 1;
            } else if ((*(uint32_t*)(value1 + 0x20) & 0x3fffff) != 0) {
                *(uint32_t*)(value1 + 0x20) = *(uint32_t*)(value1 + 0x20) - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal((void*)value1);
            }
        }
        *self = p;
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_QName_SetPtr

// @f4 0x1421a01a0  Scaleform/gfx/as3/abc/as3_abc_type.h:250
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*);

uint64_t* Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_RegExp_SetPtr(uint64_t* self, uint64_t p)
{
    uint64_t value1;
    if (p != *self) {
        if (p != 0) {
            *(uint32_t*)(p + 0x20) = *(int*)(p + 0x20) + 1U & 0x8fbfffff;
        }
        value1 = *self;
        if (value1 != 0) {
            if ((value1 & 1) != 0) {
                *self = value1 - 1;
            } else if ((*(uint32_t*)(value1 + 0x20) & 0x3fffff) != 0) {
                *(uint32_t*)(value1 + 0x20) = *(uint32_t*)(value1 + 0x20) - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal((void*)value1);
            }
        }
        *self = p;
    }
    return self;
}

// @f4 0x1421a0220  Scaleform/gfx/as3/abc/as3_abc_type.h:250
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_VMAppDomain_SetPtr {
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*);

uint64_t* Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_VMAppDomain_SetPtr(uint64_t* self, uint64_t p)
{
    uint64_t value1;
    if (p != *self) {
        if (p != 0) {
            *(uint32_t*)(p + 0x20) = *(int*)(p + 0x20) + 1U & 0x8fbfffff;
        }
        value1 = *self;
        if (value1 != 0) {
            if ((value1 & 1) != 0) {
                *self = value1 - 1;
            } else if ((*(uint32_t*)(value1 + 0x20) & 0x3fffff) != 0) {
                *(uint32_t*)(value1 + 0x20) = *(uint32_t*)(value1 + 0x20) - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal((void*)value1);
            }
        }
        *self = p;
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_VMAppDomain_SetPtr

// @f4 0x1421a02a0  Scaleform/gfx/as3/abc/as3_abc_type.h:250
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*);

uint64_t* Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_XML_SetPtr(uint64_t* self, uint64_t p)
{
    uint64_t value1;
    if (p != *self) {
        if (p != 0) {
            *(uint32_t*)(p + 0x20) = *(int*)(p + 0x20) + 1U & 0x8fbfffff;
        }
        value1 = *self;
        if (value1 != 0) {
            if ((value1 & 1) != 0) {
                *self = value1 - 1;
            } else if ((*(uint32_t*)(value1 + 0x20) & 0x3fffff) != 0) {
                *(uint32_t*)(value1 + 0x20) = *(uint32_t*)(value1 + 0x20) - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal((void*)value1);
            }
        }
        *self = p;
    }
    return self;
}

// @f4 0x1421a0320  Scaleform/gfx/as3/abc/as3_abc_type.h:250
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_XMLList_SetPtr {
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*);

uint64_t* Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_XMLList_SetPtr(uint64_t* self, uint64_t p)
{
    uint64_t value1;
    if (p != *self) {
        if (p != 0) {
            *(uint32_t*)(p + 0x20) = *(int*)(p + 0x20) + 1U & 0x8fbfffff;
        }
        value1 = *self;
        if (value1 != 0) {
            if ((value1 & 1) != 0) {
                *self = value1 - 1;
            } else if ((*(uint32_t*)(value1 + 0x20) & 0x3fffff) != 0) {
                *(uint32_t*)(value1 + 0x20) = *(uint32_t*)(value1 + 0x20) - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal((void*)value1);
            }
        }
        *self = p;
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_XMLList_SetPtr

// @f4 0x1421a03d0  Scaleform/gfx/as3/obj/as3_obj_xmllist.cpp:1038
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_SetTargetProperty {
struct LocalRefCounted;


struct Holder
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    ASStringNode* ref;
};
void Scaleform_GFx_ASStringNode_ReleaseNode(LocalRefCounted*);

void Scaleform_GFx_AS3_Instances_fl_XMLList_SetTargetProperty(Holder* holder, ASStringNode* v)
{
    ASStringNode* old = holder->ref;
    if (old != 0 && --old->RefCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode((LocalRefCounted*)old);

    holder->ref = v;
    if (v != 0)
        ++v->RefCount;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_SetTargetProperty

// @f4 0x1421a0430  Scaleform/gfx/as3/obj/as3_obj_namespace.h:119
namespace ns_Scaleform_GFx_AS3_Instances_fl_Namespace_SetUri_ASString {
namespace Scaleform { namespace GFx
{
    class ASStringManager;

    class ASStringNode
    {
    public:
        void AddRef() { RefCount++; }
        void Release()
        {
            if (--RefCount == 0)
                ReleaseNode();
        }

        void ReleaseNode();

        const char*      pData;
        ASStringManager* pManager;
        ASStringNode*    pNextAlloc;
        uint32_t         RefCount;
        uint32_t         HashFlags;
        uint32_t         Size;
    };

    class ASConstString
    {
    protected:
        void AssignNode(ASStringNode* pnode) const
        {
            pnode->AddRef();
            pNode->Release();
            pNode = pnode;
        }

        mutable ASStringNode* pNode;
    };

    class ASString : public ASConstString
    {
    public:
        void operator=(const ASString& src) { AssignNode(src.pNode); }
    };
} }

namespace Scaleform { namespace GFx { namespace AS3
{
    class Value;
} } }

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl {
    using namespace Scaleform::GFx;
    using namespace Scaleform::GFx::AS3;

    class GASRefCountBase
    {
    public:
        virtual ~GASRefCountBase();

        uint64_t unk08;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
        uint64_t unk28;
        uint64_t unk30;
    };

    class Namespace : public GASRefCountBase
    {
    public:
        void SetUri(ASString const& value);

        ASString Uri;
    };

    // src: PC_PDB_2019 0x1421a0430
    void Namespace::SetUri(ASString const& value)
    {
        Uri = value;
    }
} } } } }
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Namespace_SetUri_ASString

// @f4 0x1421a0550  Scaleform/gfx/as3/obj/as3_obj_classclass.cpp:36
namespace ns_Scaleform_GFx_AS3_Classes_ClassClass_SetupPrototype {
struct ClassClass;
struct Traits;
struct Object3;
struct Object;
struct Object5;

struct ClassClass
{
    Object5* m0; // +0x0
    uint8_t pad8[0x20];
    Traits* pTraits; // +0x28
    uint8_t pad30[0x18];
    Object* pPrototype; // +0x48
    void SetupPrototype();
};

struct Traits
{
    uint8_t pad0[0x80];
    void* m80; // +0x80
};

struct Object3
{
    void* m0; // +0x0
};

struct Object
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object5
{
    uint8_t pad0[0xb8];
    void* mb8; // +0xb8
};

void* Scaleform_GFx_AS3_Class_GetPrototype(ClassClass*);
Object3* Scaleform_GFx_AS3_VM_MakeObject(void*, void*);
void* Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*);

void ClassClass::SetupPrototype()
{
    Object3* result;
    {
        __int64 tmp;
        auto t1 = pTraits->m80;
        result = (Object3*)(Scaleform_GFx_AS3_VM_MakeObject(t1, &tmp));
    }
    void* value10 = result->m0;
    if (result->m0 != pPrototype)
    {
        void* value9 = result->m0;
        if (pPrototype != 0)
        {
            void* value8;
            if ((((unsigned __int64)pPrototype) & 1) != 0)
            {
                void* value3 = result->m0;
                pPrototype = (Object*)((uint8_t*)pPrototype - 1);
                value8 = value3;
            }
            else
            {
                void* value7 = result->m0;
                if ((pPrototype->m20 & 0x3fffff) != 0)
                {
                    void* value4 = pPrototype;
                    void* value5 = result->m0;
                    pPrototype->m20 = pPrototype->m20 - 1;
                    value7 = value5;
                    Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value4);
                }
                value8 = value7;
            }
            value9 = value8;
        }
        pPrototype = (Object*)value9;
        value10 = value9;
    }
    Object5* value11 = m0;
    void* result3 = Scaleform_GFx_AS3_Class_GetPrototype(this);
    ((void (*)(ClassClass*, void*))value11->mb8)(this, result3);
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_ClassClass_SetupPrototype

// @f4 0x1421a05d0  Scaleform/gfx/as3/obj/as3_obj_object.cpp:473
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_AS3_Classes_fl_Object_SetupSlotValues() {
}

// @f4 0x1421a05e0  Scaleform/gfx/as3/obj/as3_obj_userdefined.cpp:228
extern void Scaleform_GFx_AS3_Traits_SetupSlotValues_VMAbcFile(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t Scaleform_GFx_AS3_ClassTraits_UserDefined_SetupSlotValues(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  Scaleform_GFx_AS3_Traits_SetupSlotValues_VMAbcFile((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(*(uint64_t *)(argument1 + 0xd0)), (uint64_t)(*(int64_t *)(argument1 + 0xd8) + 0x48), (uint64_t)(argument3));
  return argument2;
}

// @f4 0x1421a0610  Scaleform/gfx/as3/obj/as3_obj_userdefined.cpp:418
namespace ns_Scaleform_GFx_AS3_InstanceTraits_UserDefined_SetupSlotValues {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/AS3_Obj_All.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1421a0610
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
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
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
struct ListNode
{
};
}
namespace Scaleform {
struct AllocInfo
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
ArrayDataBase<T, Allocator, SizePolicy>
{
    const MemoryHeap* pHeap;
};
template<class ArrayData> class ArrayBase
{
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, SID>, SizePolicy> >
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
template<typename T>
class ConstructorPagedMovCC : public ConstructorMov<T>
{
};
template<typename T, int SID> struct AllocatorPagedCC : AllocatorBaseLH<SID>, ConstructorPagedMovCC<T> {};
template<class T, int PageSh, int PtrPoolInc, class Allocator>
class ArrayPagedBase : public Allocator
{
};
template<typename T, int PageSh=6, int PtrPoolInc=64, int SID=Stat_Default_Mem>
class ArrayPagedCC :
    public ArrayPagedBase<T, PageSh, PtrPoolInc, AllocatorPagedCC<T, SID> >
{
};
}
namespace Scaleform {
template<class C>
class FixedSizeHash
{
};
template<class C, class HashF>
class HashsetEntry
{
};
template<class C, class HashF>
class HashsetCachedEntry
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         int SID = Stat_Default_Mem,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetLH : public HashSet<C, HashF, AltHashF, AllocatorLH<C, SID>, Entry>
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         int SID = Stat_Default_Mem,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetDH : public HashSetBase<C, HashF, AltHashF, AllocatorDH<C, SID>, Entry>
{
};
template<class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF
    {
    };
    struct NodeAltHashF
    {
    };
};
template<class C, class HashF>
class HashsetNodeEntry
{
};
template<class C, class HashF>
class HashsetCachedNodeEntry
{
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         class Allocator = AllocatorGH<C>,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF>,
         class Container =  HashSet<HashNode, typename HashNode::NodeHashF,
             typename HashNode::NodeAltHashF, Allocator,
             Entry> >
class Hash
{
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         int SID = Stat_Default_Mem,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class HashLH
    : public Hash<C, U, HashF, AllocatorLH<C, SID>, HashNode, Entry>
{
};
template<class C, class U, class HashF = FixedSizeHash<C>, int StatId = Stat_Default_Mem>
class HashUncachedLH
    : public HashLH<C, U, HashF, StatId, HashNode<C,U,HashF>,
                   HashsetNodeEntry<HashNode<C,U,HashF>, typename HashNode<C,U,HashF>::NodeHashF> >
{
};
}
namespace Scaleform {
class RefCountImplCore
{
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountVImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
class RefCountWeakSupportImpl : public RefCountNTSImpl
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
enum PickType { PickValue };
template <typename T>
class Pickable
{
};
template<class C>
class Ptr
{
};
}
namespace Scaleform { namespace GFx {
enum StatMovieView
{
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
struct ASStringNode
{
};
struct ASStringNodeHolder
{
};
class ASConstString : protected ASStringNodeHolder
{
};
class ASString : public ASConstString
{
};
template<class Builtin_Type, unsigned Builtin_Count>
class ASStringBuiltinManagerT
{
};
}}
namespace Scaleform { namespace GFx { namespace AS3 {
enum BuiltinType
{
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
    : public ASStringBuiltinManagerT<BuiltinType, AS3BuiltinConst_Count_>
{
};
}}}
namespace Scaleform
{
enum { Mem_Stat = GFx::StatMV_VM };
}
namespace Scaleform { namespace GFx { namespace AS3
{
class Object;
class Class;
class VM;
class VMAppDomain;
template <typename T>
class SPtr
{
public:
    typedef T       ObjType;
public:
    ObjType* operator->() const
    {
        return pObject;
    }
    operator ObjType*() const
    {
        return pObject;
    }
private:
    mutable ObjType* pObject;
};
namespace ClassTraits
{
    class Traits;
}
struct TypeInfo
{
};
struct ThunkInfo;
struct ClassInfo
{
};
namespace Abc
{
    enum NamespaceKind
    {
        NS_Undefined = -1,
        NS_Public,
        NS_Protected,
        NS_StaticProtected,
        NS_Private,
        NS_Explicit,
        NS_PackageInternal
    };
    typedef SInt32 SInd;
    class MiInd
    {
    };
    class MbiInd
    {
    };
}
}}}
namespace Scaleform { namespace Render {
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
{
};
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
};
}}
namespace Scaleform { namespace Render {
    template <typename T>
    class Matrix3x4Data
    {
    };
    template <typename T>
    class Matrix3x4 : public Matrix3x4Data<T>
    {
    };
}}
namespace Scaleform { namespace GFx { namespace AS3
{
class Traits;
class WeakProxy;
namespace Instances
{
    class Function;
    class ThunkFunction;
}
namespace Instances {
    namespace fl
    {
        class GlobalObject;
        class Namespace;
    }
}
namespace InstanceTraits
{
    class Traits;
}
class CheckResult
{
public:
    CheckResult(bool r)
        : Result(r)
    {
    }
public:
    operator bool() const
    {
        return Result;
    }
private:
    bool Result;
};
class Value
{
};
template <int Stat> class RefCountCollector;
typedef ArrayDH<Value>  ValueArrayDH;
typedef ValueArrayDH    ScopeStackType;
typedef ArrayLH<Instances::fl::GlobalObject*> TGlobalObjects;
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class AbsoluteIndex
{
};
class GlobalSlotIndex
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat = Stat_Default_Mem>
class RefCountBaseGC : public NewOverrideBase<Stat>
{
public:
    typedef class RefCountCollector<Stat> Collector;
    typedef void (*GcOp)(Collector* prcc, const RefCountBaseGC<Stat>** pchild );
private:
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
        mutable Collector*            _pRCC;
        mutable UPInt                 pRCCRaw;
    };
    union
    {
        mutable const RefCountBaseGC* pNext;
        mutable const RefCountBaseGC* pNextRoot;
    };
    union
    {
        mutable const RefCountBaseGC* pPrev;
        mutable const RefCountBaseGC* pPrevRoot;
    };
    mutable UInt32                    RefCount;
private:
    virtual void ForEachChild_GC(Collector* prcc, GcOp op) const = 0;
protected:
    virtual ~RefCountBaseGC();
    virtual void Finalize_GC() ;
};
template <int Stat = Stat_Default_Mem>
class RefCountCollector : public RefCountBase<RefCountCollector<Stat>, Stat>
{
};
class ASRefCountCollector : public RefCountCollector<Mem_Stat>
{
};
typedef RefCountBaseGC<Mem_Stat> GASRefCountBaseType;
class GASRefCountBase : public GASRefCountBaseType
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
    class VMAbcFile;
}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc
{
class MethodBodyTable;
class MethodInfo : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
};
class MethodTable : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
};
class File;
class TraitInfo : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
};
class HasTraits : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
};
class HasCode : public HasTraits
{
};
class Instance : public HasCode
{
};
class StaticInfo : public HasCode
{
};
class ClassInfo : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
public:
    const Instance& GetInstanceInfo() const
    {
        return inst_info;
    }
private:
    Instance    inst_info;
};
class ScriptInfo : public HasCode
{
};
}}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class VTable;
class SlotInfo
{
public:
    enum
    {
        aReadOnlyOffset     = 0,
        aDontEnumOffset     = 1,
        aDontDeleteOffset   = 2,
        aInternalOffset     = 3,
        aCppBindingOffset   = 4,
        aBindingTypeOffset  = 5,
        aValueIndOffset     = 9
    };
    enum Attribute
    {
        aNone       = 0,
        aReadOnly   = 1 << aReadOnlyOffset,
        aDontEnum   = 1 << aDontEnumOffset,
        aDontDelete = 1 << aDontDeleteOffset,
        aInternal   = 1 << aInternalOffset,
        aCppBinding = 1 << aCppBindingOffset
    };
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
};
}}}
namespace Scaleform {
template<class T> class AutoPtr
{
private:
    T*   pObject;
    bool Owner;
};
}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    class XMLList;
}}
class Multiname
{
};
class PropRef
{
};
enum BuiltinTraitsType
{
    Traits_Unknown,
    Traits_Boolean,
    Traits_SInt,
    Traits_UInt,
    Traits_Number,
    Traits_String,
    Traits_Namespace,
    Traits_Array,
    Traits_Date,
    Traits_Function,
    Traits_Dictionary,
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
    Traits_DisplayObject_End, Traits_ByteArray, Traits_Vector_int, Traits_Vector_uint, Traits_Vector_double, Traits_Vector_String
};
namespace Instances
{
    namespace fl
    {
        class GlobalObjectCPP;
    }
}
namespace InstanceTraits
{
    class UserDefined;
}
class Object : public GASRefCountBase
{
public:
    struct DynAttrsKey
    {
        struct HashFunctor
        {
        };
    };
    typedef HashLH<DynAttrsKey, Value, DynAttrsKey::HashFunctor> DynAttrsType;
public:
    virtual CheckResult SetProperty(const Multiname& prop_name, const Value& value);
    virtual CheckResult GetProperty(const Multiname& prop_name, Value& value);
    virtual void GetDynamicProperty(AbsoluteIndex ind, Value& value);
    virtual bool HasProperty(const Multiname& prop_name, bool check_prototype);
    virtual void GetDescendants(Instances::fl::XMLList& list, const Multiname& prop_name);
    virtual CheckResult DeleteProperty(const Multiname& prop_name);
    virtual void Call(const Value& _this, Value& result, unsigned argc, const Value* const argv);
    virtual CheckResult ExecutePropertyUnsafe(const Multiname& prop_name, Value& result, unsigned argc, const Value* argv);
    virtual void AS3Constructor(unsigned argc, const Value* argv);
    virtual void Construct(Value& result, unsigned argc, const Value* argv, bool extCall = false) = 0;
    virtual void InitInstance(bool  = false) ;
public:
    virtual void AddDynamicSlotValuePair(const Value& prop_name, const Value& v,
        SlotInfo::Attribute a = SlotInfo::aNone);
public:
    virtual void GetNextPropertyName(Value& name, GlobalSlotIndex ind) const;
    virtual GlobalSlotIndex GetNextDynPropIndex(GlobalSlotIndex ind) const;
    virtual void GetNextPropertyValue(Value& value, GlobalSlotIndex ind);
public:
    const Traits& GetTraits() const
    {
        return *pTraits;
    }
    VM& GetVM() const;
public:
    virtual PropRef FindDynamicSlot(const Multiname& mn);
public:
    virtual const SlotInfo* InitializeOnDemand(
        const SlotInfo* si,
        const ASString& name,
        const Instances::fl::Namespace& ns,
        UPInt& index);
protected:
    struct UserDataHolder : public NewOverrideBase<StatMV_VM_Instance_Mem>
    {
    };
private:
    SPtr<Traits>    pTraits;
    DynAttrsType    DynAttrs;
    UserDataHolder* pUserDataHolder;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class ASStringNodePtrHashFunc
{
};
class Slots
{
public:
    typedef HashUncachedLH<Ptr<ASStringNode>, UInt32, ASStringNodePtrHashFunc, StatMV_VM_SlotInfoHash_Mem> SetType;
private:
    struct Pair
    {
    };
    typedef ArrayLH<Pair, StatMV_VM_SlotInfo_Mem> VArrayType;
    UPInt           FirstOwnSlotNum;
    const Slots*    Parent;
    VArrayType      VArray;
    SetType         Set;
};
namespace Instances
{
    namespace fl
    {
        class GlobalObjectScript;
    }
}
class Traits : public GASRefCountBase, public Slots
{
public:
    virtual bool IsGlobal() const;
public:
    const Traits* GetParent() const
    {
        return pParent;
    }
    enum QNameFormat { qnfWithColons, qnfWithDot };
    virtual ASString GetName() const = 0;
    virtual ASString GetQualifiedName(QNameFormat f = qnfWithColons) const = 0;
public:
    virtual unsigned GetFixedMemSize() const;
public:
    VM& GetVM() const
    {
        return *pVM;
    }
    virtual VMAbcFile* GetFilePtr() const;
public:
    virtual CheckResult SetupSlotValues(Object& ) const;
protected:
    CheckResult SetupSlotValues(VMAbcFile& file, const Abc::HasTraits& t, Object& for_obj) const;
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
    unsigned            MemSize;
    mutable SPInt       Flags;
    BuiltinTraitsType   TraitsType;
    VM*                 pVM;
    SPtr<Class>         pConstructor;
    SPtr<const Traits>  pParent;
    mutable AutoPtr<VTable> pVTable;
    ScopeStackType      InitScope;
};
namespace ClassTraits
{
    class Traits : public AS3::Traits
    {
    };
}
inline
VM& Object::GetVM() const
{
    return GetTraits().GetVM();
}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace InstanceTraits
{
    class Traits : public AS3::Traits
    {
    private:
        SPtr<Instances::fl::Namespace> Ns;
    };
    class CTraits : public Traits
    {
    private:
        const ClassInfo& CI;
        ArrayLH<Multiname> ImplementsInterfaces;
    };
    class RTraits : public Traits
    {
    private:
        ASString Name;
    };
}
class Instance : public AS3::Object
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    class Object : public Instance
    {
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class FlashUI
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class VSBase
{
public:
    typedef Value ValueType;
protected:
    ValueType*  pCurrent;
    ValueType*  pStack;
};
class ValueStack : public VSBase
{
public:
    struct Page
    {
    };
private:
    Page*   pCurrentPage;
    Page*   pReserved;
};
class VRFBase
{
public:
    typedef Value ValueType;
protected:
    UInt16      ReservedNum;
    ValueType*  pRF;
};
class ValueRegisterFile : public VRFBase
{
public:
    struct Page
    {
    };
private:
    UInt16      MaxReservedPageSize;
    Page*       pCurrentPage;
    Page*       pReserved;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class VMFile : public GASRefCountBase
{
};
typedef ValueRegisterFile RegistersType;
class CallFrame : public NewOverrideBase<StatMV_VM_CallFrame_Mem>
{
};
class XMLSupport : public GASRefCountBase
{
};
class VM : public NewOverrideBase<StatMV_VM_VM_Mem>
{
    friend class Instances::fl::GlobalObjectScript;
public:
    virtual ~VM();
public:
    enum ErrorID
    {
        eOutOfMemoryError                               = 1000,
        eNotImplementedError                            = 1001,
        eInvalidPrecisionError                          = 1002,
        eInvalidRadixError                              = 1003,
        eInvokeOnIncompatibleObjectError                = 1004,
        eArrayIndexNotIntegerError                      = 1005,
        eCallOfNonFunctionError                         = 1006,
        eConstructOfNonFunctionError                    = 1007,
        eAmbiguousBindingError                          = 1008,
        eConvertNullToObjectError                       = 1009,
        eConvertUndefinedToObjectError                  = 1010,
        eIllegalOpcodeError                             = 1011,
        eLastInstExceedsCodeSizeError                   = 1012,
        eFindVarWithNoScopeError                        = 1013,
        eClassNotFoundError                             = 1014,
        eIllegalSetDxns                                 = 1015,
        eDescendentsError                               = 1016,
        eScopeStackOverflowError                        = 1017,
        eScopeStackUnderflowError                       = 1018,
        eGetScopeObjectBoundsError                      = 1019,
        eCannotFallOffMethodError                       = 1020,
        eInvalidBranchTargetError                       = 1021,
        eIllegalVoidError                               = 1022,
        eStackOverflowError                             = 1023,
        eStackUnderflowError                            = 1024,
        eInvalidRegisterError                           = 1025,
        eSlotExceedsCountError                          = 1026,
        eMethodInfoExceedsCountError                    = 1027,
        eDispIdExceedsCountError                        = 1028,
        eDispIdUndefinedError                           = 1029,
        eStackDepthUnbalancedError                      = 1030,
        eScopeDepthUnbalancedError                      = 1031,
        eCpoolIndexRangeError                           = 1032,
        eCpoolEntryWrongTypeError                       = 1033,
        eCheckTypeFailedError                           = 1034,
        eIllegalSuperCallError                          = 1035,
        eCannotAssignToMethodError                      = 1037,
        eRedefinedError                                 = 1038,
        eCannotVerifyUntilReferencedError               = 1039,
        eCantUseInstanceofOnNonObjectError              = 1040,
        eIsTypeMustBeClassError                         = 1041,
        eInvalidMagicError                              = 1042,
        eInvalidCodeLengthError                         = 1043,
        eInvalidMethodInfoFlagsError                    = 1044,
        eUnsupportedTraitsKindError                     = 1045,
        eMethodInfoOrderError                           = 1046,
        eMissingEntryPointError                         = 1047,
        ePrototypeTypeError                             = 1049,
        eConvertToPrimitiveError                        = 1050,
        eIllegalEarlyBindingError                       = 1051,
        eInvalidURIError                                = 1052,
        eIllegalOverrideError                           = 1053,
        eIllegalExceptionHandlerError                   = 1054,
        eWriteSealedError                               = 1056,
        eIllegalSlotError                               = 1057,
        eIllegalOperandTypeError                        = 1058,
        eClassInfoOrderError                            = 1059,
        eClassInfoExceedsCountError                     = 1060,
        eNumberOutOfRangeError                          = 1061,
        eWrongArgumentCountError                        = 1063,
        eCannotCallMethodAsConstructor                  = 1064,
        eUndefinedVarError                              = 1065,
        eFunctionConstructorError                       = 1066,
        eIllegalNativeMethodBodyError                   = 1067,
        eCannotMergeTypesError                          = 1068,
        eReadSealedError                                = 1069,
        ePropertyNotFoundError                          = 1069,
        eCallNotFoundError                              = 1070,
        eAlreadyBoundError                              = 1071,
        eZeroDispIdError                                = 1072,
        eDuplicateDispIdError                           = 1073,
        eConstWriteError                                = 1074,
        eMathNotFunctionError                           = 1075,
        eMathNotConstructorError                        = 1076,
        eWriteOnlyError                                 = 1077,
        eIllegalOpMultinameError                        = 1078,
        eIllegalNativeMethodError                       = 1079,
        eIllegalNamespaceError                          = 1080,
        eReadSealedErrorNs                              = 1081,
        eNoDefaultNamespaceError                        = 1082,
        eXMLPrefixNotBound                              = 1083,
        eXMLBadQName                                    = 1084,
        eXMLUnterminatedElementTag                      = 1085,
        eXMLOnlyWorksWithOneItemLists                   = 1086,
        eXMLAssignmentToIndexedXMLNotAllowed            = 1087,
        eXMLMarkupMustBeWellFormed                      = 1088,
        eXMLAssigmentOneItemLists                       = 1089,
        eXMLMalformedElement                            = 1090,
        eXMLUnterminatedCData                           = 1091,
        eXMLUnterminatedXMLDecl                         = 1092,
        eXMLUnterminatedDocTypeDecl                     = 1093,
        eXMLUnterminatedComment                         = 1094,
        eXMLUnterminatedAttribute                       = 1095,
        eXMLUnterminatedElement                         = 1096,
        eXMLUnterminatedProcessingInstruction           = 1097,
        eXMLNamespaceWithPrefixAndNoURI                 = 1098,
        eRegExpFlagsArgumentError                       = 1100,
        eNoScopeError                                   = 1101,
        eIllegalDefaultValue                            = 1102,
        eCannotExtendFinalClass                         = 1103,
        eXMLDuplicateAttribute                          = 1104,
        eCorruptABCError                                = 1107,
        eInvalidBaseClassError                          = 1108,
        eDanglingFunctionError                          = 1109,
        eCannotExtendError                              = 1110,
        eCannotImplementError                           = 1111,
        eCoerceArgumentCountError                       = 1112,
        eInvalidNewActivationError                      = 1113,
        eNoGlobalScopeError                             = 1114,
        eNotConstructorError                            = 1115,
        eApplyError                                     = 1116,
        eXMLInvalidName                                 = 1117,
        eXMLIllegalCyclicalLoop                         = 1118,
        eDeleteTypeError                                = 1119,
        eDeleteSealedError                              = 1120,
        eDuplicateMethodBodyError                       = 1121,
        eIllegalInterfaceMethodBodyError                = 1122,
        eFilterError                                    = 1123,
        eInvalidHasNextError                            = 1124,
        eOutOfRangeError                                = 1125,
        eVectorFixedError                               = 1126,
        eTypeAppOfNonParamType                          = 1127,
        eWrongTypeArgCountError                         = 1128,
        eFileOpenError                                  = 1500,
        eFileWriteError                                 = 1501,
        eScriptTimeoutError                             = 1502,
        eScriptTerminatedError                          = 1503,
        eEndOfFileError                                 = 1504,
        eStringIndexOutOfBoundsError                    = 1505,
        eInvalidRangeError                              = 1506,
        eNullArgumentError                              = 1507,
        eInvalidArgumentError                           = 1508,
        eShellCompressedDataError                       = 1509,
        eArrayFilterNonNullObjectError                  = 1510,
        eParamRangeError                                = 2006,
        eNullPointerError                               = 2007,
        eInvalidEnumError                               = 2008,
        eCannotInstantiateError                         = 2012,
        eArgumentError                                  = 2015,
        eAddObjectItselfError                           = 2024,
        eMustBeChildError                               = 2025,
        eMustBeNonNegative                              = 2027,
        eEOFError                                       = 2030,
        eCompressedDataError                            = 2058,
        eIllegalOperationError                          = 2077,
        eProxyGetPropertyError                          = 2088,
        eProxySetPropertyError                          = 2089,
        eProxyCallPropertyError                         = 2090,
        eProxyHasPropertyError                          = 2091,
        eProxyDeletePropertyError                       = 2092,
        eProxyGetDescendantsError                       = 2093,
        eProxyNextNameIndexError                        = 2105,
        eProxyNextNameError                             = 2106,
        eProxyNextValueError                            = 2107,
        eSceneNotFound                                  = 2108,
        eFrameLabelNotFoundInScene                      = 2109,
        eSWFHasInvalidData                              = 2136,
    };
public:
    class Error
    {
    };
private:
    int ExecuteCode(unsigned max_stack_depth = 1);
public:
    typedef ValueStack OpStackType;
    typedef ArrayPagedCC<CallFrame, 6, 64, StatMV_VM_VM_Mem> CallStackType;
public:
    bool IsException() const
    {
        return HandleException;
    }
private:
    class GCGuard
    {
    };
private:
    bool                InDestructor;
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
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
template <typename T, size_t N, typename R, typename A0>
struct ThunkFunc1
{
};
}}}
namespace Scaleform {
struct MemPoolImmediateFree
{
};
template <UPInt N = 512, UPInt A = sizeof(void*), class AFP = MemPoolImmediateFree>
class StackMemPool : AFP
{
};
}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    class GlobalObject : public Instances::fl::Object
    {
    };
    class GlobalObjectScript : public GlobalObject
    {
        friend class InstanceTraits::UserDefined;
    public:
        virtual void Execute();
    public:
        bool IsInitialized() const
        {
            return Initialized;
        }
    public:
        VMAbcFile& GetFile() const;
    private:
        void InitOnDemand();
    private:
        bool Initialized;
    };
}}
namespace InstanceTraits { namespace fl
{
    class GlobalObject : public CTraits
    {
    };
    class GlobalObjectScript : public GlobalObject
    {
    public:
        VMAbcFile& GetFile() const
        {
            return *File;
        }
    private:
        SPtr<VMAbcFile> File;
    };
}}
namespace Instances { namespace fl
{
    inline
    VMAbcFile& GlobalObjectScript::GetFile() const
    {
        return static_cast<const InstanceTraits::fl::GlobalObjectScript&>(GetTraits()).GetFile();
    }
}}
}}}
namespace Scaleform { namespace Render { namespace Text {
class WordWrapHelper
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace InstanceTraits
{
    class UserDefined : public RTraits
    {
    public:
        virtual CheckResult SetupSlotValues(AS3::Object& for_obj) const;
        VMAbcFile& GetFile() const;
        Instances::fl::GlobalObjectScript& GetScript() const;
    private:
        SPtr<Instances::fl::GlobalObjectScript> Script;
        const Abc::ClassInfo& class_info;
    };
}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    void GlobalObjectScript::InitOnDemand()
    {
        if (!Initialized)
        {
            Execute();
            if (GetVM().IsException())
                return;
            GetVM().ExecuteCode();
        }
    }
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace InstanceTraits
{
    CheckResult UserDefined::SetupSlotValues(AS3::Object& for_obj) const
    {
        if (GetParent())
        {
            if (!GetParent()->SetupSlotValues(for_obj))
                return false;
        }
        return Traits::SetupSlotValues(GetFile(), class_info.GetInstanceInfo(), for_obj);
    }
    VMAbcFile& UserDefined::GetFile() const
    {
        return GetScript().GetFile();
    }
    Instances::fl::GlobalObjectScript& UserDefined::GetScript() const
    {
        if (!Script->IsInitialized())
            Script->InitOnDemand();
        return *Script;
    }
}
}}}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_UserDefined_SetupSlotValues

// @f4 0x1421a0770  Scaleform/gfx/as3/obj/as3_obj_array.h:493
namespace ns_Scaleform_GFx_AS3_Instances_fl_Array_ShiftLeft {
struct Owner;
void Scaleform_ArrayBase_RemoveAt_Value(void*,uint32_t);
void Scaleform_GFx_AS3_Impl_SparseArray_CutHash(Owner*,uint32_t,uint32_t,uint32_t);
void Scaleform_GFx_AS3_Impl_SparseArray_Optimize(Owner*);

struct SparseArray
{
    uint64_t Length;
    uint64_t ValueHLowInd;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t list;
    uint64_t count;
};

struct Array
{
    char unk00[0x40];
    SparseArray SA;
    void ShiftLeft();
};

void Array::ShiftLeft()
{
    SparseArray* inner = &SA;

    if (inner->Length == 0)
        return;

    if (inner->count > 0)
        Scaleform_ArrayBase_RemoveAt_Value(&inner->list, 0);

    Scaleform_GFx_AS3_Impl_SparseArray_CutHash((Owner*)inner, 0, 1, 0);
    Scaleform_GFx_AS3_Impl_SparseArray_Optimize((Owner*)inner);
    --inner->Length;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Array_ShiftLeft

// @f4 0x1421a07c0  Scaleform/gfx/as3/obj/as3_obj_array.cpp:812
namespace ns_Scaleform_GFx_AS3_Impl_SparseArray_ShiftLeft {
struct SparseArray {
    uint64_t refCount;
    uint8_t unk08[0x30];
    void* unk38;
    uint64_t count40;
    void ShiftLeft();
};

void Scaleform_ArrayBase_RemoveAt_Value(void* obj, uint32_t index);
void Scaleform_GFx_AS3_Impl_SparseArray_CutHash(SparseArray* owner, uint32_t index, uint32_t value, uint32_t extra);
void Scaleform_GFx_AS3_Impl_SparseArray_Optimize(SparseArray* owner);

void SparseArray::ShiftLeft()
{
    if (refCount != 0) {
        if (count40 > 0)
            Scaleform_ArrayBase_RemoveAt_Value(&unk38, 0);

        Scaleform_GFx_AS3_Impl_SparseArray_CutHash(this, 0, 1, 0);
        Scaleform_GFx_AS3_Impl_SparseArray_Optimize(this);
        refCount--;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_SparseArray_ShiftLeft

// @f4 0x1421a0810  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:717
namespace ns_Scaleform_GFx_AS3_XMLParser_StartCDataSectionExpatCallback {
namespace Scaleform {

struct ArrayDefaultPolicy {
    size_t Capacity;
};

template <typename T, int SID>
struct AllocatorDH_POD {};

template <typename T, typename Allocator, typename SizePolicy>
struct ArrayDataBase {
    T* Data;
    size_t Size;
    SizePolicy Policy;

    void Reserve(const void* pheapAddr, size_t newCapacity);

    void ResizeNoConstruct(const void* pheapAddr, size_t newSize) {
        size_t oldSize = Size;
        if (newSize < oldSize) {
            if (newSize < (Policy.Capacity >> 1)) {
                Reserve(pheapAddr, newSize);
            }
        } else if (newSize > Policy.Capacity) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }
};

template <typename T, int SID, typename SizePolicy>
struct ArrayDH_POD : ArrayDataBase<T, AllocatorDH_POD<T, SID>, SizePolicy> {
    const void* pHeap;

    void PushBack(const T& val) {
        this->ResizeNoConstruct(pHeap, this->Size + 1);
        this->Data[this->Size - 1] = val;
    }
};

namespace GFx {
namespace AS3 {

class XMLParser {
public:
    enum Kind {
        kCData = 5
    };

    uint8_t pad00[0x48];
    ArrayDH_POD<Kind, 2, ArrayDefaultPolicy> KindStack;

private:
    static void StartCDataSectionExpatCallback(void* userData);
};

// src: PC_PDB_2019 0x1421a0810
void XMLParser::StartCDataSectionExpatCallback(void* userData) {
    XMLParser* parser = static_cast<XMLParser*>(userData);
    parser->KindStack.PushBack(kCData);
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_XMLParser_StartCDataSectionExpatCallback

// @f4 0x1421a0880  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:737
namespace ns_Scaleform_GFx_AS3_XMLParser_StartDoctypeDeclExpatCallback {
struct EntryArray
{
    uint32_t* data;
    uint64_t size;
    uint64_t capacity;
};

struct Object
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    EntryArray entries;
    void* arg;
};

void Scaleform_ArrayDataBase_Reserve_XMLParser(EntryArray* array, void* arg, uint64_t newCapacity);

void Scaleform_GFx_AS3_XMLParser_StartDoctypeDeclExpatCallback(Object* userData)
{
    uint64_t count = userData->entries.size;
    void* arg = userData->arg;
    EntryArray* array = &userData->entries;
    uint64_t newCount = count + 1;

    if (newCount < count)
    {
        if (newCount < array->capacity / 2)
            Scaleform_ArrayDataBase_Reserve_XMLParser(array, arg, newCount);
    }
    else
    {
        if (newCount > array->capacity)
            Scaleform_ArrayDataBase_Reserve_XMLParser(array, arg, newCount + newCount / 4);
    }

    uint32_t* data = array->data;
    array->size = newCount;
    data[newCount - 1] = 6;
}
}   // namespace ns_Scaleform_GFx_AS3_XMLParser_StartDoctypeDeclExpatCallback

// @f4 0x1421a13b0  Scaleform/gfx/as3/obj/as3_obj_function.cpp:454
namespace ns_Scaleform_GFx_AS3_Instances_Function_StoreScopeStack {
// src: PC_PDB_2019 0x1421a13b0

namespace Scaleform {

struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    size_t Capacity;
};

template<class T, int SID> struct AllocatorDH
{
    static void Construct(T* p, const T& v) { new (p) T(v); }
};

template<class T, class Allocator, class Policy> struct ArrayDataBase
{
    typedef T ValueType;
    T* Data;
    size_t Size;
    size_t Pad0;
    const void* pHeap;
    Policy Pol;

    void ResizeNoConstruct(const void* pheapAddr, size_t newSize);
};

template<class T, class Allocator, class Policy> struct ArrayDataDH : ArrayDataBase<T, Allocator, Policy>
{
    typedef ArrayDataBase<T, Allocator, Policy> BaseType;

    void Resize(size_t newSize)
    {
        size_t oldSize = this->Size;
        BaseType::ResizeNoConstruct(pHeap, newSize);
        if (newSize > oldSize)
            Allocator::Construct(this->Data + oldSize, ValueType());
    }
    void PushBack(const T& val)
    {
        BaseType::ResizeNoConstruct(pHeap, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }
};

template<class DataType> class ArrayBase
{
protected:
    DataType D;
public:
    void Clear() { D.ResizeNoConstruct(D.pHeap, 0); }
    size_t GetSize() const { return D.Size; }
    const typename DataType::ValueType& operator[](size_t i) const { return D.Data[i]; }
    void PushBack(const typename DataType::ValueType& v) { D.PushBack(v); }
};

template<class T, int SID = 0, class Policy = ArrayDefaultPolicy> class ArrayDH
    : public ArrayBase< ArrayDataDH<T, AllocatorDH<T, SID>, Policy> >
{
};

namespace GFx { namespace AS3 {

class Value
{
private:
    void AddRefInternal() const throw();
    void AddRefWeakRef() const throw();
public:
    unsigned int Flags;
    unsigned int Pad;
    unsigned long long D0;
    unsigned long long D1;
    unsigned long long D2;

    bool IsWeakRef() const
    {
        unsigned int hi = Flags >> 9;
        return (hi & 1) != 0;
    }
    void AddRef() const
    {
        if ((int)(Flags & 0x1f) > 9)
        {
            if (IsWeakRef())
                AddRefWeakRef();
            else
                AddRefInternal();
        }
    }

    Value(const Value& o)
        : Flags(o.Flags), D0(o.D0), D1(o.D1), D2(o.D2)
    {
        o.AddRef();
    }
    Value() : Flags(0), D0(0), D1(0), D2(0) {}
};

namespace Instances {

class Function
{
private:
    char pad[0x48];
    Scaleform::ArrayDH<Scaleform::GFx::AS3::Value, 2, Scaleform::ArrayDefaultPolicy> StoredScopeStack;
    void StoreScopeStack(unsigned __int64 baseSSInd,
                         Scaleform::ArrayDH<Scaleform::GFx::AS3::Value, 2, Scaleform::ArrayDefaultPolicy> const& ss);
};

void Function::StoreScopeStack(unsigned __int64 baseSSInd,
                               Scaleform::ArrayDH<Scaleform::GFx::AS3::Value, 2, Scaleform::ArrayDefaultPolicy> const& ss)
{
    StoredScopeStack.Clear();
    const size_t size = ss.GetSize();
    for (size_t i = baseSSInd; i < size; ++i)
        StoredScopeStack.PushBack(ss[i]);
}

} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Instances_Function_StoreScopeStack

// @f4 0x1421a1b60  Scaleform/gfx/as3/obj/as3_obj_string.cpp:1069
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_String_StringSubstring {
struct StringRef {
    void* data;
};

struct Owner {
    uint8_t unk00[0x208];
    void* unk208;
};

struct Result {
    void* data;
};

int Scaleform_GFx_ASConstString_GetLength(void* str);
void* Scaleform_GFx_ASConstString_SubstringNode(void* str, int start, int end);

Result* Scaleform_GFx_AS3_InstanceTraits_fl_String_StringSubstring(Result* result, Owner* sm, void* self, int start, int length)
{
    if (length == 0) {
        void* p = (uint8_t*)sm->unk208 + 0x40;
        result->data = p;
        ++*(int*)((uint8_t*)p + 0x18);
        return result;
    }

    if (start < 0)
        start = 0;

    int total = Scaleform_GFx_ASConstString_GetLength(self);
    void* p;
    if (start >= total) {
        p = (uint8_t*)sm->unk208 + 0x40;
    } else {
        if (length < 0 || start + length > total)
            length = total - start;
        p = Scaleform_GFx_ASConstString_SubstringNode(self, start, start + length);
    }
    result->data = p;
    ++*(int*)((uint8_t*)p + 0x18);
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_String_StringSubstring

// @f4 0x1421a1e50  Scaleform/gfx/as3/obj/as3_obj_date.cpp:837
namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_TimeClip {
namespace Scaleform {
namespace GFx {
namespace NumberUtil {
double POSITIVE_INFINITY();
}
}
}

extern "C" double fabs(double);
extern "C" double ceil(double);
extern "C" double floor(double);
extern double real_433eb208c2dc0000;

double Scaleform_GFx_AS3_Instances_fl_Date_TimeClip(double x)
{
    union {
        double value;
        uint64_t bits;
    } bx;
    bx.value = x;
    if ((bx.bits & 0x7ff0000000000000ULL) == 0x7ff0000000000000ULL ||
        fabs(x) > real_433eb208c2dc0000)
        return Scaleform::GFx::NumberUtil::POSITIVE_INFINITY();
    if (x > 0.0)
        return floor(x);
    return ceil(x);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_TimeClip

// @f4 0x1421a1ea0  Scaleform/gfx/as3/obj/as3_obj_date.h:624
double Scaleform_GFx_AS3_Instances_fl_Date_TimeFromYear(double year)
{
    double quarter = floor((year - 1969.0) * 0.25);
    double days = quarter + (year - 1970.0) * 365.0;
    days -= floor((year - 1901.0) / 100.0);
    double leap = floor((year - 1601.0) / 400.0);
    return days * 86400000.0 + leap * 86400000.0;
}

// @f4 0x1421a1f50  Scaleform/gfx/as3/obj/as3_obj_date.h:614
namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_TimeWithinDay {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

extern double real_4194997000000000;
extern "C" double fmod(double, double);

double Scaleform_GFx_AS3_Instances_fl_Date_TimeWithinDay(double time)
{
    double remainder = fmod(time, real_4194997000000000);
    if (remainder < 0.0)
        remainder += real_4194997000000000;
    return remainder;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_TimeWithinDay

// @f4 0x1421a22f0  Scaleform/gfx/GFx_ASString.h:444
namespace ns_Scaleform_GFx_ASString_ToLower {
// src: PDB 1.10.155 (names and layouts of this function and its classes)
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform
{
namespace GFx
{

struct ASStringNode
{
    uint8_t unknown000[0x18];
    uint32_t unknown018;
};

class ASConstString
{
public:
    ASStringNode* node;
    ASStringNode* ToLowerNode(void) const;
};

class ASString : public ASConstString
{
public:
    ASString(ASStringNode* sourceNode) { ++sourceNode->unknown018; node = sourceNode; }
    ASString ToLower(void) const;
};

}
}

Scaleform::GFx::ASString Scaleform::GFx::ASString::ToLower(void) const
{
    return Scaleform::GFx::ASString(ToLowerNode());
}
}   // namespace ns_Scaleform_GFx_ASString_ToLower

// @f4 0x1421a24a0  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:4411
namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_ToString {
struct XML;
struct Object2;

struct XML
{
    uint8_t pad0[0x40];
    Object2* Text; // +0x40
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    int m20; // +0x20
};

void Scaleform_StringBuffer_AppendString_char(void*, void*, int);

void Scaleform_GFx_AS3_Instances_fl_XML_ToString(XML* apArg1, void* buf)
{
    Scaleform_StringBuffer_AppendString_char(buf, apArg1->Text->m0, apArg1->Text->m20);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_ToString

// @f4 0x1421a24c0  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:3003
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLAttr_ToString {
struct XMLAttr;
struct ASStringNode;

struct XMLAttr
{
    uint8_t pad0[0x58];
    ASStringNode* Data; // +0x58
};

struct ASStringNode
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    int m20; // +0x20
};

void Scaleform_StringBuffer_AppendString_char(void*, void*, int);

void Scaleform_GFx_AS3_Instances_fl_XMLAttr_ToString(XMLAttr* apArg1, void* buf)
{
    Scaleform_StringBuffer_AppendString_char(buf, apArg1->Data->m0, apArg1->Data->m20);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLAttr_ToString

// @f4 0x1421a24e0  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:3116
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLComment_ToString {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl {

class StringBuffer;

class XMLComment {
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8(StringBuffer& buffer, long indent, uint32_t reserved, uint64_t options);
};

void Scaleform_GFx_AS3_Instances_fl_XMLComment_ToString(XMLComment* object, StringBuffer& buf, long ident)
{
    object->unknown0c8(buf, ident, 0, 0);
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLComment_ToString

// @f4 0x1421a2500  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:1086
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_ToString {
struct XML {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void unk60() = 0;
    virtual void unk68() = 0;
    virtual void unk70() = 0;
    virtual void unk78() = 0;
    virtual void unk80() = 0;
    virtual void unk88() = 0;
    virtual void unk90() = 0;
    virtual void unk98() = 0;
    virtual void unka0() = 0;
    virtual void unka8() = 0;
    virtual void unkb0() = 0;
    virtual void unkb8() = 0;
    virtual void unkc0(void* arg, uint32_t value) = 0;
    virtual void unkc8() = 0;
    virtual uint32_t unkd0() = 0;
};

struct XMLElement {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void unk60() = 0;
    virtual void unk68() = 0;
    virtual void unk70() = 0;
    virtual void unk78() = 0;
    virtual void unk80() = 0;
    virtual void unk88() = 0;
    virtual void unk90() = 0;
    virtual void unk98() = 0;
    virtual void unka0() = 0;
    virtual void unka8() = 0;
    virtual void unkb0() = 0;
    virtual void unkb8() = 0;
    virtual void unkc0() = 0;
    virtual void unkc8(void* arg, uint32_t value, uint32_t extra, uint64_t index) = 0;
    uint8_t unk08Pad[0x80];
    XML** children;
    uint64_t childCount;
};

bool Scaleform_GFx_AS3_Instances_fl_XMLElement_HasSimpleContent(XMLElement* object, void* arg, uint32_t value);

void Scaleform_GFx_AS3_Instances_fl_XMLElement_ToString(XMLElement* object, void* buf, long ident)
{
    if (Scaleform_GFx_AS3_Instances_fl_XMLElement_HasSimpleContent(object, buf, ident)) {
        uint64_t count = object->childCount;
        for (uint64_t index = 0; index < count; ++index) {
            XML* child = object->children[index];
            if (child->unkd0() == 2)
                child->unkc0(buf, ident);
        }
    } else {
        object->unkc8(buf, ident, 0, 0);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_ToString

// @f4 0x1421a25c0  Scaleform/gfx/as3/obj/as3_obj_array.cpp:1862
namespace ns_Scaleform_GFx_AS3_Instances_fl_Array_ToStringInternal {
extern char str_empty;

struct CheckResult
{
    uint8_t ok;
};

struct StringBuffer
{
    char* data;
    uint64_t length;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

struct Value
{
    uint32_t flags;
    uint32_t unk04;
    uint64_t unk08;
    void* object;
    uint64_t unk18;
};

struct HashTable
{
    uint8_t* nodes;
};

struct ASStringNode
{
    const char* text;
    uint64_t pManager;
    uint64_t pNextAlloc;
    uint32_t refCount;
};

struct ASString
{
    ASStringNode* node;
};

struct StringManager
{
    uint64_t unk00[65];
    void* manager;
};

struct VM
{
    uint64_t unk00[2];
    StringManager* stringManager;
    uint64_t unk18[3];
    void* heap;
};

struct Traits
{
    uint64_t unk00[16];
    VM* global;
};

struct Array
{
    uint64_t unk00[5];
    Traits* vm;
    uint64_t unk30[2];
    uint64_t length;
    uint64_t sparseMin;
    uint64_t sparseMax;
    Value defaultValue;
    Value* denseData;
    uint64_t denseCount;
    uint64_t unk88[2];
    HashTable hash;
    ASString* ToStringInternal(ASString* result, const ASString* separator);
};

void Scaleform_StringBuffer_ctor_SF_String_2(StringBuffer* buffer, void* heap);
void Scaleform_StringBuffer_dtor(StringBuffer* buffer);
void Scaleform_StringBuffer_AppendString_char(StringBuffer* buffer, const char* text, int64_t length);
int64_t Scaleform_HashSetBase_findIndexAlt_uint64(const HashTable* hash, const uint64_t* key);
CheckResult* Scaleform_GFx_AS3_Value_Convert2String_StringBuffer(const Value* value, CheckResult* result,
                                     StringBuffer& buffer);
ASStringNode* Scaleform_GFx_ASStringManager_CreateStringNode_char_uint64_2(void* manager, const char* text, uint64_t length);

struct FunIdx { uint64_t v; };
union SlotU { uint64_t u; int64_t s; };

ASString* Array::ToStringInternal(ASString* result,
                                  const ASString* sep)
{
    StringBuffer buff;
    Scaleform_StringBuffer_ctor_SF_String_2(&buff, vm->global->heap);

    FunIdx index = {0};
    for (; index.v < length; ++index.v)
    {
        CheckResult status;

        if (index.v != 0)
            Scaleform_StringBuffer_AppendString_char(&buff, sep->node->text, -1);

        uint64_t key = index.v;

        const Value* value;
        if (index.v < denseCount)
        {
            value = &denseData[index.v];
        }
        else if (index.v >= sparseMin && index.v <= sparseMax)
        {
            SlotU slotU; slotU.s = Scaleform_HashSetBase_findIndexAlt_uint64(&hash, &key);
            uint64_t slot = slotU.u;
            if (slotU.s < 0)
            {
                value = &defaultValue;
            }
            else
            {
                uint8_t* node = hash.nodes + 0x20 + slot * 0x38;
                if (!node)
                {
                    value = &defaultValue;
                }
                else
                {
                    const Value* candidate = reinterpret_cast<const Value*>(node + 8);
                    if (candidate)
                        value = candidate;
                    else
                        value = &defaultValue;
                }
            }
        }
        else
        {
            value = &defaultValue;
        }

        uint32_t type = value->flags & 0x1f;
        if (type != 0)
        {
            if (!((type >= 0xc && type <= 0xf || type == 0xa) && value->object == 0))
            {
                if (!Scaleform_GFx_AS3_Value_Convert2String_StringBuffer(value, &status, buff)->ok)
                    break;
            }
        }
    }

    const char* text = buff.data ? buff.data : &str_empty;
    StringManager* holder = vm->global->stringManager;
    void* mgr = holder->manager;
    ASStringNode* node = Scaleform_GFx_ASStringManager_CreateStringNode_char_uint64_2(mgr, text, buff.length);
    ++node->refCount;
    result->node = node;
    Scaleform_StringBuffer_dtor(&buff);
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Array_ToStringInternal

// @f4 0x1421a2720  Scaleform/gfx/GFx_ASString.h:443
namespace ns_Scaleform_GFx_ASString_ToUpper {
namespace Scaleform { namespace GFx {

struct ASStringNode
{
    uintptr_t unk00;
    uintptr_t unk08;
    uintptr_t unk10;
    int32_t refCount;    // 0x18
    int32_t unk1C;
};

class ASConstString
{
public:
    ASStringNode* ToUpperNode() const;

    ASStringNode* pNode;    // 0x00
};

class ASString : public ASConstString
{
public:
    ASString ToUpper() const;
};

// src: PC_PDB_2019 0x1421a2720
ASString ASString::ToUpper() const
{
    ASString str;
    ASStringNode* node = ToUpperNode();
    ++node->refCount;
    str.pNode = node;
    return str;
}

}}
}   // namespace ns_Scaleform_GFx_ASString_ToUpper

// @f4 0x1421a2740  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:2280
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_ToXML {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
    class Object;

    bool IsXMLObject(Object* object);
    bool IsXMLListObject(Object* object);

    template <class T>
    struct SPtr
    {
        T* pObject;

        operator T*() const { return pObject; }
    };

    class Value
    {
    public:
        uint32_t Flags;
        uint64_t Bonus;
        Object* VObj;

        int GetKind() const { return Flags & 0x1f; }
        bool IsObject() const { int kind = GetKind(); return kind >= 12 && kind <= 15; }
        Object* GetObject() const { return VObj; }
    };

    inline bool IsXMLObject(const Value& value) { return value.IsObject() && IsXMLObject(value.GetObject()); }
    inline bool IsXMLListObject(const Value& value) { return value.IsObject() && IsXMLListObject(value.GetObject()); }

namespace Instances
{
namespace fl
{
    class XML;

    struct XMLArray
    {
        SPtr<XML>* Data;
        uint64_t Size;
        uint64_t Policy;

        uint64_t GetSize() const { return Size; }
        const SPtr<XML>& operator[](uint64_t index) const { return Data[index]; }
    };

    // Only the list storage of an XMLList is read here; it sits at +0x58 in the instance.
    inline const XMLArray& GetXMLListItems(Object* list)
    {
        return *reinterpret_cast<const XMLArray*>(reinterpret_cast<const char*>(list) + 0x58);
    }

    class XMLElement
    {
    public:
        XML* ToXML(const Value& value) const;
    };

    // Returns the XML instance held by value, or the single element of a one-item XMLList.
    // src: PC_PDB_2019 0x1421a2740
    XML* XMLElement::ToXML(const Value& value) const
    {
        if (IsXMLObject(value))
            return reinterpret_cast<XML*>(value.GetObject());
        if (IsXMLListObject(value))
        {
            const XMLArray& items = GetXMLListItems(value.GetObject());
            if (items.GetSize() == 1)
                return items[0];
        }
        return 0;
    }
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_ToXML

// @f4 0x1421a27b0  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:4417
namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_ToXMLString {
struct XML;
struct Object2;

struct XML
{
    uint8_t pad0[0x40];
    Object2* m40; // +0x40
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    int m20; // +0x20
};

void Scaleform_StringBuffer_AppendString_char(void*, void*, int);

void Scaleform_GFx_AS3_Instances_fl_XML_ToXMLString(XML* apArg1, void* buf)
{
    Scaleform_StringBuffer_AppendString_char(buf, apArg1->m40->m0, apArg1->m40->m20);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_ToXMLString

// @f4 0x1421a27d0  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:3008
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLAttr_ToXMLString {
struct XMLAttr;

struct XMLAttr
{
    uint8_t pad0[0x58];
    unsigned char m58; // +0x58
};

void Scaleform_GFx_AS3_Instances_fl_XML_EscapeAttributeValue(void*, void*);

void Scaleform_GFx_AS3_Instances_fl_XMLAttr_ToXMLString(XMLAttr* apArg1, void* buf)
{
    Scaleform_GFx_AS3_Instances_fl_XML_EscapeAttributeValue(buf, &apArg1->m58);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLAttr_ToXMLString

// @f4 0x1421a27e0  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:3121
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLComment_ToXMLString {
struct XMLComment;
struct Object2;
struct ASStringNode;

struct XMLComment
{
    uint8_t pad0[0x28];
    void* pTraits; // +0x28
    uint8_t pad30[0x10];
    ASStringNode* Text; // +0x40
};

struct Object2
{
    uint8_t pad0[0x53];
    unsigned char m53; // +0x53
    int m54; // +0x54
};

struct ASStringNode
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    int m20; // +0x20
};

Object2* Scaleform_GFx_AS3_Traits_GetConstructor_AS3_All(void*, void*, int);
void Scaleform_StringBuffer_AppendString_char(void*, void*, int);
void Scaleform_GFx_AS3_Instances_fl_XML_AppendIdent(void*, int);

void Scaleform_GFx_AS3_Instances_fl_XMLComment_ToXMLString(XMLComment* apArg1, void* buf, int ident)
{
    Object2* result = (Object2*)(Scaleform_GFx_AS3_Traits_GetConstructor_AS3_All(apArg1->pTraits, buf, ident));
    if ((result->m54 >= 0 && result->m53 != 0) && ident > 0)
    {
        Scaleform_GFx_AS3_Instances_fl_XML_AppendIdent(buf, ident);
    }
    Scaleform_StringBuffer_AppendString_char(buf, "<!--", 4);
    Scaleform_StringBuffer_AppendString_char(buf, apArg1->Text->m0, apArg1->Text->m20);
    Scaleform_StringBuffer_AppendString_char(buf, "-->", 3);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLComment_ToXMLString

// @f4 0x1421a3970  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:3064
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLProcInstr_ToXMLString {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct XMLProcInstr;
struct Object2;
struct ASStringNode;
struct Object4;

struct XMLProcInstr
{
    void ToXMLString(void* buf, int ident);
    uint8_t pad0[0x28];
    void* pTraits_pObject; // +0x28
    uint8_t pad30[0x10];
    ASStringNode* Text_pNode; // +0x40
    uint8_t pad48[0x8];
    Object4* Data_pNode; // +0x50
};

struct Object2
{
    uint8_t pad0[0x53];
    unsigned char m53; // +0x53
    int m54; // +0x54
};

struct ASStringNode
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    int m20; // +0x20
};

struct Object4
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    int m20; // +0x20
};

Object2* Scaleform_GFx_AS3_Traits_GetConstructor_AS3_All(void*, void*, int);
void* Scaleform_StringBuffer_AppendChar(void*, int);
void* Scaleform_StringBuffer_AppendString_char(void*, void*, int);
void* Scaleform_GFx_AS3_Instances_fl_XML_AppendIdent(void*, int);

// src: PC_PDB_2019 0x1421a3970
void XMLProcInstr::ToXMLString(void* buf, int ident)
{
    Object2* result = (Object2*)(Scaleform_GFx_AS3_Traits_GetConstructor_AS3_All(this->pTraits_pObject, buf, ident));
    if ((result->m54 >= 0 && result->m53 != 0) && ident > 0)
    {
        Scaleform_GFx_AS3_Instances_fl_XML_AppendIdent(buf, ident);
    }
    Scaleform_StringBuffer_AppendString_char(buf, "<\077", 2);
    Scaleform_StringBuffer_AppendString_char(buf, this->Text_pNode->m0, this->Text_pNode->m20);
    Scaleform_StringBuffer_AppendChar(buf, 0x20);
    Scaleform_StringBuffer_AppendString_char(buf, this->Data_pNode->m0, this->Data_pNode->m20);
    Scaleform_StringBuffer_AppendString_char(buf, "\077>", 2);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLProcInstr_ToXMLString

// @f4 0x1421a3a20  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:2894
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLText_ToXMLString {
namespace Scaleform
{

class StringBuffer
{
    char* pData;
    uint64_t Size;
    uint64_t BufferSize;
    uint64_t GrowSize;
    bool LengthIsSize;
    uint8_t pad28[3];
    void* pHeap;
};

struct ASStringNode
{
    uint8_t pad0[0x18];
    int32_t refCount;
};

class ASString
{
public:
    ASStringNode* pNode;
    uint8_t pad8[0x18];
};

}

namespace Scaleform
{
namespace GFx
{
namespace AS3
{

class NamespaceArray;

namespace Instances
{
namespace fl
{

class XMLText;
class XML;

}
}
}
}
}

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Instances
{
namespace fl
{

class XML
{
public:
    virtual void ToXMLString(Scaleform::StringBuffer& buf, long ident,
        const NamespaceArray* ancestorNamespaces, const NamespaceArray* usedNotDeclared);

    uint8_t pad0[0x20];
    void* pTraits;
    uint8_t pad30[0x10];
    Scaleform::ASString Text;
};

class XMLText : public XML
{
public:
    virtual void ToXMLString(Scaleform::StringBuffer& buf, long ident,
        const NamespaceArray* ancestorNamespaces, const NamespaceArray* usedNotDeclared);
};

}
}
}
}
}

struct TraitInfo
{
    uint8_t pad0[0x53];
    uint8_t flag53;
    int32_t value54;
};

extern "C" TraitInfo* Scaleform_GFx_AS3_Traits_GetConstructor_AS3_All(void* traits);
extern "C" void Scaleform_GFx_AS3_Instances_fl_XML_AppendIdent(void* buf, long ident);
extern "C" void Scaleform_GFx_AS3_Instances_fl_XML_EscapeElementValue(void* buf, void* value);
extern "C" void Scaleform_GFx_ASStringNode_ReleaseNode(void* node);
extern "C" Scaleform::ASStringNode* Scaleform_GFx_ASConstString_TruncateWhitespaceNode(const Scaleform::ASString& value);

// src: PC_PDB_2019 0x1421a3a20
void Scaleform::GFx::AS3::Instances::fl::XMLText::ToXMLString(Scaleform::StringBuffer& buf, long ident,
    const Scaleform::GFx::AS3::NamespaceArray* ancestorNamespaces,
    const Scaleform::GFx::AS3::NamespaceArray* usedNotDeclared)
{
    TraitInfo* info = Scaleform_GFx_AS3_Traits_GetConstructor_AS3_All(this->pTraits);
    if (info->value54 >= 0 && info->flag53 != 0 && ident > 0)
    {
        Scaleform_GFx_AS3_Instances_fl_XML_AppendIdent(&buf, ident);
    }

    info = Scaleform_GFx_AS3_Traits_GetConstructor_AS3_All(this->pTraits);
    if (info->flag53 != 0)
    {
        Scaleform::ASStringNode* node = Scaleform_GFx_ASConstString_TruncateWhitespaceNode(this->Text);
        ++node->refCount;
        {
            struct K2Temp { Scaleform::ASStringNode* pNode; } value;
            value.pNode = node;
            Scaleform_GFx_AS3_Instances_fl_XML_EscapeElementValue(&buf, &value);
        }
        if (--node->refCount == 0)
        {
            return Scaleform_GFx_ASStringNode_ReleaseNode(node);
        }
    }
    else
    {
        Scaleform_GFx_AS3_Instances_fl_XML_EscapeElementValue(&buf, &this->Text);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLText_ToXMLString

// @f4 0x1421a3af0  Scaleform/gfx/GFx_ASString.h:440
extern uint64_t Scaleform_GFx_ASConstString_TruncateWhitespaceNode(void);

int64_t * Scaleform_GFx_ASString_TruncateWhitespace(uint64_t argument1,int64_t *argument2)
{
  int64_t truncateWhitespaceNode;

  truncateWhitespaceNode = Scaleform_GFx_ASConstString_TruncateWhitespaceNode();
  *(int *)(truncateWhitespaceNode + 0x18) = *(int *)(truncateWhitespaceNode + 0x18) + 1;
  *argument2 = truncateWhitespaceNode;
  return argument2;
}

// @f4 0x1421a3b10  Scaleform/kernel/SF_String.h:770
extern uint64_t Scaleform_StringDataPtr_GetTruncateWhitespace(uint64_t, uint64_t);

uint64_t * Scaleform_StringDataPtr_TruncateWhitespace(uint64_t *self)
{
  uint64_t *truncateWhitespace;
  uint8_t buffer18 [16];

  truncateWhitespace = (uint64_t *)Scaleform_StringDataPtr_GetTruncateWhitespace((uint64_t)(self), (uint64_t)(buffer18));
  *self = *truncateWhitespace;
  self[1] = truncateWhitespace[1];
  return self;
}

// @f4 0x1421a3b40  Scaleform/gfx/as3/obj/as3_obj_date.cpp:1692
namespace ns_Scaleform_GFx_AS3_Classes_fl_Date_UTC {
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(void*);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseWeakRef(void*);
extern "C" double Scaleform_GFx_AS3_Instances_fl_Date_decodeUTCArgs(unsigned int argc, const void* argv, double tz);

namespace Scaleform { namespace GFx { namespace AS3 {

class Value
{
public:
    unsigned int Flags;
    void* Bonus;
    double value;
    double extra;
};

namespace Classes { namespace fl {
class Date
{
public:
    void UTC(Value& result, unsigned int argc, const Value* const argv);
};

// src: PC_PDB_2019 0x1421a3b40
void Date::UTC(Value& result, unsigned int argc, const Value* const argv)
{
    double utc[2];
    utc[0] = Scaleform_GFx_AS3_Instances_fl_Date_decodeUTCArgs(argc, argv, 0.0);
    unsigned int flags = result.Flags;
    int kind = (int)(flags & 0x1F);
    if (kind > 9)
    {
        unsigned char weak = (unsigned char)(flags >> 9);
        if ((weak & 1) != 0)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(&result);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(&result);
    }
    result.Flags &= 0xFFFFFFE4u;
    result.Flags |= 4u;
    result.value = utc[0];
    result.extra = utc[1];
}
} }

} } }
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_Date_UTC

// @f4 0x1421a3bb0  Scaleform/gfx/as3/obj/as3_obj_date.cpp:716
extern double real_4194997000000000;
extern double real_401c000000000000;
extern double real_4010000000000000;

int Scaleform_GFx_AS3_Instances_fl_Date_WeekDay(double value)
{
    int result = (int)fmod(floor(value / real_4194997000000000) + real_4010000000000000, real_401c000000000000);
    if (result < 0)
        result += 7;
    return result;
}

// @f4 0x1421a3bf0  Scaleform/gfx/as3/obj/as3_obj_date.cpp:737
namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_YearFromTime {
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl {

// src: PC_PDB_2019 Scaleform::GFx::AS3::Instances::fl::Date
class Date
{
public:
    static double YearFromTime(double time);
};

static inline double TimeFromYear(int y)
{
    return (365.0 * (y - 1970.0) + floor((y - 1969.0) / 4.0) - floor((y - 1901.0) / 100.0)) * 86400000.0
        + floor((y - 1601.0) / 400.0) * 86400000.0;
}

// src: PC_PDB_2019 0x1421a3bf0
double Date::YearFromTime(double time)
{
    int hi = (int)floor(time / 31536000000.0) + 1970;
    int lo = (int)floor(time / 31622400000.0) + 1970;
    if (hi < lo) {
        int t = hi;
        hi = lo;
        lo = t;
    }
    while (hi > lo) {
        int mid = (lo + hi) / 2;
        if (TimeFromYear(mid) > time) {
            hi = mid - 1;
        } else {
            lo = mid + 1;
            if (TimeFromYear(lo) > time) {
                --lo;
                break;
            }
        }
    }
    return lo;
}

}}}}}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_YearFromTime

// @f4 0x1421a3e50  Scaleform/gfx/as3/obj/as3_obj_math.cpp:50
namespace ns_Scaleform_GFx_AS3_Classes_fl_Math_abs {
extern bool Scaleform_GFx_NumberUtil_IsNEGATIVE_ZERO(double x);

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Classes {
namespace fl {

class Math {
public:
    void abs(double& result, double x);
};

// src: PC_PDB_2019 0x1421a3e50
void Math::abs(double& result, double x) {
    if (Scaleform_GFx_NumberUtil_IsNEGATIVE_ZERO(x)) {
        result = 0.0;
        return;
    }
    result = fabs(x);
}

} // namespace fl
} // namespace Classes
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_Math_abs

// @f4 0x1421a3ea0  Scaleform/gfx/as3/obj/as3_obj_math.cpp:59
namespace ns_Scaleform_GFx_AS3_Classes_fl_Math_acos {
void Scaleform_GFx_AS3_Classes_fl_Math_acos(void* object, double& result, double x)
{
    result = std::acos(x);
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_Math_acos

// @f4 0x1421a4340  Scaleform/gfx/as3/obj/as3_obj_math.cpp:65
namespace ns_Scaleform_GFx_AS3_Classes_fl_Math_asin {
// src: PC_PDB_2019 0x1421a4340
// Scaleform::GFx::AS3::Classes::fl::Math::asin

extern "C" double asin(double x);

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl {

class Math
{
public:
    void asin(double& result, double x);
};

} } } } } // namespace Scaleform::GFx::AS3::Classes::fl

void Scaleform::GFx::AS3::Classes::fl::Math::asin(double& result, double x)
{
    result = ::asin(x);
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_Math_asin

// @f4 0x1421a4360  Scaleform/gfx/as3/obj/as3_obj_math.cpp:77
namespace ns_Scaleform_GFx_AS3_Classes_fl_Math_atan2 {
// The AS3 Math object; the factor this function multiplies by for infinite
// arguments is stored at offset 0x78.
struct AS3MathObject
{
    uint8_t padding0[0x78];
    double infinityFactor;
};

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl { namespace Math {

const uint64_t kPositiveInfinity = 0x7FF0000000000000ULL;
const uint64_t kNegativeInfinity = 0xFFF0000000000000ULL;

inline uint64_t AsBits(double value)
{
    double copy = value;
    return *(const uint64_t *)&copy;
}


// src: PC_PDB_2019 0x1421a4360
void atan2(AS3MathObject *self, double &result, double y, double x)
{
    double yValue = y;

    if (AsBits(yValue) == kPositiveInfinity)
    {
        double base = self->infinityFactor;
        if (AsBits(x) == kPositiveInfinity)
        {
            result = base * 0.25;
        }
        else if (AsBits(x) == kNegativeInfinity)
        {
            result = base * 0.75;
        }
        else
        {
            result = base * 0.5;
        }
    }
    else if (AsBits(yValue) == kNegativeInfinity)
    {
        double base = self->infinityFactor;
        if (AsBits(x) == kPositiveInfinity)
        {
            result = base * -0.25;
        }
        else if (AsBits(x) == kNegativeInfinity)
        {
            result = base * -0.75;
        }
        else
        {
            result = base * -0.5;
        }
    }
    else
    {
        result = ::atan2(y, x);
    }
}

} } } } } }
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_Math_atan2

// @f4 0x1421a4460  Scaleform/gfx/as3/obj/as3_obj_math.cpp:71
// src: REASONED (no name in the shared symbol map; stores the arc tangent of the third value)
void Scaleform_GFx_AS3_Classes_fl_Math_atan(double a, double* pOut, double c, double d)
{
    (void)a;
    (void)d;
    *pOut = atan(c);
}

// @f4 0x1421a4480  Scaleform/gfx/as3/obj/as3_obj_math.cpp:102
namespace ns_Scaleform_GFx_AS3_Classes_fl_Math_ceil {
namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Classes {
namespace fl {

class Math {
public:
    void ceil(double& result, double x);
};

// src: PC_PDB_2019 0x1421a4480
void Math::ceil(double& result, double x) {
    result = ::ceil(x);
}

} // namespace fl
} // namespace Classes
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_Math_ceil

// @f4 0x1421a44a0  Scaleform/gfx/as3/obj/as3_obj_global.cpp:888
namespace ns_Scaleform_GFx_AS3_Instances_fl_GlobalObjectCPP_clearInterval {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct GlobalObjectCPP;
struct Object2;
struct Object3;
struct Object4;

struct GlobalObjectCPP
{
    uint8_t pad0[0x28];
    Object2* pTraits; // +0x28
    void clearInterval(void* apArg2, unsigned long apArg3);
};

struct Object2
{
    uint8_t pad0[0x80];
    Object3* m80; // +0x80
};

struct Object3
{
    uint8_t pad0[0x2d0];
    Object4* m2d0; // +0x2d0
};

struct Object4
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void Scaleform_GFx_MovieImpl_ClearIntervalTimer(void*, int);

void GlobalObjectCPP::clearInterval(void* result, unsigned long id)
{
    Scaleform_GFx_MovieImpl_ClearIntervalTimer(pTraits->m80->m2d0->m10, id);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_GlobalObjectCPP_clearInterval

// @f4 0x1421a44c0  Scaleform/gfx/as3/obj/as3_obj_global.cpp:896
namespace ns_Scaleform_GFx_AS3_Instances_fl_GlobalObjectCPP_clearTimeout {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct GlobalObjectCPP;
struct Object2;
struct Object3;
struct Object4;

struct GlobalObjectCPP
{
    uint8_t pad0[0x28];
    Object2* m28; // +0x28
    void clearTimeout(void* apArg2, unsigned long apArg3);
};

struct Object2
{
    uint8_t pad0[0x80];
    Object3* m80; // +0x80
};

struct Object3
{
    uint8_t pad0[0x2d0];
    Object4* m2d0; // +0x2d0
};

struct Object4
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void Scaleform_GFx_MovieImpl_ClearIntervalTimer(void*, int);

void GlobalObjectCPP::clearTimeout(void* result, unsigned long id)
{
    Scaleform_GFx_MovieImpl_ClearIntervalTimer(m28->m80->m2d0->m10, id);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_GlobalObjectCPP_clearTimeout

// @f4 0x1421a44e0  Scaleform/gfx/as3/obj/as3_obj_math.cpp:108
namespace ns_Scaleform_GFx_AS3_Classes_fl_Math_cos {
// src: PC_PDB_2019 0x1421a44e0
// Scaleform::GFx::AS3::Classes::fl::Math::cos

extern "C" double cos(double x);

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl {

class Math
{
public:
    void cos(double& result, double x);
};

} } } } } // namespace Scaleform::GFx::AS3::Classes::fl

void Scaleform::GFx::AS3::Classes::fl::Math::cos(double& result, double x)
{
    result = ::cos(x);
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_Math_cos

// @f4 0x1421a4500  Scaleform/gfx/as3/obj/as3_obj_domain.cpp:239
namespace ns_Scaleform_GFx_AS3_Classes_fl_Domain_currentDomainGet {
// src: PC_PDB_2019 0x1421a4500 (declaration types; members are read and written at byte offsets)

extern uint8_t Scaleform_GFx_AS3_Instances_fl_Domain_vftable[];
uint8_t* Scaleform_GFx_AS3_Traits_Alloc(uint8_t*);
uint8_t* Scaleform_GFx_AS3_VM_GetFrameAppDomain(uint8_t*);
uint8_t* Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_VMAppDomain_SetPtr(uint8_t*, uint8_t*);
void Scaleform_GFx_AS3_Instance_ctor_InstanceTraits(uint8_t*, uint8_t*);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(uint8_t*);
void Scaleform_String_ctor_SF_String_2(uint8_t*);

void Scaleform_GFx_AS3_Classes_fl_Domain_currentDomainGet(uint8_t* self, uint8_t* result)
{
    uint8_t* v0;
    uint8_t* v1;
    uint8_t* v2;
    uint64_t t0;
    uint64_t t1;
    uint8_t* alloc;
    uint64_t t3;
    uint64_t t4;
    uint8_t* frameAppDomain;
    uint64_t t6;
    uint64_t t7;
    uint64_t t8;
    uint64_t t9;
    uint64_t t10;
    t0 = *(uint64_t*)(self + 0x28);
    t1 = *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0xc8);
    alloc = Scaleform_GFx_AS3_Traits_Alloc((uint8_t*)t1);
    if (((uint64_t)alloc != (uint64_t)0)) {
        Scaleform_GFx_AS3_Instance_ctor_InstanceTraits(alloc, (uint8_t*)t1);
        *(uint64_t*)(alloc) = (uint64_t)Scaleform_GFx_AS3_Instances_fl_Domain_vftable;
        t3 = *(uint64_t*)(alloc + 0x28);
        t4 = *(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x80);
        frameAppDomain = Scaleform_GFx_AS3_VM_GetFrameAppDomain((uint8_t*)t4);
        *(uint64_t*)(alloc + 0x40) = (uint64_t)frameAppDomain;
        if (((uint64_t)frameAppDomain != (uint64_t)0)) {
            *(uint32_t*)(frameAppDomain + 0x20) = ((*(uint32_t*)(frameAppDomain + 0x20) + 1) & 0x8fbfffffu);
            v0 = frameAppDomain;
        } else {
            v0 = 0;
        }
        Scaleform_String_ctor_SF_String_2((alloc + 0x48));
        *(uint64_t*)(alloc + 0x50) = (uint64_t)0;
        *(uint64_t*)(alloc + 0x58) = (uint64_t)0;
        *(uint64_t*)(alloc + 0x60) = (uint64_t)0;
        v1 = 0;
        v2 = alloc;
    } else {
        v1 = 0;
        v2 = 0;
    }
    t6 = *(uint64_t*)(result);
    if (((uint64_t)v2 != t6)) {
        if ((t6 != (uint64_t)0)) {
            if (((uint8_t)((uint8_t)t6 & (uint8_t)0x1) != (uint8_t)0x0)) {
                *(uint64_t*)(result) = (t6 + 0xffffffffffffffffull);
            } else {
                if (((*(uint32_t*)((uint8_t*)(uint8_t*)t6 + 0x20) & 0x3fffff) != 0)) {
                    *(uint32_t*)((uint8_t*)(uint8_t*)t6 + 0x20) = (*(uint32_t*)((uint8_t*)(uint8_t*)t6 + 0x20) - 1);
                    Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal((uint8_t*)t6);
                }
            }
        }
        *(uint64_t*)(result) = (uint64_t)v2;
    }
    t7 = *(uint64_t*)(self + 0x28);
    t8 = *(uint64_t*)(result);
    t9 = *(uint64_t*)((uint8_t*)(uint8_t*)t7 + 0x80);
    t10 = *(uint64_t*)((uint8_t*)(uint8_t*)t9 + 0x1a0);
    Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_VMAppDomain_SetPtr((uint8_t*)(t8 + (uint64_t)0x40), (uint8_t*)t10);
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_Domain_currentDomainGet

// @f4 0x1421a4600  Scaleform/gfx/as3/obj/as3_obj_date.cpp:516
// Same code as 0x14019c020 (matched). Original name unknown.
void Scaleform_GFx_AS3_Instances_fl_Date_AS3getDate();

void Scaleform_GFx_AS3_Instances_fl_Date_dateGet(void)
{
    Scaleform_GFx_AS3_Instances_fl_Date_AS3getDate();
    return;
}

// @f4 0x1421a4610  Scaleform/gfx/as3/obj/as3_obj_date.cpp:522
namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_dateSet {
// src: PDB 1.10.155 (names and layouts of this function and its classes)
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl {

class Value;

class Date
{
public:
    int GetLocalTZA(void) const;

    enum DateEntry
    {
    };

    void applyDateArg(enum DateEntry, double, double);
};

void Scaleform_GFx_AS3_Instances_fl_Date_dateSet(Date* object, const Value& result, double value)
{
    double adjusted = value;
    int offset = object->GetLocalTZA();
    object->applyDateArg((enum Date::DateEntry)2, adjusted, (double)offset);
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_dateSet

// @f4 0x1421a4650  Scaleform/gfx/as3/obj/as3_obj_date.cpp:607
namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_dateUTCGet {
// src: PC_PDB_2019 0x1421a4650

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Instances
{
namespace fl
{

// fl::Object is 0x40 bytes of AS3 object internals that this getter does not touch.
class Object
{
public:
    unsigned char m_internals[0x40];
};

class Date : public Object
{
public:
    int LocalTZA;       // 0x40
    bool UseDST;        // 0x44
    double TimeValue;   // 0x48

    static int DateFromTime(double time);

    void dateUTCGet(double& result);
};

void Date::dateUTCGet(double& result)
{
    union
    {
        double   d;
        uint64_t u;
    } bits;
    bits.d = TimeValue;

    const bool isNaN = (bits.u & 0x7ff0000000000000ull) == 0x7ff0000000000000ull &&
                       (bits.u & 0x000fffffffffffffull) != 0;
    result = isNaN ? TimeValue : DateFromTime(TimeValue);
}

} // namespace fl
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_dateUTCGet

// @f4 0x1421a46b0  Scaleform/gfx/as3/obj/as3_obj_date.cpp:613
namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_dateUTCSet {
namespace Scaleform {
namespace GFx {

namespace AS3 {

class Value;

namespace Instances {
namespace fl {

class Date
{
public:
    enum DateEntry { Date_FullYear, Date_Month, Date_Day };

    void applyDateArg(DateEntry entry, double value, double timeZoneOffset);

    void dateUTCSet(const Value& result, double value);
};

// src: STRING "dateUTC" (property setter of the ActionScript class Date)
void Date::dateUTCSet(const Value&, double value)
{
    applyDateArg(Date_Day, value, 0.0);   // no time zone offset: UTC
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_dateUTCSet

// @f4 0x1421a46c0  Scaleform/gfx/as3/obj/as3_obj_date.cpp:692
namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_dayGet {
// Same code as 0x14019c020 (matched). Original name unknown.
void Scaleform_GFx_AS3_Instances_fl_Date_AS3getDay();

void Scaleform_GFx_AS3_Instances_fl_Date_dayGet(void)
{
    Scaleform_GFx_AS3_Instances_fl_Date_AS3getDay();
    return;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_dayGet

// @f4 0x1421a46d0  Scaleform/gfx/as3/obj/as3_obj_date.cpp:698
// Same code as 0x14019c020 (matched). Original name unknown.
void Scaleform_GFx_AS3_Instances_fl_Date_AS3getUTCDay();

void Scaleform_GFx_AS3_Instances_fl_Date_dayUTCGet(void)
{
    Scaleform_GFx_AS3_Instances_fl_Date_AS3getUTCDay();
    return;
}

// @f4 0x1421a46e0  Scaleform/gfx/as3/obj/as3_obj_global.cpp:574
namespace ns_Scaleform_GFx_AS3_Instances_fl_GlobalObjectCPP_decodeURI {
namespace Scaleform {

class MemoryHeap {
public:
    virtual void vf00() = 0;
    virtual void vf01() = 0;
    virtual void vf02() = 0;
    virtual void vf03() = 0;
    virtual void vf04() = 0;
    virtual void vf05() = 0;
    virtual void vf06() = 0;
    virtual void vf07() = 0;
    virtual void vf08() = 0;
    virtual void vf09() = 0;
    virtual void vf10() = 0;
    virtual void vf11() = 0;
    virtual void vf12() = 0;
    virtual void vf13() = 0;
    virtual void vf14() = 0;
    virtual void vf15() = 0;
    virtual void vf16() = 0;
    virtual void vf17() = 0;
    virtual void vf18() = 0;
    virtual void vf19() = 0;
    virtual void vf20() = 0;
    virtual void vf21() = 0;
    virtual void vf22() = 0;
    virtual void vf23() = 0;
    virtual void vf24() = 0;
    virtual void vf25() = 0;
    virtual void vf26() = 0;
    virtual void vf27() = 0;
    virtual void vf28() = 0;
    virtual void vf29() = 0;
    virtual void vf30() = 0;
    virtual void vf31() = 0;
    virtual void vf32() = 0;
    virtual void vf33() = 0;
    virtual void vf34() = 0;
    virtual void vf35() = 0;
    virtual void vf36() = 0;
    virtual void vf37() = 0;
    virtual void vf38() = 0;
    virtual void vf39() = 0;
    virtual void vf40() = 0;
    virtual void vf41() = 0;
    virtual void vf42() = 0;
    virtual void vf43() = 0;
    virtual void vf44() = 0;
    virtual void vf45() = 0;
    virtual void vf46() = 0;
    virtual void vf47() = 0;
    virtual void vf48() = 0;
    virtual void vf49() = 0;
    virtual void vf50() = 0;
    virtual void vf51() = 0;
    virtual void vf52() = 0;
    virtual void vf53() = 0;
    virtual void vf54() = 0;
    virtual void vf55() = 0;
    virtual void vf56() = 0;
    virtual void vf57() = 0;
    virtual void vf58() = 0;
    virtual void vf59() = 0;
    virtual void vf60() = 0;
    virtual void vf61() = 0;
    virtual void vf62() = 0;
    virtual void vf63() = 0;
    virtual void vf64() = 0;
    virtual void vf65() = 0;
    virtual void vf66() = 0;
    virtual void vf67() = 0;
    virtual void vf68() = 0;
    virtual void vf69() = 0;
    virtual void vf70() = 0;
    virtual void vf71() = 0;
    virtual void vf72() = 0;
    virtual void vf73() = 0;
    virtual void vf74() = 0;
    virtual void vf75() = 0;
    virtual void vf76() = 0;
    virtual void vf77() = 0;
    virtual void vf78() = 0;
    virtual void vf79() = 0;
    virtual void vf80() = 0;
    virtual void vf81() = 0;
    virtual void vf82() = 0;
    virtual void vf83() = 0;
    virtual void vf84() = 0;
    virtual void vf85() = 0;
    virtual void vf86() = 0;
    virtual void vf87() = 0;
    virtual void vf88() = 0;
    virtual void vf89() = 0;
    virtual void vf90() = 0;
    virtual void vf91() = 0;
    virtual void vf92() = 0;
    virtual void vf93() = 0;
    virtual void vf94() = 0;
    virtual void vf95() = 0;
    virtual void vf96() = 0;
    virtual void vf97() = 0;
    virtual void vf98() = 0;
    virtual void vf99() = 0;
    virtual void vf100() = 0;
    virtual void vf101() = 0;
    virtual void vf102() = 0;
    virtual void vf103() = 0;
    virtual void vf104() = 0;
    virtual void vf105() = 0;
    virtual void vf106() = 0;
    virtual void vf107() = 0;
    virtual void vf108() = 0;
    virtual void vf109() = 0;
    virtual void vf110() = 0;
    virtual void vf111() = 0;
    virtual void vf112() = 0;
    virtual void vf113() = 0;
    virtual void vf114() = 0;
    virtual void vf115() = 0;
    virtual void vf116() = 0;
    virtual void vf117() = 0;
    virtual void vf118() = 0;
    virtual void vf119() = 0;
    virtual void vf120() = 0;
    virtual void vf121() = 0;
    virtual void vf122() = 0;
    virtual void vf123() = 0;
    virtual void vf124() = 0;
    virtual void vf125() = 0;
    virtual void vf126() = 0;
    virtual void vf127() = 0;
    virtual MemoryHeap* GetHeapByAddress(const void*) = 0;
};
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

class String {
protected:
    struct DataDesc {
        unsigned __int64 Size;
        volatile long RefCount;
        char Data[1];
        unsigned __int64 GetSize() const { return Size & 0x7fffffffffffffffULL; }
    };
    union {
        DataDesc* pData;
        unsigned __int64 HeapTypeBits;
    };
public:
    const char* GetChars() const {
        return (const char*)((uintptr_t)pData & ~(uintptr_t)3) + 0xc;
    }
    unsigned __int64 GetLength() const {
        const DataDesc* d = (const DataDesc*)((uintptr_t)pData & ~(uintptr_t)3);
        return d->Size & 0x7fffffffffffffffULL;
    }
    String() throw();
    ~String() {
        DataDesc* d = (DataDesc*)((uintptr_t)pData & ~(uintptr_t)3);
        if (_InterlockedDecrement(&d->RefCount) == 0) {
            void* alloc = Scaleform_Memory_pGlobalHeap;
            void** vt = *(void***)alloc;
            ((void (*)(void*, void*))vt[0x60 / 8])(alloc, d);
        }
    }
};

namespace GFx {

struct ASStringManager;

struct ASStringNode {
    const char* pData;
    ASStringManager* pManager;
    ASStringNode* pLower;
    unsigned int RefCount;
    unsigned int HashFlags;
    unsigned int Size;

    void AddRef() { ++RefCount; }
    void Release() { if (--RefCount == 0) ReleaseNode(); }
    void ReleaseNode();
};

class ASString {
public:
    ASStringNode* pNode;
    const char* GetChars() const { return pNode->pData; }
    unsigned int GetLength() const { return pNode->Size; }
    ASString(ASStringNode* node) : pNode(node) { pNode->AddRef(); }
    ASString& operator=(const ASString& other) {
        ASStringNode* n = other.pNode;
        n->AddRef();
        ASStringNode* old = pNode;
        if (--old->RefCount == 0) old->ReleaseNode();
        pNode = n;
        return *this;
    }
    ~ASString() { pNode->Release(); }
};

struct ASStringManager {
    ASStringNode* CreateStringNode(const char* chars, size_t length);
};

namespace ASUtils {
namespace AS3 {
bool Unescape(const char* uri, size_t length, Scaleform::String& result, bool useUtf8);
}
}

namespace AS3 {

class VM {
public:
    enum ErrorID {
        eURIError = 0x41c
    };
    struct StringManagerHolder {
        char pad00[0x208];
        ASStringManager* pManager;
    };
    char pad00[0x10];
    StringManagerHolder* pStringState;
    class Error {
    public:
        ErrorID ID;
        ASString Message;
        Error(ErrorID id, VM& vm) throw();
        ~Error() {}
    };
    ASStringManager* GetStringManager() const { return pStringState->pManager; }
    void ThrowURIError(const Error& error) throw();
};

struct Traits {
    char pad00[0x80];
    VM* pVM;
};

namespace Instances {
namespace fl {

class GlobalObjectCPP {
public:
    char pad_00[0x28];
    Traits* pTraits;

    // src: PC_PDB_2019 0x1421a46e0
    void decodeURI(ASString& result, const ASString& uri) throw();
};

void GlobalObjectCPP::decodeURI(ASString& result, const ASString& uri) throw()
{
    Scaleform::String unescapedStr;
    bool ok = ASUtils::AS3::Unescape(uri.GetChars(), uri.GetLength(), unescapedStr, false);
    if (!ok)
    {
        VM* vm = pTraits->pVM;
        vm->ThrowURIError(VM::Error((VM::ErrorID)0x41c, *vm));
    }
    else
    {
        VM* vm = pTraits->pVM;
        ASStringNode* node = vm->GetStringManager()->CreateStringNode(unescapedStr.GetChars(), unescapedStr.GetLength());
        ASString tmp(node);
        result = tmp;
    }
}

} // namespace fl
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_GlobalObjectCPP_decodeURI

// @f4 0x1421a48e0  Scaleform/gfx/as3/obj/as3_obj_date.cpp:873
namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_decodeUTCArgs {
// src: PC_PDB_2019 0x1421a48e0 (function name, class names)
// src: PDB 1.10.155 (parameter and helper names, layouts)
namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            // src: PDB 1.10.155 (member, constructors, destructor, operator bool)
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                CheckResult(const CheckResult& other) : Result(other.Result) {}
                ~CheckResult() {}

                operator bool() const { return Result; }

                bool Result;
            };

            // src: PDB 1.10.155 (size, Convert2Number)
            class Value
            {
            public:
                CheckResult Convert2Number(double& result) const;

                uint8_t unknown000[0x20];
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (decodeUTCArgs, MakeDay, MakeTime, MakeDate, TimeClip)
                    class Date
                    {
                    public:
                        static double decodeUTCArgs(unsigned int argc, const Value* const argv, double tza);

                        static double MakeDay(double yearNumber, double monthNumber, double dayOfMonth);
                        static double MakeTime(double hourPart, double minutePart, double secondPart, double msPart);
                        // a day number and a time of day in milliseconds give one time value
                        static double MakeDate(double dayNumber, double timeOfDay) { return dayNumber * 86400000.0 + timeOfDay; }
                        static double TimeClip(double timeValue);
                    };

                    double Date::decodeUTCArgs(unsigned int argc, const Value* const argv, double tza)
                    {
                        // the numbers stay doubles so that NaN still yields an invalid date
                        double yearArg;
                        if (!argv[0].Convert2Number(yearArg))
                        {
                            return 0;
                        }
                        // two-digit years count from 1900
                        const double yearNumber = (int(yearArg) > 99 || int(yearArg) < 0) ? yearArg : 1900.0 + yearArg;

                        double month;
                        if (!argv[1].Convert2Number(month))
                        {
                            return 0;
                        }

                        double date = 1.0;
                        double hours = 0.0;
                        double minutes = 0.0;
                        double seconds = 0.0;
                        double ms = 0.0;

                        if (argc >= 3)
                        {
                            if (!argv[2].Convert2Number(date))
                            {
                                return 0;
                            }
                        }
                        if (argc >= 4)
                        {
                            if (!argv[3].Convert2Number(hours))
                            {
                                return 0;
                            }
                            hours = int(hours);
                        }
                        if (argc >= 5)
                        {
                            if (!argv[4].Convert2Number(minutes))
                            {
                                return 0;
                            }
                            minutes = int(minutes);
                        }
                        if (argc >= 6)
                        {
                            if (!argv[5].Convert2Number(seconds))
                            {
                                return 0;
                            }
                            seconds = int(seconds);
                        }
                        if (argc >= 7)
                        {
                            if (!argv[6].Convert2Number(ms))
                            {
                                return 0;
                            }
                            ms = int(ms);
                        }

                        return TimeClip(MakeDate(MakeDay(yearNumber, month, date), MakeTime(hours, minutes, seconds, ms)) - tza);
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_decodeUTCArgs

// @f4 0x1421a4ad0  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:4889
namespace ns_Scaleform_GFx_AS3_Classes_fl_XML_defaultSettings {
// Same code as 0x14019c020 (matched). Original name unknown.
void Scaleform_GFx_AS3_Classes_fl_XML_AS3defaultSettings();

void Scaleform_GFx_AS3_Classes_fl_XML_defaultSettings(void)
{
    Scaleform_GFx_AS3_Classes_fl_XML_AS3defaultSettings();
    return;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_XML_defaultSettings

// @f4 0x1421a4ae0  Scaleform/gfx/as3/obj/as3_obj_global.cpp:904
namespace ns_Scaleform_GFx_AS3_Instances_fl_GlobalObjectCPP_describeType {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct GlobalObjectCPP;
struct Object2;
struct Object3;
struct XMLSupport;

struct GlobalObjectCPP
{
    uint8_t pad0[0x28];
    Object2* m28; // +0x28
    void describeType(void* apArg2, void* apArg3);
};

struct Object2
{
    uint8_t pad0[0x80];
    Object3* m80; // +0x80
};

struct Object3
{
    uint8_t pad0[0x38];
    XMLSupport* m38; // +0x38
};

struct XMLSupport
{
    virtual void ForEachChild_GC();
    virtual void vf1();
    virtual void Finalize_GC();
    virtual void vf3();
    virtual void vf4();
    virtual void EqualsXMLList();
    virtual void EqualsQName();
    virtual void Add();
    virtual void ToXMLString();
    virtual void DescribeType(void*, void*, void*);
};


void GlobalObjectCPP::describeType(void* result, void* value)
{
    m28->m80->m38->DescribeType(m28->m80, result, value);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_GlobalObjectCPP_describeType

// @f4 0x1421a4b00  Scaleform/gfx/as3/obj/as3_obj_regexp.cpp:139
namespace ns_Scaleform_GFx_AS3_Instances_fl_RegExp_dotallGet {
    struct RegExp { unsigned char unknown[0x60]; unsigned flags;
    void dotallGet(unsigned char* result) const;
};

void RegExp::dotallGet(unsigned char* result) const
{
    *result = (flags & 0x4u) != 0;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_RegExp_dotallGet

// @f4 0x1421a4be0  Scaleform/gfx/as3/obj/as3_obj_global.cpp:612
// src: PC_PDB_2019 0x1421a4be0 (declaration types; members are read and written at byte offsets)

extern uint64_t Scaleform_Memory_pGlobalHeap;
uint8_t* Scaleform_String_ctor_SF_String_2(uint8_t*);
uint8_t* Scaleform_GFx_ASStringManager_CreateStringNode_char_uint64_2(uint8_t*, uint8_t*, uint64_t);
void Scaleform_GFx_ASStringNode_ReleaseNode(uint8_t*);
void Scaleform_GFx_ASUtils_AS3_EncodeURIComponent(uint8_t*, uint64_t, uint8_t*, bool);

void Scaleform_GFx_AS3_Instances_fl_GlobalObjectCPP_encodeURIComponent(uint8_t* self, uint8_t* result, uint8_t* uri)
{
    uint64_t h8;
    uint64_t t0;
    uint64_t t1;
    uint64_t t2;
    uint64_t t3;
    uint64_t t4;
    uint64_t t5;
    uint8_t* uint;
    uint32_t t7;
    uint64_t t8;
    uint32_t t9;
    uint64_t t10;
    Scaleform_String_ctor_SF_String_2((uint8_t*)&h8);
    Scaleform_GFx_ASUtils_AS3_EncodeURIComponent((uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(uri)), (uint64_t)*(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(uri) + 0x20), (uint8_t*)&h8, true);
    t0 = *(uint64_t*)(self + 0x28);
    t1 = h8;
    t2 = *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x80);
    t3 = *(uint64_t*)((uint8_t*)(uint8_t*)t2 + 0x10);
    t4 = *(uint64_t*)((uint8_t*)(uint8_t*)(t1 & 0xfffffffffffffffcull));
    t5 = *(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x208);
    uint = Scaleform_GFx_ASStringManager_CreateStringNode_char_uint64_2((uint8_t*)t5, (uint8_t*)((t1 & 0xfffffffffffffffcull) + (uint64_t)0xc), (t4 & 0x7fffffffffffffffull));
    *(uint32_t*)(uint + 0x18) = (*(uint32_t*)(uint + 0x18) + 2);
    t7 = *(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(result) + 0x18);
    t8 = *(uint64_t*)(result);
    *(uint32_t*)((uint8_t*)(uint8_t*)t8 + 0x18) = (t7 - 1);
    if (((t7 - 1) == 0)) {
        Scaleform_GFx_ASStringNode_ReleaseNode((uint8_t*)t8);
    }
    *(uint64_t*)(result) = (uint64_t)uint;
    t9 = *(uint32_t*)(uint + 0x18);
    *(uint32_t*)(uint + 0x18) = (t9 - 1);
    if (((t9 - 1) == 0)) {
        Scaleform_GFx_ASStringNode_ReleaseNode(uint);
    }
    t10 = h8;
    if ((_InterlockedDecrement((long*)((uint8_t*)(uint8_t*)(t10 & 0xfffffffffffffffcull) + 0x8)) == 0)) {
        ((void (*)(uint64_t, uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)Scaleform_Memory_pGlobalHeap) + 0x60))(Scaleform_Memory_pGlobalHeap, (uint8_t*)(t10 & 0xfffffffffffffffcull));
    }
}

// @f4 0x1421a4ca0  Scaleform/gfx/as3/obj/as3_obj_error.cpp:66
namespace ns_Scaleform_GFx_AS3_Instances_fl_Error_errorIDGet {
namespace Scaleform {
typedef long SInt32;
namespace GFx {

namespace AS3 {

namespace Instances {
namespace fl {

class Error
{
public:
    void errorIDGet(SInt32& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48;
    SInt32 errorID;
};

// src: STRING "errorID" (property getter of the ActionScript class Error)
void Error::errorIDGet(SInt32& result)
{
    result = errorID;
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Error_errorIDGet

// @f4 0x1421a4e30  Scaleform/gfx/as3/obj/as3_obj_global.cpp:916
namespace ns_Scaleform_GFx_AS3_Instances_fl_GlobalObjectCPP_escapeMultiByte {
namespace Scaleform { namespace GFx {
class ASString;
namespace AS3 {
class VM;
void escapeMultiByteInternal(VM&, ASString&, const ASString&);
}}}
struct Runtime { unsigned char unknown[0x80]; Scaleform::GFx::AS3::VM* vm; };
    struct GlobalObjectCPP { unsigned char unknown[0x28]; Runtime* runtime;
    void escapeMultiByte(Scaleform::GFx::ASString& result, const Scaleform::GFx::ASString& source) const;
};

void GlobalObjectCPP::escapeMultiByte(Scaleform::GFx::ASString& result, const Scaleform::GFx::ASString& value) const
{
    Scaleform::GFx::AS3::escapeMultiByteInternal(*runtime->vm, result, value);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_GlobalObjectCPP_escapeMultiByte

// @f4 0x1421a4e40  Scaleform/gfx/as3/obj/as3_obj_math.cpp:114
namespace ns_Scaleform_GFx_AS3_Classes_fl_Math_exp {
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl {
class Math {
public:
    void floor(double& result, double x);
};
}}}}}

// src: PC_PDB_2019 0x1421a4e40 (identical-code-folded: this body is Math::exp's, the folded symbol carries the name floor)
void Scaleform::GFx::AS3::Classes::fl::Math::floor(double& result, double x) {
    result = ::exp(x);
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_Math_exp

// @f4 0x1421a4e60  Scaleform/gfx/as3/obj/as3_obj_regexp.cpp:149
namespace ns_Scaleform_GFx_AS3_Instances_fl_RegExp_extendedGet {
    struct RegExp { unsigned char unknown[0x60]; unsigned flags;
    void extendedGet(unsigned char* result) const;
};

void RegExp::extendedGet(unsigned char* result) const
{
    *result = (flags & 0x8u) != 0;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_RegExp_extendedGet

// @f4 0x1421a4e80  Scaleform/gfx/as3/obj/as3_obj_math.cpp:120
namespace ns_Scaleform_GFx_AS3_Classes_fl_Math_floor {
void Scaleform_GFx_AS3_Classes_fl_Math_floor(void* pThis, double& result, double x)
{
    result = floor(x);
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_Math_floor

// @f4 0x1421a5260  Scaleform/gfx/as3/obj/as3_obj_string.cpp:1154
// Same code as 0x14019c020 (matched). Original name unknown.
void Scaleform_GFx_AS3_Classes_fl_String_AS3fromCharCode();

void Scaleform_GFx_AS3_Classes_fl_String_fromCharCode(void)
{
    Scaleform_GFx_AS3_Classes_fl_String_AS3fromCharCode();
    return;
}

// @f4 0x1421a5390  Scaleform/gfx/as3/obj/as3_obj_date.cpp:490
namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_fullYearGet {
// Same code as 0x14019c020 (matched). Original name unknown.
void Scaleform_GFx_AS3_Instances_fl_Date_AS3getFullYear();

void Scaleform_GFx_AS3_Instances_fl_Date_fullYearGet(void)
{
    Scaleform_GFx_AS3_Instances_fl_Date_AS3getFullYear();
    return;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_fullYearGet

// @f4 0x1421a53a0  Scaleform/gfx/as3/obj/as3_obj_date.cpp:496
int Scaleform_GFx_AS3_Instances_fl_Date_GetLocalTZA(void* self);
void Scaleform_GFx_AS3_Instances_fl_Date_applyDateArg(void* self, void* unused, double value, double converted);

void Scaleform_GFx_AS3_Instances_fl_Date_fullYearSet(void* self, double value, double second)
{
    int result = Scaleform_GFx_AS3_Instances_fl_Date_GetLocalTZA(self);
    Scaleform_GFx_AS3_Instances_fl_Date_applyDateArg(self, 0, second, (double)result);
}

// @f4 0x1421a53e0  Scaleform/gfx/as3/obj/as3_obj_date.cpp:581
namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_fullYearUTCGet {
// src: PC_PDB_2019 0x1421a53e0

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Instances
{
namespace fl
{

// fl::Object is 0x40 bytes of AS3 object internals that this getter does not touch.
class Object
{
public:
    unsigned char m_internals[0x40];
};

class Date : public Object
{
public:
    int LocalTZA;       // 0x40
    bool UseDST;        // 0x44
    double TimeValue;   // 0x48

    static double YearFromTime(double time);

    void fullYearUTCGet(double& result);
};

void Date::fullYearUTCGet(double& result)
{
    union
    {
        double   d;
        uint64_t u;
    } bits;
    bits.d = TimeValue;

    const bool isNaN = (bits.u & 0x7ff0000000000000ull) == 0x7ff0000000000000ull &&
                       (bits.u & 0x000fffffffffffffull) != 0;
    result = isNaN ? TimeValue : YearFromTime(TimeValue);
}

} // namespace fl
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_fullYearUTCGet

// @f4 0x1421a5430  Scaleform/gfx/as3/obj/as3_obj_date.cpp:587
#pragma push_macro("F4_DATE_DECL")
namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_fullYearUTCSet {
#ifndef F4_DATE_DECL
#define F4_DATE_DECL
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl {
class Date
{
public:
    enum DateEntry { FirstDate = 0 };
    enum TimeEntry { FirstTime = 0 };
    void applyDateArg(DateEntry, double, double);
    void applyTimeArg(TimeEntry, double, double);
};
}}}}}
#endif

void Scaleform_GFx_AS3_Instances_fl_Date_fullYearUTCSet(Scaleform::GFx::AS3::Instances::fl::Date* self, void*, double value)
{
    self->applyDateArg(Scaleform::GFx::AS3::Instances::fl::Date::FirstDate, value, 0.0);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_fullYearUTCSet
#pragma pop_macro("F4_DATE_DECL")

// @f4 0x1421a5560  Scaleform/gfx/as3/obj/as3_obj_global.cpp:854
namespace ns_Scaleform_GFx_AS3_Instances_fl_GlobalObjectCPP_getClassByAlias {
// src: PC_PDB_2019 0x1421a5560

namespace Scaleform {
namespace GFx {

class ASStringNode {
public:
    char pad[0x18];
    unsigned int RefCount;

    void ReleaseNode();
    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }
};

class ASString {
public:
    ASStringNode* pNode;

    ~ASString() {
        pNode->Release();
    }
};

namespace AS3 {

class Class;

template <class T>
class SPtr {
public:
    T* pObject;
};

class FlashUI {
public:
    enum OutputMessageType {
        Output_Warning = 2
    };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* msg) = 0;
};

class VM {
public:
    enum ErrorID {
        e_ClassNotFoundError = 1014
    };

    class Error {
    public:
        ErrorID ID;
        ASString Message;

        Error(ErrorID id, VM& vm);
    };

    char pad_00[0x20];
    FlashUI* pUI;

    FlashUI& GetUI() const { return *pUI; }
    void ThrowReferenceError(const Error& err) throw();
};

class Traits {
public:
    char pad_00[0x80];
    VM* pVM;

    VM& GetVM() const { return *pVM; }
};

namespace Instances {
namespace fl {

class GlobalObjectCPP {
public:
    char pad_00[0x28];
    Traits* pTraits;

    Traits& GetTraits() const { return *pTraits; }
    VM& GetVM() const { return pTraits->GetVM(); }

    void getClassByAlias(SPtr<Class>&, const ASString&);
};

void GlobalObjectCPP::getClassByAlias(SPtr<Class>&, const ASString&)
{
    GetVM().GetUI().Output(FlashUI::Output_Warning, "The method instance::getClassByAlias() is not implemented\n");
    VM& vm = GetVM();
    vm.ThrowReferenceError(VM::Error((VM::ErrorID)0x3f6, vm));
}

} // namespace fl
} // namespace Instances

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_GlobalObjectCPP_getClassByAlias

// @f4 0x1421a5690  Scaleform/gfx/as3/obj/as3_obj_error.cpp:183
namespace ns_Scaleform_GFx_AS3_Classes_fl_Error_getErrorMessage {
// void Scaleform::GFx::AS3::Classes::fl::Error::getErrorMessage(Scaleform::GFx::ASString& result, long index)
// src: PC_PDB_2019 0x1421a5690
namespace Scaleform { namespace GFx {

class ASStringNode
{
public:
    void ReleaseNode();
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    char pad[0x18];
    int RefCount;
};

class ASConstString
{
public:
    ASStringNode* pNode;
};

class ASString : public ASConstString
{
public:
    ~ASString()
    {
        pNode->Release();
    }
};

namespace AS3 {

class Value;

class VM
{
public:
    enum ErrorID { eNotImplementedYetError = 1001 };
    class Error
    {
    public:
        Error(ErrorID id, VM& vm);
        int ID;
        ASString Message;
    };
    void ThrowError(const Error& e) throw(); // VM::ThrowError (records the error in the VM; no C++ exception)
};

class Traits
{
public:
    char pad[0x80];
    VM* pVM;
};

class Class
{
public:
    char pad[0x28];
    Traits* pTraits;
    VM& GetVM() const { return *pTraits->pVM; }
};

namespace Classes { namespace fl {

class Error : public Class
{
public:
    void getErrorMessage(ASString& result, long index);
};

// src: PC_PDB_2019 0x1421a5690
void Error::getErrorMessage(ASString& result, long index)
{
    VM& vm = GetVM();
    vm.ThrowError(VM::Error(VM::eNotImplementedYetError, vm));
}

}}}}}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_Error_getErrorMessage

// @f4 0x1421a5750  Scaleform/gfx/as3/obj/as3_obj_global.cpp:951
namespace ns_Scaleform_GFx_AS3_Instances_fl_GlobalObjectCPP_getQualifiedSuperclassName {
namespace Scaleform {
namespace GFx {

class ASStringManager;

// src: RTTI and string node reference counting
struct ASStringNode {
    const char* pData;
    ASStringManager* pManager;
    ASStringNode* pLower;
    unsigned RefCount;
    unsigned HashFlags;

    void ReleaseNode();
};

// src: string assignment signature
class ASString {
public:
    ~ASString()
    {
        ASStringNode* node = pNode;
        if (--node->RefCount == 0)
            node->ReleaseNode();
    }

private:
    ASStringNode* pNode;
};

namespace AS3 {

class Object;
class VM;
class Value;
class VMAbcFile;

// src: trait virtual methods and superclass lookup
class Traits {
public:
    enum QNameFormat { qnfWithColons };

    virtual ~Traits();
    virtual void ForEachChild_GC() const;
    virtual void Finalize_GC();
    virtual unsigned GetFixedMemSize() const;
    virtual ASString GetName() const;
    virtual ASString GetQualifiedName(QNameFormat format) const;

    // Members preceding the VM and parent are unused here.
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    VM* pVM;
    VMAbcFile* pFile;
    const Traits* pParent;
};

extern "C" const Traits& Scaleform_GFx_AS3_VM_GetInstanceTraits(const VM* vm, const Value& value);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* value);

// src: value layout and assignment and release signatures
class Value {
public:
    void Assign(const ASString& string) throw();

    void SetNull()
    {
        const unsigned long flags = Flags;
        if (static_cast<int>(flags & KindMask) > LastTrivialKind) {
            if (static_cast<unsigned char>(flags >> WeakRefShift) & 1)
                ReleaseWeakRef();
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
        }

        VU nullValue;
        nullValue.pObject = nullptr;
        Flags = (Flags & ~KindMask) | KindObject;
        value = nullValue;
    }

private:
    void ReleaseWeakRef();

    // src: value kind and weak reference flag encoding
    enum {
        KindMask = 0x1f,
        LastTrivialKind = 9,
        KindObject = 12,
        WeakRefShift = 9
    };

    union VU {
        Object* pObject;
        struct {
            const void* pCode;
            Object* pReceiver;
        } closure;
    };

    unsigned long Flags;
    uintptr_t Bonus;
    VU value;
};

namespace Instances {
namespace fl {

// src: global object layout and access to the instance traits
class GlobalObjectCPP {
public:
    void getQualifiedSuperclassName(Value& result, const Value& value);

private:
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    const Traits* pTraits;
};

// src: PC_PDB_2019 0x1421a5750
void GlobalObjectCPP::getQualifiedSuperclassName(Value& result, const Value& value)
{
    const VM* vm = pTraits->pVM;
    const Traits& traits = Scaleform_GFx_AS3_VM_GetInstanceTraits(vm, value);
    const Traits* parent = traits.pParent;
    if (parent) {
        result.Assign(parent->GetQualifiedName(Traits::qnfWithColons));
        return;
    }
    result.SetNull();
}

}  // namespace fl
}  // namespace Instances
}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_GlobalObjectCPP_getQualifiedSuperclassName

// @f4 0x1421a57f0  Scaleform/gfx/as3/obj/as3_obj_error.cpp:72
namespace ns_Scaleform_GFx_AS3_Instances_fl_Error_getStackTrace {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform { namespace GFx {

struct ASStringNode
{
    uint8_t unknown000[0x18];
    int32_t refCount;

    void ReleaseNode();
};

struct ASString
{
    ASStringNode* node;
};

}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl {

struct Wrapper
{
    uint8_t unknown000[0x10];
    Scaleform::GFx::ASStringNode* unknown010;
};

struct Source
{
    uint8_t unknown000[0x10];
    Wrapper* unknown010;
};

struct Holder
{
    uint8_t unknown000[0x80];
    Source* unknown080;
};

struct Error
{
    uint8_t unknown000[0x28];
    Holder* unknown028;
};

void Scaleform_GFx_AS3_Instances_fl_Error_getStackTrace(Error* object, Scaleform::GFx::ASString& result)
{
    Holder* holder = object->unknown028;
    Source* source = holder->unknown080;
    Wrapper* wrapper = source->unknown010;
    Scaleform::GFx::ASStringNode* replacement = wrapper->unknown010;
    ++replacement->refCount;
    Scaleform::GFx::ASStringNode* previous = result.node;
    if (--previous->refCount == 0)
        previous->ReleaseNode();
    result.node = replacement;
}

}}}}}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Error_getStackTrace

// @f4 0x1421a5840  Scaleform/gfx/as3/obj/as3_obj_global.cpp:962
namespace ns_Scaleform_GFx_AS3_Instances_fl_GlobalObjectCPP_getTimer {
struct GlobalObjectCPP;
struct Object2;
struct Object3;
struct Object4;
struct MovieImpl;
struct Object6;

struct GlobalObjectCPP
{
    uint8_t pad0[0x28];
    Object2* m28; // +0x28
    void getTimer(Object6* apArg2);
};

struct Object2
{
    uint8_t pad0[0x80];
    Object3* m80; // +0x80
};

struct Object3
{
    uint8_t pad0[0x2d0];
    Object4* m2d0; // +0x2d0
};

struct Object4
{
    uint8_t pad0[0x10];
    MovieImpl* m10; // +0x10
};

struct MovieImpl
{
    virtual void vf0();
    virtual void GetMovieDef();
    virtual void GetCurrentFrame();
    virtual void HasLooped();
    virtual void GotoFrame();
    virtual void GotoLabeledFrame();
    virtual void SetPlayState();
    virtual void GetPlayState();
    virtual void IsValid();
    virtual void SetVisible();
    virtual void GetVisible();
    virtual int GetASTimerMs(void*);
};

struct Object6
{
    int m0; // +0x0
};


void GlobalObjectCPP::getTimer(Object6* result)
{
    result->m0 = m28->m80->m2d0->m10->GetASTimerMs(result);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_GlobalObjectCPP_getTimer

// @f4 0x1421a5870  Scaleform/gfx/as3/obj/as3_obj_regexp.cpp:87
namespace ns_Scaleform_GFx_AS3_Instances_fl_RegExp_globalGet {
namespace Scaleform {
namespace GFx {

namespace AS3 {

namespace Instances {
namespace fl {

class RegExp
{
public:
    void globalGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50;
    bool global;
};

// src: STRING "global" (property getter of the ActionScript class RegExp)
void RegExp::globalGet(bool& result)
{
    result = global;
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_RegExp_globalGet

// @f4 0x1421a58a0  Scaleform/gfx/as3/obj/as3_obj_date.cpp:529
namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_hoursGet {
// Same code as 0x14019c020 (matched). Original name unknown.
void Scaleform_GFx_AS3_Instances_fl_Date_AS3getHours();

void Scaleform_GFx_AS3_Instances_fl_Date_hoursGet(void)
{
    Scaleform_GFx_AS3_Instances_fl_Date_AS3getHours();
    return;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_hoursGet

// @f4 0x1421a58b0  Scaleform/gfx/as3/obj/as3_obj_date.cpp:535
int Scaleform_GFx_AS3_Instances_fl_Date_GetLocalTZA(void* self);
void Scaleform_GFx_AS3_Instances_fl_Date_applyTimeArg(void* self, void* unused, double value, double converted);

void Scaleform_GFx_AS3_Instances_fl_Date_hoursSet(void* self, double value, double second)
{
    int result = Scaleform_GFx_AS3_Instances_fl_Date_GetLocalTZA(self);
    Scaleform_GFx_AS3_Instances_fl_Date_applyTimeArg(self, 0, second, (double)result);
}

// @f4 0x1421a58f0  Scaleform/gfx/as3/obj/as3_obj_date.cpp:620
namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_hoursUTCGet {
// Same code as 0x14019c020 (matched). Original name unknown.
void Scaleform_GFx_AS3_Instances_fl_Date_AS3getUTCHours();

void Scaleform_GFx_AS3_Instances_fl_Date_hoursUTCGet(void)
{
    Scaleform_GFx_AS3_Instances_fl_Date_AS3getUTCHours();
    return;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_hoursUTCGet

// @f4 0x1421a5900  Scaleform/gfx/as3/obj/as3_obj_date.cpp:626
#pragma push_macro("F4_DATE_DECL")
namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_hoursUTCSet {
#ifndef F4_DATE_DECL
#define F4_DATE_DECL
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl {
class Date
{
public:
    enum DateEntry { FirstDate = 0 };
    enum TimeEntry { FirstTime = 0 };
    void applyDateArg(DateEntry, double, double);
    void applyTimeArg(TimeEntry, double, double);
};
}}}}}
#endif

void Scaleform_GFx_AS3_Instances_fl_Date_hoursUTCSet(Scaleform::GFx::AS3::Instances::fl::Date* self, void*, double value)
{
    self->applyTimeArg(Scaleform::GFx::AS3::Instances::fl::Date::FirstTime, value, 0.0);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_hoursUTCSet
#pragma pop_macro("F4_DATE_DECL")

// @f4 0x1421a5910  Scaleform/gfx/as3/obj/as3_obj_regexp.cpp:97
namespace ns_Scaleform_GFx_AS3_Instances_fl_RegExp_ignoreCaseGet {
struct RegExp
{
    unsigned char unknown[0x60];
    unsigned char value;
    void ignoreCaseGet(unsigned char* result) const;
};

void RegExp::ignoreCaseGet(unsigned char* result) const
{
    *result = value & 1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_RegExp_ignoreCaseGet

// @f4 0x1421a5930  Scaleform/gfx/as3/obj/as3_obj_date.cpp:1326
namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_Parser_interpretDateString {
// src: PC_PDB_2019 0x1421a5930 (function name, class names)
// src: PDB 1.10.155 (parameter names, StringType values, the day and month name tables)
namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            namespace Instances
            {
                namespace fl
                {
                    extern const char* Scaleform_GFx_AS3_Instances_fl_Date_DayNames[7];    // Date::DayNames (src: PDB 1.10.155)
                    extern const char* Scaleform_GFx_AS3_Instances_fl_Date_MonthNames[12];   // Date::MonthNames (src: PDB 1.10.155)

                    // src: PDB 1.10.155 (Parser, StringType, interpretDateString)
                    class Date
                    {
                    public:
                        class Parser
                        {
                        public:
                            enum StringType
                            {
                                String_Invalid = 0,
                                String_Month = 1,
                                String_WeekDay = 2,
                                String_GMT = 3,
                                String_UTC = 4,
                                String_AM = 5,
                                String_PM = 6
                            };

                        private:
                            static StringType interpretDateString(const char* str, __int64 length, int* index);
                        };
                    };

                    Date::Parser::StringType Date::Parser::interpretDateString(const char* str, __int64 length, int* index)
                    {
                        // "AM" and "PM"
                        if (length == 2)
                        {
                            if (str[1] == 'M')
                            {
                                if (str[0] == 'A')
                                {
                                    return String_AM;
                                }
                                if (str[0] == 'P')
                                {
                                    return String_PM;
                                }
                            }
                        }

                        // every other word is three letters long
                        if (length != 3)
                        {
                            return String_Invalid;
                        }
                        if (!memcmp(str, "GMT", 3))
                        {
                            return String_GMT;
                        }
                        if (!memcmp(str, "UTC", 3))
                        {
                            return String_UTC;
                        }

                        int i;
                        for (i = 0; i < 7; i++)
                        {
                            if (!memcmp(str, Scaleform_GFx_AS3_Instances_fl_Date_DayNames[i], 3))
                            {
                                *index = i;
                                return String_WeekDay;
                            }
                        }
                        for (i = 0; i < 12; i++)
                        {
                            if (!memcmp(str, Scaleform_GFx_AS3_Instances_fl_Date_MonthNames[i], 3))
                            {
                                *index = i;
                                return String_Month;
                            }
                        }
                        return String_Invalid;
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_Parser_interpretDateString

// @f4 0x1421a5a60  Scaleform/gfx/as3/obj/as3_obj_global.cpp:626
namespace ns_Scaleform_GFx_AS3_Instances_fl_GlobalObjectCPP_isFinite {
namespace Scaleform {
namespace GFx {

namespace AS3 {

// The bits of a floating point number.
inline uint64_t BitsOf(double number)
{
    union
    {
        double asDouble;
        uint64_t asBits;
    };
    asDouble = number;
    return asBits;
}
const uint64_t ExponentMask = 0x7FF0000000000000ui64;
const uint64_t FractionMask = 0x000FFFFFFFFFFFFFui64;

namespace Instances {
namespace fl {

class GlobalObjectCPP
{
public:
    void isFinite(bool& result, double value);
};

// src: STRING "isFinite" (method of the ActionScript class GlobalObjectCPP)
void GlobalObjectCPP::isFinite(bool& result, double n)
{
    result = (BitsOf(n) & ExponentMask) != ExponentMask;
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_GlobalObjectCPP_isFinite

// @f4 0x1421a5a90  Scaleform/gfx/as3/obj/as3_obj_global.cpp:620
namespace ns_Scaleform_GFx_AS3_Instances_fl_GlobalObjectCPP_isNaN {
namespace Scaleform {
namespace GFx {

namespace AS3 {

// True when the bits of a number stand for "not a number".
inline bool IsNaN(double number)
{
    union
    {
        double asDouble;
        uint64_t asBits;
    };
    asDouble = number;
    return (asBits & 0x7FF0000000000000ui64) == 0x7FF0000000000000ui64 && (asBits & 0x000FFFFFFFFFFFFFui64) != 0;
}

namespace Instances {
namespace fl {

class GlobalObjectCPP
{
public:
    void isNaN(bool& result, double value);
};

// src: STRING "isNaN" (method of the ActionScript class GlobalObjectCPP)
void GlobalObjectCPP::isNaN(bool& result, double n)
{
    result = IsNaN(n);
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_GlobalObjectCPP_isNaN

// @f4 0x1421a5d00  Scaleform/gfx/as3/obj/as3_obj_regexp.cpp:117
namespace ns_Scaleform_GFx_AS3_Instances_fl_RegExp_lastIndexGet {
struct RegExp
{
    unsigned char unknown[0x5c];
    unsigned value;
    void lastIndexGet(unsigned* result) const;
};

void RegExp::lastIndexGet(unsigned* result) const
{
    *result = value;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_RegExp_lastIndexGet

// @f4 0x1421a5d10  Scaleform/gfx/as3/obj/as3_obj_regexp.cpp:127
namespace ns_Scaleform_GFx_AS3_Instances_fl_RegExp_lastIndexSet {
namespace Scaleform {
typedef long SInt32;
namespace GFx {

namespace AS3 {

class Value;

namespace Instances {
namespace fl {

class RegExp
{
public:
    void lastIndexSet(const Value& result, SInt32 value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50;
    uint32_t unk58;
    SInt32 lastIndex;
};

// src: STRING "lastIndex" (property setter of the ActionScript class RegExp)
void RegExp::lastIndexSet(const Value&, SInt32 i)
{
    lastIndex = i;
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_RegExp_lastIndexSet

// @f4 0x1421a5d20  Scaleform/gfx/as3/obj/as3_obj_function.cpp:476
namespace ns_Scaleform_GFx_AS3_Instances_ThunkFunction_length {
namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo {
    void* Method;
    void* Name;
    void* NamespaceName;
    void* Unk18;
    uint64_t Packed;
    unsigned GetArgNum() const
    {
        unsigned n = (unsigned)((Packed >> 9) & 0xfff);
        if (n == 0xfff)
            n = (unsigned)((Packed >> 6) & 7);
        return n;
    }
};

class Value {
public:
    enum KindType { kUndefined, kBoolean, kInt, kUInt, kNumber, kThunk, k6, k7, k8, kNamespace };
    union VU {
        int32_t VInt;
        uint32_t VUInt;
        const ThunkInfo* pThunk;
        struct { void* _1; void* _2; } VS;
    };

    Value(const ThunkInfo& t) : Flags(5), Bonus(0)
    {
        value.pThunk = &t;
    }
    ~Value() { Release(); }

    void SetUInt32(uint32_t v)
    {
        Release();
        Flags = (Flags & ~0x1fu) | 3u;
        VU tmp;
        tmp.VUInt = v;
        value = tmp;
    }

    signed char GetKind() const { return (signed char)(Flags & 0x1f); }
    static bool IsWeakRef(unsigned long f) { return ((f >> 9) & 1) != 0; }
    void Release()
    {
        const unsigned long f = Flags;
        if ((KindType)(f & 0x1f) > kNamespace) {
            if (IsWeakRef(f))
                ReleaseWeakRef();
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal();
        }
    }

    unsigned long Flags;
    void* Bonus;
    VU value;

private:
    void ReleaseWeakRef() throw();
    void Scaleform_GFx_AS3_Value_ReleaseInternal() throw();
};

namespace Instances {

class ThunkFunction {
public:
    void length(Value& result, unsigned argc, const Value* argv);
    char pad[0x48];
    const ThunkInfo& Thunk;
};

// src: PC_PDB_2019 0x1421a5d20
void ThunkFunction::length(Value& result, unsigned argc, const Value* argv)
{
    Value v(Thunk);
    result.SetUInt32(Thunk.GetArgNum());
}

} } } }
}   // namespace ns_Scaleform_GFx_AS3_Instances_ThunkFunction_length

// @f4 0x1421a5df0  Scaleform/gfx/as3/obj/as3_obj_array.cpp:1044
// src: PC_PDB_2019 0x1421a5df0
// Scaleform::GFx::AS3::Instances::fl::Array::lengthGet(unsigned long& result)
// The element count is the 32-bit value at offset 0x40 of the object.

void Scaleform_GFx_AS3_Instances_fl_Array_lengthGet_ulong(char* self, unsigned long& result)
{
    result = *reinterpret_cast<unsigned long*>(self + 0x40);
}

// @f4 0x1421a5e00  Scaleform/gfx/as3/obj/as3_obj_function.cpp:292
namespace ns_Scaleform_GFx_AS3_Instances_FunctionBase_lengthGet {
struct FunctionBase;
struct Object2;

struct FunctionBase
{
    virtual void ForEachChild_GC();
    virtual void vf1();
    virtual void Finalize_GC();
    virtual void SetProperty();
    virtual void GetProperty();
    virtual void GetDynamicProperty();
    virtual void HasProperty();
    virtual void GetDescendants();
    virtual void DeleteProperty();
    virtual void Call();
    virtual void ExecutePropertyUnsafe();
    virtual void AS3Constructor();
    virtual void Construct();
    virtual void InitInstance();
    virtual void AddDynamicSlotValuePair();
    virtual void GetNextPropertyName();
    virtual void GetNextDynPropIndex();
    virtual void GetNextPropertyValue();
    virtual void FindDynamicSlot();
    virtual void InitializeOnDemand();
    virtual void ExecuteUnsafe();
    virtual void Execute();
    virtual int GetMaxParamNum(void*);
    void lengthGet(Object2* apArg2);
};

struct Object2
{
    int m0; // +0x0
};


void FunctionBase::lengthGet(Object2* result)
{
    result->m0 = GetMaxParamNum(result);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_FunctionBase_lengthGet

// @f4 0x1421a5e20  Scaleform/gfx/as3/obj/as3_obj_function.cpp:618
namespace ns_Scaleform_GFx_AS3_InstanceTraits_MethodInd_lengthGet {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/AS3_Obj_All.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1421a5e20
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
namespace Scaleform {
struct AtomicOpsRawBase
{
};
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
};
template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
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
struct ListNode
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH     : AllocatorBaseGH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    UPInt   GetSize()       const       { return Data.Size;  }
    const ValueType& operator [] (UPInt index) const
    {
        return Data.Data[index];
    }
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, SID>, SizePolicy> >
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
template<typename T>
class ConstructorPagedMovCC : public ConstructorMov<T>
{
};
template<typename T, int SID> struct AllocatorPagedCC : AllocatorBaseLH<SID>, ConstructorPagedMovCC<T> {};
template<class T, int PageSh, int PtrPoolInc, class Allocator>
class ArrayPagedBase : public Allocator
{
};
template<typename T, int PageSh=6, int PtrPoolInc=64, int SID=Stat_Default_Mem>
class ArrayPagedCC :
    public ArrayPagedBase<T, PageSh, PtrPoolInc, AllocatorPagedCC<T, SID> >
{
};
}
namespace Scaleform {
class String
{
protected:
    struct DataDesc
    {
    };
    union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    };
};
class StringDataPtr
{
protected:
    const char* pStr;
    UPInt       Size;
};
}
namespace Scaleform {
template<class C>
class FixedSizeHash
{
};
template<class C, class HashF>
class HashsetEntry
{
};
template<class C, class HashF>
class HashsetCachedEntry
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         int SID = Stat_Default_Mem,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetLH : public HashSet<C, HashF, AltHashF, AllocatorLH<C, SID>, Entry>
{
};
template<class C, class HashF = FixedSizeHash<C>,
                  class AltHashF = HashF,
                  int SID = Stat_Default_Mem >
class HashSetUncachedLH : public HashSet<C, HashF, AltHashF, AllocatorLH<C, SID>, HashsetEntry<C, HashF> >
{
};
template<class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF
    {
    };
    struct NodeAltHashF
    {
    };
};
template<class C, class HashF>
class HashsetCachedNodeEntry
{
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         class Allocator = AllocatorGH<C>,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF>,
         class Container =  HashSet<HashNode, typename HashNode::NodeHashF,
             typename HashNode::NodeAltHashF, Allocator,
             Entry> >
class Hash
{
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         int SID = Stat_Default_Mem,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class HashLH
    : public Hash<C, U, HashF, AllocatorLH<C, SID>, HashNode, Entry>
{
};
}
namespace Scaleform {
class RefCountImplCore
{
protected:
    int    RefCount;
public:
     virtual ~RefCountImplCore();
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountVImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline C* operator -> ()  const        { return pObject; }
};
}
namespace Scaleform { namespace GFx {
enum StatMovieView
{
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
struct ASStringNode
{
};
struct ASStringNodeHolder
{
};
class ASConstString : protected ASStringNodeHolder
{
};
class ASString : public ASConstString
{
};
template<class C>
class ASStringNodeHashFunc
{
};
template<class Builtin_Type, unsigned Builtin_Count>
class ASStringBuiltinManagerT
{
};
}}
namespace Scaleform { namespace GFx { namespace AS3 {
enum BuiltinType
{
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
    : public ASStringBuiltinManagerT<BuiltinType, AS3BuiltinConst_Count_>
{
};
}}}
namespace Scaleform
{
enum { Mem_Stat = GFx::StatMV_VM };
}
namespace Scaleform { namespace GFx { namespace AS3
{
class Object;
class Class;
class VM;
class VMAppDomain;
template <typename T>
class SPtr
{
public:
    typedef T       ObjType;
public:
    operator ObjType*() const
    {
        return pObject;
    }
private:
    mutable ObjType* pObject;
};
namespace ClassTraits
{
    class Traits;
}
namespace Abc
{
    enum NamespaceKind
    {
        NS_Undefined = -1,
        NS_Public,
        NS_Protected,
        NS_StaticProtected,
        NS_Private,
        NS_Explicit,
        NS_PackageInternal
    };
    typedef SInt32 SInd;
    class MiInd
    {
    public:
        explicit MiInd(SInd ind = -1) : Ind(ind) {}
    public:
        SInd Get() const
        {
            return Ind;
        }
    private:
        SInd    Ind;
    };
    class MbiInd
    {
    };
}
}}}
namespace Scaleform { namespace Render {
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
{
};
}}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform { namespace GFx { namespace AS3
{
class Traits;
class WeakProxy;
namespace Instances
{
    class Function;
    class ThunkFunction;
}
namespace Instances {
    namespace fl
    {
        class GlobalObject;
        class Namespace;
    }
}
namespace InstanceTraits
{
    class Traits;
}
struct ThunkInfo
{
};
class Value
{
public:
    typedef Double Number;
    enum KindType
    {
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
public:
    void SetUInt32(UInt32 v)
    {
        Release();
        SetKind(kUInt);
        value = v;
    }
public:
    Object* GetClosure() const
    {
        return value.VS._2.VObj;
    }
    inline
    const Traits& GetTraits() const
    {
        return value.GetTraits();
    }
public:
    bool IsWeakRef() const { return (Flags & weakRefMask) != 0; }
public:
    enum { kindMask = 0x1F, valueTypeMask = 0x60, valueTypeOffset = 5, withMask = 0x100, weakRefMask = 0x200, artClassMask = 0x400, superCallMask = 0x800 };
    inline
    KindType GetKind() const
    {
        return static_cast<KindType>(Flags & kindMask);
    }
    Abc::MiInd GetMethodInfoInd() const
    {
        return Abc::MiInd(static_cast<SInt32>(value));
    }
public:
    static bool IsMethodInd(const KindType k) { return k == kMethodInd; }
    bool IsMethodInd() const { return IsMethodInd(GetKind()); }
    static bool IsRefCounted(const KindType k) { return k > kClassTraits; }
    bool IsRefCounted() const { return IsRefCounted(GetKind()); }
private:
    void ReleaseInternal();
    void ReleaseWeakRef();
    inline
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
private:
    inline
    void SetKind(KindType v)
    {
        Flags = (Flags & ~kindMask) | (static_cast<UInt32>(v));
    }
private:
    union Extra
    {
        Extra() : pWeakProxy(0) {}
        Extra(WeakProxy* v) : pWeakProxy(v) {}
        WeakProxy* pWeakProxy;
    };
    union V1U
    {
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
        VU(Object* p, const ThunkInfo& f)
        {
            VS._2.VObj = p;
            VS._1.VThunk = &f;
        }
        VU(Object* p, SInt32 v)
        {
            VS._2.VObj = p;
            VS._1.VInt = v;
        }
        VU(SInt32 v, const Traits& tr)
        {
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
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat = Stat_Default_Mem>
class RefCountBaseGC : public NewOverrideBase<Stat>
{
public:
    typedef class RefCountCollector<Stat> Collector;
    typedef void (*GcOp)(Collector* prcc, const RefCountBaseGC<Stat>** pchild );
private:
    union
    {
        mutable Collector*            _pRCC;
        mutable UPInt                 pRCCRaw;
    };
    union
    {
        mutable const RefCountBaseGC* pNext;
        mutable const RefCountBaseGC* pNextRoot;
    };
    union
    {
        mutable const RefCountBaseGC* pPrev;
        mutable const RefCountBaseGC* pPrevRoot;
    };
    mutable UInt32                    RefCount;
private:
    virtual void ForEachChild_GC(Collector* prcc, GcOp op) const = 0;
protected:
    virtual ~RefCountBaseGC();
    virtual void Finalize_GC() ;
};
template <int Stat = Stat_Default_Mem>
class RefCountCollector : public RefCountBase<RefCountCollector<Stat>, Stat>
{
};
typedef RefCountBaseGC<Mem_Stat> GASRefCountBaseType;
class GASRefCountBase : public GASRefCountBaseType
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc
{
class NamespaceInfo
{
private:
    NamespaceKind   Kind;
    StringDataPtr   NameURI;
};
class NamespaceSetInfo
{
};
enum MultinameKindBits
{
    MN_NS_Mask      = 0x03,
    MN_NS_Qualified = 0x00,
    MN_NS_Runtime   = 0x01,
    MN_NS_Multi     = 0x02,
    MN_NameLate     = 0x04,
    MN_Attr         = 0x08
};
class Multiname
{
};
class StringView
{
};
class ConstPool : public NewOverrideBase<StatMV_VM_AbcConstPool_Mem>
{
public:
    typedef ArrayLH_POD<SInt32, StatMV_VM_AbcConstPool_Mem> IntType;
    typedef ArrayLH_POD<UInt32, StatMV_VM_AbcConstPool_Mem> UIntType;
    typedef ArrayLH<Multiname, StatMV_VM_AbcConstPool_Mem> MultinamesType;
    typedef ArrayLH<StringView, StatMV_VM_AbcConstPool_Mem> StringsType;
    typedef ArrayLH<NamespaceInfo, StatMV_VM_AbcConstPool_Mem> NamespaceType;
    typedef ArrayLH_POD<NamespaceSetInfo, StatMV_VM_AbcConstPool_Mem> NamespaceSetType;
private:
    UInt32              DoubleCount;
    const UInt8*        Doubles;
    IntType             ConstInt;
    UIntType            ConstUInt;
    StringsType         ConstStr;
    NamespaceType       ConstNamespace;
    NamespaceSetType    const_ns_set;
    MultinamesType      const_multiname;
    const NamespaceInfo any_namespace;
};
}}}}
namespace Scaleform { namespace GFx { namespace AS3
{
    class VMAbcFile;
}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc
{
class MethodBodyInfo;
class MethodInfo : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
public:
    UPInt GetParamCount() const
    {
        return ParamTypes.GetSize();
    }
public:
    UInt8                   Flags;
    SInd                    RetTypeInd;
    SInd                    MethodBodyInfoInd;
    ArrayLH_POD<unsigned, StatMV_VM_AbcFile_Mem>   ParamTypes;
};
class MethodTable : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
public:
    const MethodInfo& Get(Abc::MiInd ind) const
    {
        return *Info[ind.Get()];
    }
private:
    ArrayLH_POD<MethodInfo*, StatMV_VM_AbcFile_Mem> Info;
};
class TraitInfo : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
};
class TraitTable : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
};
class HasTraits : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
};
class HasCode : public HasTraits
{
};
class Instance : public HasCode
{
};
class StaticInfo : public HasCode
{
};
class ClassInfo : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
};
class ClassTable : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
};
class MethodBodyTable : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
};
class File : public NewOverrideBase<StatMV_VM_AbcFile_Mem>, public RefCountImpl
{
public:
    const MethodTable& GetMethods() const
    {
        return Methods;
    }
private:
    UInt32          DataSize;
    String          Source;
    UInt16          MinorVersion;
    ConstPool       Const_Pool;
    MethodTable     Methods;
};
}}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class SlotInfo
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class NamespaceSet : public GASRefCountBase
{
};
class Object : public GASRefCountBase
{
public:
    struct DynAttrsKey
    {
        struct HashFunctor
        {
        };
    };
public:
    const Traits& GetTraits() const
    {
        return *pTraits;
    }
private:
    SPtr<Traits>    pTraits;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class ASStringNodePtrHashFunc
{
};
class Slots
{
};
namespace Instances
{
    namespace fl
    {
        class GlobalObjectScript;
    }
}
class Traits : public GASRefCountBase, public Slots
{
public:
    virtual bool IsGlobal() const;
public:
    enum QNameFormat { qnfWithColons, qnfWithDot };
    virtual ASString GetName() const = 0;
    virtual ASString GetQualifiedName(QNameFormat f = qnfWithColons) const = 0;
public:
    virtual unsigned GetFixedMemSize() const;
public:
    virtual VMAbcFile* GetFilePtr() const;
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
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace InstanceTraits
{
    class Traits : public AS3::Traits
    {
    };
    class CTraits : public Traits
    {
    };
}
class Instance : public AS3::Object
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    class Object : public Instance
    {
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace InstanceTraits
{
    class MethodInd : public CTraits
    {
    public:
        static void lengthGet(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
    };
}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class VSBase
{
public:
    typedef Value ValueType;
};
class ValueStack : public VSBase
{
};
class VRFBase
{
};
class ValueRegisterFile : public VRFBase
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
template<class C, int SID = Stat_Default_Mem>
class AbcMultinameHash
{
};
class VMFile : public GASRefCountBase
{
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
class VMAbcFile : public VMFile
{
public:
    const Abc::MethodTable&     GetMethods() const    { return File->GetMethods(); }
private:
    Ptr<Abc::File>  File;
};
class CallFrame : public NewOverrideBase<StatMV_VM_CallFrame_Mem>
{
};
class VM : public NewOverrideBase<StatMV_VM_VM_Mem>
{
};
}}}
namespace Scaleform {
struct MemPoolImmediateFree
{
};
template <UPInt N = 512, UPInt A = sizeof(void*), class AFP = MemPoolImmediateFree>
class StackMemPool : AFP
{
};
}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    class GlobalObject : public Instances::fl::Object
    {
    };
    struct ConstStringKey
    {
    };
    class ConstStringHashFn
    {
    };
}}
namespace InstanceTraits { namespace fl
{
    class GlobalObject : public CTraits
    {
    };
}}
}}}
namespace Scaleform { namespace Render {
struct MeshStagingNode : public ListNode<MeshStagingNode>
{
};
}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace InstanceTraits
{
    void MethodInd::lengthGet(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned , const Value* )
    {
        (ti);(vm);
        const Abc::MiInd ind(_this.GetMethodInfoInd());
        const AS3::Traits& tr = (_this.IsMethodInd() ? _this.GetTraits() : _this.GetClosure()->GetTraits());
        if (tr.GetFilePtr() == 0)
            return;
        const VMAbcFile& file = *tr.GetFilePtr();
        const Abc::MethodInfo& mi = file.GetMethods().Get(ind);
        result.SetUInt32(static_cast<UInt32>(mi.GetParamCount()));
    }
}
}}}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_MethodInd_lengthGet

// @f4 0x1421a5ed0  Scaleform/gfx/as3/obj/as3_obj_function.cpp:566
namespace ns_Scaleform_GFx_AS3_InstanceTraits_Thunk_lengthGet {
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(void*);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseWeakRef(void*);

namespace Scaleform {
namespace GFx {
namespace AS3 {

struct Blob {
    unsigned char pad[0x20];
    uint64_t length;
};

union VU {
    const Blob* blob;
    uint32_t i;
    unsigned char raw[16];
    struct { uint32_t v; unsigned char rest[12]; } s;
};

struct Value {
    union {
        unsigned long Flags;
        struct {
            unsigned long Type : 5;
            unsigned long Padding : 4;
            unsigned long Weak : 1;
            unsigned long Other : 22;
        } bits;
    };
    unsigned char Extra[8];
    VU value;
};

struct ThunkInfo {
    unsigned char pad[48];
};

struct VM {
    unsigned char pad[720];
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

using namespace Scaleform::GFx::AS3;

void Scaleform_GFx_AS3_InstanceTraits_Thunk_lengthGet(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                   unsigned int formal, const Value* args)
{
    uint64_t bits = _this.value.blob->length;
    unsigned int n = (unsigned int)((bits >> 9) & 0xfff);
    if (n == 0xfff)
        n = (unsigned int)((bits >> 6) & 7);

    unsigned int flags = result.Flags;
    if ((int)(flags & 0x1fu) > 9) {
        if ((unsigned char)(flags >> 9) & 1u)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(&result);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(&result);
    }
    result.Flags &= ~0x1fu;
    result.Flags |= 3u;

    VU tmp;
    tmp.s.v = n;
    result.value = tmp;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_Thunk_lengthGet

// @f4 0x1421a5f50  Scaleform/gfx/as3/obj/as3_obj_function.cpp:662
namespace ns_Scaleform_GFx_AS3_InstanceTraits_VTableInd_lengthGet {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/AS3_Obj_All.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1421a5f50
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
namespace Scaleform {
struct AtomicOpsRawBase
{
};
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
};
template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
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
struct ListNode
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH     : AllocatorBaseGH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    UPInt   GetSize()       const       { return Data.Size;  }
    const ValueType& operator [] (UPInt index) const
    {
        return Data.Data[index];
    }
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, SID>, SizePolicy> >
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
template<typename T>
class ConstructorPagedMovCC : public ConstructorMov<T>
{
};
template<typename T, int SID> struct AllocatorPagedCC : AllocatorBaseLH<SID>, ConstructorPagedMovCC<T> {};
template<class T, int PageSh, int PtrPoolInc, class Allocator>
class ArrayPagedBase : public Allocator
{
};
template<typename T, int PageSh=6, int PtrPoolInc=64, int SID=Stat_Default_Mem>
class ArrayPagedCC :
    public ArrayPagedBase<T, PageSh, PtrPoolInc, AllocatorPagedCC<T, SID> >
{
};
}
namespace Scaleform {
class String
{
protected:
    struct DataDesc
    {
    };
    union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    };
};
class StringDataPtr
{
protected:
    const char* pStr;
    UPInt       Size;
};
}
namespace Scaleform {
template<class C>
class FixedSizeHash
{
};
template<class C, class HashF>
class HashsetEntry
{
};
template<class C, class HashF>
class HashsetCachedEntry
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         int SID = Stat_Default_Mem,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetLH : public HashSet<C, HashF, AltHashF, AllocatorLH<C, SID>, Entry>
{
};
template<class C, class HashF = FixedSizeHash<C>,
                  class AltHashF = HashF,
                  int SID = Stat_Default_Mem >
class HashSetUncachedLH : public HashSet<C, HashF, AltHashF, AllocatorLH<C, SID>, HashsetEntry<C, HashF> >
{
};
template<class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF
    {
    };
    struct NodeAltHashF
    {
    };
};
template<class C, class HashF>
class HashsetCachedNodeEntry
{
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         class Allocator = AllocatorGH<C>,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF>,
         class Container =  HashSet<HashNode, typename HashNode::NodeHashF,
             typename HashNode::NodeAltHashF, Allocator,
             Entry> >
class Hash
{
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         int SID = Stat_Default_Mem,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class HashLH
    : public Hash<C, U, HashF, AllocatorLH<C, SID>, HashNode, Entry>
{
};
}
namespace Scaleform {
class RefCountImplCore
{
protected:
    int    RefCount;
public:
     virtual ~RefCountImplCore();
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountVImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline C* operator -> ()  const        { return pObject; }
};
}
namespace Scaleform { namespace GFx {
enum StatMovieView
{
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
struct ASStringNode
{
};
struct ASStringNodeHolder
{
};
class ASConstString : protected ASStringNodeHolder
{
};
class ASString : public ASConstString
{
};
template<class C>
class ASStringNodeHashFunc
{
};
template<class Builtin_Type, unsigned Builtin_Count>
class ASStringBuiltinManagerT
{
};
}}
namespace Scaleform { namespace GFx { namespace AS3 {
enum BuiltinType
{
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
    : public ASStringBuiltinManagerT<BuiltinType, AS3BuiltinConst_Count_>
{
};
}}}
namespace Scaleform
{
enum { Mem_Stat = GFx::StatMV_VM };
}
namespace Scaleform { namespace GFx { namespace AS3
{
class Object;
class Class;
class VM;
class VMAppDomain;
template <typename T>
class SPtr
{
public:
    typedef T       ObjType;
public:
    operator ObjType*() const
    {
        return pObject;
    }
private:
    mutable ObjType* pObject;
};
namespace ClassTraits
{
    class Traits;
}
namespace Abc
{
    enum NamespaceKind
    {
        NS_Undefined = -1,
        NS_Public,
        NS_Protected,
        NS_StaticProtected,
        NS_Private,
        NS_Explicit,
        NS_PackageInternal
    };
    typedef SInt32 SInd;
    class MiInd
    {
    public:
        explicit MiInd(SInd ind = -1) : Ind(ind) {}
    public:
        SInd Get() const
        {
            return Ind;
        }
    private:
        SInd    Ind;
    };
    class MbiInd
    {
    };
}
}}}
namespace Scaleform { namespace Render {
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
{
};
}}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform { namespace GFx { namespace AS3
{
class Traits;
class WeakProxy;
namespace Instances
{
    class Function;
    class ThunkFunction;
}
namespace Instances {
    namespace fl
    {
        class GlobalObject;
        class Namespace;
    }
}
namespace InstanceTraits
{
    class Traits;
}
struct ThunkInfo
{
};
class Value
{
public:
    typedef Double Number;
    enum KindType
    {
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
public:
    void SetUInt32(UInt32 v)
    {
        Release();
        SetKind(kUInt);
        value = v;
    }
public:
    Object* GetClosure() const
    {
        return value.VS._2.VObj;
    }
    inline
    const Traits& GetTraits() const
    {
        return value.GetTraits();
    }
public:
    bool IsWeakRef() const { return (Flags & weakRefMask) != 0; }
public:
    enum { kindMask = 0x1F, valueTypeMask = 0x60, valueTypeOffset = 5, withMask = 0x100, weakRefMask = 0x200, artClassMask = 0x400, superCallMask = 0x800 };
    inline
    KindType GetKind() const
    {
        return static_cast<KindType>(Flags & kindMask);
    }
    Abc::MiInd GetMethodInfoInd() const
    {
        return Abc::MiInd(static_cast<SInt32>(value));
    }
    SInt32 GetVTableInd() const
    {
        return value;
    }
public:
    static bool IsVTableInd(const KindType k) { return k == kVTableInd; }
    bool IsVTableInd() const { return IsVTableInd(GetKind()); }
    static bool IsRefCounted(const KindType k) { return k > kClassTraits; }
    bool IsRefCounted() const { return IsRefCounted(GetKind()); }
private:
    void ReleaseInternal();
    void ReleaseWeakRef();
    inline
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
private:
    inline
    void SetKind(KindType v)
    {
        Flags = (Flags & ~kindMask) | (static_cast<UInt32>(v));
    }
private:
    union Extra
    {
        Extra() : pWeakProxy(0) {}
        Extra(WeakProxy* v) : pWeakProxy(v) {}
        WeakProxy* pWeakProxy;
    };
    union V1U
    {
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
        VU(Object* p, const ThunkInfo& f)
        {
            VS._2.VObj = p;
            VS._1.VThunk = &f;
        }
        VU(Object* p, SInt32 v)
        {
            VS._2.VObj = p;
            VS._1.VInt = v;
        }
        VU(SInt32 v, const Traits& tr)
        {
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
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class AbsoluteIndex
{
public:
    explicit AbsoluteIndex(SPInt ind)
    : Index(ind)
    {
    }
public:
    UInt32 Get() const
    {
        return static_cast<UInt32>(Index);
    }
protected:
    SPInt Index;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat = Stat_Default_Mem>
class RefCountBaseGC : public NewOverrideBase<Stat>
{
public:
    typedef class RefCountCollector<Stat> Collector;
    typedef void (*GcOp)(Collector* prcc, const RefCountBaseGC<Stat>** pchild );
private:
    union
    {
        mutable Collector*            _pRCC;
        mutable UPInt                 pRCCRaw;
    };
    union
    {
        mutable const RefCountBaseGC* pNext;
        mutable const RefCountBaseGC* pNextRoot;
    };
    union
    {
        mutable const RefCountBaseGC* pPrev;
        mutable const RefCountBaseGC* pPrevRoot;
    };
    mutable UInt32                    RefCount;
private:
    virtual void ForEachChild_GC(Collector* prcc, GcOp op) const = 0;
protected:
    virtual ~RefCountBaseGC();
    virtual void Finalize_GC() ;
};
template <int Stat = Stat_Default_Mem>
class RefCountCollector : public RefCountBase<RefCountCollector<Stat>, Stat>
{
};
typedef RefCountBaseGC<Mem_Stat> GASRefCountBaseType;
class GASRefCountBase : public GASRefCountBaseType
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc
{
class NamespaceInfo
{
private:
    NamespaceKind   Kind;
    StringDataPtr   NameURI;
};
class NamespaceSetInfo
{
};
enum MultinameKindBits
{
    MN_NS_Mask      = 0x03,
    MN_NS_Qualified = 0x00,
    MN_NS_Runtime   = 0x01,
    MN_NS_Multi     = 0x02,
    MN_NameLate     = 0x04,
    MN_Attr         = 0x08
};
class Multiname
{
};
class StringView
{
};
class ConstPool : public NewOverrideBase<StatMV_VM_AbcConstPool_Mem>
{
public:
    typedef ArrayLH_POD<SInt32, StatMV_VM_AbcConstPool_Mem> IntType;
    typedef ArrayLH_POD<UInt32, StatMV_VM_AbcConstPool_Mem> UIntType;
    typedef ArrayLH<Multiname, StatMV_VM_AbcConstPool_Mem> MultinamesType;
    typedef ArrayLH<StringView, StatMV_VM_AbcConstPool_Mem> StringsType;
    typedef ArrayLH<NamespaceInfo, StatMV_VM_AbcConstPool_Mem> NamespaceType;
    typedef ArrayLH_POD<NamespaceSetInfo, StatMV_VM_AbcConstPool_Mem> NamespaceSetType;
private:
    UInt32              DoubleCount;
    const UInt8*        Doubles;
    IntType             ConstInt;
    UIntType            ConstUInt;
    StringsType         ConstStr;
    NamespaceType       ConstNamespace;
    NamespaceSetType    const_ns_set;
    MultinamesType      const_multiname;
    const NamespaceInfo any_namespace;
};
}}}}
namespace Scaleform { namespace GFx { namespace AS3
{
    class VMAbcFile;
}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc
{
class MethodBodyInfo;
class MethodInfo : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
public:
    UPInt GetParamCount() const
    {
        return ParamTypes.GetSize();
    }
public:
    UInt8                   Flags;
    SInd                    RetTypeInd;
    SInd                    MethodBodyInfoInd;
    ArrayLH_POD<unsigned, StatMV_VM_AbcFile_Mem>   ParamTypes;
};
class MethodTable : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
public:
    const MethodInfo& Get(Abc::MiInd ind) const
    {
        return *Info[ind.Get()];
    }
private:
    ArrayLH_POD<MethodInfo*, StatMV_VM_AbcFile_Mem> Info;
};
class TraitInfo : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
};
class TraitTable : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
};
class HasTraits : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
};
class HasCode : public HasTraits
{
};
class Instance : public HasCode
{
};
class StaticInfo : public HasCode
{
};
class ClassInfo : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
};
class ClassTable : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
};
class MethodBodyTable : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
};
class File : public NewOverrideBase<StatMV_VM_AbcFile_Mem>, public RefCountImpl
{
public:
    const MethodTable& GetMethods() const
    {
        return Methods;
    }
private:
    UInt32          DataSize;
    String          Source;
    UInt16          MinorVersion;
    ConstPool       Const_Pool;
    MethodTable     Methods;
};
}}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class VTable;
class SlotInfo
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class NamespaceSet : public GASRefCountBase
{
};
class Object : public GASRefCountBase
{
public:
    Traits& GetTraits()
    {
        return *pTraits;
    }
private:
    SPtr<Traits>    pTraits;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class ASStringNodePtrHashFunc
{
};
class Slots
{
};
namespace Instances
{
    namespace fl
    {
        class GlobalObjectScript;
    }
}
class Traits : public GASRefCountBase, public Slots
{
public:
    virtual bool IsGlobal() const;
public:
    enum QNameFormat { qnfWithColons, qnfWithDot };
    virtual ASString GetName() const = 0;
    virtual ASString GetQualifiedName(QNameFormat f = qnfWithColons) const = 0;
public:
    virtual unsigned GetFixedMemSize() const;
public:
    VTable& GetVT() const;
    virtual VMAbcFile* GetFilePtr() const;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace InstanceTraits
{
    class Traits : public AS3::Traits
    {
    };
    class CTraits : public Traits
    {
    };
}
class Instance : public AS3::Object
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    class Object : public Instance
    {
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace InstanceTraits
{
    class VTableInd : public CTraits
    {
    public:
        static void lengthGet(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
    };
}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class VSBase
{
};
class ValueStack : public VSBase
{
};
class VRFBase
{
};
class ValueRegisterFile : public VRFBase
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
template<class C, int SID = Stat_Default_Mem>
class AbcMultinameHash
{
};
class VMFile : public GASRefCountBase
{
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
class VMAbcFile : public VMFile
{
public:
    const Abc::MethodTable&     GetMethods() const    { return File->GetMethods(); }
private:
    Ptr<Abc::File>  File;
};
class CallFrame : public NewOverrideBase<StatMV_VM_CallFrame_Mem>
{
};
class VM : public NewOverrideBase<StatMV_VM_VM_Mem>
{
};
}}}
namespace Scaleform {
struct MemPoolImmediateFree
{
};
template <UPInt N = 512, UPInt A = sizeof(void*), class AFP = MemPoolImmediateFree>
class StackMemPool : AFP
{
};
}
namespace Scaleform { namespace GFx { namespace AS3
{
class VTable : public NewOverrideBase<StatMV_VM_VTable_Mem>
{
public:
    const Value& GetRaw(AbsoluteIndex ind) const
    {
        return VTMethods[ind.Get()];
    }
private:
    typedef ArrayLH<Value, StatMV_VM_VTable_Mem>    MethodsT;
    Traits*         pTraits;
    MethodsT        VTMethods;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    class GlobalObject : public Instances::fl::Object
    {
    };
    struct ConstStringKey
    {
    };
    class ConstStringHashFn
    {
    };
}}
namespace InstanceTraits { namespace fl
{
    class GlobalObject : public CTraits
    {
    };
}}
}}}
namespace Scaleform { namespace Render {
struct MeshStagingNode : public ListNode<MeshStagingNode>
{
};
}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace InstanceTraits
{
    void VTableInd::lengthGet(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned , const Value* )
    {
        (ti);(vm);
        const SInt32 vt_ind = _this.GetVTableInd();
        const AS3::Traits& tr = (_this.IsVTableInd() ? _this.GetTraits() : _this.GetClosure()->GetTraits());
        const Value& real_value = tr.GetVT().GetRaw(AbsoluteIndex(vt_ind));
        const Abc::MiInd method_ind(real_value.GetMethodInfoInd());
        if (tr.GetFilePtr() == 0)
            return;
        const VMAbcFile& file = *tr.GetFilePtr();
        const Abc::MethodInfo& mi = file.GetMethods().Get(method_ind);
        result.SetUInt32(static_cast<UInt32>(mi.GetParamCount()));
    }
}
}}}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_VTableInd_lengthGet

// @f4 0x1421a6020  Scaleform/gfx/as3/obj/as3_obj_array.cpp:1050
namespace ns_Scaleform_GFx_AS3_Instances_fl_Array_lengthSet {
namespace Scaleform { namespace GFx { namespace AS3 { namespace Impl {
class SparseArray { public: void Resize(uint64_t); };
}}}}
struct ArrayOwner { unsigned char unknown[0x40]; Scaleform::GFx::AS3::Impl::SparseArray array; };

void Scaleform_GFx_AS3_Instances_fl_Array_lengthSet(ArrayOwner* self, void*, unsigned long newLength)
{
    self->array.Resize(newLength);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Array_lengthSet

// @f4 0x1421a64f0  Scaleform/gfx/as3/obj/as3_obj_qname.cpp:62
namespace ns_Scaleform_GFx_AS3_Instances_fl_QName_localNameGet {
struct ASStringNode
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int32_t refCount;
};

struct QName
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    ASStringNode* target;
    void localNameGet(ASStringNode** slot);
};

void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* object);

void QName::localNameGet(ASStringNode** result)
{
    ASStringNode* incoming = target;
    ++incoming->refCount;

    ASStringNode* previous = *result;
    if (--previous->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(previous);

    *result = incoming;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_QName_localNameGet

// @f4 0x1421a6690  Scaleform/gfx/as3/obj/as3_obj_date.cpp:568
namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_millisecondsGet {
// Same code as 0x14019c020 (matched). Original name unknown.
void Scaleform_GFx_AS3_Instances_fl_Date_AS3getMilliseconds();

void Scaleform_GFx_AS3_Instances_fl_Date_millisecondsGet(void)
{
    Scaleform_GFx_AS3_Instances_fl_Date_AS3getMilliseconds();
    return;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_millisecondsGet

// @f4 0x1421a66a0  Scaleform/gfx/as3/obj/as3_obj_date.cpp:574
int Scaleform_GFx_AS3_Instances_fl_Date_GetLocalTZA(void* self);
void Scaleform_GFx_AS3_Instances_fl_Date_applyTimeArg(void*,void*,double,double);

void Scaleform_GFx_AS3_Instances_fl_Date_millisecondsSet(void* self, double a, double b)
{
    int count = Scaleform_GFx_AS3_Instances_fl_Date_GetLocalTZA(self);
    Scaleform_GFx_AS3_Instances_fl_Date_applyTimeArg(self, (void*)3, b, (double)count);
}

// @f4 0x1421a66e0  Scaleform/gfx/as3/obj/as3_obj_date.cpp:659
namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_millisecondsUTCGet {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern double real_408f400000000000;

double fmod_2(double value, double modulus);

class Date
{
public:
    void millisecondsUTCGet(double& result);

    uint8_t unknown000[0x48];
    double unknown048;
};

void Date::millisecondsUTCGet(double& result)
{
    double value = unknown048;
    uint64_t bits;
    memcpy(&bits, &value, sizeof(bits));
    if ((bits & 0x7ff0000000000000ULL) == 0x7ff0000000000000ULL && (bits & 0xfffffffffffffULL) != 0)
    {
        result = value;
        return;
    }
    value = fmod_2(value, real_408f400000000000);
    if (0.0 > value)
        value += real_408f400000000000;
    result = value;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_millisecondsUTCGet

// @f4 0x1421a6750  Scaleform/gfx/as3/obj/as3_obj_date.cpp:665
#pragma push_macro("F4_DATE_DECL")
namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_millisecondsUTCSet {
#ifndef F4_DATE_DECL
#define F4_DATE_DECL
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl {
class Date
{
public:
    enum DateEntry { FirstDate = 0, LastDate = 3 };
    enum TimeEntry { FirstTime = 0, LastTime = 3 };
    void applyDateArg(DateEntry, double, double);
    void applyTimeArg(TimeEntry, double, double);
};
}}}}}
#endif

void Scaleform_GFx_AS3_Instances_fl_Date_millisecondsUTCSet(Scaleform::GFx::AS3::Instances::fl::Date* self, void*, double value)
{
    self->applyTimeArg(static_cast<Scaleform::GFx::AS3::Instances::fl::Date::TimeEntry>(3), value, 0.0);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_millisecondsUTCSet
#pragma pop_macro("F4_DATE_DECL")

// @f4 0x1421a68a0  Scaleform/gfx/as3/obj/as3_obj_date.cpp:542
namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_minutesGet {
// Same code as 0x14019c020 (matched). Original name unknown.
void Scaleform_GFx_AS3_Instances_fl_Date_AS3getMinutes();

void Scaleform_GFx_AS3_Instances_fl_Date_minutesGet(void)
{
    Scaleform_GFx_AS3_Instances_fl_Date_AS3getMinutes();
    return;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_minutesGet

// @f4 0x1421a68b0  Scaleform/gfx/as3/obj/as3_obj_date.cpp:548
namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_minutesSet {
// src: PDB 1.10.155 (names and layouts of this function and its classes)
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl {

class Value;

class Date
{
public:
    int GetLocalTZA(void) const;
    enum TimeEntry;
    void applyTimeArg(TimeEntry entry, double first, double second);
    void minutesSet(const Value& result, double value);
};

} } } } }

void Scaleform::GFx::AS3::Instances::fl::Date::minutesSet(const Value& result, double value)
{
    int localTZA = GetLocalTZA();
    applyTimeArg(TimeEntry(1), value, static_cast<double>(localTZA));
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_minutesSet

// @f4 0x1421a68f0  Scaleform/gfx/as3/obj/as3_obj_date.cpp:633
// Same code as 0x14019c020 (matched). Original name unknown.
void Scaleform_GFx_AS3_Instances_fl_Date_AS3getUTCMinutes();

void Scaleform_GFx_AS3_Instances_fl_Date_minutesUTCGet(void)
{
    Scaleform_GFx_AS3_Instances_fl_Date_AS3getUTCMinutes();
    return;
}

// @f4 0x1421a6900  Scaleform/gfx/as3/obj/as3_obj_date.cpp:639
#pragma push_macro("F4_DATE_DECL")
namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_minutesUTCSet {
#ifndef F4_DATE_DECL
#define F4_DATE_DECL
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl {
class Date
{
public:
    enum DateEntry { FirstDate = 0, LastDate = 3 };
    enum TimeEntry { FirstTime = 0, LastTime = 3 };
    void applyDateArg(DateEntry, double, double);
    void applyTimeArg(TimeEntry, double, double);
};
}}}}}
#endif

void Scaleform_GFx_AS3_Instances_fl_Date_minutesUTCSet(Scaleform::GFx::AS3::Instances::fl::Date* self, void*, double value)
{
    self->applyTimeArg(static_cast<Scaleform::GFx::AS3::Instances::fl::Date::TimeEntry>(1), value, 0.0);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_minutesUTCSet
#pragma pop_macro("F4_DATE_DECL")

// @f4 0x1421a6910  Scaleform/gfx/as3/obj/as3_obj_date.cpp:503
namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_monthGet {
// Same code as 0x14019c020 (matched). Original name unknown.
void Scaleform_GFx_AS3_Instances_fl_Date_AS3getMonth();

void Scaleform_GFx_AS3_Instances_fl_Date_monthGet(void)
{
    Scaleform_GFx_AS3_Instances_fl_Date_AS3getMonth();
    return;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_monthGet

// @f4 0x1421a6920  Scaleform/gfx/as3/obj/as3_obj_date.cpp:509
namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_monthSet {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{

struct Value;

namespace Instances
{
namespace fl
{

enum DateEntry
{
    DateEntry_Month = 1
};

struct Date
{
    int GetLocalTZA() const;
    void applyDateArg(DateEntry entry, double value, double localTZA);
    void monthSet(Value const& result, double value);
};

}
}
}
}
}

int Scaleform_GFx_AS3_Instances_fl_Date_GetLocalTZA(void* obj);
void Scaleform_GFx_AS3_Instances_fl_Date_applyDateArg(void* obj, int entry, double value, double localTZA);

// src: PC_PDB_2019 0x1421a6920
void Scaleform::GFx::AS3::Instances::fl::Date::monthSet(Scaleform::GFx::AS3::Value const& result, double value)
{
    int localTZA = Scaleform_GFx_AS3_Instances_fl_Date_GetLocalTZA(this);
    Scaleform_GFx_AS3_Instances_fl_Date_applyDateArg(this, 1, value, static_cast<double>(localTZA));
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_monthSet

// @f4 0x1421a6960  Scaleform/gfx/as3/obj/as3_obj_date.cpp:594
namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_monthUTCGet {
// src: PC_PDB_2019 0x1421a6960

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Instances
{
namespace fl
{

// fl::Object is 0x40 bytes of AS3 object internals that this getter does not touch.
class Object
{
public:
    unsigned char m_internals[0x40];
};

class Date : public Object
{
public:
    int LocalTZA;       // 0x40
    bool UseDST;        // 0x44
    double TimeValue;   // 0x48

    static int MonthFromTime(double time);

    void monthUTCGet(double& result);
};

void Date::monthUTCGet(double& result)
{
    union
    {
        double   d;
        uint64_t u;
    } bits;
    bits.d = TimeValue;

    const bool isNaN = (bits.u & 0x7ff0000000000000ull) == 0x7ff0000000000000ull &&
                       (bits.u & 0x000fffffffffffffull) != 0;
    result = isNaN ? TimeValue : MonthFromTime(TimeValue);
}

} // namespace fl
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_monthUTCGet

// @f4 0x1421a69c0  Scaleform/gfx/as3/obj/as3_obj_date.cpp:600
#pragma push_macro("F4_DATE_DECL")
namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_monthUTCSet {
#ifndef F4_DATE_DECL
#define F4_DATE_DECL
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl {
class Date
{
public:
    enum DateEntry { FirstDate = 0, LastDate = 3 };
    enum TimeEntry { FirstTime = 0, LastTime = 3 };
    void applyDateArg(DateEntry, double, double);
    void applyTimeArg(TimeEntry, double, double);
};
}}}}}
#endif

void Scaleform_GFx_AS3_Instances_fl_Date_monthUTCSet(Scaleform::GFx::AS3::Instances::fl::Date* self, void*, double value)
{
    self->applyDateArg(static_cast<Scaleform::GFx::AS3::Instances::fl::Date::DateEntry>(1), value, 0.0);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_monthUTCSet
#pragma pop_macro("F4_DATE_DECL")

// @f4 0x1421a69d0  Scaleform/gfx/as3/obj/as3_obj_regexp.cpp:107
namespace ns_Scaleform_GFx_AS3_Instances_fl_RegExp_multilineGet {
    struct RegExp { unsigned char unknown[0x60]; unsigned flags;
    void multilineGet(unsigned char* result) const;
};

void RegExp::multilineGet(unsigned char* result) const
{
    *result = (flags & 0x2u) != 0;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_RegExp_multilineGet

// @f4 0x1421a6b40  Scaleform/gfx/as3/obj/as3_obj_regexp.cpp:340
namespace ns_Scaleform_GFx_AS3_Instances_fl_RegExp_optionFlagsGet {
extern "C" char str_empty[];
extern "C" char str_g[];
extern "C" char str_i_2[];
extern "C" char str_m[];
extern "C" char str_s_6[];
extern "C" char str_x[];

namespace Scaleform {
namespace GFx {

class ASString {
public:
    const char* m_data;
    void Append(const char* text, unsigned __int64 length);
};

namespace AS3 {
namespace Instances {
namespace fl {

class Object {
public:
    char m_unknown[0x58];
    bool IsGlobal;
    char m_pad[7];
    unsigned int OptionFlags;
};

class RegExp : public Object {
};

// src: PC_PDB_2019 0x1421a6b40
ASString* Scaleform_GFx_AS3_Instances_fl_RegExp_optionFlagsGet(RegExp* self, ASString* result) {
    char* owner = *(char**)((char*)self + 0x28);
    char* holder = *(char**)(owner + 0x80);
    char* table = *(char**)(holder + 0x10);
    char* data = *(char**)(table + 0x208) + 0x40;
    result->m_data = data;
    ++*(int*)(data + 0x18);

    const char* text = self->IsGlobal ? str_g : str_empty;
    result->Append(text, strlen(text));

    text = (self->OptionFlags & 1) ? str_i_2 : str_empty;
    result->Append(text, strlen(text));

    unsigned char low = (unsigned char)(self->OptionFlags >> 1);
    text = (low & 1) ? str_m : str_empty;
    result->Append(text, strlen(text));

    low = (unsigned char)(self->OptionFlags >> 2);
    text = (low & 1) ? str_s_6 : str_empty;
    result->Append(text, strlen(text));

    low = (unsigned char)(self->OptionFlags >> 3);
    text = (low & 1) ? str_x : str_empty;
    result->Append(text, strlen(text));

    return result;
}

}}}}}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_RegExp_optionFlagsGet

// @f4 0x1421a6c90  Scaleform/gfx/as3/obj/as3_obj_domain.cpp:76
namespace ns_Scaleform_GFx_AS3_Instances_fl_Domain_parentDomainGet {
namespace Scaleform {

template <typename T>
class Pickable {
public:
    T* pV;
    Pickable() : pV(0) {}
    explicit Pickable(T* p) : pV(p) {}
};

namespace GFx {
namespace AS3 {

class VMAppDomain;

template <int Stat>
class RefCountBaseGC {
public:
    void* vftable;
    uint64_t pad08[3];
    mutable uint32_t RefCount;

    void Release() const {
        if ((RefCount & 0x3fffff) != 0) {
            --RefCount;
            ReleaseInternal();
        }
    }

private:
    void ReleaseInternal() const;
};

template <typename T>
class SPtr {
public:
    T* pObject;

    SPtr<T>& SetPtr(T* p);

    void Release() {
        if (pObject) {
            if (reinterpret_cast<uintptr_t>(pObject) & 1) {
                pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
            } else {
                pObject->Release();
            }
        }
    }

    SPtr<T>& operator=(T* p) {
        if (pObject != p) {
            Release();
            pObject = p;
        }
        return *this;
    }

    SPtr<T>& Pick(Pickable<T> p) {
        if (p.pV != pObject) {
            Release();
            pObject = p.pV;
        }
        return *this;
    }
};

namespace Instances {
namespace fl {
class Domain;
}
}

namespace InstanceTraits {
namespace fl {
class Domain {
public:
    static Pickable<Instances::fl::Domain> MakeInstance(Domain& t);
};
}
}

namespace Instances {
namespace fl {

class Domain : public RefCountBaseGC<328> {
public:
    InstanceTraits::fl::Domain* pTraits;
    uint64_t pad30[2];
    SPtr<VMAppDomain> VMDomain;

    void parentDomainGet(SPtr<Domain>& result);
};

}  // namespace fl
}  // namespace Instances
}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

Scaleform::GFx::AS3::VMAppDomain* Scaleform_GFx_AS3_VMAppDomain_GetParent(Scaleform::GFx::AS3::VMAppDomain* domain);

// src: PC_PDB_2019 0x1421a6c90
void Scaleform::GFx::AS3::Instances::fl::Domain::parentDomainGet(
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Domain>& result) {
    VMAppDomain* parent = Scaleform_GFx_AS3_VMAppDomain_GetParent(VMDomain.pObject);
    if (!parent) {
        result = 0;
        return;
    }

    result.Pick(InstanceTraits::fl::Domain::MakeInstance(*pTraits));
    result.pObject->VMDomain.SetPtr(parent);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Domain_parentDomainGet

// @f4 0x1421a6ed0  Scaleform/gfx/as3/obj/as3_obj_global.cpp:632
namespace ns_Scaleform_GFx_AS3_Instances_fl_GlobalObjectCPP_parseInt {
namespace Scaleform { namespace GFx {

// Reference counted string node behind ASString. // src: PDB 1.10.155
class ASStringNode
{
public:
    const char* pData;          // 0x00
    void* pManager;             // 0x08
    ASStringNode* pLower;       // 0x10
    unsigned int RefCount;      // 0x18
    unsigned int HashFlags;     // 0x1c
    unsigned int Size;          // 0x20

    void ReleaseNode();
};

// Constant string node holder. // src: PDB 1.10.155
class ASStringNodeHolder
{
public:
    ASStringNode* pNode;
};

// 8 byte string handle. // src: PDB 1.10.155
class ASString
{
public:
    ASStringNode* pNode;
};

namespace NumberUtil {
    double POSITIVE_INFINITY();
    double StringToInt(const char* pstr, unsigned long size, long radix, unsigned long* pOffset);
}

namespace AS3 {

// Outcome of a value conversion. // src: PDB 1.10.155
class CheckResult
{
public:
    bool Result;

    CheckResult() : Result(false) {}
    CheckResult(const CheckResult& other) : Result(other.Result) {}
};

class VM;
class Traits;

// 65 builtin strings, index 16 holds the empty string. // src: PDB 1.10.155
class StringManager
{
public:
    ASStringNodeHolder Builtins[65];
};

// Script virtual machine. // src: PDB 1.10.155
class VM
{
public:
    void* __vftable;                        // 0x00
    bool Initialized;                       // 0x08
    bool InDestructor;                      // 0x09
    bool LoadingAbcFile;                    // 0x0a
    char gap_0b[5];
    StringManager* StringManagerRef;        // 0x10
};

// Traits every object points at, pVM sits at 0x80. // src: reasoned
class Traits
{
public:
    char gap_00[0x80];
    VM* pVM;                                // 0x80
};

template<class T>
class SPtr
{
public:
    T* pObject;
};

// AS3 value: 32 bytes, type tag, weak reference and the payload. // src: PDB 1.10.155
class Value
{
public:
    union Extra
    {
        void* pWeakProxy;
    };

    union V1U
    {
        bool VBool;
        int VInt;
        unsigned int VUInt;
        void* VObject;
        Scaleform::GFx::ASStringNode* VStr;
    };

    union V2U
    {
        void* VObject;
        const void* pTraits;
    };

    struct VStruct
    {
        V1U _1;
        V2U _2;
    };

    union VU
    {
        double VNumber;
        VStruct VS;
    };

    unsigned int Flags;     // 0x00
    Extra Bonus;            // 0x08
    VU value;               // 0x10

    Value();
    Value(double number);

    CheckResult Convert2String(Scaleform::GFx::ASString& str) const;
    CheckResult Convert2Int32(long& value) const;
    void Assign(const Value& other);
};

// Value::ReleaseWeakRef // src: PC_PDB_2019 0x1420c6b30
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Value* pValue);

// Value::ReleaseInternal // src: PC_PDB_2019 0x1420c6890
void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* pValue);

inline Value::Value() : Flags(0)
{
    Bonus.pWeakProxy = nullptr;
    value.VS._1.VObject = nullptr;
    value.VS._2.VObject = nullptr;
}

inline Value::Value(double number) : Flags(4)
{
    Bonus.pWeakProxy = nullptr;
    value.VNumber = number;
}

namespace Instances { namespace fl {

// The ActionScript global object. // src: PDB 1.10.155
class GlobalObjectCPP
{
public:
    char gap_00[0x28];
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Traits> pTraits;   // 0x28

    void parseInt(Value& result, unsigned int argc, Value const* const argv);
};

}}

}}}

// src: PC_PDB_2019 0x1421a6ed0
void Scaleform::GFx::AS3::Instances::fl::GlobalObjectCPP::parseInt(
    Scaleform::GFx::AS3::Value& result, unsigned int argc,
    Scaleform::GFx::AS3::Value const* const argv)
{
    unsigned long offset;
    ASString str;
    str.pNode = this->pTraits.pObject->pVM->StringManagerRef->Builtins[16].pNode;
    ++str.pNode->RefCount;

    if (argc < 1 || argv->Convert2String(str).Result)
    {
        long radix = 0;
        unsigned int size = str.pNode->Size;
        offset = 0;

        if (size == 0)
        {
            Value number(NumberUtil::POSITIVE_INFINITY());
            result.Assign(number);

            int flags = number.Flags;
            if ((flags & 0x1f) > 9)
            {
                if ((unsigned char)((unsigned int)flags >> 9) & 1)
                    Scaleform_GFx_AS3_Value_ReleaseWeakRef(&number);
                else
                    Scaleform_GFx_AS3_Value_ReleaseInternal(&number);
            }
        }
        else if (argc < 2 || argv[1].Convert2Int32(radix).Result)
        {
            const char* pText = str.pNode->pData;
            Value number(NumberUtil::StringToInt(pText, size, radix, &offset));
            result.Assign(number);

            int flags = number.Flags;
            if ((flags & 0x1f) > 9)
            {
                if ((unsigned char)((unsigned int)flags >> 9) & 1)
                    Scaleform_GFx_AS3_Value_ReleaseWeakRef(&number);
                else
                    Scaleform_GFx_AS3_Value_ReleaseInternal(&number);
            }
        }
    }

    Scaleform::GFx::ASStringNode* pNode = str.pNode;
    if (--pNode->RefCount == 0)
        pNode->ReleaseNode();
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_GlobalObjectCPP_parseInt

// @f4 0x1421a7040  Scaleform/gfx/as3/obj/as3_obj_math.cpp:161
namespace ns_Scaleform_GFx_AS3_Classes_fl_Math_pow {
extern double real_3ff0000000000000;
extern double real_bff0000000000000;

extern "C" double __cdecl pow(double x, double y);

namespace Scaleform
{
namespace GFx
{
namespace NumberUtil
{
double POSITIVE_INFINITY();
}
namespace AS3
{
namespace Classes
{
namespace fl
{

class Math_1a7040
{
public:
    void pow(double& result, double x, double y);
};

// src: PC_PDB_2019 0x1421a7040
void Math_1a7040::pow(double& result, double x, double y)
{
    union DoubleBits
    {
        double value;
        uint64_t bits;
    };

    if (y == 0.0)
    {
        result = 1.0;
        return;
    }

    if (x == real_3ff0000000000000 || x == real_bff0000000000000)
    {
        DoubleBits exponent;
        exponent.value = y;
        if ((exponent.bits & 0x7ff0000000000000ull) == 0x7ff0000000000000ull)
        {
            result = Scaleform::GFx::NumberUtil::POSITIVE_INFINITY();
            return;
        }
    }

    result = ::pow(x, y);
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_Math_pow

// @f4 0x1421a70c0  Scaleform/gfx/as3/obj/as3_obj_global.cpp:826
// Same code as 0x14019c020 (matched). Original name unknown.
void Scaleform_GFx_AS3_Instances_fl_GlobalObjectCPP_trace();

void Scaleform_GFx_AS3_Instances_fl_GlobalObjectCPP_print(void)
{
    Scaleform_GFx_AS3_Instances_fl_GlobalObjectCPP_trace();
    return;
}

// @f4 0x1421a70d0  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:4083
namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_prototypeGet_AS3_Obj_All {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_GFx_AS3_Instances_fl_XML_prototypeGet_SPtr(void*, Object*);

void* Scaleform_GFx_AS3_Instances_fl_XML_prototypeGet_AS3_Obj_All(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    Scaleform_GFx_AS3_Instances_fl_XML_prototypeGet_SPtr(apArg1, apArg2);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_prototypeGet_AS3_Obj_All

// @f4 0x1421a70f0  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:3478
namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_prototypeGet_SPtr {
struct VTab
{
    char gap[0x60];
    void* slot12;
};

struct XMLSupport
{
    virtual void* ForEachChild_GC() = 0;
    virtual void* v1() = 0;
    virtual void* Finalize_GC() = 0;
    virtual void* v3() = 0;
    virtual void* v4() = 0;
    virtual void* EqualsXMLList() = 0;
    virtual void* EqualsQName() = 0;
    virtual void* Add() = 0;
    virtual void* ToXMLString() = 0;
    virtual void* DescribeType() = 0;
    virtual void* GetClassTraitsXML() = 0;
    virtual void* GetITraitsXML() = 0;
    virtual void* getClassTraits() = 0;
};

struct VM
{
    char gap[0x38];
    XMLSupport* it;
};

struct OuterWithTraits
{
    char gap[0x80];
    VM* traits;
};

struct Traits
{
    char gap[0xc8];
    Traits* allocatedTraits;
};

struct XMLList
{
    void* vptr;
    char gap1[0x18];
    int refcount;
    char gap2[0x1c];
    void* f40;
    void* f48;
    void* f50;
    void* f58;
    void* f60;
    void* f68;
};

struct SPtr
{
    XMLList* pObject;
};

struct XML
{
    char gap[0x28];
    OuterWithTraits* outer;
    void prototypeGet(SPtr& result);
};

extern "C" void* Scaleform_GFx_AS3_Traits_Alloc(void* traits);
extern "C" void Scaleform_GFx_AS3_Instance_ctor_InstanceTraits(void* object, void* traits);
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* object);
extern "C" char Scaleform_GFx_AS3_Instances_fl_XMLList_vftable;

inline XMLList* createList(Traits* traits)
{
    XMLList* p = (XMLList*)Scaleform_GFx_AS3_Traits_Alloc(traits);
    if (p)
    {
        Scaleform_GFx_AS3_Instance_ctor_InstanceTraits(p, traits);
        p->vptr = &Scaleform_GFx_AS3_Instances_fl_XMLList_vftable;
        p->f40 = 0;
        p->f48 = 0;
        p->f50 = 0;
        p->f58 = 0;
        p->f60 = 0;
        p->f68 = 0;
        return p;
    }
    return p;
}

// src: PC_PDB_2019 0x1421a70f0
void XML::prototypeGet(SPtr& result)
{
    XMLSupport* it = outer->traits->it;
    Traits* source = (Traits*)it->getClassTraits();
    Traits* traits = source->allocatedTraits;
    XMLList* created = createList(traits);
    XMLList* old = result.pObject;
    if (created != old)
    {
        if (old)
        {
            if ((unsigned __int64)old & 1)
                result.pObject = (XMLList*)((char*)old - 1);
            else
            {
                int refs = old->refcount;
                if (refs & 0x3fffff)
                {
                    old->refcount = refs - 1;
                    Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(old);
                }
            }
        }
        result.pObject = created;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_prototypeGet_SPtr

// @f4 0x1421a71c0  Scaleform/gfx/as3/obj/as3_obj_xmllist.cpp:129
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_prototypeGet {
struct XMLList;
struct ASStringNode;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct XMLList
{
    uint8_t pad0[0x28];
    void* pTraits;
    uint8_t pad30[0x10];
    void* TargetObject;
    ASStringNode* TargetProperty;
    void* TargetNamespace;
    void prototypeGet(Object5* apArg2);
};

struct ASStringNode
{
    uint8_t pad0[0x18];
    int refCount;
};

struct Object3
{
    void* vtable;
    uint8_t pad8[0x38];
    void* TargetObject;
    Object4* TargetProperty;
    void* TargetNamespace;
    void* m58;
    void* m60;
    void* m68;
};

struct Object4
{
    uint8_t pad0[0x18];
    int refCount;
};

struct Object5
{
    Object6* m0;
};

struct Object6
{
    uint8_t pad0[0x20];
    int refCount;
};

extern unsigned char Scaleform_GFx_AS3_Instances_fl_XMLList_vftable[];
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*);
void Scaleform_GFx_ASStringNode_ReleaseNode(void*);
Object3* Scaleform_GFx_AS3_Traits_Alloc(void*);
void Scaleform_GFx_AS3_Instance_ctor_InstanceTraits(Object3*, void*);
void* Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Object_SetPtr(void*, void*);
void* Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Namespace_SetPtr_AS3_All_2(void*, void*);

void XMLList::prototypeGet(Object5* apArg2)
{
    void* traits = pTraits;
    Object5* resultHolder = apArg2;
    void* targetNamespace = TargetNamespace;
    Object3* result;

    if (targetNamespace != 0 && TargetObject != 0 && TargetProperty != 0)
    {
        ASStringNode* targetProperty = TargetProperty;
        ++targetProperty->refCount;
        void* targetObject = TargetObject;
        result = Scaleform_GFx_AS3_Traits_Alloc(traits);
        if (result != 0)
        {
            Scaleform_GFx_AS3_Instance_ctor_InstanceTraits(result, traits);
            result->vtable = Scaleform_GFx_AS3_Instances_fl_XMLList_vftable;
            result->TargetObject = 0;
            result->TargetProperty = 0;
            result->TargetNamespace = 0;
            result->m58 = 0;
            result->m60 = 0;
            result->m68 = 0;
        }
        else
        {
            result = 0;
        }
        Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Object_SetPtr(&result->TargetObject, targetObject);
        Object4* oldProperty = result->TargetProperty;
        if (oldProperty != 0)
        {
            if (--oldProperty->refCount == 0)
            {
                Scaleform_GFx_ASStringNode_ReleaseNode(oldProperty);
            }
        }
        result->TargetProperty = (Object4*)targetProperty;
        ++targetProperty->refCount;
        Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Namespace_SetPtr_AS3_All_2(&result->TargetNamespace, targetNamespace);
        if (--targetProperty->refCount == 0)
        {
            Scaleform_GFx_ASStringNode_ReleaseNode(targetProperty);
        }
    }
    else
    {
        result = Scaleform_GFx_AS3_Traits_Alloc(traits);
        if (result != 0)
        {
            Scaleform_GFx_AS3_Instance_ctor_InstanceTraits(result, traits);
            result->vtable = Scaleform_GFx_AS3_Instances_fl_XMLList_vftable;
            result->TargetObject = 0;
            result->TargetProperty = 0;
            result->TargetNamespace = 0;
            result->m58 = 0;
            result->m60 = 0;
            result->m68 = 0;
        }
        else
        {
            result = 0;
        }
    }

    Object6* oldValue = resultHolder->m0;
    if (result != (Object3*)oldValue)
    {
        if (oldValue == 0)
        {
            resultHolder->m0 = (Object6*)result;
            return;
        }
        if (!(((uintptr_t)oldValue & 1) == 0)) {
            resultHolder->m0 = (Object6*)((uint8_t*)oldValue - 1);
        } else {
            if ((oldValue->refCount & 0x3fffff) != 0)
            {
                --oldValue->refCount;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(oldValue);
            }
        }
        resultHolder->m0 = (Object6*)result;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_prototypeGet

// @f4 0x1421a7330  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:3484
namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_prototypeSet {
// Same code as 0x140043a30 (matched). Original name unknown.

void Scaleform_GFx_AS3_Instances_fl_XML_prototypeSet()
{
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_prototypeSet

// @f4 0x1421a7340  Scaleform/gfx/as3/obj/as3_obj_xmllist.cpp:135
// Same code as 0x140043a30 (matched). Original name unknown.

void Scaleform_GFx_AS3_Instances_fl_XMLList_prototypeSet()
{
}

// @f4 0x1421a7350  Scaleform/gfx/as3/obj/as3_obj_math.cpp:228
namespace ns_Scaleform_GFx_AS3_Classes_fl_Math_random {
extern double real_41efffffffe00000;
extern uint64_t Scaleform_Alg_Random_NextRandom(void);

void Scaleform_GFx_AS3_Classes_fl_Math_random(uint64_t self,double *result)
{
  uint32_t nextRandom;

  nextRandom = (uint32_t)Scaleform_Alg_Random_NextRandom();
  *result = (double)nextRandom / real_41efffffffe00000;
  return;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_Math_random

// @f4 0x1421a7380  Scaleform/gfx/as3/obj/as3_obj_global.cpp:866
namespace ns_Scaleform_GFx_AS3_Instances_fl_GlobalObjectCPP_registerClassAlias {
namespace Scaleform {
namespace GFx {

class ASString;

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class Value;
class Class;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl {

class GlobalObjectCPP
{
public:
    void registerClassAlias(const Value& result, const ASString&, Class*);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method instance::registerClassAlias() is not implemented"
void GlobalObjectCPP::registerClassAlias(const Value&, const ASString&, Class*)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method instance::registerClassAlias() is not implemented\n");
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_GlobalObjectCPP_registerClassAlias

// @f4 0x1421a73b0  Scaleform/gfx/as3/obj/as3_obj_math.cpp:132
namespace ns_Scaleform_GFx_AS3_Classes_fl_Math_round {
extern double real_3fe0000000000000;

extern "C" double __cdecl floor_2(double value);

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Classes
{
namespace fl
{

class Math
{
public:
    void round(double& result, double x);
};

// src: PC_PDB_2019 0x1421a73b0
void Math::round(double& result, double x)
{
    union DoubleBits
    {
        double value;
        uint64_t bits;
    };

    DoubleBits input;
    input.value = x;

    if ((input.bits & 0x7ff0000000000000ull) == 0x7ff0000000000000ull)
    {
        result = x;
        return;
    }

    x = x + real_3fe0000000000000;
    result = floor_2(x);
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_Math_round

// @f4 0x1421a7460  Scaleform/gfx/as3/obj/as3_obj_date.cpp:555
// Same code as 0x14019c020 (matched). Original name unknown.
void Scaleform_GFx_AS3_Instances_fl_Date_AS3getSeconds();

void Scaleform_GFx_AS3_Instances_fl_Date_secondsGet(void)
{
    Scaleform_GFx_AS3_Instances_fl_Date_AS3getSeconds();
    return;
}

// @f4 0x1421a7470  Scaleform/gfx/as3/obj/as3_obj_date.cpp:561
namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_secondsSet {
namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			class Value;

			namespace Instances
			{
				namespace fl
				{
					class Date
					{
					public:
						enum TimeEntry { Hour = 0, Minute = 1, Second = 2 };

						void secondsSet(const Value& result, double value);
						int GetLocalTZA() const;
						void applyTimeArg(TimeEntry entry, double value, double tza);
					};

					// src: PC_PDB_2019 0x1421a7470
					void Date::secondsSet(const Value&, double value)
					{
						applyTimeArg(Second, value, GetLocalTZA());
					}
				}
			}
		}
	}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_secondsSet

// @f4 0x1421a74b0  Scaleform/gfx/as3/obj/as3_obj_date.cpp:646
namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_secondsUTCGet {
// Same code as 0x14019c020 (matched). Original name unknown.
void Scaleform_GFx_AS3_Instances_fl_Date_AS3getUTCSeconds();

void Scaleform_GFx_AS3_Instances_fl_Date_secondsUTCGet(void)
{
    Scaleform_GFx_AS3_Instances_fl_Date_AS3getUTCSeconds();
    return;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_secondsUTCGet

// @f4 0x1421a74c0  Scaleform/gfx/as3/obj/as3_obj_date.cpp:652
#pragma push_macro("F4_DATE_DECL")
namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_secondsUTCSet {
#ifndef F4_DATE_DECL
#define F4_DATE_DECL
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl {
class Date
{
public:
    enum DateEntry { FirstDate = 0, LastDate = 3 };
    enum TimeEntry { FirstTime = 0, LastTime = 3 };
    void applyDateArg(DateEntry, double, double);
    void applyTimeArg(TimeEntry, double, double);
};
}}}}}
#endif

void Scaleform_GFx_AS3_Instances_fl_Date_secondsUTCSet(Scaleform::GFx::AS3::Instances::fl::Date* self, void*, double value)
{
    self->applyTimeArg(static_cast<Scaleform::GFx::AS3::Instances::fl::Date::TimeEntry>(2), value, 0.0);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_secondsUTCSet
#pragma pop_macro("F4_DATE_DECL")

// @f4 0x1421a7640  Scaleform/kernel/sf_hash.h:829
namespace ns_Scaleform_HashSetBase_setRawCapacity_NamespaceInstanceFactory {
class MemoryHeap {
public:
    virtual void v00() = 0;
    virtual void v08() = 0;
    virtual void v10() = 0;
    virtual void v18() = 0;
    virtual void v20() = 0;
    virtual void v28() = 0;
    virtual void v30() = 0;
    virtual void v38() = 0;
    virtual void v40() = 0;
    virtual void v48() = 0;
    virtual void v50() = 0;
    virtual void v58() = 0;
    virtual void Free(void* ptr) = 0; // +0x60
    virtual void v68() = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, size_t size, const AllocInfo* info) = 0; // +0x70
};

extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {
namespace Alg {
    uint8_t __cdecl UpperBit(uint64_t val);
}

namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl {
class Namespace {};
}
}
class NamespaceInstanceFactory {
public:
    class NamespaceHashFunc {};
};
}
}

template <class T, int SID>
struct AllocatorLH {};

template <class T, class HashF>
class HashsetEntry {
public:
    int64_t NextInChain;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void SetEmpty() { NextInChain = -2; }
    void Clear() { NextInChain = -2; }
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    struct TableType {
        uint64_t EntryCount;
        uint64_t SizeMask;
        Entry Entries[1];
    };

    TableType* pTable;

    HashSetBase() : pTable(0) {}

    Entry& E(uint64_t index) { return pTable->Entries[index]; }

    void Clear();

    template <class K>
    void Add(void* pmemAddr, const K& key);

private:
    void setRawCapacity(void* pheapAddr, uint64_t newSize);
};

typedef GFx::AS3::Instances::fl::Namespace* NsPtr;
typedef GFx::AS3::NamespaceInstanceFactory::NamespaceHashFunc NsHash;
typedef HashSetBase<NsPtr, NsHash, NsHash, AllocatorLH<NsPtr, 2>, HashsetEntry<NsPtr, NsHash> > NsHashSet;

// src: PC_PDB_2019 0x1421a7640
template <>
void NsHashSet::setRawCapacity(void* pheapAddr, uint64_t newSize)
{
    if (newSize == 0) {
        Clear();
        return;
    }

    if (newSize < 8) {
        newSize = 8;
    } else {
        newSize = static_cast<uint64_t>(1) << (Alg::UpperBit(newSize - 1) + 1);
    }

    AllocInfo info;
    info.StatId = 2;
    NsHashSet newHash;
    newHash.pTable = static_cast<TableType*>(
        Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, sizeof(TableType) + sizeof(HashsetEntry<NsPtr, NsHash>) * (newSize - 1), &info));
    newHash.pTable->EntryCount = 0;
    newHash.pTable->SizeMask = newSize - 1;

    for (uint64_t i = 0; i < newSize; ++i) {
        newHash.E(i).NextInChain = -2;
    }

    if (pTable) {
        for (uint64_t i = 0, n = pTable->SizeMask; i <= n; ++i) {
            HashsetEntry<NsPtr, NsHash>& e = E(i);
            if (!e.IsEmpty()) {
                newHash.Add(pheapAddr, e.Value);
                e.Clear();
            }
        }
        Scaleform_Memory_pGlobalHeap->Free(pTable);
    }

    pTable = newHash.pTable;
}
}
}   // namespace ns_Scaleform_HashSetBase_setRawCapacity_NamespaceInstanceFactory

// @f4 0x1421a7760  Scaleform/kernel/sf_hash.h:829
namespace ns_Scaleform_HashSetBase_setRawCapacity_ConstStringKey {
class MemoryHeap {
public:
    virtual void v00() = 0;
    virtual void v08() = 0;
    virtual void v10() = 0;
    virtual void v18() = 0;
    virtual void v20() = 0;
    virtual void v28() = 0;
    virtual void v30() = 0;
    virtual void v38() = 0;
    virtual void v40() = 0;
    virtual void v48() = 0;
    virtual void* Alloc(size_t size, const AllocInfo* info) = 0; // +0x50
    virtual void v58() = 0;
    virtual void Free(void* ptr) = 0; // +0x60
    virtual void v68() = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, size_t size, const AllocInfo* info) = 0; // +0x70
};

extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {
namespace Alg {
    uint8_t __cdecl UpperBit(uint64_t val);
}

struct StringDataDesc {
    uint64_t Size;
    volatile long RefCount;
    char Data[1];
};

class String {
public:
    uintptr_t HeapTypeBits;

    __forceinline StringDataDesc* GetData() const {
        return reinterpret_cast<StringDataDesc*>(HeapTypeBits & ~static_cast<uintptr_t>(3));
    }
    __forceinline uint64_t GetSize() const { return GetData()->Size & 0x7fffffffffffffffULL; }
    __forceinline const char* ToCStr() const { return GetData()->Data; }

    __forceinline ~String() {
        StringDataDesc* p = GetData();
        if (_InterlockedDecrement(&p->RefCount) == 0) {
            Scaleform_Memory_pGlobalHeap->Free(p);
        }
    }

    static uint64_t __cdecl BernsteinHashFunction(const void* pdataIn, uint64_t size, uint64_t seed);
    static uint64_t __cdecl BernsteinHashFunctionCIS(const void* pdataIn, uint64_t size, uint64_t seed);

    struct NoCaseHashFunctor {
        __forceinline uint64_t operator()(const String& s) const {
            StringDataDesc* d = s.GetData();
            return String::BernsteinHashFunctionCIS(d->Data, d->Size & 0x7fffffffffffffffULL, 5381);
        }
    };
};

class StringLH : public String {};

template <class T, int SID>
struct AllocatorLH {};

template <class T, int SID>
struct AllocatorGH {};

template <class T, class HashF>
class HashsetEntry {
public:
    int64_t NextInChain;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class T, class HashF>
class HashsetCachedEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class T, class HashF>
class HashsetNodeEntry {
public:
    int64_t NextInChain;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class T, class HashF>
class HashsetCachedNodeEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class C, class U, class HashF>
struct HashNode {
    C First;
    U Second;
    struct NodeHashF {
        __forceinline uint64_t operator()(const HashNode& data) const {
            return HashF()(data.First);
        }
    };
    struct NodeAltHashF {};
};

template <class U, class HashF>
struct StringLH_HashNode {
    StringLH First;
    U Second;
    struct NodeHashF {
        __forceinline uint64_t operator()(const StringLH_HashNode& data) const {
            return HashF()(data.First);
        }
    };
    struct NodeAltHashF {};
};

template <class T>
class IdentityHash {
public:
    __forceinline uint64_t operator()(const T& data) const {
        return reinterpret_cast<uint64_t>(data);
    }
};

template <class T>
class FixedSizeHash {
public:
    uint64_t operator()(const T& data) const;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    struct TableType {
        uint64_t EntryCount;
        uint64_t SizeMask;
    };

    TableType* pTable;

    HashSetBase() : pTable(0) {}

    Entry& E(uint64_t index) { return reinterpret_cast<Entry*>(pTable + 1)[index]; }

    void Clear();

    template <class K>
    void Add(void* pmemAddr, const K& key) {
        uint64_t hashValue = HashF()(key);
        add(pmemAddr, key, hashValue);
    }

private:
    template <class K>
    void add(void* pmemAddr, const K& key, uint64_t hashValue);

    void setRawCapacity(void* pheapAddr, uint64_t newSize);
};

namespace GFx { namespace AS3 {
struct ClassInfo {};
namespace Instances { namespace fl {
struct ConstStringKey {
    const char* pStr;
};
class ConstStringHashFn {
public:
    __forceinline uint64_t operator()(const ConstStringKey& k) const {
        return String::BernsteinHashFunction(k.pStr, strlen(k.pStr), 5381);
    }
};
}}}}

typedef GFx::AS3::Instances::fl::ConstStringKey KeyT;
typedef GFx::AS3::Instances::fl::ConstStringHashFn HashFnT;
typedef HashNode<KeyT, const GFx::AS3::ClassInfo*, HashFnT> ValT;
typedef HashsetCachedNodeEntry<ValT, ValT::NodeHashF> EntryT;
typedef HashSetBase<ValT, ValT::NodeHashF, ValT::NodeAltHashF, AllocatorGH<KeyT, 0x148>, EntryT> TargetHashSet;

// src: PC_PDB_2019 0x1421a7760
template <>
void TargetHashSet::setRawCapacity(void* pheapAddr, uint64_t newSize)
{
    if (newSize == 0) {
        Clear();
        return;
    }

    if (newSize < 8) {
        newSize = 8;
    } else {
        newSize = static_cast<uint64_t>(1) << (Alg::UpperBit(newSize - 1) + 1);
    }

    AllocInfo info;
    info.StatId = 0x148;
    TargetHashSet newHash;
    newHash.pTable = static_cast<TableType*>(Scaleform_Memory_pGlobalHeap->Alloc(sizeof(TableType) + sizeof(EntryT) * newSize, &info));
    newHash.pTable->EntryCount = 0;
    newHash.pTable->SizeMask = newSize - 1;

    for (uint64_t i = 0; i < newSize; ++i) {
        newHash.E(i).NextInChain = -2;
    }

    if (pTable) {
        for (uint64_t i = 0, n = pTable->SizeMask; i <= n; ++i) {
            EntryT& e = E(i);
            if (!e.IsEmpty()) {
                newHash.Add(pheapAddr, e.Value);
                e.Clear();
            }
        }
        if (pTable) { Scaleform_Memory_pGlobalHeap->Free(pTable); }
    }

    pTable = newHash.pTable;
}
}
}   // namespace ns_Scaleform_HashSetBase_setRawCapacity_ConstStringKey

// @f4 0x1421a78c0  Scaleform/kernel/sf_hash.h:829
namespace ns_Scaleform_HashSetBase_setRawCapacity_Value_AllocatorDH {
// src: PC_PDB_2019 0x1421a78c0
// Scaleform/GFx/AS3/Obj/AS3_Obj_All.cpp (template from Scaleform/Kernel/SF_Hash.h)

namespace Scaleform
{
typedef unsigned __int64 UPInt;
typedef __int64 SPInt;

namespace Alg
{
    unsigned char UpperBit(UPInt val);
}

struct AllocInfo
{
    AllocInfo(unsigned int statId = 0) : StatId(statId) {}

    unsigned int StatId;
};

class SysAllocPaged;
struct HeapDesc;
class LimitHandler;

class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
    virtual void SetLimitHandler(LimitHandler* handler) = 0;
    virtual void SetLimit(UPInt newLimit) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void* Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void* Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void Free(void* ptr) = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info = 0) = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
};

}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

namespace Scaleform
{

template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

template <class C>
class FixedSizeHash
{
public:
    static UPInt SDBM_Hash(const void* data_in, UPInt size, UPInt seed = 5381)
    {
        const unsigned char* data = (const unsigned char*)data_in;
        UPInt h = seed;
        while (size > 0)
        {
            size--;
            h = (h << 16) + (h << 6) - h + (UPInt)data[size];
        }
        return h;
    }

    UPInt operator()(const C& data) const
    {
        unsigned char* p = (unsigned char*)&data;
        int size = sizeof(C);
        return SDBM_Hash(p, size);
    }
};

template <class C, class HashF>
class HashsetCachedEntry
{
public:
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

template <class C>
class IdentityHash
{
public:
    UPInt operator()(const C& data) const { return (UPInt)data; }
};

template <class C, class U, class HashF = FixedSizeHash<C> >
struct HashNode
{
    typedef C FirstType;
    typedef U SecondType;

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

    UPInt GetHash() const { return HashF()(First); }

    C First;
    U Second;
};

template <class T, int SID>
struct AllocatorGH
{
    static void* Alloc(void*, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->Alloc(size, &info);
    }
    static void Free(void* p)
    {
        if (p)
            Scaleform_Memory_pGlobalHeap->Free(p);
    }
};

template <class T, int SID>
struct AllocatorDH
{
    static void* Alloc(void* pheap, UPInt size)
    {
        AllocInfo info(SID);
        return ((MemoryHeap*)pheap)->Alloc(size, &info);
    }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

template <class C, class HashF>
class HashsetEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    C Value;
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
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

template <class C, class HashF>
class HashsetNodeEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry> SelfType;
    typedef Allocator AllocatorType;
    typedef Entry EntryType;

    struct TableType
    {
        UPInt EntryCount;
        UPInt SizeMask;
    };

    HashSetBase() : pTable(0) {}

    void Clear();

    template <class CRef>
    void Add(void* pmemAddr, const CRef& key)
    {
        const UPInt hashValue = HashF()(key);
        add(pmemAddr, key, hashValue);
    }

private:
    template <class CRef>
    void add(void* pmemAddr, const CRef& key, UPInt hashValue);

    Entry& E(UPInt index) { return ((Entry*)(pTable + 1))[index]; }

    void setRawCapacity(void* pheapAddr, UPInt newSize);

    TableType* pTable;
};

}


namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            class Value;
        }
    }
}

// Value::ReleaseInternal (not in the symbol map).
void Scaleform_GFx_AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* pValue);

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            class Value
            {
            public:
                enum KindType
                {
                    kUndefined,
                    kBoolean,
                    kInt,
                    kUInt,
                    kNumber,
                    kThunk,
                    kVTableInd,
                    kInstanceTraits,
                    kClassTraits,
                    kNamespaceSet,
                    kString,
                    kNamespace,
                    kObject,
                    kClass,
                    kFunction,
                    kThunkFunction,
                    kThunkClosure,
                    kVTableIndClosure
                };

                enum
                {
                    kKindMask = 0x1F,
                    kWeakRef = 0x200
                };

                ~Value()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                            ReleaseWeakRef();
                        else
                            Scaleform_GFx_AS3_Value_ReleaseInternal(this);
                    }
                }

                KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
                bool IsRefCounted() const { return GetKind() > kNamespaceSet; }
                bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

            private:
                void ReleaseWeakRef();

            public:
                unsigned int Flags;
                void* Bonus;
                union
                {
                    unsigned __int64 VU64[2];
                    void* VPtr[2];
                } value;
            };
        }
    }
}

typedef Scaleform::HashNode<unsigned __int64, Scaleform::GFx::AS3::Value, Scaleform::FixedSizeHash<unsigned __int64> > NodeType;
typedef Scaleform::HashSetBase<NodeType, NodeType::NodeHashF, NodeType::NodeAltHashF, Scaleform::AllocatorDH<NodeType, 2>,
                               Scaleform::HashsetCachedNodeEntry<NodeType, NodeType::NodeHashF> > HashSetType;

template <>
void HashSetType::setRawCapacity(void* pheapAddr, Scaleform::UPInt newSize)
{
    if (newSize == 0)
    {
        Clear();
        return;
    }

    if (newSize < 8)
        newSize = 8;
    else
    {
        int bits = Scaleform::Alg::UpperBit(newSize - 1) + 1;
        newSize = Scaleform::UPInt(1) << bits;
    }

    SelfType newHash;
    newHash.pTable = (TableType*)AllocatorType::Alloc(pheapAddr, sizeof(TableType) + sizeof(EntryType) * newSize);

    newHash.pTable->EntryCount = 0;
    newHash.pTable->SizeMask = newSize - 1;
    Scaleform::UPInt i, n;

    for (i = 0; i < newSize; i++)
        newHash.E(i).NextInChain = -2;

    if (pTable)
    {
        for (i = 0, n = pTable->SizeMask; i <= n; i++)
        {
            EntryType* e = &E(i);
            if (e->IsEmpty() == false)
            {
                newHash.Add(pheapAddr, e->Value);
                e->Clear();
            }
        }

        AllocatorType::Free(pTable);
    }

    pTable = newHash.pTable;
    newHash.pTable = 0;
}
}   // namespace ns_Scaleform_HashSetBase_setRawCapacity_Value_AllocatorDH

// @f4 0x1421a7a50  Scaleform/kernel/sf_hash.h:829
namespace ns_Scaleform_HashSetBase_setRawCapacity_Value_HashFunctor_AllocatorGH {
// src: PC_PDB_2019 0x1421a7a50
// Scaleform/GFx/AS3/Obj/AS3_Obj_All.cpp (template from Scaleform/Kernel/SF_Hash.h)

namespace Scaleform
{
typedef unsigned __int64 UPInt;
typedef __int64 SPInt;

namespace Alg
{
    unsigned char UpperBit(UPInt val);
}

struct AllocInfo
{
    AllocInfo(unsigned int statId = 0) : StatId(statId) {}

    unsigned int StatId;
};

class SysAllocPaged;
struct HeapDesc;
class LimitHandler;

class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
    virtual void SetLimitHandler(LimitHandler* handler) = 0;
    virtual void SetLimit(UPInt newLimit) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void* Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void* Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void Free(void* ptr) = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info = 0) = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
};

}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

namespace Scaleform
{

template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

template <class C>
class FixedSizeHash
{
public:
    static UPInt SDBM_Hash(const void* data_in, UPInt size, UPInt seed = 5381)
    {
        const unsigned char* data = (const unsigned char*)data_in;
        UPInt h = seed;
        while (size > 0)
        {
            size--;
            h = (h << 16) + (h << 6) - h + (UPInt)data[size];
        }
        return h;
    }

    UPInt operator()(const C& data) const
    {
        unsigned char* p = (unsigned char*)&data;
        int size = sizeof(C);
        return SDBM_Hash(p, size);
    }
};

template <class C, class HashF>
class HashsetCachedEntry
{
public:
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

template <class C>
class IdentityHash
{
public:
    UPInt operator()(const C& data) const { return (UPInt)data; }
};

template <class C, class U, class HashF = FixedSizeHash<C> >
struct HashNode
{
    typedef C FirstType;
    typedef U SecondType;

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

    UPInt GetHash() const { return HashF()(First); }

    C First;
    U Second;
};

template <class T, int SID>
struct AllocatorGH
{
    static void* Alloc(void*, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->Alloc(size, &info);
    }
    static void Free(void* p)
    {
        if (p)
            Scaleform_Memory_pGlobalHeap->Free(p);
    }
};

template <class T, int SID>
struct AllocatorDH
{
    static void* Alloc(void* pheap, UPInt size)
    {
        AllocInfo info(SID);
        return ((MemoryHeap*)pheap)->Alloc(size, &info);
    }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

template <class C, class HashF>
class HashsetEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    C Value;
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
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

template <class C, class HashF>
class HashsetNodeEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry> SelfType;
    typedef Allocator AllocatorType;
    typedef Entry EntryType;

    struct TableType
    {
        UPInt EntryCount;
        UPInt SizeMask;
    };

    HashSetBase() : pTable(0) {}

    void Clear();

    template <class CRef>
    void Add(void* pmemAddr, const CRef& key)
    {
        const UPInt hashValue = HashF()(key);
        add(pmemAddr, key, hashValue);
    }

private:
    template <class CRef>
    void add(void* pmemAddr, const CRef& key, UPInt hashValue);

    Entry& E(UPInt index) { return ((Entry*)(pTable + 1))[index]; }

    void setRawCapacity(void* pheapAddr, UPInt newSize);

    TableType* pTable;
};

}


namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            class Value;
        }
    }
}

// Value::ReleaseInternal (not in the symbol map).
void Scaleform_GFx_AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* pValue);

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            class Value
            {
            public:
                enum KindType
                {
                    kUndefined,
                    kBoolean,
                    kInt,
                    kUInt,
                    kNumber,
                    kThunk,
                    kVTableInd,
                    kInstanceTraits,
                    kClassTraits,
                    kNamespaceSet,
                    kString,
                    kNamespace,
                    kObject,
                    kClass,
                    kFunction,
                    kThunkFunction,
                    kThunkClosure,
                    kVTableIndClosure
                };

                enum
                {
                    kKindMask = 0x1F,
                    kWeakRef = 0x200
                };

                ~Value()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                            ReleaseWeakRef();
                        else
                            Scaleform_GFx_AS3_Value_ReleaseInternal(this);
                    }
                }

                KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
                bool IsRefCounted() const { return GetKind() > kNamespaceSet; }
                bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

                struct HashFunctor
                {
                    UPInt operator()(const Value& v) const;
                };

            private:
                void ReleaseWeakRef();

            public:
                unsigned int Flags;
                void* Bonus;
                union
                {
                    unsigned __int64 VU64[2];
                    void* VPtr[2];
                } value;
            };
        }
    }
}

// Value::HashFunctor::operator() was folded into another instantiation's name (0x142074ea0).
Scaleform::UPInt Scaleform_GFx_AS3_Value_HashFunctor_operator_call(const void* pHash, const void* pData);

inline Scaleform::UPInt Scaleform::GFx::AS3::Value::HashFunctor::operator()(const Value& v) const
{
    return Scaleform_GFx_AS3_Value_HashFunctor_operator_call(this, &v);
}

typedef Scaleform::GFx::AS3::Value NodeType;
typedef Scaleform::HashSetBase<NodeType, NodeType::HashFunctor, NodeType::HashFunctor, Scaleform::AllocatorGH<NodeType, 2>,
                               Scaleform::HashsetCachedEntry<NodeType, NodeType::HashFunctor> > HashSetType;

template <>
void HashSetType::setRawCapacity(void* pheapAddr, Scaleform::UPInt newSize)
{
    if (newSize == 0)
    {
        Clear();
        return;
    }

    if (newSize < 8)
        newSize = 8;
    else
    {
        int bits = Scaleform::Alg::UpperBit(newSize - 1) + 1;
        newSize = Scaleform::UPInt(1) << bits;
    }

    SelfType newHash;
    newHash.pTable = (TableType*)AllocatorType::Alloc(pheapAddr, sizeof(TableType) + sizeof(EntryType) * newSize);

    newHash.pTable->EntryCount = 0;
    newHash.pTable->SizeMask = newSize - 1;
    Scaleform::UPInt i, n;

    for (i = 0; i < newSize; i++)
        newHash.E(i).NextInChain = -2;

    if (pTable)
    {
        for (i = 0, n = pTable->SizeMask; i <= n; i++)
        {
            EntryType* e = &E(i);
            if (e->IsEmpty() == false)
            {
                newHash.Add(pheapAddr, e->Value);
                e->Clear();
            }
        }

        AllocatorType::Free(pTable);
    }

    pTable = newHash.pTable;
    newHash.pTable = 0;
}
}   // namespace ns_Scaleform_HashSetBase_setRawCapacity_Value_HashFunctor_AllocatorGH

// @f4 0x1421a7bd0  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:4868
// Same code as 0x14019c020 (matched). Original name unknown.
void Scaleform_GFx_AS3_Classes_fl_XML_AS3setSettings();

void Scaleform_GFx_AS3_Classes_fl_XML_setSettings(void)
{
    Scaleform_GFx_AS3_Classes_fl_XML_AS3setSettings();
    return;
}

// @f4 0x1421a7d50  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:4826
namespace ns_Scaleform_GFx_AS3_Classes_fl_XML_settings {
// Same code as 0x14019c020 (matched). Original name unknown.
void Scaleform_GFx_AS3_Classes_fl_XML_AS3settings();

void Scaleform_GFx_AS3_Classes_fl_XML_settings(void)
{
    Scaleform_GFx_AS3_Classes_fl_XML_AS3settings();
    return;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_XML_settings

// @f4 0x1421a7d60  Scaleform/gfx/as3/obj/as3_obj_math.cpp:143
namespace ns_Scaleform_GFx_AS3_Classes_fl_Math_sin {
// src: PC_PDB_2019 0x1421a7d60
// Scaleform::GFx::AS3::Classes::fl::Math::sin

extern "C" double sin(double x);

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl {

class Math
{
public:
    void sin(double& result, double x);
};

} } } } } // namespace Scaleform::GFx::AS3::Classes::fl

void Scaleform::GFx::AS3::Classes::fl::Math::sin(double& result, double x)
{
    result = ::sin(x);
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_Math_sin

// @f4 0x1421a7db0  Scaleform/gfx/as3/obj/as3_obj_regexp.h:144
namespace ns_Scaleform_GFx_AS3_Instances_fl_RegExp_sourceGet_AS3_Obj_All {
struct Inner {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t refCount;
    uint8_t unk1c[0x1ec];
    void* unk208;
};

struct Mid {
    uint64_t unk00;
    uint64_t unk08;
    Inner* unk10;
};

struct Outer {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    Mid* unk80;
};

struct Holder {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    Outer* unk28;
};

struct Result {
    Inner* ptr;
};

void Scaleform_GFx_AS3_Instances_fl_RegExp_sourceGet_ASString(Holder* self, Result* result);

Result* Scaleform_GFx_AS3_Instances_fl_RegExp_sourceGet_AS3_Obj_All(Holder* self, Result* result)
{
    Outer* outer = self->unk28;
    Mid* mid = outer->unk80;
    Inner* inner = mid->unk10;
    Inner* target = (Inner*)((uint8_t*)inner->unk208 + 0x40);
    result->ptr = target;
    ++target->refCount;
    Scaleform_GFx_AS3_Instances_fl_RegExp_sourceGet_ASString(self, result);
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_RegExp_sourceGet_AS3_Obj_All

// @f4 0x1421a7df0  Scaleform/gfx/as3/obj/as3_obj_regexp.cpp:76
namespace ns_Scaleform_GFx_AS3_Instances_fl_RegExp_sourceGet_ASString {
struct Counted
{
    char pad00[0x18];
    int32_t refCount;               // 0x18
};

struct Buffer
{
    uint64_t length;                // 0x00 (top bit is a flag)
    uint32_t pad08;
    char data[1];                   // 0x0c
};

struct StringManager
{
    char pad00[0x208];
    void* pStringManager;                  // 0x208
};

struct VM
{
    char pad00[0x10];
    StringManager* pool;           // 0x10
};

struct Traits
{
    char pad00[0x80];
    VM* inner;        // 0x80
};

struct RegExp
{
    char pad00[0x28];
    Traits* pTraits;      // 0x28
    char pad30[0x20];
    uint64_t Pattern;               // 0x50 (tagged String data)
    void sourceGet(Counted** dst);
};

Counted* Scaleform_GFx_ASStringManager_CreateStringNode_char_uint64_2(void* strings, const char* data, uint64_t length);
void Scaleform_GFx_ASStringNode_ReleaseNode(Counted* object);

void RegExp::sourceGet(Counted** result)
{
    void* strings = pTraits->inner->pool->pStringManager;
    Buffer* buf = (Buffer*)(Pattern & ~3ull);
    Counted* created = Scaleform_GFx_ASStringManager_CreateStringNode_char_uint64_2(strings, buf->data, buf->length & 0x7fffffffffffffffull);
    created->refCount += 2;
    Counted* old = *result;
    if (--old->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(old);
    *result = created;
    if (--created->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(created);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_RegExp_sourceGet_ASString

// @f4 0x1421a7e70  Scaleform/gfx/as3/obj/as3_obj_math.cpp:149
namespace ns_Scaleform_GFx_AS3_Classes_fl_Math_sqrt {
// src: PC_PDB_2019 0x1421a7e70
// Scaleform::GFx::AS3::Classes::fl::Math::sqrt
// Writes the square root of a double into the result reference.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Classes
{
namespace fl
{
    class Math
    {
    public:
        void sqrt(double& result, double x);
    };
}
}
}
}
}

void Scaleform::GFx::AS3::Classes::fl::Math::sqrt(double& result, double x)
{
    result = ::sqrt(x);
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_Math_sqrt

// @f4 0x1421a7e90  Scaleform/gfx/as3/obj/as3_obj_math.cpp:155
namespace ns_Scaleform_GFx_AS3_Classes_fl_Math_tan {
extern "C" double tan(double x);

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Classes {
namespace fl {

class Math {
public:
    void tan(double& result, double x);
};

} // namespace fl
} // namespace Classes
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x1421a7e90
void Scaleform::GFx::AS3::Classes::fl::Math::tan(double& result, double x)
{
    result = ::tan(x);
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_Math_tan

// @f4 0x1421a7eb0  Scaleform/gfx/as3/obj/as3_obj_error.cpp:190
namespace ns_Scaleform_GFx_AS3_Classes_fl_Error_throwError {
// void Scaleform::GFx::AS3::Classes::fl::Error::throwError(Scaleform::GFx::AS3::Value& result, unsigned int argc, Scaleform::GFx::AS3::Value const* cons
// src: PC_PDB_2019 0x1421a7eb0
namespace Scaleform { namespace GFx {

class ASStringNode
{
public:
    void ReleaseNode();
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    char pad[0x18];
    int RefCount;
};

class ASConstString
{
public:
    ASStringNode* pNode;
};

class ASString : public ASConstString
{
public:
    ~ASString()
    {
        pNode->Release();
    }
};

namespace AS3 {

class Value;

class VM
{
public:
    enum ErrorID { eNotImplementedYetError = 1001 };
    class Error
    {
    public:
        Error(ErrorID id, VM& vm);
        int ID;
        ASString Message;
    };
    void ThrowError(const Error& e) throw(); // VM::ThrowError (records the error in the VM; no C++ exception)
};

class Traits
{
public:
    char pad[0x80];
    VM* pVM;
};

class Class
{
public:
    char pad[0x28];
    Traits* pTraits;
    VM& GetVM() const { return *pTraits->pVM; }
};

namespace Classes { namespace fl {

class Error : public Class
{
public:
    void throwError(Value& result, unsigned int argc, const Value* const argv);
};

// src: PC_PDB_2019 0x1421a7eb0
void Error::throwError(Value& result, unsigned int argc, const Value* const argv)
{
    VM& vm = GetVM();
    vm.ThrowError(VM::Error(VM::eNotImplementedYetError, vm));
}

}}}}}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_Error_throwError

// @f4 0x1421a7f00  Scaleform/gfx/as3/obj/as3_obj_date.cpp:672
namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_timeGet {
struct Date
{
    unsigned char unknown[0x48];
    unsigned __int64 value;
    void timeGet(unsigned __int64* result) const;
};

void Date::timeGet(unsigned __int64* result) const
{
    *result = value;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_timeGet

// @f4 0x1421a7f10  Scaleform/gfx/as3/obj/as3_obj_date.cpp:678
namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_timeSet {
namespace Scaleform {
namespace GFx {

namespace NumberUtil {
    double POSITIVE_INFINITY();

    static bool IsNaNOrInfinity(double v) {
        union {
            unsigned __int64 I;
            double D;
        } u;
        u.D = v;
        return (u.I & 0x7FF0000000000000ull) == 0x7FF0000000000000ull;
    }
}

class Date {
public:
    char pad00[0x44];
    bool Flag44; // +0x44
    char pad45[3];
    double TimeValue; // +0x48

    static double TimeClip(double t) {
        if (NumberUtil::IsNaNOrInfinity(t) || fabs(t) > 8.64e15) {
            return NumberUtil::POSITIVE_INFINITY();
        }
        return (t > 0.0) ? floor(t) : ceil(t);
    }

    void SetTimeClip(void* result, double t);
};

void Date::SetTimeClip(void*, double value) {
    TimeValue = TimeClip(value);
    Flag44 = false;
}

}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_timeSet

// @f4 0x1421a7fa0  Scaleform/gfx/as3/obj/as3_obj_date.cpp:686
// Same code as 0x14019c020 (matched). Original name unknown.
void Scaleform_GFx_AS3_Instances_fl_Date_AS3getTimezoneOffset();

void Scaleform_GFx_AS3_Instances_fl_Date_timezoneOffsetGet(void)
{
    Scaleform_GFx_AS3_Instances_fl_Date_AS3getTimezoneOffset();
    return;
}

// @f4 0x1421a7fb0  Scaleform/gfx/as3/obj/as3_obj_date.cpp:801

double Scaleform_GFx_AS3_Instances_fl_toInt(double value)
{
    if (value > 0.0)
        return floor(value);

    return -floor(-value);
}

// @f4 0x1421a81c0  Scaleform/gfx/as3/obj/as3_obj_regexp.cpp:361
namespace ns_Scaleform_GFx_AS3_Instances_fl_RegExp_toStringProto {
struct RefCounted;

struct LocalRefCounted {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t refCount;
};

struct Value {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void* Scaleform_GFx_AS3_Instances_fl_RegExp_ToString(void* source, LocalRefCounted** out);
void Scaleform_GFx_AS3_Value_Assign_ASString(void* context, void* value);
void Scaleform_GFx_ASStringNode_ReleaseNode(RefCounted*);

void Scaleform_GFx_AS3_Instances_fl_RegExp_toStringProto(void* ti, void* vm, Value* source, void* result)
{
    LocalRefCounted* local;
    void* value = Scaleform_GFx_AS3_Instances_fl_RegExp_ToString(source->unk10, &local);
    Scaleform_GFx_AS3_Value_Assign_ASString(result, value);
    LocalRefCounted* object = local;
    if (--object->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode((RefCounted*)object);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_RegExp_toStringProto

// @f4 0x1421a8550  Scaleform/gfx/as3/obj/as3_obj_global.cpp:1009
namespace ns_Scaleform_GFx_AS3_Instances_fl_GlobalObjectCPP_unescapeMultiByte {
namespace Scaleform { namespace GFx {
class ASString;
namespace AS3 {
class VM;
void unescapeMultiByteInternal(VM&, ASString&, const ASString&);
}}}
struct Runtime { unsigned char unknown[0x80]; Scaleform::GFx::AS3::VM* vm; };
    struct GlobalObjectCPP { unsigned char unknown[0x28]; Runtime* runtime;
    void unescapeMultiByte(Scaleform::GFx::ASString& result, const Scaleform::GFx::ASString& source) const;
};

void GlobalObjectCPP::unescapeMultiByte(Scaleform::GFx::ASString& result, const Scaleform::GFx::ASString& value) const
{
    Scaleform::GFx::AS3::unescapeMultiByteInternal(*runtime->vm, result, value);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_GlobalObjectCPP_unescapeMultiByte

// @f4 0x1421a8560  Scaleform/gfx/as3/obj/as3_obj_qname.cpp:68
namespace ns_Scaleform_GFx_AS3_Instances_fl_QName_uriGet {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/AS3_Obj_All.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1421a8560
typedef __int64 ptrdiff_t;
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef long                SInt32;
typedef unsigned long       UInt32;
}
namespace Scaleform {
    typedef double  Double;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
};
template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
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
struct ListNode
{
};
}
namespace Scaleform {
class SysAllocBase
{
};
}
namespace Scaleform {
struct AllocInfo
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH_POD : AllocatorBaseDH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
template<class C, class HashF>
class HashsetEntry
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         int SID = Stat_Default_Mem,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetDH : public HashSetBase<C, HashF, AltHashF, AllocatorDH<C, SID>, Entry>
{
};
template<class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF
    {
    };
    struct NodeAltHashF
    {
    };
};
template<class C, class HashF>
class HashsetCachedNodeEntry
{
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         class Allocator = AllocatorGH<C>,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF>,
         class Container =  HashSet<HashNode, typename HashNode::NodeHashF,
             typename HashNode::NodeAltHashF, Allocator,
             Entry> >
class Hash
{
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         int SID = Stat_Default_Mem,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class HashLH
    : public Hash<C, U, HashF, AllocatorLH<C, SID>, HashNode, Entry>
{
};
}
namespace Scaleform {
class RefCountImplCore
{
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
enum PickType { PickValue };
template <typename T>
class Pickable
{
};
template<class C>
class Ptr
{
};
}
namespace Scaleform { namespace GFx {
enum StatMovieView
{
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
struct ASStringNode
{
};
struct ASStringNodeHolder
{
};
class ASConstString : protected ASStringNodeHolder
{
};
class ASString : public ASConstString
{
};
}}
namespace Scaleform
{
enum { Mem_Stat = GFx::StatMV_VM };
}
namespace Scaleform { namespace GFx { namespace AS3
{
class Object;
class Class;
class VM;
template <typename T>
class SPtr
{
public:
    typedef T       ObjType;
public:
    ObjType* operator->() const
    {
        return pObject;
    }
    ObjType*  GetPtr() const
    {
        return pObject;
    }
private:
    mutable ObjType* pObject;
};
namespace ClassTraits
{
    class Traits;
}
struct ThunkInfo;
namespace Abc
{
    enum NamespaceKind
    {
        NS_Undefined = -1,
        NS_Public,
        NS_Protected,
        NS_StaticProtected,
        NS_Private,
        NS_Explicit,
        NS_PackageInternal
    };
}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class Traits;
class WeakProxy;
namespace Instances
{
    class Function;
    class ThunkFunction;
}
namespace Instances {
    namespace fl
    {
        class Namespace;
    }
}
namespace InstanceTraits
{
    class Traits;
}
class Value
{
public:
    typedef Double Number;
    enum KindType
    {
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
public:
    void Assign(const ASString& v);
public:
    Value& operator =(const ASString& v) { Assign(v); return *this; }
public:
    void SetNull()
    {
        Release();
        SetKind(kObject);
        value = (Object*)0;
    }
public:
    bool IsWeakRef() const { return (Flags & weakRefMask) != 0; }
public:
    enum { kindMask = 0x1F, valueTypeMask = 0x60, valueTypeOffset = 5, withMask = 0x100, weakRefMask = 0x200, artClassMask = 0x400, superCallMask = 0x800 };
    inline
    KindType GetKind() const
    {
        return static_cast<KindType>(Flags & kindMask);
    }
public:
    static bool IsRefCounted(const KindType k) { return k > kClassTraits; }
    bool IsRefCounted() const { return IsRefCounted(GetKind()); }
private:
    void ReleaseInternal();
    void ReleaseWeakRef();
    inline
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
private:
    inline
    void SetKind(KindType v)
    {
        Flags = (Flags & ~kindMask) | (static_cast<UInt32>(v));
    }
private:
    union Extra
    {
        Extra() : pWeakProxy(0) {}
        Extra(WeakProxy* v) : pWeakProxy(v) {}
        WeakProxy* pWeakProxy;
    };
    union V1U
    {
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
        VU(Object* p, const ThunkInfo& f)
        {
            VS._2.VObj = p;
            VS._1.VThunk = &f;
        }
        VU(Object* p, SInt32 v)
        {
            VS._2.VObj = p;
            VS._1.VInt = v;
        }
        VU(SInt32 v, const Traits& tr)
        {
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
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat = Stat_Default_Mem>
class RefCountBaseGC : public NewOverrideBase<Stat>
{
public:
    typedef class RefCountCollector<Stat> Collector;
    typedef void (*GcOp)(Collector* prcc, const RefCountBaseGC<Stat>** pchild );
private:
    union
    {
        mutable Collector*            _pRCC;
        mutable UPInt                 pRCCRaw;
    };
    union
    {
        mutable const RefCountBaseGC* pNext;
        mutable const RefCountBaseGC* pNextRoot;
    };
    union
    {
        mutable const RefCountBaseGC* pPrev;
        mutable const RefCountBaseGC* pPrevRoot;
    };
    mutable UInt32                    RefCount;
private:
    virtual void ForEachChild_GC(Collector* prcc, GcOp op) const = 0;
};
typedef RefCountBaseGC<Mem_Stat> GASRefCountBaseType;
class GASRefCountBase : public GASRefCountBaseType
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class SlotInfo
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class Object : public GASRefCountBase
{
public:
    struct DynAttrsKey
    {
        struct HashFunctor
        {
        };
    };
    typedef HashLH<DynAttrsKey, Value, DynAttrsKey::HashFunctor> DynAttrsType;
protected:
    struct UserDataHolder : public NewOverrideBase<StatMV_VM_Instance_Mem>
    {
    };
private:
    SPtr<Traits>    pTraits;
    DynAttrsType    DynAttrs;
    UserDataHolder* pUserDataHolder;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class Slots
{
};
class Traits : public GASRefCountBase, public Slots
{
};
namespace ClassTraits
{
    class Traits : public AS3::Traits
    {
    };
}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace InstanceTraits
{
    class Traits : public AS3::Traits
    {
    };
    class CTraits : public Traits
    {
    };
}
class Instance : public AS3::Object
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    class Object : public Instance
    {
    };
}}
namespace InstanceTraits { namespace fl
{
    class Object : public CTraits
    {
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class NamespaceInstanceFactory;
namespace InstanceTraits { namespace fl
{
    class Namespace;
}}
namespace Instances { namespace fl
{
    class Namespace : public GASRefCountBase
    {
    public:
        const ASString& GetUri() const      { return Uri; }
    private:
        SPInt                           Kind:4;
        VM&                             VMRef;
        ASString                        Uri;
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    class QName : public Instances::fl::Object
    {
    public:
        void uriGet(Value& result);
        ASString        LocalName;
        SPtr<Namespace> Ns;
    };
}}
}}}
namespace Scaleform {
struct MemPoolImmediateFree
{
};
template <UPInt N = 512, UPInt A = sizeof(void*), class AFP = MemPoolImmediateFree>
class StackMemPool : AFP
{
};
}
namespace Scaleform {
class FmtResource
{
};
}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    void QName::uriGet(Value& result)
    {
        if (Ns.GetPtr())
            result = Ns->GetUri();
        else
            result.SetNull();
    }
}}
}}}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_QName_uriGet

// @f4 0x1421a85d0  Scaleform/gfx/as3/obj/net/as3_obj_net_urlrequest.h:240
namespace ns_Scaleform_GFx_AS3_Instances_fl_net_URLRequest_urlGet_AS3_Obj_All {
struct Inner {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t refCount;
    uint8_t unk1c[0x1ec];
    void* unk208;
};

struct VM {
    uint64_t unk00;
    uint64_t unk08;
    Inner* StringManagerRef;
};

struct Traits {
    uint64_t unk00;
    uint64_t _pRCC;
    uint64_t pNext;
    uint64_t pPrev;
    uint64_t unk20;
    uint64_t FirstOwnSlotNum;
    uint64_t Parent;
    uint64_t VArray_Data_Data;
    uint64_t VArray_Data_Size;
    uint64_t VArray_Data_Policy;
    uint64_t Set;
    uint64_t FirstOwnSlotInd;
    uint64_t FixedValueSlotNumber;
    uint64_t unk68;
    uint64_t Flags;
    uint64_t unk78;
    VM* pVM;
};

struct URLRequest {
    uint64_t unk00;
    uint64_t _pRCC;
    uint64_t pNext;
    uint64_t pPrev;
    uint64_t unk20;
    Traits* pTraits;
};

struct ASString {
    Inner* pNode;
};

void Scaleform_GFx_AS3_Instances_fl_net_URLRequest_urlGet_ASString(URLRequest* self, ASString* result);

ASString* Scaleform_GFx_AS3_Instances_fl_net_URLRequest_urlGet_AS3_Obj_All(URLRequest* self, ASString* result)
{
    Traits* outer = self->pTraits;
    VM* mid = outer->pVM;
    Inner* inner = mid->StringManagerRef;
    Inner* target = (Inner*)((uint8_t*)inner->unk208 + 0x40);
    result->pNode = target;
    ++target->refCount;
    Scaleform_GFx_AS3_Instances_fl_net_URLRequest_urlGet_ASString(self, result);
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_net_URLRequest_urlGet_AS3_Obj_All

// @f4 0x142b160f0  Scaleform/kernel/sf_hash.h:1209
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 Scaleform_Render_Matrix3x4_float_Identity;

// Sets the global matrix to identity.
void init_Scaleform_Render_Matrix3x4_float_Identity_AS3_Obj_All()
{
    memset(&Scaleform_Render_Matrix3x4_float_Identity, 0, sizeof(Scaleform_Render_Matrix3x4_float_Identity));
    Scaleform_Render_Matrix3x4_float_Identity.entry[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[2][2] = 1.0f;
}

// @f4 0x142b16130  Scaleform/gfx/as3/obj/as3_obj_array.cpp:1013
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Array_3 {
// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Instances_fl_Array_AS3pop();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_Array_3)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Array_3()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Array_3 = &Handler::Scaleform_GFx_AS3_Instances_fl_Array_AS3pop;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Array_3

// @f4 0x142b16160  Scaleform/gfx/as3/obj/as3_obj_array.cpp:1015
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Array_5 {
struct HavokCreateFlags
{
    HavokCreateFlags() : value(0) {}
    int value;
    int reserved;
};

struct HavokCreateEntry
{
    void* (*create)();
    HavokCreateFlags flags;
};

void* Scaleform_GFx_AS3_Instances_fl_Array_AS3reverse();

extern HavokCreateEntry Scaleform_GFx_AS3_ThunkFunc0_Method_Array_5;

// src: reasoned name (static initializer storing a create function and cleared flags)
void InitHavokCreateEntry()
{
    HavokCreateEntry entry = {Scaleform_GFx_AS3_Instances_fl_Array_AS3reverse, HavokCreateFlags()};
    Scaleform_GFx_AS3_ThunkFunc0_Method_Array_5 = entry;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Array_5

// @f4 0x142b16190  Scaleform/gfx/as3/obj/as3_obj_array.cpp:1017
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Array_7 {
// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Instances_fl_Array_AS3shift();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_Array_7)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Array_7()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Array_7 = &Handler::Scaleform_GFx_AS3_Instances_fl_Array_AS3shift;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Array_7

// @f4 0x142b161c0  Scaleform/gfx/as3/obj/as3_obj_array.cpp:1010
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Array_ulong {
// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Instances_fl_Array_lengthGet_ulong();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_Array_ulong)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Array_ulong()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Array_ulong = &Handler::Scaleform_GFx_AS3_Instances_fl_Array_lengthGet_ulong;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Array_ulong

// @f4 0x142b161f0  Scaleform/gfx/as3/obj/as3_obj_date.cpp:132
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_2 {
// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Instances_fl_Date_AS3toString();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_Date_2)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_2()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Date_2 = &Handler::Scaleform_GFx_AS3_Instances_fl_Date_AS3toString;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_2

// @f4 0x142b16220  Scaleform/gfx/as3/obj/as3_obj_date.cpp:133
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_3 {
// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Instances_fl_Date_AS3toDateString();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_Date_3)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_3()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Date_3 = &Handler::Scaleform_GFx_AS3_Instances_fl_Date_AS3toDateString;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_3

// @f4 0x142b16250  Scaleform/gfx/as3/obj/as3_obj_date.cpp:134
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_4 {
// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Instances_fl_Date_AS3toTimeString();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_Date_4)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_4()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Date_4 = &Handler::Scaleform_GFx_AS3_Instances_fl_Date_AS3toTimeString;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_4

// @f4 0x142b16280  Scaleform/gfx/as3/obj/as3_obj_date.cpp:135
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_5 {
// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Instances_fl_Date_AS3toLocaleString();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_Date_5)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_5()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Date_5 = &Handler::Scaleform_GFx_AS3_Instances_fl_Date_AS3toLocaleString;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_5

// @f4 0x142b162b0  Scaleform/gfx/as3/obj/as3_obj_date.cpp:136
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_6 {
// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Instances_fl_Date_AS3toLocaleDateString();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_Date_6)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_6()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Date_6 = &Handler::Scaleform_GFx_AS3_Instances_fl_Date_AS3toLocaleDateString;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_6

// @f4 0x142b162e0  Scaleform/gfx/as3/obj/as3_obj_date.cpp:137
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_7 {
// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Instances_fl_Date_AS3toLocaleTimeString();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_Date_7)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_7()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Date_7 = &Handler::Scaleform_GFx_AS3_Instances_fl_Date_AS3toLocaleTimeString;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_7

// @f4 0x142b16310  Scaleform/gfx/as3/obj/as3_obj_date.cpp:138
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_8 {
// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Instances_fl_Date_AS3toUTCString();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_Date_8)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_8()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Date_8 = &Handler::Scaleform_GFx_AS3_Instances_fl_Date_AS3toUTCString;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_8

// @f4 0x142b16340  Scaleform/gfx/as3/obj/as3_obj_date.cpp:139
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_9 {
// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Instances_fl_Date_AS3getUTCFullYear();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_Date_9)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_9()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Date_9 = &Handler::Scaleform_GFx_AS3_Instances_fl_Date_AS3getUTCFullYear;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_9

// @f4 0x142b16370  Scaleform/gfx/as3/obj/as3_obj_date.cpp:140
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_10 {
// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Instances_fl_Date_AS3getUTCMonth();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_Date_10)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_10()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Date_10 = &Handler::Scaleform_GFx_AS3_Instances_fl_Date_AS3getUTCMonth;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_10

// @f4 0x142b163a0  Scaleform/gfx/as3/obj/as3_obj_date.cpp:130
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_0 {
// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Instances_fl_Date_AS3valueOf();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_Date_0)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_0()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Date_0 = &Handler::Scaleform_GFx_AS3_Instances_fl_Date_AS3valueOf;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_0

// @f4 0x142b163d0  Scaleform/gfx/as3/obj/as3_obj_date.cpp:146
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_16 {
// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Instances_fl_Date_AS3getUTCMilliseconds();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_Date_16)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_16()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Date_16 = &Handler::Scaleform_GFx_AS3_Instances_fl_Date_AS3getUTCMilliseconds;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_16

// @f4 0x142b16400  Scaleform/gfx/as3/obj/as3_obj_date.cpp:147
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_17 {
// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Instances_fl_Date_AS3getFullYear();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_Date_17)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_17()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Date_17 = &Handler::Scaleform_GFx_AS3_Instances_fl_Date_AS3getFullYear;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_17

// @f4 0x142b16430  Scaleform/gfx/as3/obj/as3_obj_date.cpp:148
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_18 {
// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Instances_fl_Date_AS3getMonth();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_Date_18)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_18()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Date_18 = &Handler::Scaleform_GFx_AS3_Instances_fl_Date_AS3getMonth;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_18

// @f4 0x142b16460  Scaleform/gfx/as3/obj/as3_obj_date.cpp:149
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_19 {
// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Instances_fl_Date_AS3getDate();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_Date_19)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_19()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Date_19 = &Handler::Scaleform_GFx_AS3_Instances_fl_Date_AS3getDate;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_19

// @f4 0x142b16490  Scaleform/gfx/as3/obj/as3_obj_date.cpp:150
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_20 {
// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Instances_fl_Date_AS3getDay();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_Date_20)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_20()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Date_20 = &Handler::Scaleform_GFx_AS3_Instances_fl_Date_AS3getDay;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_20

// @f4 0x142b164c0  Scaleform/gfx/as3/obj/as3_obj_date.cpp:151
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_21 {
// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Instances_fl_Date_AS3getHours();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_Date_21)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_21()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Date_21 = &Handler::Scaleform_GFx_AS3_Instances_fl_Date_AS3getHours;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_21

// @f4 0x142b164f0  Scaleform/gfx/as3/obj/as3_obj_date.cpp:152
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_22 {
// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Instances_fl_Date_AS3getMinutes();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_Date_22)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_22()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Date_22 = &Handler::Scaleform_GFx_AS3_Instances_fl_Date_AS3getMinutes;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_22

// @f4 0x142b16520  Scaleform/gfx/as3/obj/as3_obj_date.cpp:153
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_23 {
// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Instances_fl_Date_AS3getSeconds();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_Date_23)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_23()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Date_23 = &Handler::Scaleform_GFx_AS3_Instances_fl_Date_AS3getSeconds;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_23

// @f4 0x142b16550  Scaleform/gfx/as3/obj/as3_obj_date.cpp:154
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_24 {
// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Instances_fl_Date_AS3getMilliseconds();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_Date_24)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_24()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Date_24 = &Handler::Scaleform_GFx_AS3_Instances_fl_Date_AS3getMilliseconds;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_24

// @f4 0x142b16580  Scaleform/gfx/as3/obj/as3_obj_date.cpp:155
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_25 {
// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Instances_fl_Date_AS3getTimezoneOffset();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_Date_25)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_25()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Date_25 = &Handler::Scaleform_GFx_AS3_Instances_fl_Date_AS3getTimezoneOffset;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_25

// @f4 0x142b165b0  Scaleform/gfx/as3/obj/as3_obj_date.cpp:156
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_26 {
// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Instances_fl_Date_AS3getTime();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_Date_26)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_26()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Date_26 = &Handler::Scaleform_GFx_AS3_Instances_fl_Date_AS3getTime;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_26

// @f4 0x142b165e0  Scaleform/gfx/as3/obj/as3_obj_date.cpp:171
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_41 {
// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Instances_fl_Date_fullYearGet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_Date_41)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_41()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Date_41 = &Handler::Scaleform_GFx_AS3_Instances_fl_Date_fullYearGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_41

// @f4 0x142b16610  Scaleform/gfx/as3/obj/as3_obj_date.cpp:173
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_43 {
// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Instances_fl_Date_monthGet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_Date_43)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_43()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Date_43 = &Handler::Scaleform_GFx_AS3_Instances_fl_Date_monthGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_43

// @f4 0x142b16640  Scaleform/gfx/as3/obj/as3_obj_date.cpp:175
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_45 {
// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Instances_fl_Date_dateGet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_Date_45)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_45()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Date_45 = &Handler::Scaleform_GFx_AS3_Instances_fl_Date_dateGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_45

// @f4 0x142b16670  Scaleform/gfx/as3/obj/as3_obj_date.cpp:177
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_47 {
// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Instances_fl_Date_hoursGet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_Date_47)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_47()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Date_47 = &Handler::Scaleform_GFx_AS3_Instances_fl_Date_hoursGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_47

// @f4 0x142b166a0  Scaleform/gfx/as3/obj/as3_obj_date.cpp:179
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_49 {
// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Instances_fl_Date_minutesGet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_Date_49)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_49()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Date_49 = &Handler::Scaleform_GFx_AS3_Instances_fl_Date_minutesGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_49

// @f4 0x142b166d0  Scaleform/gfx/as3/obj/as3_obj_date.cpp:181
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_51 {
// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Instances_fl_Date_secondsGet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_Date_51)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_51()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Date_51 = &Handler::Scaleform_GFx_AS3_Instances_fl_Date_secondsGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_51

// @f4 0x142b16700  Scaleform/gfx/as3/obj/as3_obj_date.cpp:183
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_53 {
// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Instances_fl_Date_millisecondsGet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_Date_53)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_53()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Date_53 = &Handler::Scaleform_GFx_AS3_Instances_fl_Date_millisecondsGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_53

// @f4 0x142b16730  Scaleform/gfx/as3/obj/as3_obj_date.cpp:185
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_55 {
// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Instances_fl_Date_fullYearUTCGet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_Date_55)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_55()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Date_55 = &Handler::Scaleform_GFx_AS3_Instances_fl_Date_fullYearUTCGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_55

// @f4 0x142b16760  Scaleform/gfx/as3/obj/as3_obj_date.cpp:187
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_57 {
// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Instances_fl_Date_monthUTCGet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_Date_57)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_57()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Date_57 = &Handler::Scaleform_GFx_AS3_Instances_fl_Date_monthUTCGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_57

// @f4 0x142b16790  Scaleform/gfx/as3/obj/as3_obj_date.cpp:189
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_59 {
// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Instances_fl_Date_dateUTCGet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_Date_59)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_59()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Date_59 = &Handler::Scaleform_GFx_AS3_Instances_fl_Date_dateUTCGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_59

// @f4 0x142b167c0  Scaleform/gfx/as3/obj/as3_obj_date.cpp:191
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_61 {
// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Instances_fl_Date_hoursUTCGet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_Date_61)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_61()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Date_61 = &Handler::Scaleform_GFx_AS3_Instances_fl_Date_hoursUTCGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_61

// @f4 0x142b167f0  Scaleform/gfx/as3/obj/as3_obj_date.cpp:193
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_63 {
// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Instances_fl_Date_minutesUTCGet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_Date_63)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_63()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Date_63 = &Handler::Scaleform_GFx_AS3_Instances_fl_Date_minutesUTCGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_63

// @f4 0x142b16820  Scaleform/gfx/as3/obj/as3_obj_date.cpp:195
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_65 {
// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Instances_fl_Date_secondsUTCGet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_Date_65)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_65()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Date_65 = &Handler::Scaleform_GFx_AS3_Instances_fl_Date_secondsUTCGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_65

// @f4 0x142b16850  Scaleform/gfx/as3/obj/as3_obj_date.cpp:197
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_67 {
// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Instances_fl_Date_millisecondsUTCGet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_Date_67)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_67()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Date_67 = &Handler::Scaleform_GFx_AS3_Instances_fl_Date_millisecondsUTCGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_67

// @f4 0x142b16880  Scaleform/gfx/as3/obj/as3_obj_date.cpp:199
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_69 {
// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Instances_fl_Date_timeGet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_Date_69)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_69()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Date_69 = &Handler::Scaleform_GFx_AS3_Instances_fl_Date_timeGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_69

// @f4 0x142b168b0  Scaleform/gfx/as3/obj/as3_obj_date.cpp:201
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_71 {
// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Instances_fl_Date_timezoneOffsetGet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_Date_71)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_71()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Date_71 = &Handler::Scaleform_GFx_AS3_Instances_fl_Date_timezoneOffsetGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_71

// @f4 0x142b168e0  Scaleform/gfx/as3/obj/as3_obj_date.cpp:202
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_72 {
// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Instances_fl_Date_dayGet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_Date_72)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_72()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Date_72 = &Handler::Scaleform_GFx_AS3_Instances_fl_Date_dayGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_72

// @f4 0x142b16910  Scaleform/gfx/as3/obj/as3_obj_date.cpp:203
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_73 {
// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Instances_fl_Date_dayUTCGet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_Date_73)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_73()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Date_73 = &Handler::Scaleform_GFx_AS3_Instances_fl_Date_dayUTCGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_73

// @f4 0x142b16940  Scaleform/gfx/as3/obj/as3_obj_date.cpp:141
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_11 {
// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Instances_fl_Date_AS3getUTCDate();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_Date_11)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_11()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Date_11 = &Handler::Scaleform_GFx_AS3_Instances_fl_Date_AS3getUTCDate;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_11

// @f4 0x142b16970  Scaleform/gfx/as3/obj/as3_obj_date.cpp:142
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_12 {
// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Instances_fl_Date_AS3getUTCDay();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_Date_12)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_12()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Date_12 = &Handler::Scaleform_GFx_AS3_Instances_fl_Date_AS3getUTCDay;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_12

// @f4 0x142b169a0  Scaleform/gfx/as3/obj/as3_obj_date.cpp:143
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_13 {
// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Instances_fl_Date_AS3getUTCHours();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_Date_13)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_13()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Date_13 = &Handler::Scaleform_GFx_AS3_Instances_fl_Date_AS3getUTCHours;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_13

// @f4 0x142b169d0  Scaleform/gfx/as3/obj/as3_obj_date.cpp:144
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_14 {
// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Instances_fl_Date_AS3getUTCMinutes();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_Date_14)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_14()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Date_14 = &Handler::Scaleform_GFx_AS3_Instances_fl_Date_AS3getUTCMinutes;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_14

// @f4 0x142b16a00  Scaleform/gfx/as3/obj/as3_obj_date.cpp:145
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_15 {
// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Instances_fl_Date_AS3getUTCSeconds();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_Date_15)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_15()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Date_15 = &Handler::Scaleform_GFx_AS3_Instances_fl_Date_AS3getUTCSeconds;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Date_15

// @f4 0x142b16a30  Scaleform/gfx/as3/obj/as3_obj_domain.cpp:253
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Classes_Domain {
// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Classes_fl_Domain_currentDomainGet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_Classes_Domain)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Classes_Domain()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Classes_Domain = &Handler::Scaleform_GFx_AS3_Classes_fl_Domain_currentDomainGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Classes_Domain

// @f4 0x142b16a60  Scaleform/gfx/as3/obj/as3_obj_domain.cpp:38
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Domain_1 {
// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Instances_fl_Domain_parentDomainGet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_Domain_1)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Domain_1()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Domain_1 = &Handler::Scaleform_GFx_AS3_Instances_fl_Domain_parentDomainGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Domain_1

// @f4 0x142b16a90  Scaleform/gfx/as3/obj/as3_obj_error.cpp:35
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Error_1 {
// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Instances_fl_Error_getStackTrace();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_Error_1)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Error_1()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Error_1 = &Handler::Scaleform_GFx_AS3_Instances_fl_Error_getStackTrace;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Error_1

// @f4 0x142b16ac0  Scaleform/gfx/as3/obj/as3_obj_error.cpp:39
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Error_2 {
// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Instances_fl_Error_toStringProto();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_Error_2)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Error_2()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Error_2 = &Handler::Scaleform_GFx_AS3_Instances_fl_Error_toStringProto;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Error_2

// @f4 0x142b16af0  Scaleform/gfx/as3/obj/as3_obj_error.cpp:34
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Error_long {
// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Instances_fl_Error_errorIDGet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_Error_long)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Error_long()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Error_long = &Handler::Scaleform_GFx_AS3_Instances_fl_Error_errorIDGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Error_long

// @f4 0x142b16b20  Scaleform/gfx/as3/obj/as3_obj_function.cpp:538
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_FunctionBase {
// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Instances_FunctionBase_lengthGet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_FunctionBase)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_FunctionBase()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_FunctionBase = &Handler::Scaleform_GFx_AS3_Instances_FunctionBase_lengthGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_FunctionBase

// @f4 0x142b16b50  Scaleform/gfx/as3/obj/as3_obj_global.cpp:102
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_GlobalObjectCPP {
// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Instances_fl_GlobalObjectCPP_getTimer();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_GlobalObjectCPP)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_GlobalObjectCPP()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_GlobalObjectCPP = &Handler::Scaleform_GFx_AS3_Instances_fl_GlobalObjectCPP_getTimer;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_GlobalObjectCPP

// @f4 0x142b16b80  Scaleform/gfx/as3/obj/as3_obj_math.cpp:284
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Math {
// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Classes_fl_Math_random();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_Math)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Math()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Math = &Handler::Scaleform_GFx_AS3_Classes_fl_Math_random;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Math

// @f4 0x142b16bb0  Scaleform/gfx/as3/obj/as3_obj_qname.cpp:36
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_QName_1 {
struct HandlerBase {
    virtual void HandleEvent();
};

struct EventReceiver {
    virtual void ReceiveEvent();
};

struct CallbackTarget : HandlerBase, EventReceiver {
    void Scaleform_GFx_AS3_Instances_fl_QName_uriGet();
};

typedef void (CallbackTarget::*EventCallback)();
extern "C" EventCallback Scaleform_GFx_AS3_ThunkFunc0_Method_QName_1;

void init_Scaleform_GFx_AS3_ThunkFunc0_Method_QName_1()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_QName_1 = &CallbackTarget::Scaleform_GFx_AS3_Instances_fl_QName_uriGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_QName_1

// @f4 0x142b16be0  Scaleform/gfx/as3/obj/as3_obj_qname.cpp:37
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_QName_2 {
// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Instances_fl_QName_AS3valueOf();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_QName_2)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_QName_2()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_QName_2 = &Handler::Scaleform_GFx_AS3_Instances_fl_QName_AS3valueOf;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_QName_2

// @f4 0x142b16c10  Scaleform/gfx/as3/obj/as3_obj_qname.cpp:38
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_QName_3 {
// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Instances_fl_QName_AS3toString();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_QName_3)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_QName_3()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_QName_3 = &Handler::Scaleform_GFx_AS3_Instances_fl_QName_AS3toString;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_QName_3

// @f4 0x142b16c40  Scaleform/gfx/as3/obj/as3_obj_qname.cpp:35
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_QName_0 {
// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Instances_fl_QName_localNameGet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_QName_0)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_QName_0()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_QName_0 = &Handler::Scaleform_GFx_AS3_Instances_fl_QName_localNameGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_QName_0

// @f4 0x142b16c70  Scaleform/gfx/as3/obj/as3_obj_regexp.cpp:45
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_RegExp_1 {
// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Instances_fl_RegExp_globalGet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_RegExp_1)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_RegExp_1()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_RegExp_1 = &Handler::Scaleform_GFx_AS3_Instances_fl_RegExp_globalGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_RegExp_1

// @f4 0x142b16ca0  Scaleform/gfx/as3/obj/as3_obj_regexp.cpp:46
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_RegExp_2 {
// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Instances_fl_RegExp_ignoreCaseGet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_RegExp_2)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_RegExp_2()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_RegExp_2 = &Handler::Scaleform_GFx_AS3_Instances_fl_RegExp_ignoreCaseGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_RegExp_2

// @f4 0x142b16cd0  Scaleform/gfx/as3/obj/as3_obj_regexp.cpp:47
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_RegExp_3 {
// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Instances_fl_RegExp_multilineGet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_RegExp_3)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_RegExp_3()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_RegExp_3 = &Handler::Scaleform_GFx_AS3_Instances_fl_RegExp_multilineGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_RegExp_3

// @f4 0x142b16d00  Scaleform/gfx/as3/obj/as3_obj_regexp.cpp:48
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_RegExp_4 {
// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Instances_fl_RegExp_lastIndexGet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_RegExp_4)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_RegExp_4()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_RegExp_4 = &Handler::Scaleform_GFx_AS3_Instances_fl_RegExp_lastIndexGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_RegExp_4

// @f4 0x142b16d30  Scaleform/gfx/as3/obj/as3_obj_regexp.cpp:50
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_RegExp_6 {
// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Instances_fl_RegExp_dotallGet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_RegExp_6)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_RegExp_6()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_RegExp_6 = &Handler::Scaleform_GFx_AS3_Instances_fl_RegExp_dotallGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_RegExp_6

// @f4 0x142b16d60  Scaleform/gfx/as3/obj/as3_obj_regexp.cpp:51
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_RegExp_7 {
// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Instances_fl_RegExp_extendedGet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_RegExp_7)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_RegExp_7()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_RegExp_7 = &Handler::Scaleform_GFx_AS3_Instances_fl_RegExp_extendedGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_RegExp_7

// @f4 0x142b16d90  Scaleform/gfx/as3/obj/as3_obj_regexp.cpp:44
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_RegExp_0 {
struct HavokCreateFlags
{
    HavokCreateFlags() : value(0) {}
    int value;
    int reserved;
};

struct HavokCreateEntry
{
    void* (*create)();
    HavokCreateFlags flags;
};

void* Scaleform_GFx_AS3_Instances_fl_RegExp_sourceGet_ASString();

extern HavokCreateEntry Scaleform_GFx_AS3_ThunkFunc0_Method_RegExp_0;

// src: reasoned name (static initializer storing a create function and cleared flags)
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_RegExp_0()
{
    HavokCreateEntry entry = {Scaleform_GFx_AS3_Instances_fl_RegExp_sourceGet_ASString, HavokCreateFlags()};
    Scaleform_GFx_AS3_ThunkFunc0_Method_RegExp_0 = entry;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_RegExp_0

// @f4 0x142b16dc0  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:5092
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_XML_1_Object {
// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Classes_fl_XML_settings();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_XML_1_Object)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_XML_1_Object()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_XML_1_Object = &Handler::Scaleform_GFx_AS3_Classes_fl_XML_settings;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_XML_1_Object

// @f4 0x142b16df0  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:5095
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_XML_4_Object {
// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Classes_fl_XML_AS3defaultSettings();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_XML_4_Object)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_XML_4_Object()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_XML_4_Object = &Handler::Scaleform_GFx_AS3_Classes_fl_XML_AS3defaultSettings;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_XML_4_Object

// @f4 0x142b16e20  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:5096
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_XML_5_Object {
// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Classes_fl_XML_defaultSettings();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_XML_5_Object)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_XML_5_Object()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_XML_5_Object = &Handler::Scaleform_GFx_AS3_Classes_fl_XML_defaultSettings;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_XML_5_Object

// @f4 0x142b16e50  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:5091
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Classes_XML_Object {
// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Classes_fl_XML_AS3settings();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_Classes_XML_Object)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Classes_XML_Object()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Classes_XML_Object = &Handler::Scaleform_GFx_AS3_Classes_fl_XML_AS3settings;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Classes_XML_Object

// @f4 0x142b16e80  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:3425
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_XML_2 {
// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Instances_fl_XML_AS3toString();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_XML_2)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_XML_2()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_XML_2 = &Handler::Scaleform_GFx_AS3_Instances_fl_XML_AS3toString;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_XML_2

// @f4 0x142b16eb0  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:3431
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_XML_8_XMLList {
// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Instances_fl_XML_AS3attributes_SPtr();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_XML_8_XMLList)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_XML_8_XMLList()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_XML_8_XMLList = &Handler::Scaleform_GFx_AS3_Instances_fl_XML_AS3attributes_SPtr;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_XML_8_XMLList

// @f4 0x142b16ee0  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:3433
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_XML_10 {
// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Instances_fl_XML_AS3childIndex();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_XML_10)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_XML_10()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_XML_10 = &Handler::Scaleform_GFx_AS3_Instances_fl_XML_AS3childIndex;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_XML_10

// @f4 0x142b16f10  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:3423
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_XML_0_XMLList {
// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Instances_fl_XML_prototypeGet_SPtr();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_XML_0_XMLList)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_XML_0_XMLList()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_XML_0_XMLList = &Handler::Scaleform_GFx_AS3_Instances_fl_XML_prototypeGet_SPtr;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_XML_0_XMLList

// @f4 0x142b16f40  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:3440
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_XML_17 {
struct __declspec(align(8)) CallbackState
{
    uint32_t index;
    CallbackState() : index(0) {}
};

struct CallbackBinding
{
    void (*invoke)();
    CallbackState state;
};

extern CallbackBinding Scaleform_GFx_AS3_ThunkFunc0_Method_XML_17;
void Scaleform_GFx_AS3_Instances_fl_XML_AS3hasComplexContent();

void init_Scaleform_GFx_AS3_ThunkFunc0_Method_XML_17()
{
    CallbackBinding binding = { Scaleform_GFx_AS3_Instances_fl_XML_AS3hasComplexContent, CallbackState() };
    Scaleform_GFx_AS3_ThunkFunc0_Method_XML_17 = binding;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_XML_17

// @f4 0x142b16f70  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:3441
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_XML_18 {
// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Instances_fl_XML_AS3hasSimpleContent();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_XML_18)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_XML_18()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_XML_18 = &Handler::Scaleform_GFx_AS3_Instances_fl_XML_AS3hasSimpleContent;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_XML_18

// @f4 0x142b16fa0  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:3442
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_19_Array {
// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Instances_fl_XML_AS3inScopeNamespaces_SPtr();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_19_Array)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_19_Array()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_19_Array = &Handler::Scaleform_GFx_AS3_Instances_fl_XML_AS3inScopeNamespaces_SPtr;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_19_Array

// @f4 0x142b16fd0  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:3445
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_XML_22 {
// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Instances_fl_XML_AS3length();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_XML_22)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_XML_22()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_XML_22 = &Handler::Scaleform_GFx_AS3_Instances_fl_XML_AS3length;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_XML_22

// @f4 0x142b17000  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:3446
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_XML_23 {
// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Instances_fl_XML_AS3localName();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_XML_23)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_XML_23()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_XML_23 = &Handler::Scaleform_GFx_AS3_Instances_fl_XML_AS3localName;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_XML_23

// @f4 0x142b17030  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:3447
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_24_QName {
// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Instances_fl_XML_AS3name_SPtr();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_24_QName)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_24_QName()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_24_QName = &Handler::Scaleform_GFx_AS3_Instances_fl_XML_AS3name_SPtr;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_24_QName

// @f4 0x142b17060  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:3449
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_26_Array {
struct InstanceBase0
{
    void* unk00;
};

struct InstanceBase1
{
    void* unk00;
};

struct Instance : InstanceBase0, InstanceBase1
{
    void Scaleform_GFx_AS3_Instances_fl_XML_AS3namespaceDeclarations_SPtr(void* result);
};

extern void (Instance::*Scaleform_GFx_AS3_ThunkFunc0_Method_26_Array)(void* result);

// Stores the method pointer used by the native thunk.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_26_Array()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_26_Array = &Instance::Scaleform_GFx_AS3_Instances_fl_XML_AS3namespaceDeclarations_SPtr;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_26_Array

// @f4 0x142b17090  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:3450
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_XML_27 {
// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Instances_fl_XML_AS3nodeKind();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_XML_27)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_XML_27()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_XML_27 = &Handler::Scaleform_GFx_AS3_Instances_fl_XML_AS3nodeKind;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_XML_27

// @f4 0x142b170c0  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:3451
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_XML_28 {
// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Instances_fl_XML_AS3normalize();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_XML_28)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_XML_28()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_XML_28 = &Handler::Scaleform_GFx_AS3_Instances_fl_XML_AS3normalize;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_XML_28

// @f4 0x142b170f0  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:3452
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_XML_29 {
// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Instances_fl_XML_AS3parent();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_XML_29)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_XML_29()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_XML_29 = &Handler::Scaleform_GFx_AS3_Instances_fl_XML_AS3parent;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_XML_29

// @f4 0x142b17120  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:3461
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_XML_38 {
// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Instances_fl_XML_AS3text_SPtr();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_XML_38)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_XML_38()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_XML_38 = &Handler::Scaleform_GFx_AS3_Instances_fl_XML_AS3text_SPtr;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_XML_38

// @f4 0x142b17150  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:3462
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_XML_39 {
// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Instances_fl_XML_AS3toXMLString();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_XML_39)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_XML_39()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_XML_39 = &Handler::Scaleform_GFx_AS3_Instances_fl_XML_AS3toXMLString;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_XML_39

// @f4 0x142b17180  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:3463
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_XML_40 {
// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Instances_fl_XML_AS3valueOf();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_XML_40)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_XML_40()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_XML_40 = &Handler::Scaleform_GFx_AS3_Instances_fl_XML_AS3valueOf;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_XML_40

// @f4 0x142b171b0  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:3434
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_XML_11 {
// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Instances_fl_XML_AS3children_SPtr();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_XML_11)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_XML_11()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_XML_11 = &Handler::Scaleform_GFx_AS3_Instances_fl_XML_AS3children_SPtr;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_XML_11

// @f4 0x142b171e0  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:3435
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_XML_12 {
// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Instances_fl_XML_AS3comments_SPtr();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_XML_12)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_XML_12()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_XML_12 = &Handler::Scaleform_GFx_AS3_Instances_fl_XML_AS3comments_SPtr;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_XML_12

// @f4 0x142b17210  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:3437
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_XML_14 {
// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Instances_fl_XML_AS3copy();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_XML_14)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_XML_14()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_XML_14 = &Handler::Scaleform_GFx_AS3_Instances_fl_XML_AS3copy;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_XML_14

// @f4 0x142b17240  Scaleform/gfx/as3/obj/as3_obj_xmllist.cpp:77
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_XMLList_long {
// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Instances_fl_XMLList_AS3length();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_XMLList_long)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_XMLList_long()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_XMLList_long = &Handler::Scaleform_GFx_AS3_Instances_fl_XMLList_AS3length;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_XMLList_long

// @f4 0x142b17270  Scaleform/gfx/as3/obj/as3_obj_xmllist.cpp:78
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_XMLList_3 {
// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Instances_fl_XMLList_AS3toString();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_XMLList_3)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_XMLList_3()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_XMLList_3 = &Handler::Scaleform_GFx_AS3_Instances_fl_XMLList_AS3toString;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_XMLList_3

// @f4 0x142b172a0  Scaleform/gfx/as3/obj/as3_obj_xmllist.cpp:79
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_XMLList_4 {
// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Instances_fl_XMLList_AS3valueOf();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_XMLList_4)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_XMLList_4()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_XMLList_4 = &Handler::Scaleform_GFx_AS3_Instances_fl_XMLList_AS3valueOf;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_XMLList_4

// @f4 0x142b172d0  Scaleform/gfx/as3/obj/as3_obj_xmllist.cpp:82
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_XMLList_8 {
// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Instances_fl_XMLList_AS3attributes();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_XMLList_8)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_XMLList_8()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_XMLList_8 = &Handler::Scaleform_GFx_AS3_Instances_fl_XMLList_AS3attributes;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_XMLList_8

// @f4 0x142b17300  Scaleform/gfx/as3/obj/as3_obj_xmllist.cpp:84
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_XMLList_10 {
// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Instances_fl_XMLList_AS3children();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_XMLList_10)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_XMLList_10()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_XMLList_10 = &Handler::Scaleform_GFx_AS3_Instances_fl_XMLList_AS3children;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_XMLList_10

// @f4 0x142b17330  Scaleform/gfx/as3/obj/as3_obj_xmllist.cpp:75
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_XMLList_0 {
// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Instances_fl_XMLList_prototypeGet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_XMLList_0)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_XMLList_0()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_XMLList_0 = &Handler::Scaleform_GFx_AS3_Instances_fl_XMLList_prototypeGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_XMLList_0

// @f4 0x142b17360  Scaleform/gfx/as3/obj/as3_obj_xmllist.cpp:90
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_XMLList_16 {
// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Instances_fl_XMLList_AS3hasComplexContent();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_XMLList_16)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_XMLList_16()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_XMLList_16 = &Handler::Scaleform_GFx_AS3_Instances_fl_XMLList_AS3hasComplexContent;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_XMLList_16

// @f4 0x142b17390  Scaleform/gfx/as3/obj/as3_obj_xmllist.cpp:91
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_XMLList_17 {
// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Instances_fl_XMLList_AS3hasSimpleContent();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_XMLList_17)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_XMLList_17()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_XMLList_17 = &Handler::Scaleform_GFx_AS3_Instances_fl_XMLList_AS3hasSimpleContent;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_XMLList_17

// @f4 0x142b173c0  Scaleform/gfx/as3/obj/as3_obj_xmllist.cpp:92
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_18_QName {
// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Instances_fl_XMLList_AS3name_SPtr();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_18_QName)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_18_QName()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_18_QName = &Handler::Scaleform_GFx_AS3_Instances_fl_XMLList_AS3name_SPtr;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_18_QName

// @f4 0x142b173f0  Scaleform/gfx/as3/obj/as3_obj_xmllist.cpp:93
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_XMLList_19 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_XMLList_AS3normalize();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_XMLList_19)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_XMLList_19()
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_XMLList_19 = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_XMLList_AS3normalize;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_XMLList_19

// @f4 0x142b17420  Scaleform/gfx/as3/obj/as3_obj_xmllist.cpp:94
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_XMLList_20 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_XMLList_AS3parent();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_XMLList_20)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_XMLList_20()
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_XMLList_20 = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_XMLList_AS3parent;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_XMLList_20

// @f4 0x142b17450  Scaleform/gfx/as3/obj/as3_obj_xmllist.cpp:96
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_XMLList_22 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_XMLList_AS3text();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_XMLList_22)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_XMLList_22()
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_XMLList_22 = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_XMLList_AS3text;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_XMLList_22

// @f4 0x142b17480  Scaleform/gfx/as3/obj/as3_obj_xmllist.cpp:97
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_XMLList_23 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_XMLList_AS3toXMLString_ASString();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_XMLList_23)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_XMLList_23()
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_XMLList_23 = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_XMLList_AS3toXMLString_ASString;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_XMLList_23

// @f4 0x142b174b0  Scaleform/gfx/as3/obj/as3_obj_xmllist.cpp:100
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_XMLList_26 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_XMLList_AS3childIndex();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_XMLList_26)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_XMLList_26()
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_XMLList_26 = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_XMLList_AS3childIndex;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_XMLList_26

// @f4 0x142b174e0  Scaleform/gfx/as3/obj/as3_obj_xmllist.cpp:101
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_27_Array {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_XMLList_AS3inScopeNamespaces_SPtr();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_27_Array)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_27_Array()
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_27_Array = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_XMLList_AS3inScopeNamespaces_SPtr;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_27_Array

// @f4 0x142b17510  Scaleform/gfx/as3/obj/as3_obj_xmllist.cpp:104
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_XMLList_30 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_XMLList_AS3nodeKind();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_XMLList_30)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_XMLList_30()
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_XMLList_30 = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_XMLList_AS3nodeKind;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_XMLList_30

// @f4 0x142b17540  Scaleform/gfx/as3/obj/as3_obj_xmllist.cpp:106
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_XMLList_32 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_XMLList_AS3localName();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_XMLList_32)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_XMLList_32()
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_XMLList_32 = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_XMLList_AS3localName;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_XMLList_32

// @f4 0x142b17570  Scaleform/gfx/as3/obj/as3_obj_xmllist.cpp:107
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_33_Array {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_XMLList_AS3namespaceDeclarations_SPtr();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_33_Array)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_33_Array()
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_33_Array = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_XMLList_AS3namespaceDeclarations_SPtr;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_33_Array

// @f4 0x142b175a0  Scaleform/gfx/as3/obj/as3_obj_xmllist.cpp:85
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_XMLList_11 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_XMLList_AS3comments();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_XMLList_11)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_XMLList_11()
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_XMLList_11 = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_XMLList_AS3comments;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_XMLList_11

// @f4 0x142b175d0  Scaleform/gfx/as3/obj/as3_obj_xmllist.cpp:87
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_XMLList_13 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_XMLList_AS3copy();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_XMLList_13)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_XMLList_13()
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_XMLList_13 = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_XMLList_AS3copy;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_XMLList_13

// @f4 0x142b17600  Scaleform/gfx/as3/obj/as3_obj_array.cpp:1011
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Array_ulong {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_Array_lengthSet();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_Array_ulong)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_Array_ulong()
{
	Scaleform_GFx_AS3_ThunkFunc1_Method_Array_ulong = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_Array_lengthSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Array_ulong

// @f4 0x142b17630  Scaleform/gfx/as3/obj/as3_obj_date.cpp:1732
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Date_0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Classes_fl_Date_parse();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_Date_0)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_Date_0()
{
	Scaleform_GFx_AS3_ThunkFunc1_Method_Date_0 = &MemberOwner::Scaleform_GFx_AS3_Classes_fl_Date_parse;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Date_0

// @f4 0x142b17660  Scaleform/gfx/as3/obj/as3_obj_date.cpp:131
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Date_1 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_Date_AS3setTime();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_Date_1)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_Date_1()
{
	Scaleform_GFx_AS3_ThunkFunc1_Method_Date_1 = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_Date_AS3setTime;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Date_1

// @f4 0x142b17690  Scaleform/gfx/as3/obj/as3_obj_date.cpp:172
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Date_42 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_Date_fullYearSet();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_Date_42)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_Date_42()
{
	Scaleform_GFx_AS3_ThunkFunc1_Method_Date_42 = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_Date_fullYearSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Date_42

// @f4 0x142b176c0  Scaleform/gfx/as3/obj/as3_obj_date.cpp:174
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Date_44 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_Date_monthSet();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_Date_44)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_Date_44()
{
	Scaleform_GFx_AS3_ThunkFunc1_Method_Date_44 = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_Date_monthSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Date_44

// @f4 0x142b176f0  Scaleform/gfx/as3/obj/as3_obj_date.cpp:176
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Date_46 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_Date_dateSet();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_Date_46)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_Date_46()
{
	Scaleform_GFx_AS3_ThunkFunc1_Method_Date_46 = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_Date_dateSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Date_46

// @f4 0x142b17720  Scaleform/gfx/as3/obj/as3_obj_date.cpp:178
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Date_48 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_Date_hoursSet();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_Date_48)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_Date_48()
{
	Scaleform_GFx_AS3_ThunkFunc1_Method_Date_48 = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_Date_hoursSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Date_48

// @f4 0x142b17750  Scaleform/gfx/as3/obj/as3_obj_date.cpp:180
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Date_50 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_Date_minutesSet();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_Date_50)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_Date_50()
{
	Scaleform_GFx_AS3_ThunkFunc1_Method_Date_50 = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_Date_minutesSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Date_50

// @f4 0x142b17780  Scaleform/gfx/as3/obj/as3_obj_date.cpp:182
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Date_52 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_Date_secondsSet();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_Date_52)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_Date_52()
{
	Scaleform_GFx_AS3_ThunkFunc1_Method_Date_52 = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_Date_secondsSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Date_52

// @f4 0x142b177b0  Scaleform/gfx/as3/obj/as3_obj_date.cpp:184
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Date_54 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_Date_millisecondsSet();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_Date_54)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_Date_54()
{
	Scaleform_GFx_AS3_ThunkFunc1_Method_Date_54 = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_Date_millisecondsSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Date_54

// @f4 0x142b177e0  Scaleform/gfx/as3/obj/as3_obj_date.cpp:186
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Date_56 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_Date_fullYearUTCSet();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_Date_56)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_Date_56()
{
	Scaleform_GFx_AS3_ThunkFunc1_Method_Date_56 = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_Date_fullYearUTCSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Date_56

// @f4 0x142b17810  Scaleform/gfx/as3/obj/as3_obj_date.cpp:188
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Date_58 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_Date_monthUTCSet();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_Date_58)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_Date_58()
{
	Scaleform_GFx_AS3_ThunkFunc1_Method_Date_58 = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_Date_monthUTCSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Date_58

// @f4 0x142b17840  Scaleform/gfx/as3/obj/as3_obj_date.cpp:190
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Date_60 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_Date_dateUTCSet();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_Date_60)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_Date_60()
{
	Scaleform_GFx_AS3_ThunkFunc1_Method_Date_60 = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_Date_dateUTCSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Date_60

// @f4 0x142b17870  Scaleform/gfx/as3/obj/as3_obj_date.cpp:192
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Date_62 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_Date_hoursUTCSet();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_Date_62)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_Date_62()
{
	Scaleform_GFx_AS3_ThunkFunc1_Method_Date_62 = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_Date_hoursUTCSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Date_62

// @f4 0x142b178a0  Scaleform/gfx/as3/obj/as3_obj_date.cpp:194
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Date_64 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_Date_minutesUTCSet();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_Date_64)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_Date_64()
{
	Scaleform_GFx_AS3_ThunkFunc1_Method_Date_64 = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_Date_minutesUTCSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Date_64

// @f4 0x142b178d0  Scaleform/gfx/as3/obj/as3_obj_date.cpp:196
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Date_66 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_Date_secondsUTCSet();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_Date_66)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_Date_66()
{
	Scaleform_GFx_AS3_ThunkFunc1_Method_Date_66 = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_Date_secondsUTCSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Date_66

// @f4 0x142b17900  Scaleform/gfx/as3/obj/as3_obj_date.cpp:198
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Date_68 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_Date_millisecondsUTCSet();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_Date_68)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_Date_68()
{
	Scaleform_GFx_AS3_ThunkFunc1_Method_Date_68 = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_Date_millisecondsUTCSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Date_68

// @f4 0x142b17930  Scaleform/gfx/as3/obj/as3_obj_date.cpp:200
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Date_70 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_Date_timeSet();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_Date_70)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_Date_70()
{
	Scaleform_GFx_AS3_ThunkFunc1_Method_Date_70 = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_Date_timeSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Date_70

// @f4 0x142b17960  Scaleform/gfx/as3/obj/as3_obj_domain.cpp:39
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Domain_2 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_Domain_getClass();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_Domain_2)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_Domain_2()
{
	Scaleform_GFx_AS3_ThunkFunc1_Method_Domain_2 = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_Domain_getClass;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Domain_2

// @f4 0x142b17990  Scaleform/gfx/as3/obj/as3_obj_domain.cpp:40
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Domain_3 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_Domain_load();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_Domain_3)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_Domain_3()
{
	Scaleform_GFx_AS3_ThunkFunc1_Method_Domain_3 = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_Domain_load;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Domain_3

// @f4 0x142b179c0  Scaleform/gfx/as3/obj/as3_obj_domain.cpp:37
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Domain_0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_Domain_loadBytes();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_Domain_0)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_Domain_0()
{
	Scaleform_GFx_AS3_ThunkFunc1_Method_Domain_0 = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_Domain_loadBytes;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Domain_0

// @f4 0x142b179f0  Scaleform/gfx/as3/obj/as3_obj_error.cpp:225
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Error {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Classes_fl_Error_getErrorMessage();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_Error)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_Error()
{
	Scaleform_GFx_AS3_ThunkFunc1_Method_Error = &MemberOwner::Scaleform_GFx_AS3_Classes_fl_Error_getErrorMessage;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Error

// @f4 0x142b17a20  Scaleform/gfx/as3/obj/as3_obj_global.cpp:60
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_GlobalObjectCPP_46 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_GlobalObjectCPP_decodeURI();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_GlobalObjectCPP_46)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_GlobalObjectCPP_46()
{
	Scaleform_GFx_AS3_ThunkFunc1_Method_GlobalObjectCPP_46 = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_GlobalObjectCPP_decodeURI;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_GlobalObjectCPP_46

// @f4 0x142b17a50  Scaleform/gfx/as3/obj/as3_obj_global.cpp:61
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_GlobalObjectCPP_47 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_GlobalObjectCPP_decodeURIComponent();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_GlobalObjectCPP_47)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_GlobalObjectCPP_47()
{
	Scaleform_GFx_AS3_ThunkFunc1_Method_GlobalObjectCPP_47 = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_GlobalObjectCPP_decodeURIComponent;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_GlobalObjectCPP_47

// @f4 0x142b17a80  Scaleform/gfx/as3/obj/as3_obj_global.cpp:62
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_GlobalObjectCPP_48 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_GlobalObjectCPP_encodeURI();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_GlobalObjectCPP_48)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_GlobalObjectCPP_48()
{
	Scaleform_GFx_AS3_ThunkFunc1_Method_GlobalObjectCPP_48 = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_GlobalObjectCPP_encodeURI;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_GlobalObjectCPP_48

// @f4 0x142b17ab0  Scaleform/gfx/as3/obj/as3_obj_global.cpp:63
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_GlobalObjectCPP_49 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_GlobalObjectCPP_encodeURIComponent();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_GlobalObjectCPP_49)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_GlobalObjectCPP_49()
{
	Scaleform_GFx_AS3_ThunkFunc1_Method_GlobalObjectCPP_49 = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_GlobalObjectCPP_encodeURIComponent;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_GlobalObjectCPP_49

// @f4 0x142b17ae0  Scaleform/gfx/as3/obj/as3_obj_global.cpp:64
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_GlobalObjectCPP_50 {
struct HandlerBase
{
    virtual void HandleEvent();
};

struct EventReceiver
{
    virtual void ReceiveEvent();
};

struct CallbackTarget : HandlerBase, EventReceiver
{
    void Scaleform_GFx_AS3_Instances_fl_GlobalObjectCPP_isNaN();
};

typedef void (CallbackTarget::*EventCallback)();
extern EventCallback Scaleform_GFx_AS3_ThunkFunc1_Method_GlobalObjectCPP_50;

void init_Scaleform_GFx_AS3_ThunkFunc1_Method_GlobalObjectCPP_50()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_GlobalObjectCPP_50 = &CallbackTarget::Scaleform_GFx_AS3_Instances_fl_GlobalObjectCPP_isNaN;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_GlobalObjectCPP_50

// @f4 0x142b17b10  Scaleform/gfx/as3/obj/as3_obj_global.cpp:65
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_GlobalObjectCPP_51 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_GlobalObjectCPP_isFinite();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_GlobalObjectCPP_51)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_GlobalObjectCPP_51()
{
	Scaleform_GFx_AS3_ThunkFunc1_Method_GlobalObjectCPP_51 = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_GlobalObjectCPP_isFinite;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_GlobalObjectCPP_51

// @f4 0x142b17b40  Scaleform/gfx/as3/obj/as3_obj_global.cpp:67
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_GlobalObjectCPP_53 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_GlobalObjectCPP_parseFloat();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_GlobalObjectCPP_53)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_GlobalObjectCPP_53()
{
	Scaleform_GFx_AS3_ThunkFunc1_Method_GlobalObjectCPP_53 = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_GlobalObjectCPP_parseFloat;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_GlobalObjectCPP_53

// @f4 0x142b17b70  Scaleform/gfx/as3/obj/as3_obj_global.cpp:70
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_GlobalObjectCPP_56 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_GlobalObjectCPP_isXMLName();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_GlobalObjectCPP_56)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_GlobalObjectCPP_56()
{
	Scaleform_GFx_AS3_ThunkFunc1_Method_GlobalObjectCPP_56 = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_GlobalObjectCPP_isXMLName;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_GlobalObjectCPP_56

// @f4 0x142b17ba0  Scaleform/gfx/as3/obj/as3_obj_global.cpp:78
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_74_Class {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_GlobalObjectCPP_getClassByAlias();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_74_Class)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_74_Class()
{
	Scaleform_GFx_AS3_ThunkFunc1_Method_74_Class = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_GlobalObjectCPP_getClassByAlias;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_74_Class

// @f4 0x142b17bd0  Scaleform/gfx/as3/obj/as3_obj_global.cpp:95
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_GlobalObjectCPP_83 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_GlobalObjectCPP_clearInterval();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_GlobalObjectCPP_83)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_GlobalObjectCPP_83()
{
	Scaleform_GFx_AS3_ThunkFunc1_Method_GlobalObjectCPP_83 = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_GlobalObjectCPP_clearInterval;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_GlobalObjectCPP_83

// @f4 0x142b17c00  Scaleform/gfx/as3/obj/as3_obj_global.cpp:96
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_GlobalObjectCPP_84 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_GlobalObjectCPP_clearTimeout();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_GlobalObjectCPP_84)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_GlobalObjectCPP_84()
{
	Scaleform_GFx_AS3_ThunkFunc1_Method_GlobalObjectCPP_84 = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_GlobalObjectCPP_clearTimeout;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_GlobalObjectCPP_84

// @f4 0x142b17c30  Scaleform/gfx/as3/obj/as3_obj_global.cpp:97
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_GlobalObjectCPP_85 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_GlobalObjectCPP_describeType();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_GlobalObjectCPP_85)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_GlobalObjectCPP_85()
{
	Scaleform_GFx_AS3_ThunkFunc1_Method_GlobalObjectCPP_85 = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_GlobalObjectCPP_describeType;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_GlobalObjectCPP_85

// @f4 0x142b17c60  Scaleform/gfx/as3/obj/as3_obj_global.cpp:98
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_GlobalObjectCPP_86 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_GlobalObjectCPP_escapeMultiByte();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_GlobalObjectCPP_86)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_GlobalObjectCPP_86()
{
	Scaleform_GFx_AS3_ThunkFunc1_Method_GlobalObjectCPP_86 = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_GlobalObjectCPP_escapeMultiByte;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_GlobalObjectCPP_86

// @f4 0x142b17c90  Scaleform/gfx/as3/obj/as3_obj_global.cpp:99
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_GlobalObjectCPP_87 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_GlobalObjectCPP_getDefinitionByName();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_GlobalObjectCPP_87)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_GlobalObjectCPP_87()
{
	Scaleform_GFx_AS3_ThunkFunc1_Method_GlobalObjectCPP_87 = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_GlobalObjectCPP_getDefinitionByName;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_GlobalObjectCPP_87

// @f4 0x142b17cc0  Scaleform/gfx/as3/obj/as3_obj_global.cpp:100
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_GlobalObjectCPP_88 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_GlobalObjectCPP_getQualifiedClassName();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_GlobalObjectCPP_88)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_GlobalObjectCPP_88()
{
	Scaleform_GFx_AS3_ThunkFunc1_Method_GlobalObjectCPP_88 = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_GlobalObjectCPP_getQualifiedClassName;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_GlobalObjectCPP_88

// @f4 0x142b17cf0  Scaleform/gfx/as3/obj/as3_obj_global.cpp:101
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_GlobalObjectCPP_89 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_GlobalObjectCPP_getQualifiedSuperclassName();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_GlobalObjectCPP_89)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_GlobalObjectCPP_89()
{
	Scaleform_GFx_AS3_ThunkFunc1_Method_GlobalObjectCPP_89 = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_GlobalObjectCPP_getQualifiedSuperclassName;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_GlobalObjectCPP_89

// @f4 0x142b17d20  Scaleform/gfx/as3/obj/as3_obj_global.cpp:105
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_GlobalObjectCPP_93 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_GlobalObjectCPP_unescapeMultiByte();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_GlobalObjectCPP_93)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_GlobalObjectCPP_93()
{
	Scaleform_GFx_AS3_ThunkFunc1_Method_GlobalObjectCPP_93 = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_GlobalObjectCPP_unescapeMultiByte;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_GlobalObjectCPP_93

// @f4 0x142b17d50  Scaleform/gfx/as3/obj/as3_obj_math.cpp:268
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Classes_Math {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Classes_fl_Math_acos();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_Classes_Math)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_Classes_Math()
{
	Scaleform_GFx_AS3_ThunkFunc1_Method_Classes_Math = &MemberOwner::Scaleform_GFx_AS3_Classes_fl_Math_acos;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Classes_Math

// @f4 0x142b17d80  Scaleform/gfx/as3/obj/as3_obj_math.cpp:269
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Math_2 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Classes_fl_Math_asin();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_Math_2)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_Math_2()
{
	Scaleform_GFx_AS3_ThunkFunc1_Method_Math_2 = &MemberOwner::Scaleform_GFx_AS3_Classes_fl_Math_asin;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Math_2

// @f4 0x142b17db0  Scaleform/gfx/as3/obj/as3_obj_math.cpp:270
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Math_3 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Classes_fl_Math_atan();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_Math_3)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_Math_3()
{
	Scaleform_GFx_AS3_ThunkFunc1_Method_Math_3 = &MemberOwner::Scaleform_GFx_AS3_Classes_fl_Math_atan;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Math_3

// @f4 0x142b17de0  Scaleform/gfx/as3/obj/as3_obj_math.cpp:272
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Math_5 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Classes_fl_Math_ceil();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_Math_5)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_Math_5()
{
	Scaleform_GFx_AS3_ThunkFunc1_Method_Math_5 = &MemberOwner::Scaleform_GFx_AS3_Classes_fl_Math_ceil;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Math_5

// @f4 0x142b17e10  Scaleform/gfx/as3/obj/as3_obj_math.cpp:273
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Math_6 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Classes_fl_Math_cos();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_Math_6)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_Math_6()
{
	Scaleform_GFx_AS3_ThunkFunc1_Method_Math_6 = &MemberOwner::Scaleform_GFx_AS3_Classes_fl_Math_cos;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Math_6

// @f4 0x142b17e40  Scaleform/gfx/as3/obj/as3_obj_math.cpp:274
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Math_7 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Classes_fl_Math_exp();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_Math_7)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_Math_7()
{
	Scaleform_GFx_AS3_ThunkFunc1_Method_Math_7 = &MemberOwner::Scaleform_GFx_AS3_Classes_fl_Math_exp;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Math_7

// @f4 0x142b17e70  Scaleform/gfx/as3/obj/as3_obj_math.cpp:275
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Math_8 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Classes_fl_Math_floor();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_Math_8)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_Math_8()
{
	Scaleform_GFx_AS3_ThunkFunc1_Method_Math_8 = &MemberOwner::Scaleform_GFx_AS3_Classes_fl_Math_floor;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Math_8

// @f4 0x142b17ea0  Scaleform/gfx/as3/obj/as3_obj_math.cpp:276
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Math_9 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Classes_fl_Math_log();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_Math_9)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_Math_9()
{
	Scaleform_GFx_AS3_ThunkFunc1_Method_Math_9 = &MemberOwner::Scaleform_GFx_AS3_Classes_fl_Math_log;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Math_9

// @f4 0x142b17ed0  Scaleform/gfx/as3/obj/as3_obj_math.cpp:277
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Math_10 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Classes_fl_Math_round();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_Math_10)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_Math_10()
{
	Scaleform_GFx_AS3_ThunkFunc1_Method_Math_10 = &MemberOwner::Scaleform_GFx_AS3_Classes_fl_Math_round;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Math_10

// @f4 0x142b17f00  Scaleform/gfx/as3/obj/as3_obj_math.cpp:267
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Math_0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Classes_fl_Math_abs();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_Math_0)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_Math_0()
{
	Scaleform_GFx_AS3_ThunkFunc1_Method_Math_0 = &MemberOwner::Scaleform_GFx_AS3_Classes_fl_Math_abs;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Math_0

// @f4 0x142b17f30  Scaleform/gfx/as3/obj/as3_obj_math.cpp:278
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Math_11 {
struct MathContext;

struct __declspec(align(8)) CallbackState
{
    uint32_t index;

    CallbackState() : index(0) {}
};

struct MathCallback
{
    void (*invoke)(MathContext* context, double* result, double argument);
    CallbackState state;
};

extern MathCallback Scaleform_GFx_AS3_ThunkFunc1_Method_Math_11;

void Scaleform_GFx_AS3_Classes_fl_Math_sin(MathContext* context, double* result, double argument);

void init_Scaleform_GFx_AS3_ThunkFunc1_Method_Math_11()
{
    MathCallback binding = {Scaleform_GFx_AS3_Classes_fl_Math_sin, CallbackState()};
    Scaleform_GFx_AS3_ThunkFunc1_Method_Math_11 = binding;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Math_11

// @f4 0x142b17f60  Scaleform/gfx/as3/obj/as3_obj_math.cpp:279
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Math_12 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Classes_fl_Math_sqrt();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_Math_12)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_Math_12()
{
	Scaleform_GFx_AS3_ThunkFunc1_Method_Math_12 = &MemberOwner::Scaleform_GFx_AS3_Classes_fl_Math_sqrt;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Math_12

// @f4 0x142b17f90  Scaleform/gfx/as3/obj/as3_obj_math.cpp:280
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Math_13 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Classes_fl_Math_tan();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_Math_13)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_Math_13()
{
	Scaleform_GFx_AS3_ThunkFunc1_Method_Math_13 = &MemberOwner::Scaleform_GFx_AS3_Classes_fl_Math_tan;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Math_13

// @f4 0x142b17fc0  Scaleform/gfx/as3/obj/as3_obj_regexp.cpp:49
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_RegExp_5 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_RegExp_lastIndexSet();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_RegExp_5)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_RegExp_5()
{
	Scaleform_GFx_AS3_ThunkFunc1_Method_RegExp_5 = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_RegExp_lastIndexSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_RegExp_5

// @f4 0x142b17ff0  Scaleform/gfx/as3/obj/as3_obj_regexp.cpp:52
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_RegExp_Object {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_RegExp_AS3exec_SPtr();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_RegExp_Object)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_RegExp_Object()
{
	Scaleform_GFx_AS3_ThunkFunc1_Method_RegExp_Object = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_RegExp_AS3exec_SPtr;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_RegExp_Object

// @f4 0x142b18020  Scaleform/gfx/as3/obj/as3_obj_regexp.cpp:53
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_RegExp_9 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_RegExp_AS3test();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_RegExp_9)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_RegExp_9()
{
	Scaleform_GFx_AS3_ThunkFunc1_Method_RegExp_9 = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_RegExp_AS3test;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_RegExp_9

// @f4 0x142b18050  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:5093
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_XML_2 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Classes_fl_XML_AS3setSettings();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_XML_2)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_XML_2()
{
	Scaleform_GFx_AS3_ThunkFunc1_Method_XML_2 = &MemberOwner::Scaleform_GFx_AS3_Classes_fl_XML_AS3setSettings;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_XML_2

// @f4 0x142b18080  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:5094
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Classes_XML_3 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Classes_fl_XML_setSettings();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_Classes_XML_3)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_Classes_XML_3()
{
	Scaleform_GFx_AS3_ThunkFunc1_Method_Classes_XML_3 = &MemberOwner::Scaleform_GFx_AS3_Classes_fl_XML_setSettings;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Classes_XML_3

// @f4 0x142b180b0  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:3424
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_XML_1 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_XML_prototypeSet();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_XML_1)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_XML_1()
{
	Scaleform_GFx_AS3_ThunkFunc1_Method_XML_1 = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_XML_prototypeSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_XML_1

// @f4 0x142b180e0  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:3426
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_XML_3 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_XML_AS3hasOwnProperty();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_fl_XML_3)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_XML_3()
{
	Scaleform_GFx_AS3_ThunkFunc1_Method_fl_XML_3 = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_XML_AS3hasOwnProperty;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_XML_3

// @f4 0x142b18110  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:3428
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_XML_5 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_XML_AS3addNamespace();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_XML_5)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_XML_5()
{
	Scaleform_GFx_AS3_ThunkFunc1_Method_XML_5 = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_XML_AS3addNamespace;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_XML_5

// @f4 0x142b18140  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:3429
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_XML_6 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_XML_AS3appendChild();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_XML_6)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_XML_6()
{
	Scaleform_GFx_AS3_ThunkFunc1_Method_XML_6 = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_XML_AS3appendChild;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_XML_6

// @f4 0x142b18170  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:3430
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_XML_7_XMLList {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_XML_AS3attribute_SPtr();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_XML_7_XMLList)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_XML_7_XMLList()
{
	Scaleform_GFx_AS3_ThunkFunc1_Method_XML_7_XMLList = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_XML_AS3attribute_SPtr;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_XML_7_XMLList

// @f4 0x142b181a0  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:3432
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_XML_9_XMLList {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_XML_AS3child_SPtr();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_XML_9_XMLList)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_XML_9_XMLList()
{
	Scaleform_GFx_AS3_ThunkFunc1_Method_XML_9_XMLList = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_XML_AS3child_SPtr;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_XML_9_XMLList

// @f4 0x142b181d0  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:3454
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_XML_31 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_XML_AS3prependChild();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_XML_31)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_XML_31()
{
	Scaleform_GFx_AS3_ThunkFunc1_Method_XML_31 = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_XML_AS3prependChild;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_XML_31

// @f4 0x142b18200  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:3455
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_XML_32 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_XML_AS3removeNamespace();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_XML_32)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_XML_32()
{
	Scaleform_GFx_AS3_ThunkFunc1_Method_XML_32 = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_XML_AS3removeNamespace;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_XML_32

// @f4 0x142b18230  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:3457
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_XML_34 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_XML_AS3setChildren();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_XML_34)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_XML_34()
{
	Scaleform_GFx_AS3_ThunkFunc1_Method_XML_34 = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_XML_AS3setChildren;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_XML_34

// @f4 0x142b18260  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:3458
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_XML_35 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_XML_AS3setLocalName();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_XML_35)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_XML_35()
{
	Scaleform_GFx_AS3_ThunkFunc1_Method_XML_35 = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_XML_AS3setLocalName;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_XML_35

// @f4 0x142b18290  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:3459
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_XML_36 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_XML_AS3setName_AS3_Obj_All();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_XML_36)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_XML_36()
{
	Scaleform_GFx_AS3_ThunkFunc1_Method_XML_36 = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_XML_AS3setName_AS3_Obj_All;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_XML_36

// @f4 0x142b182c0  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:3460
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_XML_37 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_XML_AS3setNamespace();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_XML_37)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_XML_37()
{
	Scaleform_GFx_AS3_ThunkFunc1_Method_XML_37 = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_XML_AS3setNamespace;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_XML_37

// @f4 0x142b182f0  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:3436
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_XML_13 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_XML_AS3contains();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_XML_13)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_XML_13()
{
	Scaleform_GFx_AS3_ThunkFunc1_Method_XML_13 = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_XML_AS3contains;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_XML_13

// @f4 0x142b18320  Scaleform/gfx/as3/obj/as3_obj_xmllist.cpp:76
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_XMLList_1 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_XMLList_prototypeSet();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_XMLList_1)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_XMLList_1()
{
	Scaleform_GFx_AS3_ThunkFunc1_Method_XMLList_1 = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_XMLList_prototypeSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_XMLList_1

// @f4 0x142b18350  Scaleform/gfx/as3/obj/as3_obj_xmllist.cpp:81
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_XMLList_7 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_XMLList_AS3attribute();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_XMLList_7)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_XMLList_7()
{
	Scaleform_GFx_AS3_ThunkFunc1_Method_XMLList_7 = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_XMLList_AS3attribute;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_XMLList_7

// @f4 0x142b18380  Scaleform/gfx/as3/obj/as3_obj_xmllist.cpp:83
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_XMLList_9 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_XMLList_AS3child();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_XMLList_9)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_XMLList_9()
{
	Scaleform_GFx_AS3_ThunkFunc1_Method_XMLList_9 = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_XMLList_AS3child;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_XMLList_9

// @f4 0x142b183b0  Scaleform/gfx/as3/obj/as3_obj_xmllist.cpp:98
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_XMLList_24 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_XMLList_AS3addNamespace_SPtr();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_XMLList_24)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_XMLList_24()
{
	Scaleform_GFx_AS3_ThunkFunc1_Method_XMLList_24 = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_XMLList_AS3addNamespace_SPtr;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_XMLList_24

// @f4 0x142b183e0  Scaleform/gfx/as3/obj/as3_obj_xmllist.cpp:99
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_XMLList_25 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_XMLList_AS3appendChild();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_XMLList_25)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_XMLList_25()
{
	Scaleform_GFx_AS3_ThunkFunc1_Method_XMLList_25 = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_XMLList_AS3appendChild;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_XMLList_25

// @f4 0x142b18410  Scaleform/gfx/as3/obj/as3_obj_xmllist.cpp:108
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_XMLList_34 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_XMLList_AS3prependChild_SPtr();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_XMLList_34)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_XMLList_34()
{
	Scaleform_GFx_AS3_ThunkFunc1_Method_XMLList_34 = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_XMLList_AS3prependChild_SPtr;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_XMLList_34

// @f4 0x142b18440  Scaleform/gfx/as3/obj/as3_obj_xmllist.cpp:109
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_XMLList_35 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_XMLList_AS3removeNamespace_SPtr();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_XMLList_35)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_XMLList_35()
{
	Scaleform_GFx_AS3_ThunkFunc1_Method_XMLList_35 = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_XMLList_AS3removeNamespace_SPtr;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_XMLList_35

// @f4 0x142b18470  Scaleform/gfx/as3/obj/as3_obj_xmllist.cpp:111
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_XMLList_37 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_XMLList_AS3setChildren_SPtr();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_XMLList_37)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_XMLList_37()
{
	Scaleform_GFx_AS3_ThunkFunc1_Method_XMLList_37 = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_XMLList_AS3setChildren_SPtr;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_XMLList_37

// @f4 0x142b184a0  Scaleform/gfx/as3/obj/as3_obj_xmllist.cpp:112
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_XMLList_38 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_XMLList_AS3setLocalName();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_XMLList_38)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_XMLList_38()
{
	Scaleform_GFx_AS3_ThunkFunc1_Method_XMLList_38 = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_XMLList_AS3setLocalName;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_XMLList_38
