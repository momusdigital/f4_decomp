// Functions of Scaleform/gfx/as3/obj/as3_obj_xml in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include <windows.h>
#include <new>

// @f4 0x142178ba0  Scaleform/gfx/as3/obj/as3_obj_string.cpp:466
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_String_AS3replace {
// src: PC_PDB_2019 0x142178ba0 (function name, parameter names, local names str, orig, repl, head and tail)
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
    // src: PDB 1.10.155 (class and its first slots)
    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void CreateArena(size_t, void*) = 0;
        virtual void DestroyArena(size_t) = 0;
        virtual bool ArenaIsEmpty(size_t) = 0;
        virtual MemoryHeap* CreateHeap(const char*, const void*) = 0;
        virtual void SetLimitHandler(void*) = 0;
        virtual void SetLimit(size_t) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(size_t, const void*) = 0;
        virtual void* Alloc(size_t, size_t, const void*) = 0;
        virtual void* Realloc(void*, size_t) = 0;
        virtual void Free(void*) = 0;
    };

    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (class, Free)
    class Memory
    {
    public:
        static void Free(void* block) { Scaleform_Memory_pGlobalHeap->Free(block); }
    };

    // src: PDB 1.10.155 (structs AtomicOpsRawBase, AtomicOpsRaw_4ByteImpl, AtomicOpsRaw_DefImpl<AtomicOpsRaw_4ByteImpl>,
    // AtomicOpsRaw<4> and the class template AtomicOps with its ExchangeAdd_NoSync); the raw layers are the library's
    // atomic back ends, written with the intrinsic at the lowest level
    struct AtomicOpsRawBase
    {
    };

    struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
    {
        static long ExchangeAdd_NoSync(volatile long* target, long delta) { return _InterlockedExchangeAdd(target, delta); }
    };

    template <class Impl>
    struct AtomicOpsRaw_DefImpl : public Impl
    {
    };

    template <int Width>
    struct AtomicOpsRaw;

    template <>
    struct AtomicOpsRaw<4> : public AtomicOpsRaw_DefImpl<AtomicOpsRaw_4ByteImpl>
    {
    };

    template <class Operand>
    class AtomicOps
    {
    public:
        typedef AtomicOpsRaw<sizeof(Operand)> Raw;

        union ValueAndRaw
        {
            Operand asValue;
            long asRaw;
        };

        static Operand ExchangeAdd_NoSync(volatile Operand* target, Operand delta)
        {
            ValueAndRaw amount;

            amount.asValue = delta;
            amount.asRaw = Raw::ExchangeAdd_NoSync(target, amount.asRaw);
            return amount.asValue;
        }
    };

    // src: PDB 1.10.155 (class, the nested DataDesc with its members Size, RefCount and Data and its Release and GetSize,
    // the heap types, the data union, the constructor from text and a length, the destructor, GetData, GetSize, ToCStr):
    // a counted string whose data pointer carries the heap type in its low two bits
    class String
    {
    public:
        struct DataDesc
        {
            void Release()
            {
                if (AtomicOps<long>::ExchangeAdd_NoSync(&RefCount, -1) - 1 == 0)
                    Memory::Free(this);
            }

            // the top bit of the size marks a length equal to the size
            static unsigned __int64 GetLengthFlagBit() { return static_cast<unsigned __int64>(1) << 63; }
            unsigned __int64 GetSize() const { return Size & ~GetLengthFlagBit(); }

            unsigned __int64 Size;
            volatile long RefCount;
            char Data[1];
        };

        enum HeapType
        {
            HT_Global = 0,
            HT_Local = 1,
            HT_Dynamic = 2,
            HT_Mask = 3
        };

        typedef union
        {
            DataDesc* pData;
            unsigned __int64 HeapTypeBits;
        } DataDescUnion;

        String(const char* text, unsigned __int64 count);
        ~String() { GetData()->Release(); }

        DataDesc* GetData() const
        {
            DataDescUnion word;

            word.pData = pData;
            word.HeapTypeBits = (word.HeapTypeBits & ~static_cast<unsigned __int64>(HT_Mask));
            return word.pData;
        }
        const char* ToCStr() const { return GetData()->Data; }
        unsigned __int64 GetSize() const { return GetData()->GetSize(); }

    private:
        union
        {
            DataDesc* pData;
            unsigned __int64 HeapTypeBits;
        };
    };

    template <class Picked>
    class Pickable;

    namespace GFx
    {
        class ASStringManager;

        // src: PDB 1.10.155 (struct, members, AddRef, Release, ReleaseNode)
        struct ASStringNode
        {
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                {
                    ReleaseNode();
                }
            }
            void ReleaseNode();

            const char* pData;
            ASStringManager* pManager;
            ASStringNode* pLower;
            unsigned long RefCount;
            unsigned long HashFlags;
            unsigned int Size;
        };

        // src: PDB 1.10.155 (struct, member pNode)
        struct ASStringNodeHolder
        {
            ASStringNodeHolder(ASStringNode* node = 0) : pNode(node) {}

            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (class, base, ToCStr, GetSize, GetLength)
        class ASConstString : protected ASStringNodeHolder
        {
        public:
            explicit ASConstString(ASStringNode* node) : ASStringNodeHolder(node) {}

            const char* ToCStr() const { return pNode->pData; }
            unsigned int GetSize() const { return pNode->Size; }
            unsigned int GetLength() const;
        };

        // src: PDB 1.10.155 (class, base, the constructors from a node and from another string, the destructor, the
        // assignment, AssignNode, operator+)
        class ASString : public ASConstString
        {
        public:
            explicit ASString(ASStringNode* node) : ASConstString(node) { pNode->AddRef(); }
            ASString(const ASString& other) : ASConstString(other.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }

            void operator=(const ASString& other) { AssignNode(other.pNode); }

            ASString operator+(const ASString&) const;

            // the new node held, the old one let go (the library's own force-inline marker)
            __forceinline void AssignNode(ASStringNode* node)
            {
                node->AddRef();
                pNode->Release();
                pNode = node;
            }
        };

        // src: PDB 1.10.155 (class, member EmptyStringNode, GetEmptyStringNode, CreateString, CreateStringNode); the
        // members before it are one gap
        class ASStringManager
        {
        public:
            // an interned string of a String's text
            ASString CreateString(const String& text) { return ASString(CreateStringNode(text.ToCStr(), text.GetSize())); }

            ASStringNode* CreateStringNode(const char*, unsigned __int64);

            ASStringNode* GetEmptyStringNode() { return &EmptyStringNode; }

        private:
            unsigned char unknown000[0x40];
            ASStringNode EmptyStringNode;
        };

        // src: PDB 1.10.155 (class template, members Builtins, pStringManager and pStaticStrings, CreateString,
        // CreateEmptyString)
        template <class Builtin, unsigned int Count>
        class ASStringBuiltinManagerT
        {
        public:
            ASString CreateString(const String& text) const { return pStringManager->CreateString(text); }
            ASString CreateEmptyString() const { return ASString(pStringManager->GetEmptyStringNode()); }

        private:
            ASStringNodeHolder Builtins[Count];
            ASStringManager* pStringManager;
            const char** pStaticStrings;
        };

        namespace AS3
        {
            struct ThunkInfo;
            class VMAppDomain;

            template <int Id>
            class RefCountCollector;

            class ASRefCountCollector;
            class STPtr;
            class Value;

            // src: PDB 1.10.155 (class template, member RefCount, the state enumerators, the first three virtual slots,
            // AddRef, Release, IsRefCntZero, Increment, Decrement, SetState, ReleaseInternal); the reference count is the
            // low 22 bits, the state bits are 28 to 30 and the to-be-finalized flag is 0x400000 (literals, the PDB lacks
            // the enumerators); the collector links before it are one gap; the strong pointer is a friend, as in the
            // library
            template <int Id>
            class RefCountBaseGC
            {
                friend class RefCountCollector<Id>;
                friend class ASRefCountCollector;
                friend class Value;
                friend class STPtr;
                template <class Pointee>
                friend class SPtr;
                template <class Pointee>
                friend class APtr;
                template <class Picked>
                friend class Scaleform::Pickable;

            public:
                virtual void ForEachChild_GC(RefCountCollector<Id>*, void (*)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

            private:
                enum States
                {
                    State_InUse = 0,
                    State_InCycle = 1,
                    State_Garbage = 2,
                    State_Root = 3,
                    State_Removed = 4,
                    State_TempInUse = 5
                };

                bool IsRefCntZero() const { return (RefCount & 0x3fffffu) == 0; }
                void Increment() const { ++RefCount; }
                unsigned Decrement() const { return (--RefCount) & 0x3fffffu; }
                void SetState(States state) const { RefCount = (RefCount & ~(7u << 28)) | ((static_cast<unsigned long>(state) & 7u) << 28); }
                void ReleaseInternal() const;

                void AddRef() const
                {
                    Increment();
                    SetState(State_InUse);
                    RefCount &= ~0x400000u;
                }

                void Release() const;

                unsigned char unknown008[0x18];
                mutable unsigned long RefCount;
            };

            // the library defines Release after the class (a private member, as in the library)
            template <int Id>
            inline void RefCountBaseGC<Id>::Release() const
            {
                if (IsRefCntZero())
                    return;

                Decrement();
                ReleaseInternal();
            }

            // src: PDB 1.10.155 (class, base)
            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (class template, member pObject, the constructor from a pointer, the destructor, SetPtr,
            // the assignment from a pointer, operator->, operator*, the conversion to a pointer, AddRef, Release); a
            // pointer with its low bit set holds no reference
            template <class Pointee>
            class SPtr
            {
                friend class Value;

            public:
                SPtr(Pointee* object = 0) : pObject(object) { AddRef(); }
                ~SPtr() { Release(); }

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

                Pointee* operator->() const { return pObject; }
                Pointee& operator*() const { return *pObject; }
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
                        if (reinterpret_cast<unsigned __int64>(pObject) & 1)
                            pObject = reinterpret_cast<Pointee*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
                        else
                            pObject->Release();
                    }
                }

                mutable Pointee* pObject;
            };

            // src: PDB 1.10.155 (class, member Result, the constructor, the copy constructor, the destructor, operator!)
            class CheckResult
            {
            public:
                CheckResult(bool outcome) : Result(outcome) {}
                CheckResult(const CheckResult& source) : Result(source.Result) {}
                ~CheckResult() {}

                bool operator!() const { return !Result; }

            private:
                bool Result;
            };

            class Traits;
            class WeakProxy;

            // src: PDB 1.10.155 (class, base); the members after the reference count are one gap
            class Object : public GASRefCountBase
            {
            private:
                unsigned char unknown028[0x18];
            };

            // src: PDB 1.10.155 (class, base)
            class Instance : public Object
            {
            };

            namespace Instances
            {
                namespace fl
                {
                    class Namespace;
                }
            }

            // src: PDB 1.10.155 (class, members Flags, Bonus and value, the kind enumerators, the union Extra with its
            // constructor, the unions V1U, V2U and VU, the struct VStruct, GetKind, IsString, IsUndefined, IsNull, IsNullOrUndefined, IsObject,
            // GetObjectA, Convert2String, Assign, operator=)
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

                // the kind lives in the low five flag bits (a literal, the PDB lacks the mask enumerator)
                // the library declares GetKind force-inlined
                __forceinline KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }

                Object* GetObjectA() const { return value.VS._1.VObj; }

                bool IsNull() const
                {
                    const KindType kind = GetKind();
                    return (IsObject(kind) || IsString(kind)) && value.VS._1.VObj == 0;
                }

                static bool IsString(const KindType kind) { return kind == kString; }

                static bool IsUndefined(const KindType kind) { return kind == kUndefined; }

                bool IsNullOrUndefined() const { return IsUndefined(GetKind()) || IsNull(); }

                // the object kinds lie between the namespace and the thunk closure
                static bool IsObject(const KindType kind) { return kind > kNamespace && kind < kThunkClosure; }
                bool IsObject() const { return IsObject(GetKind()); }

                CheckResult Convert2String(ASString&) const;

                void Assign(const ASString&);

                Value& operator=(const ASString& text) { Assign(text); return *this; }

            private:
                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    WeakProxy* pWeakProxy;
                };

                union V1U
                {
                    bool VBool;
                    long VInt;
                    unsigned long VUInt;
                    ASStringNode* VStr;
                    Object* VObj;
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
                    double VNumber;
                    VStruct VS;
                };

                unsigned long Flags;
                Extra Bonus;
                VU value;
            };

            // src: PDB 1.10.155 (enumeration, enumerator AS3Builtin_empty_; 65 entries in all)
            enum BuiltinType
            {
                AS3Builtin_empty_ = 0
            };

            // src: PDB 1.10.155 (class, base)
            class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65>
            {
            };

            // src: PDB 1.10.155 (class, members StringManagerRef and CurrentDomain, GetStringManager, GetCurrentAppDomain,
            // IsOfType); the members between are gaps
            class VM
            {
            public:
                StringManager& GetStringManager() const { return StringManagerRef; }

                bool IsOfType(const Value&, const char*, VMAppDomain&);

                VMAppDomain& GetCurrentAppDomain() const { return *CurrentDomain; }

            private:
                unsigned char unknown000[0x10];
                StringManager& StringManagerRef;
                unsigned char unknown018[0x188];
                SPtr<VMAppDomain> CurrentDomain;
                unsigned char unknown1a8[0x128];
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (class, base)
                    class Object : public Instance
                    {
                    };

                    struct real_pcre;

                    // src: PDB 1.10.155 (class, base, members CompRegExp, MatchOffset, MatchLength, Pattern, IsGlobal,
                    // LastIndex, OptionFlags and HasNamedGroups, GetMatchOffset, GetMatchLength, globalGet, AS3exec)
                    class RegExp : public Instances::fl::Object
                    {
                    public:
                        long GetMatchOffset() { return MatchOffset; }
                        long GetMatchLength() { return MatchLength; }

                        void globalGet(bool& flag);
                        void AS3exec(SPtr<Instances::fl::Object>&, const ASString&);

                        // the call forms returning their answer
                        bool globalGet()
                        {
                            bool flag;
                            globalGet(flag);
                            return flag;
                        }
                        SPtr<Instances::fl::Object> AS3exec(const ASString& subject)
                        {
                            SPtr<Instances::fl::Object> found;
                            AS3exec(found, subject);
                            return found;
                        }

                        real_pcre* CompRegExp;
                        long MatchOffset;
                        long MatchLength;
                        Scaleform::String Pattern;
                        bool IsGlobal;
                        long LastIndex;
                        int OptionFlags;
                        bool HasNamedGroups;
                    };
                }
            }

            namespace InstanceTraits
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (class, AS3replace); its base and members are left out
                    class String
                    {
                    public:
                        static void AS3replace(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned int argc, const Value* argv);
                    };

                    // written after the Scaleform GFx 4.3 source: the string's text with the first match (every match for a
                    // global regular expression) replaced by the second argument's text
                    void String::AS3replace(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned int argc, const Value* argv)
                    {
                        StringManager& strings = vm.GetStringManager();

                        ASString str = strings.CreateEmptyString();
                        if (!_this.Convert2String(str))
                            return;

                        if (argc >= 1 && !argv[0].IsNullOrUndefined())
                        {
                            SPtr<Instances::fl::RegExp> regex;
                            ASString orig = strings.CreateEmptyString();
                            // a regular-expression object, or else a plain text to find
                            if (argv[0].IsObject() && vm.IsOfType(argv[0], "RegExp", vm.GetCurrentAppDomain()))
                            {
                                regex = static_cast<Instances::fl::RegExp*>(argv[0].GetObjectA());
                            }
                            else
                            {
                                if (!argv[0].Convert2String(orig))
                                    return;
                            }

                            // the replacement text (empty when missing)
                            ASString repl = strings.CreateEmptyString();
                            if (argc >= 2 && !argv[1].IsNullOrUndefined())
                            {
                                if (!argv[1].Convert2String(repl))
                                    return;
                            }

                            if (regex)
                            {
                                while (regex->AS3exec(str))
                                {
                                    int matchAt = regex->GetMatchOffset();
                                    int matchLen = regex->GetMatchLength();
                                    int afterMatch = matchAt + matchLen;
                                    Scaleform::String head(str.ToCStr(), matchAt);
                                    Scaleform::String tail(str.ToCStr() + afterMatch, str.GetSize() - afterMatch);
                                    str = strings.CreateString(head) + repl + strings.CreateString(tail);

                                    if (!regex->globalGet())
                                        break;
                                }
                                result = str;
                            }
                            else
                            {
                                const char* hit = strstr(str.ToCStr(), orig.ToCStr());
                                if (!hit)
                                {
                                    result = str;
                                    return;
                                }
                                unsigned __int64 matchAt = hit - str.ToCStr();
                                unsigned __int64 afterMatch = matchAt + orig.GetLength();
                                Scaleform::String head(str.ToCStr(), matchAt);
                                Scaleform::String tail(str.ToCStr() + afterMatch, str.GetSize() - afterMatch);
                                str = strings.CreateString(head) + repl + strings.CreateString(tail);
                                result = str;
                            }
                        }
                    }
                }
            }

            namespace Instances
            {
                namespace fl
                {
                    // the regular expression's global flag (the library defines it in the regular-expression source,
                    // which the unit includes after the string's)
                    void RegExp::globalGet(bool& flag)
                    {
                        flag = IsGlobal;
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_String_AS3replace

// @f4 0x14219b900  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:1481
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_RemoveNamespace {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/AS3_Obj_All.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14219b900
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
class SysAllocBase
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    enum MemReportType
    {
        MemReportBrief,
        MemReportFull,
        MemReportFileSummary,
        MemReportHeapDetailed
    };
public:
    void  MemReport(class StringBuffer& buffer, MemReportType detailed, bool xmlFormat = false);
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
    static void Destruct(T* p)
    {
        p->~T();
        (p);
    }
    static void CopyArrayForward(T* dst, const T* src, UPInt count)
    {
        memmove(dst, src, count * sizeof(T));
    }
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
    typedef T                                           ValueType;
    typedef Allocator                                   AllocatorType;
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy>     BaseType;
    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(this, newSize);
        if(newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    typedef typename ArrayData::AllocatorType   AllocatorType;
    UPInt   GetSize()       const       { return Data.Size;  }
    void    Clear()                     { Data.Resize(0); }
    const ValueType& operator [] (UPInt index) const
    {
        return Data.Data[index];
    }
    void    RemoveAt(UPInt index)
    {
        if (Data.Size == 1)
        {
            Clear();
        }
        else
        {
            AllocatorType::Destruct(Data.Data + index);
            AllocatorType::CopyArrayForward(
                Data.Data + index,
                Data.Data + index + 1,
                Data.Size - 1 - index);
            --Data.Size;
        }
    }
protected:
    ArrayData   Data;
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
class RefCountImpl : public RefCountImplCore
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
public:
    template <typename OT>
    Pickable(const Pickable<OT>& other) : pV(other.GetPtr()) {}
public:
    T* GetPtr() const { return pV; }
private:
    T* pV;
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
    const char*         pData;
    ASStringManager*    pManager;
    union {
        ASStringNode*   pLower;
        ASStringNode*   pNextAlloc;
    };
    UInt32              RefCount;
    void    AddRef()
    {
        RefCount++;
    }
    void    Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void    ReleaseNode();
};
struct ASStringNodeHolder
{
    ASStringNodeHolder(ASStringNode* pnode = 0): pNode(pnode) {}
    ASStringNode*  pNode;
};
class ASConstString : protected ASStringNodeHolder
{
public:
    explicit ASConstString(ASStringNode *pnode)
    : ASStringNodeHolder(pnode)
    {
    }
};
class ASString : public ASConstString
{
public:
    explicit ASString(ASStringNode *pnode)
    : ASConstString(pnode)
    {
        pNode->AddRef();
    }
    ~ASString()
    {
        pNode->Release();
    }
    bool        operator == (const ASString& str) const
    {
        return pNode == str.pNode;
    }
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
template <typename T>
class SPtr
{
public:
    typedef T       ObjType;
    typedef SPtr<T> SelfType;
public:
    SPtr(ObjType* v = 0)
        : pObject(v)
    {
        AddRef();
    }
    ~SPtr()
    {
        Release();
    }
public:
    SelfType& operator =(ObjType* p)
    {
        return SetPtr(p);
    }
    SelfType& operator =(Pickable<ObjType> v)
    {
        return Pick(v);
    }
public:
    SelfType& Pick(Pickable<ObjType> v)
    {
        if (v.GetPtr() != pObject)
        {
            Release();
            pObject = v.GetPtr();
        }
        return *this;
    }
public:
    SelfType& SetPtr(ObjType* p)
    {
        if (p != pObject)
        {
            if (p)
                p->AddRef();
            Release();
            pObject = p;
        }
        return *this;
    }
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
    void AddRef() const
    {
        if (pObject)
            pObject->AddRef();
    }
    void Release()
    {
        if (pObject)
        {
            if ((Scaleform::UPInt)pObject & 1)
                pObject = (ObjType*)((Scaleform::UPInt)pObject - 1);
            else
            {
                pObject->Release();
            }
        }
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
class CheckResult
{
};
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
    ASString AsString() const
    {
        return ASString(value);
    }
    const Instances::fl::Namespace& AsNamespace() const
    {
        return *static_cast<const Instances::fl::Namespace*>(value);
    }
public:
    static const Value& GetUndefined();
public:
    enum { kindMask = 0x1F, valueTypeMask = 0x60, valueTypeOffset = 5, withMask = 0x100, weakRefMask = 0x200, artClassMask = 0x400, superCallMask = 0x800 };
    inline
    KindType GetKind() const
    {
        return static_cast<KindType>(Flags & kindMask);
    }
public:
    static bool IsUndefined(const KindType k) { return k == kUndefined; }
    bool IsUndefined() const { return IsUndefined(GetKind()); }
    static bool IsNamespace(const KindType k) { return k == kNamespace; }
    bool IsNamespace() const { return IsNamespace(GetKind()); }
public:
    bool operator ==(const Value& other) const;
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
bool StrictEqual(const Value& x, const Value& y);
enum Boolean3 { undefined3, true3, false3 };
inline
bool Value::operator ==(const Value& other) const
{
    return StrictEqual(*this, other);
}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class AbsoluteIndex
{
public:
    explicit AbsoluteIndex(class GlobalSlotIndex ind);
};
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat = Stat_Default_Mem>
class RefCountBaseGC : public NewOverrideBase<Stat>
{
    template <typename T> friend class SPtr;
public:
    typedef class RefCountCollector<Stat> Collector;
    typedef void (*GcOp)(Collector* prcc, const RefCountBaseGC<Stat>** pchild );
private:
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
    void Increment() const
    {
        ++RefCount;;
    }
    unsigned Decrement() const
    {;
        return ((--RefCount) & Mask_RefCount);
    }
private:
    virtual void ForEachChild_GC(Collector* prcc, GcOp op) const = 0;
    bool IsRefCntZero() const { return (RefCount & Mask_RefCount) == 0; }
    void SetState(States c) const
    {
        RefCount = (RefCount & ~(Mask_State << Shift_State)) |
                   (((UInt32)c & Mask_State) << Shift_State);
    }
    void ReleaseInternal() const;
protected:
    virtual ~RefCountBaseGC();
    virtual void Finalize_GC() ;
private:
    void AddRef() const
    {
        Increment();
        SetState(State_InUse);
        RefCount &= ~Flag_ToBeFinalized;
    }
private:
    void Release() const;
};
template <int Stat = Stat_Default_Mem>
class RefCountCollector : public RefCountBase<RefCountCollector<Stat>, Stat>
{
};
template <int Stat>
inline
void RefCountBaseGC<Stat>::Release() const
{
    if (IsRefCntZero())
        return;
    Decrement();
    ReleaseInternal();
}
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
class File;
}}}}
namespace Scaleform { namespace GFx { namespace AS3
{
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
};
}}}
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
    VM& GetVM() const
    {
        return *pVM;
    }
protected:
    AbsoluteIndex       FirstOwnSlotInd;
    UPInt               FixedValueSlotNumber;
private:
    unsigned            MemSize;
    mutable SPInt       Flags;
    BuiltinTraitsType   TraitsType;
    VM*                 pVM;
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
namespace Instances { namespace fl
{
    class Namespace : public GASRefCountBase
    {
    public:
        bool operator == (const Namespace& other) const
        {
            return (Uri == other.Uri) && (Kind == other.Kind);
        }
        const Value& GetPrefix() const      { return Prefix; }
        const ASString& GetUri() const      { return Uri; }
    private:
        SPInt                           Kind:4;
        VM&                             VMRef;
        ASString                        Uri;
        Ptr<NamespaceInstanceFactory>   pFactory;
        Value                           Prefix;
    };
}}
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
namespace Instances {
    namespace fl
    {
        class QName;
    }
}
class VMFile : public GASRefCountBase
{
};
class VMAbcFile : public VMFile
{
};
class CallFrame : public NewOverrideBase<StatMV_VM_CallFrame_Mem>
{
};
class VM : public NewOverrideBase<StatMV_VM_VM_Mem>
{
public:
    Pickable<Instances::fl::Namespace> MakeNamespace(Abc::NamespaceKind kind, const ASString& uri,
                                        const Value& prefix = Value::GetUndefined()) const;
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
class NamespaceArray
{
};
namespace Instances { namespace fl
{
    class XML : public Instances::fl::Object
    {
    public:
        typedef ArrayLH<SPtr<Namespace> > NamespaceH;
        enum Kind {kNone, kElement, kText, kComment, kInstruction, kAttr};
    public:
        virtual const NamespaceH* GetInScopeNamespaces() const;
        virtual void AddInScopeNamespace(const Namespace& ns);
        virtual void AppendChild(const SPtr<XML>& child);
        virtual CheckResult AppendChild(const Value& child);
        virtual void ToString(StringBuffer& buf, SInt32 ident);
        virtual void ToXMLString(StringBuffer& buf, SInt32 ident, const NamespaceArray* ancestorNamespaces, const NamespaceArray* usedNotDeclared);
        virtual Kind GetKind() const;
        virtual Boolean3 EqualsInternal(const XML& other);
        virtual bool HasSimpleContent() const;
        virtual bool HasOwnProperty(const ASString& p);
        virtual const ASString& GetName() const;
        virtual const Namespace& GetNamespace() const;
        virtual void SetNamespace(Namespace& ns);
        virtual void SetNamespace2(Namespace& ns);
        virtual Namespace& GetCurrNamespace() const;
        virtual Pickable<XML> DeepCopy(XML* parent);
        virtual void GetChildren(Instances::fl::XMLList& list, const Multiname& prop_name);
        virtual CheckResult GetChildIndex(UPInt& ind) const;
        virtual CheckResult InsertChildAt(UPInt pos, const Value& child);
        virtual CheckResult InsertChildAfter(const Value& child1, const Value& child2);
        virtual CheckResult InsertChildBefore(const Value& child1, const Value& child2);
        virtual void DeleteChildren(XML* child);
        virtual void DeleteByIndex(UPInt ind);
        virtual void GetAttributes(Instances::fl::XMLList& list);
        virtual void GetChildren(Instances::fl::XMLList& list, Kind k, const ASString* name = 0);
        virtual SPtr<Instances::fl::QName> GetQName();
        virtual void Normalize();
        virtual Namespace* FindNamespaceByPrefix(const ASString& prefix, XML* lp) const;
        virtual Namespace* FindNamespaceByURI(const ASString& uri, XML* lp) const;
        virtual void ResolveNamespaces(HashSetDH<ASString>& nr, XML* lp) const;
        virtual XML* RemoveNamespace(const Value& ns);
    protected:
        ASString    Text;
        SPtr<XML>   Parent;
    };
}}
namespace Instances { namespace fl
{
    class XMLAttr : public XML
    {
    };
    class XMLElement : public XML
    {
    public:
        virtual XML* RemoveNamespace(const Value& ns);
    private:
        SPtr<Namespace>         Ns;
        NamespaceH              Namespaces;
        ArrayLH<SPtr<XMLAttr> > Attrs;
        ArrayLH<SPtr<XML> >     Children;
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    XML* XMLElement::RemoveNamespace(const Value& ns)
    {
        SPtr<const Namespace> removeNs;
        if (ns.IsNamespace())
            removeNs = &ns.AsNamespace();
        else
            removeNs = GetVM().MakeNamespace(Abc::NS_Private, ns.AsString());
        if (GetNamespace() == *removeNs)
            return this;
        for (UPInt i = 0; i < Attrs.GetSize(); ++i)
        {
            if (Attrs[i]->GetNamespace() == *removeNs)
                return this;
        }
        for (UPInt i = 0; i < Namespaces.GetSize(); ++i)
        {
            Namespace& inScopeNs = *Namespaces[i];
            if (inScopeNs.GetUri() == removeNs->GetUri() &&
                (removeNs->GetPrefix().IsUndefined() || removeNs->GetPrefix() == inScopeNs.GetPrefix()))
            {
                Namespaces.RemoveAt(i);
                break;
            }
        }
        for (UPInt i = 0; i < Children.GetSize(); ++i)
            Children[i]->RemoveNamespace(ns);
        return this;
    }
}}
}}}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_RemoveNamespace

// @f4 0x1421a08f0  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:371
namespace ns_Scaleform_GFx_AS3_XMLParser_StartElementExpatCallback {
// src: PC_PDB_2019 0x1421a08f0

extern "C" {
    struct XML_ParserStruct;
    int __cdecl XML_StopParser(XML_ParserStruct* parser, int resumable);
}

namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;
    typedef unsigned long UInt32;

    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap() {}
        virtual void v08() {}
        virtual void v10() {}
        virtual void v18() {}
        virtual void v20() {}
        virtual void v28() {}
        virtual void v30() {}
        virtual void v38() {}
        virtual void v40() {}
        virtual void v48() {}
        virtual void* Alloc(UPInt size, const void* info = 0) { return 0; }
        virtual void* AllocAlign(UPInt size, UPInt align, const void* info = 0) { return 0; }
        virtual void Free(void* ptr) {}
        virtual void* Realloc(void* oldPtr, UPInt newSize) { return 0; }
        virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const void* info = 0) { return 0; }

        char _pad[200 - 8];
    };

    class Memory
    {
    public:
        static MemoryHeap* pGlobalHeap;
    };

    class RefCountVImpl
    {
    public:
        virtual ~RefCountVImpl() {}
        volatile int RefCount;
        void AddRef();
    };

    template <typename T>
    class Ptr
    {
    public:
        T* pObject;
        Ptr() : pObject(0) {}
        Ptr(T* p) { if (p) p->AddRef(); pObject = p; }
        Ptr(const Ptr& src) { if (src.pObject) src.pObject->AddRef(); pObject = src.pObject; }
        ~Ptr() {}
        T* GetPtr() const { return pObject; }
        operator T*() const { return pObject; }
    };

    template <class T>
    class Pickable
    {
    public:
        T* pV;
        Pickable() : pV(0) {}
        explicit Pickable(T* p) : pV(p) {}
        T* GetPtr() const { return pV; }
    };

    template <int SID>
    class NewOverrideBase
    {
    public:
    };

    class MemAddressStub {};
    typedef MemAddressStub* MemAddress;

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;
        ArrayDefaultPolicy() : Capacity(0) {}
        UPInt GetMinSize() const { return 0; }
        UPInt GetGranularity() const { return 4; }
        bool NeverShrinking() const { return false; }
        UPInt GetCapacity() const { return Capacity; }
        void SetCapacity(UPInt capacity) { Capacity = capacity; }
    };

    template <class T>
    inline void Construct(void* p, const T& source)
    {
        ::new (p) T(source);
    }

    template <class T, int SID = 2>
    struct AllocatorDH_POD
    {
        static void Free(void* p) { Memory::pGlobalHeap->Free(p); }
        static void Construct(void* p, const T& source) { *(T*)p = source; }
        static void ConstructArray(void* p, UPInt count) {}
        static void Destruct(T*) {}
        static void DestructArray(T*, UPInt) {}
    };

    template <class T, int SID = 2>
    struct AllocatorDH
    {
        static void Free(void* p) { Memory::pGlobalHeap->Free(p); }
        static void Construct(void* p, const T& source) { ::new (p) T(source); }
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
        static void Free(void* p) { Memory::pGlobalHeap->Free(p); }
        static void Construct(void* p, const T& source) { ::new (p) T(source); }
        static void Destruct(T* p) { p->~T(); }
        static void DestructArray(T* p, UPInt count)
        {
            p += count - 1;
            for (UPInt i = 0; i < count; ++i, --p)
                p->~T();
        }
    };

    template <class T, class Allocator, class SizePolicy>
    class ArrayDataBase
    {
    public:
        typedef T ValueType;
        typedef Allocator AllocatorType;
        typedef SizePolicy SizePolicyType;

        T* Data;
        UPInt Size;
        SizePolicy Policy;

        ArrayDataBase() : Data(0), Size(0), Policy() {}
        ~ArrayDataBase()
        {
            Allocator::DestructArray(Data, Size);
            Allocator::Free(Data);
        }

        void Reserve(const void* pheapAddr, UPInt newCapacity)
        {
            if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
                return;
            if (newCapacity < Policy.GetMinSize())
                newCapacity = Policy.GetMinSize();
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
                UPInt cap = (newCapacity + gran - 1) / gran * gran;
                if (Data)
                {
                    Data = (T*)Memory::pGlobalHeap->Realloc(Data, cap * sizeof(T));
                }
                else
                {
                    unsigned int stat = 2;
                    Data = (T*)Memory::pGlobalHeap->AllocAutoHeap(pheapAddr, cap * sizeof(T), &stat);
                }
                Policy.SetCapacity(cap);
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
    };

    template <class T, class Allocator, class SizePolicy>
    class ArrayDataDH : public ArrayDataBase<T, Allocator, SizePolicy>
    {
    public:
        const MemoryHeap* pHeap;
        ArrayDataDH(const MemoryHeap* pheap) : pHeap(pheap) {}
        void PushBack(const T& val)
        {
            this->ResizeNoConstruct(pHeap, this->Size + 1);
            Allocator::Construct(this->Data + this->Size - 1, val);
        }
    };

    template <class T, class Allocator, class SizePolicy>
    class ArrayData : public ArrayDataBase<T, Allocator, SizePolicy>
    {
    public:
        ArrayData() {}
        void PushBack(const T& val)
        {
            this->ResizeNoConstruct(this, this->Size + 1);
            Allocator::Construct(this->Data + this->Size - 1, val);
        }
    };

    template <class ArrayData>
    class ArrayBase
    {
    public:
        ArrayData Data;
        ArrayBase() : Data() {}
        ArrayBase(const MemoryHeap* pheap) : Data(pheap) {}

        UPInt GetSize() const { return Data.Size; }
        const typename ArrayData::ValueType& operator[](UPInt i) const { return Data.Data[i]; }
        typename ArrayData::ValueType& operator[](UPInt i) { return Data.Data[i]; }
        void PushBack(const typename ArrayData::ValueType& val) { Data.PushBack(val); }
    };

    template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >
    {
    public:
        ArrayDH(const MemoryHeap* pheap) : ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >(pheap) {}
    };

    template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayDH_POD : public ArrayBase<ArrayDataDH<T, AllocatorDH_POD<T, SID>, SizePolicy> >
    {
    public:
        ArrayDH_POD(const MemoryHeap* pheap) : ArrayBase<ArrayDataDH<T, AllocatorDH_POD<T, SID>, SizePolicy> >(pheap) {}
    };

    template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
    {
    public:
        ArrayLH() : ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >() {}
    };

    namespace GFx
    {
        class ASStringManager;

        struct ASStringNode
        {
            const char* pData;
            ASStringManager* pManager;
            union
            {
                ASStringNode* pLower;
                ASStringNode* pNextAlloc;
            };
            unsigned long RefCount;
            unsigned long HashFlags;
            unsigned int Size;

            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }
            void ReleaseNode();
        };

        class ASStringManager
        {
        public:
            char _pad0[64];
            ASStringNode EmptyStringNode; // +0x40
            ASStringNode NullStringNode;  // +0x68
            char _pad1[16];

            ASStringNode* CreateStringNode(const char* pstr);
            ASStringNode* CreateStringNode(const char* pstr, UPInt length);
        };

        class ASConstString
        {
        public:
            ASStringNode* pNode;

            ASConstString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }
            ASConstString(const ASConstString& src) : pNode(src.pNode) { pNode->AddRef(); }
            ~ASConstString() { pNode->Release(); }

            void AssignNode(ASStringNode* pnode)
            {
                pnode->AddRef();
                pNode->Release();
                pNode = pnode;
            }
            ASConstString& operator=(const ASConstString& src)
            {
                AssignNode(src.pNode);
                return *this;
            }
            bool operator==(const ASConstString& str) const { return pNode == str.pNode; }
            UPInt GetSize() const { return pNode->Size; }
            ASStringNode* GetNode() const { return pNode; }
        };

        class ASString : public ASConstString
        {
        public:
            ASString(ASStringNode* pnode) : ASConstString(pnode) {}
            ASString(const ASString& src) : ASConstString(src) {}
            ASString& operator=(const ASString& src)
            {
                AssignNode(src.pNode);
                return *this;
            }
        };

        template <class E, int N>
        class ASStringBuiltinManagerT
        {
        public:
            char _pad[520];
            ASStringManager* pStringManager; // +0x208
            const char** pStaticStrings;

            ASString CreateEmptyString() { return ASString(&pStringManager->EmptyStringNode); }
            ASString CreateString(const char* pstr) { return ASString(pStringManager->CreateStringNode(pstr)); }
            ASString CreateString(const char* pstr, UPInt len) { return ASString(pStringManager->CreateStringNode(pstr, len)); }
        };

        namespace AS3
        {
            enum BuiltinType {};
            class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65> {};

            class VM;
            class Object;
            class Class;
            class Traits;
            class NamespaceInstanceFactory : public RefCountVImpl {};
            class XMLSupport;

            namespace Abc
            {
                enum NamespaceKind
                {
                    NS_Undefined = -1,
                    NS_Public = 0
                };
            }

            enum PickType { PickValue };

            template <class T>
            class SPtr
            {
            public:
                T* pObject;

                SPtr(T* p = 0) : pObject(p) { if (p) p->AddRef(); }
                SPtr(T* p, PickType) : pObject(p) {}
                template <class U>
                SPtr(Pickable<U> p) : pObject(p.GetPtr()) {}
                SPtr(const SPtr<T>& src) : pObject(src.pObject) { if (pObject) pObject->AddRef(); }
                ~SPtr() { Release(); }

                void AddRef() const { if (pObject) pObject->AddRef(); }
                void Release() const
                {
                    if (pObject)
                    {
                        if (((UPInt)pObject & 1) != 0)
                            const_cast<SPtr<T>*>(this)->pObject = (T*)((UPInt)pObject - 1);
                        else
                            pObject->Release();
                    }
                }

                SPtr<T>& SetPick(Pickable<T> p)
                {
                    if (p.GetPtr() != pObject)
                    {
                        Release();
                        pObject = p.GetPtr();
                    }
                    return *this;
                }

                SPtr<T>& operator=(Pickable<T> p) { return SetPick(p); }
                SPtr<T>& operator=(const SPtr<T>& src)
                {
                    if (&src != this)
                    {
                        src.AddRef();
                        Release();
                        pObject = src.pObject;
                    }
                    return *this;
                }

                T* GetPtr() const { return pObject; }
                T* operator->() const { return pObject; }
                operator T*() const { return pObject; }
            };

            template <int Stat>
            class RefCountBaseGC : public NewOverrideBase<Stat>
            {
            public:
                void* _pRCC;
                const void* pNext;
                const void* pPrev;
                unsigned long RefCount;

                virtual ~RefCountBaseGC() {}

                RefCountBaseGC(void* rcc) : _pRCC(rcc), RefCount(1) {}

                void AddRef()
                {
                    ++RefCount;
                    RefCount &= 0x8fbfffff;
                }
                void Release() const
                {
                    if ((RefCount & 0x3fffff) != 0)
                    {
                        const_cast<RefCountBaseGC*>(this)->RefCount = RefCount - 1;
                        ReleaseInternal();
                    }
                }

            private:
                void ReleaseInternal() const;
            };

            class GASRefCountBase : public RefCountBaseGC<328>
            {
            public:
                GASRefCountBase(void* rcc) : RefCountBaseGC<328>(rcc) {}
            };

            namespace Instances
            {
                namespace fl
                {
                    class Namespace;
                    class XML;
                    class XMLElement;
                    class XMLAttr;
                }
            }

            namespace ClassTraits
            {
                class Traits;
            }
            namespace InstanceTraits
            {
                class Traits;
                namespace fl
                {
                    class Namespace;
                    class XML;
                }
            }

            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = -1,
                    kString = 10,
                    kKindMask = 0x1f
                };
                union Extra { void* pWeakProxy; };
                union V1U
                {
                    ASStringNode* VStr;
                    void* ptr;
                };
                union V2U
                {
                    Object* VObj;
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

                unsigned long Flags;
                Extra Bonus;
                VU value;

                Value(const ASString& v);
                Value(const Value& other)
                    : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
                {
                    other.AddRef();
                }
                ~Value()
                {
                    Release();
                }

                KindType GetKind() const { return (KindType)(Flags & kKindMask); }
                bool IsString() const { return GetKind() == kString; }
                bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
                ASString AsString() const { return ASString(value.VS._1.VStr); }

                void AddRef() const
                {
                    if ((int)GetKind() > 9)
                    {
                        if (IsWeakRef())
                            AddRefWeakRef();
                        else
                            AddRefInternal();
                    }
                }
                void Release()
                {
                    if ((int)GetKind() > 9)
                    {
                        if (IsWeakRef())
                            ReleaseWeakRef();
                        else
                            ReleaseInternal();
                    }
                }

            private:
                void AddRefInternal() const;
                void AddRefWeakRef() const;
                void ReleaseInternal();
                void ReleaseWeakRef();
            };

            class VM
            {
            public:
                enum ErrorID
                {
                    eXMLPrefixNotBound = 0x43b,
                    eXMLParserError = 0x43c
                };

                class Error
                {
                public:
                    ErrorID ID;
                    ASString Message;
                    Error(ErrorID id, VM& vm);
                };

                virtual ~VM() {}
                bool Initialized;
                bool InDestructor;
                bool LoadingAbcFile;
                StringManager& StringManagerRef; // +0x10
                void* GC; // +0x18
                void* UI; // +0x20
                int InInitializer; // +0x28
                MemoryHeap* MHeap; // +0x30
                char _pad1[424 - 56];
                SPtr<Instances::fl::Namespace> PublicNamespace; // +0x1a8
                char _pad2[480 - 432];
                SPtr<ClassTraits::Traits> TraitsNamespace; // +0x1e0
                char _pad3[640 - 488];
                SPtr<Instances::fl::Namespace> DefXMLNamespace; // +0x280

                StringManager& GetStringManager() const { return StringManagerRef; }
                void* GetGC() const { return GC; }
                MemoryHeap* GetMemoryHeap() const { return MHeap; }
                Instances::fl::Namespace* GetPublicNamespace() const { return PublicNamespace; }
                Instances::fl::Namespace* GetDefXMLNamespace() const { return DefXMLNamespace; }

                Pickable<Instances::fl::Namespace> MakeNamespace(Abc::NamespaceKind kind, const ASString& uri, const Value& prefix) const;
                void ThrowUninitializedError(const Error& err);
            };

            class Traits : public GASRefCountBase
            {
            public:
                char _pad[128 - 40];
                VM* pVM; // +0x80
                char _pad2[200 - 136];

                VM& GetVM() const { return *pVM; }
            };

            namespace ClassTraits
            {
                class Traits : public AS3::Traits
                {
                public:
                    SPtr<InstanceTraits::Traits> ITraits; // +0xc8
                };
            }

            namespace ClassTraits
            {
                class Traits;
            }
            namespace InstanceTraits
            {
                class Traits : public AS3::Traits
                {
                public:
                    SPtr<Instances::fl::Namespace> Ns; // +0xc8
                };

                namespace fl
                {
                    class Object : public Traits
                    {
                    public:
                        char _pad[240 - 208];
                    };

                    class Namespace : public Object
                    {
                    public:
                        Ptr<NamespaceInstanceFactory> pNamespaceFactory; // +0xf0

                        Pickable<Instances::fl::Namespace> MakeInstance(Abc::NamespaceKind kind, const ASString& uri, const Value& prefix);
                    };

                    class XML : public Object
                    {
                    };
                }
            }

            class Object : public GASRefCountBase
            {
            public:
                SPtr<Traits> pTraits; // +0x28
                void* DynAttrs; // +0x30
                void* pUserDataHolder; // +0x38

                Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }
            };

            class Instance : public Object
            {
            public:
                Instance(InstanceTraits::Traits& t);
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public Instance
                    {
                    public:
                        Object(InstanceTraits::Traits& t) : Instance(t) {}
                    };

                    class Namespace : public GASRefCountBase
                    {
                    public:
                        __int64 Kind : 4;
                        unsigned __int64 IsInterface : 1;
                        VM& VMRef; // +0x30
                        ASString Uri; // +0x38
                        Ptr<NamespaceInstanceFactory> pFactory; // +0x40
                        Value Prefix; // +0x48

                        __forceinline Namespace(VM& vm, NamespaceInstanceFactory* pfactory, Abc::NamespaceKind kind, const ASString& uri, const Value& prefix, bool isInterface = false)
                            : GASRefCountBase(vm.GetGC())
                            , Kind(kind)
                            , IsInterface(isInterface)
                            , VMRef(vm)
                            , Uri(uri)
                            , pFactory(pfactory)
                            , Prefix(prefix)
                        {}

                        const ASString& GetUri() const { return Uri; }
                        const Value& GetPrefix() const { return Prefix; }
                    };

                    class XML : public Object
                    {
                    public:
                        enum Kind
                        {
                            kNone = 0,
                            kElement = 1
                        };

                        ASString Text; // +0x40
                        SPtr<XML> Parent; // +0x48

                        XML(InstanceTraits::Traits& t, const ASString& n, XML* p = 0)
                            : Object(t), Text(n), Parent(p)
                        {}

                        virtual void v08() {}
                        virtual void v10() {}
                        virtual void v18() {}
                        virtual void v20() {}
                        virtual void v28() {}
                        virtual void v30() {}
                        virtual void v38() {}
                        virtual void v40() {}
                        virtual void v48() {}
                        virtual void v50() {}
                        virtual void v58() {}
                        virtual void v60() {}
                        virtual void v68() {}
                        virtual void v70() {}
                        virtual void v78() {}
                        virtual void v80() {}
                        virtual void v88() {}
                        virtual void v90() {}
                        virtual void v98() {}
                        virtual void va0() {}
                        virtual void va8() {}
                        virtual void vb0() {}
                        virtual void AppendChild(const SPtr<XML>& child) {} // +0xb8
                        virtual void vc0() {}
                        virtual void vc8() {}
                        virtual Kind GetType() const { return kNone; } // +0xd0
                        virtual void vd8() {}
                        virtual void ve0() {}
                        virtual void ve8() {}
                        virtual void vf0() {}
                        virtual void vf8() {}
                        virtual void v100() {}
                        virtual void v108() {}
                        virtual void v110() {}
                        virtual void v118() {}
                        virtual void v120() {}
                        virtual void v128() {}
                        virtual void v130() {}
                        virtual void v138() {}
                        virtual void v140() {}
                        virtual void v148() {}
                        virtual void v150() {}
                        virtual void v158() {}
                        virtual void v160() {}
                        virtual void v168() {}
                        virtual void v170() {}
                        virtual Namespace* FindNamespaceByPrefix(const ASString& prefix, bool inherit = false) const { return 0; } // +0x178
                        virtual Namespace* FindNamespaceByURI(const ASString& uri, bool inherit = false) const { return 0; } // +0x180
                    };

                    class XMLElement : public XML
                    {
                    public:
                        SPtr<Namespace> Ns; // +0x50
                        ArrayLH<SPtr<Namespace>, 2> Namespaces; // +0x58
                        ArrayLH<SPtr<XMLAttr>, 2> Attrs; // +0x70
                        ArrayLH<SPtr<XML>, 2> Children; // +0x88

                        XMLElement(InstanceTraits::Traits& t, Namespace& ns, const ASString& n, XML* p = 0);
                    };

                    class XMLAttr : public XML
                    {
                    public:
                        SPtr<Namespace> Ns; // +0x50
                        ASString Data; // +0x58

                        XMLAttr(InstanceTraits::Traits& t, const ASString& n, XML* p, const Namespace& ns, const ASString& v)
                            : XML(t, n, p), Ns(0), Data(v)
                        {
                            Ns = GetVM().MakeNamespace(Abc::NS_Public, ns.GetUri(), ns.GetPrefix());
                        }
                    };
                }
            }

            // src: PC_PDB_2019 0x142168280. In this file in the original, so the compiler sees that the name does not escape.
            Instances::fl::XMLElement::XMLElement(InstanceTraits::Traits& t, Namespace& ns, const ASString& n, XML* p)
                : XML(t, n, p)
            {
                Ns = GetVM().MakeNamespace(Abc::NS_Public, ns.GetUri(), ns.GetPrefix());
            }

            __forceinline Pickable<Instances::fl::Namespace> InstanceTraits::fl::Namespace::MakeInstance(Abc::NamespaceKind kind, const ASString& uri, const Value& prefix)
            {
                unsigned int allocStat = 328;
                void* mem = Memory::pGlobalHeap->AllocAutoHeap(this, sizeof(Instances::fl::Namespace), &allocStat);
                return Pickable<Instances::fl::Namespace>(
                    mem ? ::new (mem) Instances::fl::Namespace(GetVM(), pNamespaceFactory, kind, uri, prefix) : 0
                );
            }

            class XMLParser
            {
            public:
                enum Kind
                {
                    kNone = 0,
                    kElement = 1
                };

                const char NsSep; // +0x00
                Kind NodeKind; // +0x04
                InstanceTraits::fl::XML& ITr; // +0x08
                XML_ParserStruct* Parser; // +0x10
                SPtr<Instances::fl::XML> pCurrElem; // +0x18
                ArrayDH<SPtr<Instances::fl::XML>, 2> RootElements; // +0x20
                ASString Text; // +0x40
                ArrayDH_POD<Kind, 2> KindStack; // +0x48

            private:
                void SetNodeKind(Kind k);
                static void StartElementExpatCallback(void* userData, const char* name, const char** atts);
            };
        }
    }
}

using namespace Scaleform;
using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

void XMLParser::StartElementExpatCallback(void* userData, const char* name, const char** atts)
{
    XMLParser* pThis = static_cast<XMLParser*>(userData);
    pThis->SetNodeKind(kElement);
    pThis->KindStack.PushBack(kElement);

    InstanceTraits::fl::XML& itr = pThis->ITr;
    VM& vm = itr.GetVM();
    StringManager& sm = vm.GetStringManager();
    ArrayDH<SPtr<Instances::fl::Namespace>, 2> namespaces(vm.GetMemoryHeap());

    for (UInt32 i = 0; atts[i]; ++i)
    {
        const char* attr = atts[i];
        UPInt len = strlen(attr);

        if (len > 0 && attr[0] == pThis->NsSep)
        {
            vm.ThrowUninitializedError(VM::Error(VM::eXMLParserError, vm));
            XML_StopParser(pThis->Parser, 0);
            return;
        }

        if (len > 4 &&
            attr[0] == 'x' && attr[1] == 'm' && attr[2] == 'l' && attr[3] == 'n' && attr[4] == 's')
        {
            ASString prefix = sm.CreateEmptyString();
            if (len > 5 && attr[5] == pThis->NsSep)
                prefix = sm.CreateString(attr + 6);

            ASString uri = sm.CreateString(atts[++i]);
            Instances::fl::Namespace* pNs;
            {
                InstanceTraits::fl::Namespace& nsTraits =
                    static_cast<InstanceTraits::fl::Namespace&>(*vm.TraitsNamespace->ITraits);
                Value prefixVal(prefix);
                unsigned int allocStat = 328;
                void* mem = Memory::pGlobalHeap->AllocAutoHeap(&nsTraits, sizeof(Instances::fl::Namespace), &allocStat);
                pNs = mem ? ::new (mem) Instances::fl::Namespace(nsTraits.GetVM(), nsTraits.pNamespaceFactory, Abc::NS_Public, uri, prefixVal) : 0;
            }
            SPtr<Instances::fl::Namespace> spNs(pNs, PickValue);
            namespaces.PushBack(spNs);
        }
        else
        {
            ++i;
        }
    }

    const char* dot = strchr(name, pThis->NsSep);
    if (dot == name)
    {
        vm.ThrowUninitializedError(VM::Error(VM::eXMLParserError, vm));
        XML_StopParser(pThis->Parser, 0);
        return;
    }

    ASString ns_prefix = sm.CreateEmptyString();
    ASString el_name = sm.CreateEmptyString();
    if (dot)
    {
        ns_prefix = sm.CreateString(name, dot - name);
        el_name = sm.CreateString(dot + 1);
    }
    else
    {
        el_name = sm.CreateString(name);
    }

        Instances::fl::Namespace* ns = 0;
        for (UPInt i = 0; i < namespaces.GetSize(); ++i)
        {
            Instances::fl::Namespace* pCur = namespaces[i];
            if (pCur->GetPrefix().IsString() && pCur->GetPrefix().AsString() == ns_prefix)
            {
                ns = pCur;
                break;
            }
        }

        if (!ns)
        {
            if (pThis->pCurrElem)
                ns = pThis->pCurrElem->FindNamespaceByPrefix(ns_prefix, false);

            if (!ns)
            {
                if (ns_prefix.GetSize() == 0)
                {
                    ns = vm.GetDefXMLNamespace();
                    if (ns)
                    {
                        struct UriLoopIdx { UPInt i; } uIdx = { 0 };
                        for (; uIdx.i < namespaces.GetSize(); ++uIdx.i)
                        {
                            if (namespaces[uIdx.i]->GetUri() == ns->GetUri())
                            {
                                ns = namespaces[uIdx.i];
                                goto ns_resolved;
                            }
                        }
                        if (pThis->pCurrElem)
                        {
                            Instances::fl::Namespace* found = pThis->pCurrElem->FindNamespaceByURI(ns->GetUri(), false);
                            if (found)
                                ns = found;
                        }
                    }
                    else
                    {
                        ns = vm.GetPublicNamespace();
                    }
                }
                else
                {
                    vm.ThrowUninitializedError(VM::Error(VM::eXMLPrefixNotBound, vm));
                    XML_StopParser(pThis->Parser, 0);
                    return;
                }
            }
        }
ns_resolved:

        Instances::fl::XML* pCurr = pThis->pCurrElem.GetPtr();
        void* elMem = itr.GetVM().GetMemoryHeap()->Alloc(sizeof(Instances::fl::XMLElement), 0);
        Instances::fl::XMLElement* xmlEl = elMem
            ? ::new (elMem) Instances::fl::XMLElement(itr, *ns, el_name, pCurr)
            : 0;
    SPtr<Instances::fl::XML> ptr_el(xmlEl, PickValue);

    if (pThis->pCurrElem && pThis->pCurrElem->GetType() == Instances::fl::XML::kElement)
        pThis->pCurrElem->AppendChild(ptr_el);
    else
        pThis->RootElements.PushBack(ptr_el);

    for (UPInt i = 0; i < namespaces.GetSize(); ++i)
    {
        if (namespaces[i]->GetPrefix().IsString())
            xmlEl->Namespaces.PushBack(namespaces[i]);
    }

    ASString attr_name = sm.CreateEmptyString();
    for (UInt32 i = 0; atts[i]; ++i)
    {
        const char* attrStr = atts[i];
        UPInt len = strlen(attrStr);

        if (len > 4 &&
            attrStr[0] == 'x' && attrStr[1] == 'm' && attrStr[2] == 'l' && attrStr[3] == 'n' && attrStr[4] == 's')
        {
            ++i;
            continue;
        }

        const char* attrDot = strchr(attrStr, pThis->NsSep);
        ASString attrVal = sm.CreateString(atts[++i]);
        Instances::fl::Namespace* attrNs;
        if (!attrDot)
        {
            attr_name = sm.CreateString(attrStr);
            attrNs = vm.GetPublicNamespace();
        }
        else
        {
            ASString attrPrefix = sm.CreateString(attrStr, attrDot - attrStr);
            attr_name = sm.CreateString(attrDot + 1);
            Instances::fl::Namespace* found = ptr_el->FindNamespaceByPrefix(attrPrefix, false);
            attrNs = found ? found : vm.GetPublicNamespace();
        }

        InstanceTraits::Traits* attrTraits = static_cast<InstanceTraits::Traits*>(xmlEl->pTraits.GetPtr());
        void* attrMem = attrTraits->GetVM().GetMemoryHeap()->Alloc(sizeof(Instances::fl::XMLAttr), 0);
        Instances::fl::XMLAttr* attrObj = attrMem
            ? ::new (attrMem) Instances::fl::XMLAttr(*attrTraits, attr_name, xmlEl, *attrNs, attrVal)
            : 0;
        SPtr<Instances::fl::XMLAttr> spAttr(attrObj, PickValue);
        xmlEl->Attrs.PushBack(spAttr);
    }

    pThis->pCurrElem = ptr_el;
}
}   // namespace ns_Scaleform_GFx_AS3_XMLParser_StartElementExpatCallback
