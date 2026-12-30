#include "f4_common.h"

// src: PC_PDB_2019 0x1422273f0 (function name, parameter names, local names str, sb, asstr, prop, asval and mn)
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
    class MemoryHeap;

    // the formatted print into a sized buffer (the game calls its out-of-line copy)
    unsigned __int64 SFsprintf(char*, unsigned __int64, const char*, ...);

    // src: PDB 1.10.155 (class, members pData, Size, BufferSize, GrowSize, LengthIsSize and pHeap, the constructor from a
    // heap, the destructor, ToCStr, AppendChar, AppendString)
    class StringBuffer
    {
    public:
        StringBuffer(MemoryHeap*);
        ~StringBuffer();

        const char* ToCStr() const { return (pData) ? pData : ""; }

        void AppendChar(unsigned long);
        void AppendString(const char*, __int64 = -1);

    private:
        char* pData;
        unsigned __int64 Size;
        unsigned __int64 BufferSize;
        unsigned __int64 GrowSize;
        bool LengthIsSize;
        MemoryHeap* pHeap;
    };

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

        // src: PDB 1.10.155 (class, base, ToCStr)
        class ASConstString : protected ASStringNodeHolder
        {
        public:
            explicit ASConstString(ASStringNode* node) : ASStringNodeHolder(node) {}

            const char* ToCStr() const { return pNode->pData; }
        };

        // src: PDB 1.10.155 (class, base, the constructors from a node and from another string, the destructor)
        class ASString : public ASConstString
        {
        public:
            explicit ASString(ASStringNode* node) : ASConstString(node) { pNode->AddRef(); }
            ASString(const ASString& other) : ASConstString(other.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }
        };

        // src: PDB 1.10.155 (class, CreateString, CreateStringNode)
        class ASStringManager
        {
        public:
            ASString CreateString(const char* text) { return ASString(CreateStringNode(text)); }

            ASStringNode* CreateStringNode(const char*);
        };

        // src: PDB 1.10.155 (class template, members Builtins, pStringManager and pStaticStrings, GetBuiltinNodeHolder,
        // GetBuiltin, CreateString)
        template <class Builtin, unsigned int Count>
        class ASStringBuiltinManagerT
        {
        public:
            const ASStringNodeHolder& GetBuiltinNodeHolder(Builtin type) const { return Builtins[type]; }

            // a built-in node holder read as the string it holds
            const ASString& GetBuiltin(Builtin type) const
            {
                return reinterpret_cast<const ASString&>(GetBuiltinNodeHolder(type));
            }

            ASString CreateString(const char* text) const { return pStringManager->CreateString(text); }

        private:
            ASStringNodeHolder Builtins[Count];
            ASStringManager* pStringManager;
            const char** pStaticStrings;
        };

        namespace AS3
        {
            class Traits;
            class VM;
            class PropRef;
            class Multiname;

            namespace Instances
            {
                namespace fl
                {
                    class Namespace;
                }
            }

            template <int Id>
            class RefCountCollector;

            // src: PDB 1.10.155 (class template, member RefCount, the first three virtual slots, IsRefCntZero, Decrement,
            // Release, ReleaseInternal); the reference count is the low 22 bits (a literal, the PDB lacks the enumerator);
            // the collector links before it are one gap
            template <int Id>
            class RefCountBaseGC
            {
                friend class RefCountCollector<Id>;
                friend class Value;
                template <class Pointee>
                friend class SPtr;

            public:
                virtual void ForEachChild_GC(RefCountCollector<Id>*, void (*)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

            private:
                void Release() const;

                bool IsRefCntZero() const { return (RefCount & 0x3fffffu) == 0; }
                unsigned Decrement() const { return (--RefCount) & 0x3fffffu; }
                void ReleaseInternal() const;

                unsigned char unknown008[0x18];
                mutable unsigned long RefCount;
            };

            // src: PC_PDB_2019 0x1420c5aa0 (function name; kept copy)
            // the library defines Release after the class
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

            // src: PDB 1.10.155 (class template, member pObject, the destructor, operator*, Release); a pointer with its
            // low bit set holds no reference
            template <class Pointee>
            class SPtr
            {
            public:
                ~SPtr() { Release(); }

                Pointee& operator*() const { return *pObject; }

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

            // src: PDB 1.10.155 (class, member Result, the constructor, the copy constructor, the destructor, DoNotCheck,
            // operator!)
            class CheckResult
            {
            public:
                CheckResult(bool outcome) : Result(outcome) {}
                CheckResult(const CheckResult& source) : Result(source.Result) {}
                ~CheckResult() {}

                void DoNotCheck() const {}
                bool operator!() const { return !Result; }

            private:
                bool Result;
            };

            class Object;
            class WeakProxy;

            // src: PDB 1.10.155 (class, members Flags, Bonus and value, the constructors, the destructor, the kind
            // enumerators, the union Extra with its constructor, the unions V1U, V2U and VU, the struct VStruct, GetKind,
            // IsString, IsUndefined, IsRefCounted, IsWeakRef, Convert2String, Assign, operator=, Release, ReleaseWeakRef,
            // ReleaseInternal)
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

                // the library declares this constructor force-inlined
                __forceinline Value() : Flags(kUndefined) {}
                Value(const ASString&);
                ~Value() { Release(); }

                // the kind lives in the low five flag bits (a literal, the PDB lacks the mask enumerator)
                // the library declares GetKind force-inlined
                __forceinline KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }

                static bool IsString(const KindType kind) { return kind == kString; }
                bool IsString() const { return IsString(GetKind()); }

                static bool IsUndefined(const KindType kind) { return kind == kUndefined; }
                bool IsUndefined() const { return IsUndefined(GetKind()); }

                CheckResult Convert2String(ASString&) const;

                void Assign(const ASString&);

                Value& operator=(const ASString& text) { Assign(text); return *this; }

            private:
                // the weak-reference bit is 0x200 (a literal, the PDB lacks the enumerator)
                static bool IsRefCounted(const KindType kind) { return kind > kClassTraits; }
                bool IsRefCounted() const { return IsRefCounted(GetKind()); }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }

                void ReleaseInternal();
                void ReleaseWeakRef();

                // the library declares Release force-inlined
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
                    double VNumber;
                    VStruct VS;
                };

                unsigned long Flags;
                Extra Bonus;
                VU value;
            };

            namespace Abc
            {
                // src: PDB 1.10.155 (enumeration, its first enumerator)
                enum MultinameKind
                {
                    MN_QName = 0
                };
            }

            // src: PDB 1.10.155 (class, members Kind, Obj and Name, the constructor from a namespace and a name)
            class Multiname
            {
            public:
                Multiname(Instances::fl::Namespace&, const Value&);

            private:
                Abc::MultinameKind Kind;
                SPtr<GASRefCountBase> Obj;
                Value Name;
            };

            // src: PDB 1.10.155 (class, the ValTarget enumeration)
            class SlotInfo
            {
            public:
                enum ValTarget
                {
                    valGet = 0,
                    valExecute = 1
                };
            };

            // src: PDB 1.10.155 (class, members pSI, pValue, pObject, SlotIndex and This, the constructor, operator bool,
            // IsFound, IsAsValue, IsAsObject, GetAsValue, GetAsObject, GetSlotValueUnsafe); the value and object flags are
            // the pointer's low two bits (literals, the PDB lacks the enumerators)
            class PropRef
            {
            public:
                PropRef() : pSI(0), SlotIndex(0) {}

                operator bool() const { return IsFound(); }

                bool IsFound() const
                {
                    return !(This.IsUndefined() || (IsAsValue() && GetAsValue() == 0) || (IsAsObject() && GetAsObject() == 0));
                }
                bool IsAsValue() const { return (reinterpret_cast<unsigned __int64>(pValue) & 1) != 0; }
                bool IsAsObject() const { return (reinterpret_cast<unsigned __int64>(pValue) & 2) != 0; }

                Value* GetAsValue() const { return reinterpret_cast<Value*>(reinterpret_cast<unsigned __int64>(pValue) & ~1ull); }
                Object* GetAsObject() const { return reinterpret_cast<Object*>(reinterpret_cast<unsigned __int64>(pValue) & ~2ull); }

                CheckResult GetSlotValueUnsafe(VM&, Value&, SlotInfo::ValTarget = SlotInfo::valGet) const;

            private:
                union
                {
                    const SlotInfo* pSI;
                    Value* pValue;
                    Object* pObject;
                };
                unsigned __int64 SlotIndex;
                Value This;
            };

            // src: PDB 1.10.155 (enumeration and enumerators)
            enum FindPropAttr
            {
                FindGet = 0,
                FindSet = 1,
                FindCall = 2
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

            // src: PDB 1.10.155 (class, member BuiltinsMgr, GetBuiltinsMgr); the members before it are one gap
            class MovieRoot
            {
            public:
                const StringManager& GetBuiltinsMgr() const { return BuiltinsMgr; }

            private:
                unsigned char unknown000[0x160];
                StringManager BuiltinsMgr;
            };

            // src: PDB 1.10.155 (class, the nested Error with its members ID and Message and its constructor, the error
            // enumerators, members StringManagerRef, MHeap and PublicNamespace, GetStringManager, GetMemoryHeap,
            // GetPublicNamespace, ThrowReferenceError); the members between are gaps
            class VM
            {
            public:
                enum ErrorID
                {
                    eWrongArgumentCountError = 0x427,
                    ePropertyNotFoundError = 0x42d
                };

                class Error
                {
                public:
                    Error(ErrorID, VM&);

                private:
                    ErrorID ID;
                    ASString Message;
                };

                StringManager& GetStringManager() const { return StringManagerRef; }
                MemoryHeap* GetMemoryHeap() const { return MHeap; }

                void ThrowReferenceError(const Error&);
                // VM::ThrowArgumentError (src: PDB 1.10.155); the shared map has no name for it
                void ThrowArgumentError(const Error&);

                Instances::fl::Namespace& GetPublicNamespace() const { return *PublicNamespace; }

            private:
                unsigned char unknown000[0x10];
                StringManager& StringManagerRef;
                unsigned char unknown018[0x18];
                MemoryHeap* const MHeap;
                unsigned char unknown038[0x170];
                SPtr<Instances::fl::Namespace> PublicNamespace;
                unsigned char unknown1b0[0x120];
            };

            // src: PDB 1.10.155 (class, base, member pMovieRoot, GetMovieRoot, GetBuiltin)
            class ASVM : public VM
            {
            public:
                MovieRoot* GetMovieRoot() const { return pMovieRoot; }
                inline const ASString& GetBuiltin(BuiltinType type) const;

            private:
                MovieRoot* pMovieRoot;
            };

            // src: PDB 1.10.155 (function name)
            // the library defines GetBuiltin after the movie root's class
            inline const ASString& ASVM::GetBuiltin(BuiltinType type) const
            {
                return GetMovieRoot()->GetBuiltinsMgr().GetBuiltin(type);
            }

            // src: PDB 1.10.155 (class, base, member pVM, GetVM); the members before it are one gap
            class Traits : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return *pVM; }

            private:
                unsigned char unknown028[0x58];
                VM* pVM;
            };

            // src: PDB 1.10.155 (class, base, member pTraits, GetTraits, GetVM, FindProperty); the members after it are
            // left out
            class Object : public GASRefCountBase
            {
            public:
                const Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const;

                void FindProperty(PropRef&, const Multiname&, FindPropAttr = FindGet);

            private:
                SPtr<Traits> pTraits;
            };

            // src: PDB 1.10.155 (function name)
            // the library defines Object::GetVM after the traits class
            inline VM& Object::GetVM() const
            {
                return GetTraits().GetVM();
            }

            // src: PDB 1.10.155 (class, base)
            class Instance : public Object
            {
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (class, base); its members are left out
                    class Object : public Instance
                    {
                    };
                }

                namespace fl_events
                {
                    // src: PDB 1.10.155 (class, base, formatToString); its members are left out
                    class Event : public fl::Object
                    {
                    public:
                        void formatToString(Value& result, unsigned int argc, const Value* const argv);
                    };

                    // written after the Scaleform GFx 4.3 source: the event's text form "[type name=value ...]" with
                    // each named property read from the event; a string value is quoted; a missing property throws a
                    // reference error
                    void Event::formatToString(Value& result, unsigned int argc, const Value* const argv)
                    {
                        if (argc < 1)
                        {
                            GetVM().ThrowArgumentError(VM::Error(VM::eWrongArgumentCountError, GetVM()));
                            return;
                        }
                        StringBuffer sb(GetVM().GetMemoryHeap());
                        char str[1024];

                        ASVM& avm = static_cast<ASVM&>(GetVM());
                        ASString asstr(avm.GetBuiltin(AS3Builtin_empty_));
                        argv[0].Convert2String(asstr).DoNotCheck();

                        SFsprintf(str, sizeof(str), "[%s", asstr.ToCStr());
                        sb.AppendString(str);

                        for (unsigned int argIndex = 1; argIndex < argc; ++argIndex)
                        {
                            argv[argIndex].Convert2String(asstr).DoNotCheck();
                            Multiname mn(avm.GetPublicNamespace(), asstr);
                            PropRef prop;

                            FindProperty(prop, mn);
                            if (!prop)
                            {
                                SFsprintf(str, sizeof(str), "Property %s not found on flash.events.Event and there is no default value.",
                                    asstr.ToCStr());

                                avm.ThrowReferenceError(VM::Error(VM::ePropertyNotFoundError, avm));
                                return;
                            }

                            Value asval;
                            if (!prop.GetSlotValueUnsafe(avm, asval))
                            {
                                return;
                            }

                            SFsprintf(str, sizeof(str), " %s=", asstr.ToCStr());
                            sb.AppendString(str);

                            bool quoted = asval.IsString();

                            asval.Convert2String(asstr).DoNotCheck();
                            if (quoted)
                                sb.AppendChar('"');
                            SFsprintf(str, sizeof(str), "%s", asstr.ToCStr());
                            sb.AppendString(str);
                            if (quoted)
                                sb.AppendChar('"');
                        }

                        sb.AppendString("]", 2);
                        result = avm.GetStringManager().CreateString(sb.ToCStr());
                    }
                }
            }
        }
    }
}
