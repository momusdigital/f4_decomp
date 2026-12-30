#include "f4_common.h"

// src: PC_PDB_2019 0x1420616a0 (function name, parameter names)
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

    // src: PDB 1.10.155 (Free)
    class Memory
    {
    public:
        static void Free(void* memory) { Scaleform_Memory_pGlobalHeap->Free(memory); }
    };

    // src: PDB 1.10.155 (function name): the length of a zero-ended text
    inline unsigned __int64 SFstrlen(const char* text)
    {
        return strlen(text);
    }

    // src: PDB 1.10.155 (the enumeration and its enumerator)
    enum PickType
    {
        PickValue
    };

    // src: PDB 1.10.155 (class template, member pV, the constructors, GetPtr): a pointer handed over with its reference
    template <class T>
    class Pickable
    {
    public:
        explicit Pickable(T* p) : pV(p) {}

        Pickable(T* p, PickType) : pV(p)
        {
            if (pV)
                pV->AddRef();
        }

        template <class Other>
        Pickable(const Pickable<Other>& other) : pV(other.GetPtr()) {}

        T* GetPtr() const { return pV; }

    private:
        T* pV;
    };

    // src: PDB 1.10.155 (class template and its delete operator)
    template <int Tag>
    class NewOverrideBase
    {
    public:
        static void operator delete(void* ptr) { Memory::Free(ptr); }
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

        class ASString;

        // src: PDB 1.10.155 (class, members EmptyStringNode and NullStringNode, GetEmptyStringNode, GetNullStringNode,
        // CreateConstStringNode, CreateConstString)
        class ASStringManager
        {
        public:
            ASStringNode* CreateConstStringNode(const char* text, unsigned __int64 length, unsigned long flags);
            ASString CreateConstString(const char* text);

            ASStringNode* GetEmptyStringNode() { return &EmptyStringNode; }
            ASStringNode* GetNullStringNode() { return &NullStringNode; }

            unsigned char unknown000[0x40];
            ASStringNode EmptyStringNode;
            ASStringNode NullStringNode;
            unsigned char unknown090[0x10];
        };

        // src: PDB 1.10.155 (struct, member pNode)
        struct ASStringNodeHolder
        {
            ASStringNodeHolder(ASStringNode* node = 0) : pNode(node) {}

            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (class, base, GetNode, GetManager, IsNull, GetSize, IsEmpty, operator[], SubstringNode)
        class ASConstString : protected ASStringNodeHolder
        {
        public:
            explicit ASConstString(ASStringNode* node) : ASStringNodeHolder(node) {}

            ASStringNode* GetNode() const { return pNode; }
            ASStringManager* GetManager() const { return pNode->pManager; }
            bool IsNull() const { return pNode == GetManager()->GetNullStringNode(); }
            unsigned int GetSize() const { return pNode->Size; }
            bool IsEmpty() const { return GetSize() == 0; }
            char operator[](unsigned int index) const { return pNode->pData[index]; }

            ASStringNode* SubstringNode(int start, int end) const;
        };

        // src: PDB 1.10.155 (class, base, the constructors from a node and from another string, the destructor, Substring)
        class ASString : public ASConstString
        {
        public:
            explicit ASString(ASStringNode* node) : ASConstString(node) { pNode->AddRef(); }
            ASString(const ASString& other) : ASConstString(other.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }

            ASString Substring(int start, int end) const { return ASString(SubstringNode(start, end)); }
        };

        // A constant string over the text's own characters, its length counted here
        inline ASString ASStringManager::CreateConstString(const char* text)
        {
            return ASString(CreateConstStringNode(text, SFstrlen(text), 0));
        }

        // src: PDB 1.10.155 (class template, member pStringManager, CreateConstString); the built-in string nodes before
        // it are one gap
        template <class Builtin, unsigned int Count>
        class ASStringBuiltinManagerT
        {
        public:
            ASString CreateConstString(const char* text) const { return pStringManager->CreateConstString(text); }

            unsigned char unknown000[0x208];
            ASStringManager* pStringManager;
        };

        namespace AS3
        {
            class Object;
            class Traits;

            // src: PDB 1.10.155 (class template, base, member RefCount, Increment, Decrement, SetState, IsRefCntZero, AddRef,
            // Release, ReleaseInternal, the States enumerators); the reference count is the low 22 bits, the state bits are
            // 28 to 30 and the to-be-finalized flag is 0x400000 (literals, the PDB lacks the enumerators)
            template <int Id>
            class RefCountBaseGC : public NewOverrideBase<Id>
            {
            public:
                enum States
                {
                    State_InUse = 0,
                    State_InCycle = 1,
                    State_Garbage = 2,
                    State_Root = 3,
                    State_Removed = 4,
                    State_TempInUse = 5
                };

                virtual ~RefCountBaseGC();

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
                void SetState(States state) const { RefCount = (RefCount & ~(7u << 28)) | ((static_cast<unsigned long>(state) & 7u) << 28); }
                void ReleaseInternal() const;

                unsigned char unknown008[0x18];
                mutable unsigned long RefCount;
            };

            // src: PDB 1.10.155 (class, base)
            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (class, base)
                    class Namespace : public GASRefCountBase
                    {
                    public:
                        unsigned char unknown028[0x40];
                    };
                }
            }

            // src: PDB 1.10.155 (class template, member pObject, the default constructor, SetPtr, Pick, Release, the
            // assignments, operator*); a pointer with its low bit set holds no reference
            template <class T>
            class SPtr
            {
            public:
                SPtr() : pObject(0) {}

                SPtr& SetPtr(T* object);

                SPtr& operator=(T* object)
                {
                    SetPtr(object);
                    return *this;
                }

                SPtr& operator=(Pickable<T> v) { return Pick(v); }

                SPtr& Pick(Pickable<T> v)
                {
                    if (v.GetPtr() != pObject)
                    {
                        Release();
                        pObject = v.GetPtr();
                    }

                    return *this;
                }

                T& operator*() const { return *pObject; }

            private:
                void Release()
                {
                    if (pObject)
                    {
                        if (reinterpret_cast<unsigned __int64>(pObject) & 1)
                            pObject = reinterpret_cast<T*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
                        else
                            pObject->Release();
                    }
                }

            public:
                T* pObject;
            };

            // src: PDB 1.10.155 (class, base, members RefCount and pObject, AddRef, Release): the proxy a weak value holds
            class WeakProxy : public NewOverrideBase<328>
            {
            public:
                void AddRef() const { ++RefCount; }

                void Release() const
                {
                    --RefCount;
                    if (RefCount == 0)
                        delete this;
                }

                mutable int RefCount;
                GASRefCountBase* pObject;
            };

            // src: PDB 1.10.155 (class, members Flags, Bonus and value, the destructor, GetUndefined, the kind enumerators, the weak-reference
            // and kind helpers, Release, ReleaseWeakRef, ReleaseInternal, SetKind, AddRefString, the default constructor,
            // IsString, AsString, operator=, Assign)
            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kClassTraits = 9,
                    kString = 10,
                    kObject = 12
                };

                Value() : Flags(0), Bonus() {}
                ~Value() { Release(); }

                static const Value& GetUndefined();

                bool IsString() const { return GetKind() == kString; }
                ASString AsString() const { return ASString(value); }

                Value& operator=(const ASString& v)
                {
                    Assign(v);
                    return *this;
                }

                void Assign(const ASString& v);

            private:
                // src: PDB 1.10.155 (union Extra, member pWeakProxy)
                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    WeakProxy* pWeakProxy;
                };

                // src: PDB 1.10.155 (unions V1U and V2U, struct VStruct, union VU with its constructors)
                union V1U
                {
                    ASStringNode* VStr;
                    Object* VObj;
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
                    VU(ASStringNode* v) { VS._1.VStr = v; }

                    operator ASStringNode*() const { return VS._1.VStr; }

                    double VNumber;
                    VStruct VS;
                };

                // the kind lives in the low five flag bits and the weak-reference bit is 0x200 (literals, the PDB lacks the enumerators)
                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
                bool IsRefCounted() const { return GetKind() > kClassTraits; }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }

                void SetKind(KindType v) { Flags = (Flags & ~0x1f) | static_cast<unsigned long>(v); }
                void SetWeakRef(bool v) { Flags = (Flags & ~0x200) | (-static_cast<long>(v) & 0x200); }

                void AddRefString() const { value.VS._1.VStr->AddRef(); }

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

                unsigned long Flags;
                Extra Bonus;
                VU value;
            };

            // src: PC_PDB_2019 0x1420810c0 (function name, parameter name)
            // @f4-second-body 0x1420810c0
            void Value::Assign(const ASString& v)
            {
                Release();
                if (v.IsNull())
                {
                    value = 0;
                    SetKind(kObject);
                }
                else
                {
                    SetKind(kString);
                    value = v.GetNode();
                    AddRefString();
                }
            }

            // src: PC_PDB_2019 0x1420ae1d0 (function name; the static's name v)
            // @f4-second-body 0x1420ae1d0
            const Value& Value::GetUndefined()
            {
                static Value v;

                return v;
            }

            namespace Abc
            {
                // src: PDB 1.10.155 (enumerations and enumerators)
                enum NamespaceKind
                {
                    NS_Undefined = -1,
                    NS_Public = 0,
                    NS_Protected = 1,
                    NS_StaticProtected = 2,
                    NS_Private = 3,
                    NS_Explicit = 4,
                    NS_PackageInternal = 5
                };

                enum MultinameKindBits
                {
                    MN_NS_Mask = 3,
                    MN_NS_Qualified = 0,
                    MN_NS_Runtime = 1,
                    MN_NS_Multi = 2,
                    MN_NameLate = 4,
                    MN_Attr = 8
                };

                enum MultinameKind
                {
                    MN_QName = 0,
                    MN_QNameA = 8,
                    MN_RTQName = 1,
                    MN_RTQNameA = 9,
                    MN_RTQNameL = 5,
                    MN_RTQNameLA = 13,
                    MN_Multiname = 2,
                    MN_MultinameA = 10,
                    MN_MultinameL = 6,
                    MN_MultinameLA = 14,
                    MN_Typename = 0x10,
                    MN_Invalid = 0x20
                };

            }

            namespace InstanceTraits
            {
                // src: PDB 1.10.155 (class)
                class Traits
                {
                };

                namespace fl
                {
                    // src: PDB 1.10.155 (class, base, MakeInternedInstance)
                    class Namespace : public Traits
                    {
                    public:
                        Pickable<Instances::fl::Namespace> MakeInternedInstance(Abc::NamespaceKind kind, const ASString& uri,
                                                                                const Value& prefix);
                    };
                }
            }

            namespace ClassTraits
            {
                // src: PDB 1.10.155 (class, member ITraits, GetInstanceTraits); the members before ITraits are one gap
                class Traits
                {
                public:
                    InstanceTraits::Traits& GetInstanceTraits() const { return *ITraits; }

                    unsigned char unknown000[0xc8];
                    SPtr<InstanceTraits::Traits> ITraits;
                };

                namespace fl
                {
                    // src: PDB 1.10.155 (class, base)
                    class Namespace : public Traits
                    {
                    };
                }
            }

            // src: PDB 1.10.155 (enumeration)
            enum BuiltinType
            {
            };

            // src: PDB 1.10.155 (class, base)
            class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65>
            {
            };

            // src: PDB 1.10.155 (class, members StringManagerRef, PublicNamespace and TraitsNamespace, GetStringManager,
            // GetPublicNamespace, GetClassTraitsNamespace, MakeInternedNamespace); the members between are gaps
            class VM
            {
            public:
                StringManager& GetStringManager() const { return StringManagerRef; }
                Instances::fl::Namespace& GetPublicNamespace() const { return *PublicNamespace; }
                ClassTraits::fl::Namespace& GetClassTraitsNamespace() const { return *TraitsNamespace; }

                Pickable<Instances::fl::Namespace> MakeInternedNamespace(Abc::NamespaceKind kind, const ASString& uri) const;

                unsigned char unknown000[0x10];
                StringManager& StringManagerRef;
                unsigned char unknown018[0x190];
                SPtr<Instances::fl::Namespace> PublicNamespace;
                unsigned char unknown1b0[0x30];
                SPtr<ClassTraits::fl::Namespace> TraitsNamespace;
            };

            // src: PDB 1.10.155 (struct, members Name and PkgName); the members before them are one gap
            struct TypeInfo
            {
                unsigned char unknown000[0x10];
                const char* Name;
                const char* PkgName;
            };

            // src: PDB 1.10.155 (class, members Kind, Obj and Name, the constructor from a VM and a type, SetAttr, PostProcessName)
            class Multiname
            {
            public:
                Multiname(const VM& vm, const TypeInfo& ti);

                void SetAttr(bool flag = true)
                {
                    Kind = static_cast<Abc::MultinameKind>((Kind & ~Abc::MN_Attr) | (-static_cast<int>(flag) & Abc::MN_Attr));
                }

                void PostProcessName(const bool fromQName)
                {
                    if (Name.IsString() && !fromQName)
                    {
                        const ASString name = Name.AsString();

                        if (!name.IsEmpty() && name[0] == '@')
                        {
                            SetAttr();
                            Name = name.Substring(1, name.GetSize());
                        }
                    }
                }

                Abc::MultinameKind Kind;
                SPtr<GASRefCountBase> Obj;
                Value Name;
            };

            // src: PC_PDB_2019 0x1420b72a0 (function name, parameter names)
            // The public namespace for an empty public URI; otherwise the interned namespace instance for the kind and the URI
            Pickable<Instances::fl::Namespace> VM::MakeInternedNamespace(Abc::NamespaceKind kind, const ASString& uri) const
            {
                if (uri.IsEmpty() && kind == Abc::NS_Public)
                    return Pickable<Instances::fl::Namespace>(&GetPublicNamespace(), PickValue);

                InstanceTraits::fl::Namespace& traits =
                    static_cast<InstanceTraits::fl::Namespace&>(GetClassTraitsNamespace().GetInstanceTraits());
                return traits.MakeInternedInstance(kind, uri, Value::GetUndefined());
            }

            // The public-kind name of a built-in type: its package's namespace and its name
            Multiname::Multiname(const VM& vm, const TypeInfo& ti) : Kind(Abc::MN_QName)
            {
                StringManager& strings = vm.GetStringManager();

                Obj = vm.MakeInternedNamespace(Abc::NS_Public, strings.CreateConstString(ti.PkgName));

                Name = strings.CreateConstString(ti.Name);
                PostProcessName(false);
            }
        }
    }
}
