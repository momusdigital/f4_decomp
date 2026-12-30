#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <string.h>

// src: PC_PDB_2019 0x1421740e0 (function name, parameter names result and s, local names outputVector, match, nameTable, nameEntrySize, nameCount, name and value)
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)

// the regular-expression engine's C interface (the PCRE library the build links; pcre_exec and pcre_fullinfo are the
// shared map's names): the compiled pattern is opaque, the extra study data is not used here
struct real_pcre;
struct pcre_extra;

extern "C" int pcre_exec(const real_pcre*, const pcre_extra*, const char*, int, int, int, int*, int);
extern "C" int pcre_fullinfo(const real_pcre*, const pcre_extra*, int, void*);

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
    // the heap types, the data union, the constructor from a text and a length, the destructor, GetData, GetSize, ToCStr):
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

        String(const char*, unsigned __int64);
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

    // src: PDB 1.10.155 (class template, the pointer handed out by the allocating calls, GetPtr, operator->)
    template <class Pointee>
    class Pickable
    {
    public:
        Pointee* GetPtr() const { return pV; }
        Pointee* operator->() const { return pV; }

    private:
        Pointee* pV;
    };

    // src: PDB 1.10.155 (struct, member Capacity)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    // src: PDB 1.10.155 (class template, Construct with a source): copies an element into raw storage
    template <class Elem>
    class ConstructorMov
    {
    public:
        static void Construct(void* place, const Elem& from)
        {
            ::new (place) Elem(from);
        }
    };

    // src: PDB 1.10.155 (struct template, the allocator with the heap of the address: its constructing base)
    template <class Elem, int StatTag>
    struct AllocatorDH : ConstructorMov<Elem>
    {
    };

    // src: PDB 1.10.155 (struct template, members Data, Size and Policy, ResizeNoConstruct)
    template <class Elem, class Alloc, class Growth>
    struct ArrayDataBase
    {
        typedef Elem ElemType;

        // resizes the storage; elements past the new size are destroyed, none are made
        void ResizeNoConstruct(const void*, unsigned __int64);

        Elem* Data;
        unsigned __int64 Size;
        Growth Policy;
    };

    // src: PDB 1.10.155 (struct template, base, member pHeap, PushBack)
    template <class Elem, class Alloc, class Growth>
    struct ArrayDataDH : ArrayDataBase<Elem, Alloc, Growth>
    {
        typedef ArrayDataBase<Elem, Alloc, Growth> Core;

        // one more element, copied in at the end
        void PushBack(const Elem& val)
        {
            Core::ResizeNoConstruct(pHeap, this->Size + 1);
            Alloc::Construct(this->Data + this->Size - 1, val);
        }

        const MemoryHeap* pHeap;
    };

    // src: PDB 1.10.155 (class template, member Data, GetSize, PushBack)
    template <class Store>
    class ArrayBase
    {
    public:
        typedef typename Store::ElemType ElemType;

        unsigned __int64 GetSize() const { return Data.Size; }

        void PushBack(const ElemType& item) { Data.PushBack(item); }

        Store Data;
    };

    // src: PDB 1.10.155 (class template, base: the array with its own heap; the statistics id 2 is the default)
    template <class Elem, int StatTag = 2, class Growth = ArrayDefaultPolicy>
    class ArrayDH : public ArrayBase<ArrayDataDH<Elem, AllocatorDH<Elem, StatTag>, Growth> >
    {
    };

    // src: PDB 1.10.155 (class template)
    template <class Lookup>
    class FixedSizeHash
    {
    };

    // src: PDB 1.10.155 (struct template, members First and Second, the nested NodeRef with its members pFirst and
    // pSecond and its constructor, the nested NodeHashF and NodeAltHashF)
    template <class Lookup, class Mapped, class Hasher>
    struct HashNode
    {
        struct NodeHashF;
        struct NodeAltHashF;

        struct NodeRef
        {
            NodeRef(const Lookup& first, const Mapped& second) : pFirst(&first), pSecond(&second) {}

            const Lookup* pFirst;
            const Mapped* pSecond;
        };

        Lookup First;
        Mapped Second;
    };

    // src: PDB 1.10.155 (class template)
    template <class Bucket, class Hasher>
    class HashsetCachedNodeEntry
    {
    };

    // src: PDB 1.10.155 (class template, member pTable, TableType, Set)
    template <class Elem, class Hasher, class AltHasher, class Alloc, class Slot>
    class HashSetBase
    {
    public:
        struct TableType;

        template <class KeyRef>
        void Set(void*, const KeyRef&);

        TableType* pTable;
    };

    // src: PDB 1.10.155 (class template, base, member pHeap, Set)
    template <class Elem, class Hasher, class AltHasher, int StatTag, class Slot>
    class HashSetDH : public HashSetBase<Elem, Hasher, AltHasher, AllocatorDH<Elem, StatTag>, Slot>
    {
        void* pHeap;

    public:
        typedef HashSetBase<Elem, Hasher, AltHasher, AllocatorDH<Elem, StatTag>, Slot> Core;

        // the entry set in this hash's own heap
        template <class KeyRef>
        void Set(const KeyRef& entry)
        {
            Core::Set(pHeap, entry);
        }
    };

    // src: PDB 1.10.155 (class template, member mHash, Set)
    template <class Lookup, class Mapped, class Hasher, class Alloc, class Bucket, class Slot, class Holder>
    class Hash
    {
    public:
        // the item stored under the index, through a reference record
        void Set(const Lookup& index, const Mapped& item)
        {
            typename Bucket::NodeRef pair(index, item);
            mHash.Set(pair);
        }

        Holder mHash;
    };

    // src: PDB 1.10.155 (class template, base: the hash with its own heap; the statistics id 2 is the default)
    template <class Lookup, class Mapped, class Hasher = FixedSizeHash<Lookup>, int StatTag = 2,
              class Bucket = HashNode<Lookup, Mapped, Hasher>,
              class Slot = HashsetCachedNodeEntry<Bucket, typename Bucket::NodeHashF> >
    class HashDH : public Hash<Lookup, Mapped, Hasher, AllocatorDH<Lookup, StatTag>, Bucket, Slot,
                               HashSetDH<Bucket, typename Bucket::NodeHashF, typename Bucket::NodeAltHashF, StatTag, Slot> >
    {
    };

    // src: PDB 1.10.155 (function name)
    // the length of a terminated text
    inline unsigned __int64 SFstrlen(const char* text)
    {
        return strlen(text);
    }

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

        // src: PDB 1.10.155 (class, base, ToCStr, GetSize)
        class ASConstString : protected ASStringNodeHolder
        {
        public:
            explicit ASConstString(ASStringNode* node) : ASStringNodeHolder(node) {}

            const char* ToCStr() const { return pNode->pData; }
            unsigned int GetSize() const { return pNode->Size; }
        };

        // src: PDB 1.10.155 (class, base, the constructors from a node and from another string, the destructor)
        class ASString : public ASConstString
        {
        public:
            explicit ASString(ASStringNode* node) : ASConstString(node) { pNode->AddRef(); }
            ASString(const ASString& other) : ASConstString(other.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }
        };

        // src: PDB 1.10.155 (class, the three CreateString forms, both CreateStringNode forms); its members are left out
        class ASStringManager
        {
        public:
            // an interned string of a terminated text
            ASString CreateString(const char* text) { return ASString(CreateStringNode(text)); }
            // an interned string of a text and a length
            ASString CreateString(const char* text, unsigned __int64 length) { return ASString(CreateStringNode(text, length)); }
            // an interned string of a String's text
            ASString CreateString(const String& text) { return ASString(CreateStringNode(text.ToCStr(), text.GetSize())); }

            ASStringNode* CreateStringNode(const char*);
            ASStringNode* CreateStringNode(const char*, unsigned __int64);
        };

        // src: PDB 1.10.155 (class template, members Builtins, pStringManager and pStaticStrings, the CreateString forms
        // taking a terminated text and a String)
        template <class Builtin, unsigned int Count>
        class ASStringBuiltinManagerT
        {
        public:
            ASString CreateString(const char* text) const { return pStringManager->CreateString(text); }
            ASString CreateString(const String& text) const { return pStringManager->CreateString(text); }

        private:
            ASStringNodeHolder Builtins[Count];
            ASStringManager* pStringManager;
            const char** pStaticStrings;
        };

        namespace AS3
        {
            template <int Id>
            class RefCountCollector;

            class Traits;
            class WeakProxy;

            class VM;
            class Value;
            class ASRefCountCollector;
            class STPtr;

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

            // src: PC_PDB_2019 0x1420c5aa0 (function name)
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

            // src: PDB 1.10.155 (class template, member pObject, the constructor from a pickable pointer, the destructor,
            // SetPtr, the assignment from a pointer, GetPtr, operator->, the conversion to a pointer, AddRef, Release); a
            // pointer with its low bit set holds no reference
            template <class Pointee>
            class SPtr
            {
                friend class Value;

            public:
                // taken over without a new reference
                SPtr(Pickable<Pointee> picked) : pObject(picked.GetPtr()) {}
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

                Pointee* GetPtr() const { return pObject; }
                Pointee* operator->() const { return pObject; }
                operator Pointee*() const { return pObject; }

            private:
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

            // src: PDB 1.10.155 (class, its first base, member pVM, GetVM); the second base and the members before pVM are one gap
            class Traits : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return *pVM; }

            private:
                unsigned char unknown028[0x58];
                VM* pVM;
            };

            // src: PDB 1.10.155 (class, the attribute enumeration with its enumerators); its members are left out
            class SlotInfo
            {
            public:
                enum Attribute
                {
                    aNone = 0,
                    aReadOnly = 1,
                    aDontEnum = 2,
                    aDontDelete = 4,
                    aInternal = 8,
                    aCppBinding = 0x10
                };
            };

            // src: PDB 1.10.155 (class, base, member pTraits, GetTraits, GetVM, AddDynamicSlotValuePair with a string
            // name); the members after the traits pointer are one gap
            class Object : public GASRefCountBase
            {
            public:
                const Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const;

                void AddDynamicSlotValuePair(const ASString&, const Value&, SlotInfo::Attribute = SlotInfo::aNone);

            private:
                SPtr<Traits> pTraits;
                unsigned char unknown030[0x10];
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
            // constructor, the unions V1U, V2U and VU (VU with its constructors from nothing and from a whole number), the
            // struct VStruct, the constructors from nothing, from another value, from a string and from a whole number,
            // the destructor, GetKind, IsWeakRef, IsRefCounted, GetUndefined, AddRefInternal, ReleaseInternal,
            // AddRefWeakRef, ReleaseWeakRef, AddRef, Release)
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

                // the library's own force-inline marker
                __forceinline Value() : Flags(kUndefined) {}

                // the library's own force-inline marker
                __forceinline Value(const Value& from)
                    : Flags(from.Flags)
                    , Bonus(from.Bonus)
                    , value(from.value)
                {
                    from.AddRef();
                }

                Value(const ASString&);

                // the library's own force-inline marker
                __forceinline explicit Value(long number)
                    : Flags(kInt)
                    , value(number)
                {
                }

                ~Value()
                {
                    Release();
                }

                // the kind lives in the low five flag bits (a literal, the PDB lacks the mask enumerator)
                // the library declares GetKind force-inlined
                __forceinline KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }

                static const Value& GetUndefined();

                // the weak-reference bit is 0x200 (a literal, the PDB lacks the enumerator)
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }

                static bool IsRefCounted(const KindType kind) { return kind > kClassTraits; }
                bool IsRefCounted() const { return IsRefCounted(GetKind()); }

            private:

                void AddRefInternal() const;
                void ReleaseInternal();

                void AddRefWeakRef() const;
                void ReleaseWeakRef();

                // the library's own force-inline marker
                __forceinline void AddRef() const
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                            AddRefWeakRef();
                        else
                            AddRefInternal();
                    }
                }

                // the library's own force-inline marker
                __forceinline void Release()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                            ReleaseWeakRef();
                        else
                            ReleaseInternal();
                    }
                }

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
                    // left unset
                    VU() {}
                    VU(long number) { VS._1.VInt = number; }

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

            typedef ArrayDH<Value> ValueArray;

            namespace Impl
            {
                // src: PDB 1.10.155 (class, members Length, ValueHLowInd, ValueHHighInd, DefaultValue, ValueA and ValueH,
                // PushBack): the elements up to the first gap in an array, the rest in a hash by index
                class SparseArray
                {
                public:
                    void PushBack(const Value& v);

                private:
                    typedef HashDH<unsigned __int64, Value> IndexHash;

                    unsigned __int64 Length;
                    unsigned __int64 ValueHLowInd;
                    unsigned __int64 ValueHHighInd;
                    const Value DefaultValue;
                    ValueArray ValueA;
                    IndexHash ValueH;
                };
            }

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (class, base)
                    class Object : public Instance
                    {
                    };

                    // src: PDB 1.10.155 (class, base, members OUTPUT_VECTOR_SIZE, CompRegExp, MatchOffset, MatchLength,
                    // Pattern, IsGlobal, LastIndex, OptionFlags and HasNamedGroups, both globalGet forms, AS3exec)
                    class RegExp : public Instances::fl::Object
                    {
                    public:
                        void globalGet(bool&);
                        void AS3exec(SPtr<Instances::fl::Object>&, const ASString&);

                        // the call form returning its answer
                        bool globalGet()
                        {
                            bool flag;
                            globalGet(flag);
                            return flag;
                        }

                        // room for 32 matches and the whole match, three numbers each
                        static const unsigned long OUTPUT_VECTOR_SIZE = 99;

                        real_pcre* CompRegExp;
                        long MatchOffset;
                        long MatchLength;
                        Scaleform::String Pattern;
                        bool IsGlobal;
                        long LastIndex;
                        int OptionFlags;
                        bool HasNamedGroups;
                    };

                    // src: PDB 1.10.155 (class, base, member SA, PushBack)
                    class Array : public Instances::fl::Object
                    {
                    public:
                        // the library's own force-inline marker
                        __forceinline void PushBack(const Value& v) { SA.PushBack(v); }

                    private:
                        Impl::SparseArray SA;
                    };
                }
            }

            // src: PDB 1.10.155 (class, member StringManagerRef, GetStringManager, MakeArray); the members before it are
            // one gap, the members after it are left out
            class VM
            {
            public:
                StringManager& GetStringManager() const { return StringManagerRef; }

                Pickable<Instances::fl::Array> MakeArray() const;

            private:
                unsigned char unknown000[0x10];
                StringManager& StringManagerRef;
            };

            // src: PDB 1.10.155 (function name)
            // the header defines this after the classes it needs
            inline VM& Object::GetVM() const
            {
                return GetTraits().GetVM();
            }

            namespace Impl
            {
                // @f4-second-body 0x14219ad70
                // written after the Scaleform GFx 4.3 source (the array's source, which the unit includes before the
                // regular expression's): the value appended at the end, into the array part while there is no gap, else
                // into the hash
                void SparseArray::PushBack(const Value& v)
                {
                    if (Length == ValueA.GetSize())
                    {
                        ValueA.PushBack(v);
                    }
                    else
                    {
                        ValueHHighInd = Length;
                        ValueH.Set(ValueHHighInd, v);
                    }

                    ++Length;
                }
            }

            namespace Instances
            {
                namespace fl
                {
                    // written after the Scaleform GFx 4.3 source: the global flag, through the result parameter
                    void RegExp::globalGet(bool& flag)
                    {
                        flag = IsGlobal;
                    }

                    // written after the Scaleform GFx 4.3 source: RegExp.prototype.exec; the pattern is matched against
                    // the text from the last index when the expression is global (else from the start); the result is an
                    // array of the whole match and each group (undefined for a group that took no part), with the
                    // properties index and input and one property per named group, or null when nothing matched
                    void RegExp::AS3exec(SPtr<Instances::fl::Object>& result, const ASString& s)
                    {
                        long previousLastIndex = LastIndex;
                        long from = (globalGet() ? LastIndex : 0);
                        MatchOffset = MatchLength = 0;

                        const char* text = s.ToCStr();
                        int textLength = s.GetSize();
                        int outputVector[OUTPUT_VECTOR_SIZE];
                        int found = 0;

                        // the pattern matched from the start offset
                        if (from < 0 || from > textLength || (
                            found = pcre_exec(CompRegExp, 0, text, textLength, from,
                                              0x2000 /* the text is not checked as UTF-8 */, outputVector, OUTPUT_VECTOR_SIZE)) < 0)
                        {
                            MatchOffset = found;
                            result = 0;
                            return;
                        }
                        MatchOffset = outputVector[0];
                        MatchLength = outputVector[1] - outputVector[0];

                        VM& machine = GetVM();
                        StringManager& strings = machine.GetStringManager();

                        // the whole match and every group
                        SPtr<Instances::fl::Array> groups = machine.MakeArray();
                        for (long group = 0; group < found; group++)
                        {
                            if (outputVector[group*2] > -1)
                            {
                                String match(text + outputVector[group*2], outputVector[group*2 + 1] - outputVector[group*2]);
                                groups->PushBack(Value(strings.CreateString(match)));
                            }
                            else
                                groups->PushBack(Value::GetUndefined());
                        }
                        groups->AddDynamicSlotValuePair(strings.CreateString("index"), Value(MatchOffset));
                        groups->AddDynamicSlotValuePair(strings.CreateString("input"), Value(strings.CreateString(text)));

                        // one property per named group
                        if (HasNamedGroups)
                        {
                            int nameCount, nameEntrySize;
                            char* nameTable;
                            pcre_fullinfo(CompRegExp, 0, 8 /* the number of named groups */, &nameCount);
                            pcre_fullinfo(CompRegExp, 0, 7 /* the size of one name-table entry */, &nameEntrySize);
                            pcre_fullinfo(CompRegExp, 0, 9 /* the name table */, &nameTable);

                            for (int entry = 0; entry < nameCount; entry++)
                            {
                                String name(nameTable + 2, SFstrlen(nameTable + 2));
                                int number = (nameTable[0] << 8) + nameTable[1];
                                String value(text + outputVector[number*2], outputVector[number*2 + 1] - outputVector[number*2]);
                                groups->AddDynamicSlotValuePair(strings.CreateString(name), strings.CreateString(value));
                                nameTable += nameEntrySize;
                            }
                        }

                        if (globalGet())
                            LastIndex = MatchOffset + MatchLength;
                        if (LastIndex == previousLastIndex)
                            LastIndex++;

                        result = groups;
                    }
                }
            }
        }
    }
}
