// Functions of Scaleform/gfx/as3/ime/AS3_IMEManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1424197d0  Scaleform/gfx/gfx_asimemanager.h:51
namespace ns_Scaleform_GFx_ASIMEManager_ctor {
extern void* Scaleform_GFx_ASIMEManager_vftable[];
void Scaleform_String_ctor_SF_String_2(void* subObject);

namespace Scaleform {
class RefCountImplCore {
public:
    volatile int RefCount;
    RefCountImplCore() : RefCount(1) {}
    virtual ~RefCountImplCore();
};
}

namespace Scaleform { namespace GFx {
class ASIMEManager : public Scaleform::RefCountImplCore
{
public:
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    uint32_t unk30;
    uint32_t unk34;
    uint32_t unk38;
    uint32_t unk3c;
    uint32_t unk40;
    uint32_t unk44;
    void* unk48;
    void* unk50;
    void* unk58;
    uint32_t unk60;
    uint32_t unk64;
    uint32_t unk68;
    uint32_t unk6c;
    uint32_t unk70;
    uint32_t unk74;
    uint32_t unk78;
    uint32_t unk7c;
    void* unk80;
    void* unk88;
    void* unk90;
    ASIMEManager();
};

// src: PC_PDB_2019 0x1424197d0
ASIMEManager::ASIMEManager()
{
    *(void***)this = Scaleform_GFx_ASIMEManager_vftable;
    Scaleform_String_ctor_SF_String_2(&unk10);
    Scaleform_String_ctor_SF_String_2(&unk18);
    unk28 = 0;
    unk30 = 0;
    unk58 = 0;
    unk60 = 0;
    unk88 = 0;
    unk90 = 0;
    unk20 = 0;
    unk80 = 0;
    unk48 = 0;
    unk50 = 0;
}
} }
}   // namespace ns_Scaleform_GFx_ASIMEManager_ctor

// @f4 0x14241ad10  Scaleform/gfx/as3/ime/AS3_IMEManager.cpp:525
namespace ns_Scaleform_GFx_AS3_IMEManager_HandleFocus {
// src: PC_PDB_2019 0x14241ad10 (function name, parameter names, local names path, val and result)
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types; the gaps and the virtual slots before the ones called are named by offset)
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

    // src: PDB 1.10.155 (class, the nested DataDesc with its members Size, RefCount and Data and its Release, the heap
    // types, the data union, the default constructor, the destructor, GetData, the conversion to a C string): a counted
    // string whose data pointer carries the heap type in its low two bits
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

        String();
        ~String() { GetData()->Release(); }

        DataDesc* GetData() const
        {
            DataDescUnion word;

            word.pData = pData;
            word.HeapTypeBits = (word.HeapTypeBits & ~static_cast<unsigned __int64>(HT_Mask));
            return word.pData;
        }
        operator const char*() const { return GetData()->Data; }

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

        // src: PDB 1.10.155 (class, base)
        class ASConstString : protected ASStringNodeHolder
        {
        public:
            explicit ASConstString(ASStringNode* node) : ASStringNodeHolder(node) {}
        };

        // src: PDB 1.10.155 (class, base, the constructors from a node and from another string, the destructor)
        class ASString : public ASConstString
        {
        public:
            explicit ASString(ASStringNode* node) : ASConstString(node) { pNode->AddRef(); }
            ASString(const ASString& other) : ASConstString(other.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }
        };

        // src: PDB 1.10.155 (class, CreateString from a C string, CreateStringNode)
        class ASStringManager
        {
        public:
            // an interned string of a C string
            ASString CreateString(const char* text) { return ASString(CreateStringNode(text)); }

            ASStringNode* CreateStringNode(const char*);
        };

        // src: PDB 1.10.155 (class template, members Builtins, pStringManager and pStaticStrings, CreateString from a
        // C string)
        template <class Builtin, unsigned int Count>
        class ASStringBuiltinManagerT
        {
        public:
            ASString CreateString(const char* text) const { return pStringManager->CreateString(text); }

        private:
            ASStringNodeHolder Builtins[Count];
            ASStringManager* pStringManager;
            const char** pStaticStrings;
        };

        class Movie;
        class InteractiveObject;
        class Sprite;
        class AvmDisplayObjBase;

        // src: PDB 1.10.155 (class, the character-type enumeration and its first five enumerators)
        class CharacterDef
        {
        public:
            enum CharacterDefType
            {
                Unknown = 0,
                Shape = 1,
                MovieData = 2,
                Sprite = 3,
                TextField = 4
            };
        };

        // src: PDB 1.10.155 (class, members pParent, Flags and AvmObjOffset, the virtual slots up to GetType, GetParent,
        // IsSprite, CharToSprite, GetAvmObjImpl); the sprite flag is 0x400 (a literal, the PDB lacks the enumerator);
        // the members between are gaps
        class DisplayObjectBase
        {
        public:
            virtual ~DisplayObjectBase();
            virtual void unknownVirtual008();
            virtual void unknownVirtual010();
            virtual void unknownVirtual018();
            virtual void unknownVirtual020();
            virtual void unknownVirtual028();
            virtual void unknownVirtual030();
            virtual void unknownVirtual038();
            virtual void unknownVirtual040();
            virtual void unknownVirtual048();
            virtual void unknownVirtual050();
            virtual void unknownVirtual058();
            virtual void unknownVirtual060();
            virtual void unknownVirtual068();
            virtual void unknownVirtual070();
            virtual void unknownVirtual078();
            virtual void unknownVirtual080();
            virtual void unknownVirtual088();
            virtual void unknownVirtual090();
            virtual void unknownVirtual098();
            virtual void unknownVirtual0a0();
            virtual void unknownVirtual0a8();
            virtual void unknownVirtual0b0();
            virtual void unknownVirtual0b8();
            virtual void unknownVirtual0c0();
            virtual void unknownVirtual0c8();
            virtual void unknownVirtual0d0();
            virtual void unknownVirtual0d8();
            virtual void unknownVirtual0e0();
            virtual void unknownVirtual0e8();
            virtual void unknownVirtual0f0();
            virtual void unknownVirtual0f8();
            virtual void unknownVirtual100();
            virtual void unknownVirtual108();
            virtual void unknownVirtual110();
            virtual void unknownVirtual118();
            virtual void unknownVirtual120();
            virtual void unknownVirtual128();
            virtual void unknownVirtual130();
            virtual void unknownVirtual138();
            virtual void unknownVirtual140();
            virtual void unknownVirtual148();
            virtual void unknownVirtual150();
            virtual void unknownVirtual158();
            virtual void unknownVirtual160();
            virtual void unknownVirtual168();
            virtual void unknownVirtual170();
            virtual void unknownVirtual178();
            virtual void unknownVirtual180();
            virtual void unknownVirtual188();
            virtual void unknownVirtual190();
            virtual void unknownVirtual198();
            virtual void unknownVirtual1a0();
            virtual void unknownVirtual1a8();
            virtual void unknownVirtual1b0();
            virtual void unknownVirtual1b8();
            virtual void unknownVirtual1c0();
            virtual void unknownVirtual1c8();
            virtual void unknownVirtual1d0();
            virtual void unknownVirtual1d8();
            virtual void unknownVirtual1e0();
            virtual void unknownVirtual1e8();
            virtual void unknownVirtual1f0();
            virtual void unknownVirtual1f8();
            virtual void unknownVirtual200();
            virtual void unknownVirtual208();
            virtual void unknownVirtual210();
            virtual void unknownVirtual218();
            virtual void unknownVirtual220();
            virtual void unknownVirtual228();
            virtual void unknownVirtual230();
            virtual void unknownVirtual238();
            virtual void unknownVirtual240();
            virtual void unknownVirtual248();
            virtual void unknownVirtual250();
            virtual void unknownVirtual258();
            virtual void unknownVirtual260();
            virtual void unknownVirtual268();
            virtual void unknownVirtual270();
            virtual void unknownVirtual278();
            virtual void unknownVirtual280();
            virtual CharacterDef::CharacterDefType GetType() const;

            InteractiveObject* GetParent() const { return pParent; }

            bool IsSprite() const { return (Flags & 0x400) != 0; }

            Sprite* CharToSprite();

            AvmDisplayObjBase* GetAvmObjImpl();

        private:
            unsigned char unknown008[0x30];
            InteractiveObject* pParent;
            unsigned char unknown040[0x2a];
            unsigned short Flags;
            unsigned char BlendMode;
            unsigned char AvmObjOffset;
        };

        // the AS-side object sits AvmObjOffset four-byte words into the display object (the library's own
        // force-inline marker)
        __forceinline AvmDisplayObjBase* DisplayObjectBase::GetAvmObjImpl()
        {
            return reinterpret_cast<AvmDisplayObjBase*>(reinterpret_cast<unsigned int*>(this) + AvmObjOffset);
        }

        // src: PDB 1.10.155 (class, base, GetAbsolutePath)
        class DisplayObject : public DisplayObjectBase
        {
        public:
            const char* GetAbsolutePath(String*) const;
        };

        // src: PDB 1.10.155 (class, base)
        class InteractiveObject : public DisplayObject
        {
        };

        // src: PDB 1.10.155 (class, base)
        class DisplayObjContainer : public InteractiveObject
        {
        };

        // src: PDB 1.10.155 (class, base)
        class Sprite : public DisplayObjContainer
        {
        };

        // a sprite's own view of a display object, or none (the library's own force-inline marker)
        __forceinline Sprite* DisplayObjectBase::CharToSprite()
        {
            return IsSprite() ? static_cast<Sprite*>(this) : 0;
        }

        // src: PDB 1.10.155 (class, base, SetCandidateListFont, IsIMEEnabled)
        class TextField : public InteractiveObject
        {
        public:
            void SetCandidateListFont(Sprite*);
            bool IsIMEEnabled() const;
        };

        // src: PDB 1.10.155 (class, the virtual slots up to IsMovieActive, DoFinalize, EnableIME)
        class IMEManagerBase
        {
        public:
            virtual ~IMEManagerBase();
            virtual void unknownVirtual008();
            virtual void unknownVirtual010();
            virtual void unknownVirtual018();
            virtual void unknownVirtual020();
            virtual void unknownVirtual028();
            virtual void unknownVirtual030();
            virtual void unknownVirtual038();
            virtual void unknownVirtual040();
            virtual void unknownVirtual048();
            virtual void unknownVirtual050();
            virtual void unknownVirtual058();
            virtual void unknownVirtual060();
            virtual void unknownVirtual068();
            virtual void unknownVirtual070();
            virtual void unknownVirtual078();
            virtual void unknownVirtual080();
            virtual void unknownVirtual088();
            virtual void unknownVirtual090();
            virtual void unknownVirtual098();
            virtual void unknownVirtual0a0();
            virtual void unknownVirtual0a8();
            virtual void unknownVirtual0b0();
            virtual void unknownVirtual0b8();
            virtual void unknownVirtual0c0();
            virtual void unknownVirtual0c8();
            virtual void unknownVirtual0d0();
            virtual void unknownVirtual0d8();
            virtual void unknownVirtual0e0();
            virtual void unknownVirtual0e8();
            virtual bool IsMovieActive(Movie*) const;

            void DoFinalize();
            void EnableIME(bool);
        };

        // src: PDB 1.10.155 (class, member pimeManager, the virtual slots up to its last, among them HandleFocus,
        // GetIMEManager); the members before pimeManager are one gap
        class ASIMEManager
        {
        public:
            virtual ~ASIMEManager();
            virtual void unknownVirtual008();
            virtual void unknownVirtual010();
            virtual void unknownVirtual018();
            virtual void unknownVirtual020();
            virtual void unknownVirtual028();
            virtual void unknownVirtual030();
            virtual void unknownVirtual038();
            virtual void unknownVirtual040();
            virtual void unknownVirtual048();
            virtual void unknownVirtual050();
            virtual void unknownVirtual058();
            virtual void unknownVirtual060();
            virtual void unknownVirtual068();
            virtual void unknownVirtual070();
            virtual void unknownVirtual078();
            virtual InteractiveObject* HandleFocus(Movie*, InteractiveObject*, InteractiveObject*, InteractiveObject*);
            virtual void unknownVirtual088();
            virtual void unknownVirtual090();
            virtual void unknownVirtual098();
            virtual void unknownVirtual0a0();
            virtual void unknownVirtual0a8();
            virtual void unknownVirtual0b0();
            virtual void unknownVirtual0b8();

            IMEManagerBase* GetIMEManager() { return pimeManager; }

        private:
            unsigned char unknown008[0x90];

        public:
            IMEManagerBase* pimeManager;
        };

        // src: PDB 1.10.155 (class, first slot)
        class AvmDisplayObjBase
        {
        public:
            virtual ~AvmDisplayObjBase();
        };

        namespace AS3
        {
            template <int Id>
            class RefCountCollector;

            class ASRefCountCollector;
            class STPtr;

            // src: PDB 1.10.155 (class template, member RefCount, the state enumerators, the first three virtual slots,
            // Release, IsRefCntZero, Decrement, ReleaseInternal); the reference count is the low 22 bits (a literal, the
            // PDB lacks the enumerator); the collector links before it are one gap; the strong pointer is a friend, as in
            // the library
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
                bool IsRefCntZero() const { return (RefCount & 0x3fffffu) == 0; }
                unsigned Decrement() const { return (--RefCount) & 0x3fffffu; }
                void ReleaseInternal() const;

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

            // src: PDB 1.10.155 (class template, member pObject, the destructor, GetPtr, operator*, Release); a pointer
            // with its low bit set holds no reference
            template <class Pointee>
            class SPtr
            {
            public:
                ~SPtr() { Release(); }

                Pointee* GetPtr() const { return pObject; }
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

            // src: PDB 1.10.155 (class, member Result, the constructor, the copy constructor, the destructor, the
            // conversion to bool)
            class CheckResult
            {
            public:
                CheckResult(bool outcome) : Result(outcome) {}
                CheckResult(const CheckResult& source) : Result(source.Result) {}
                ~CheckResult() {}

                operator bool() const { return Result; }

            private:
                bool Result;
            };

            class Traits;
            class WeakProxy;
            class Multiname;
            class Value;

            // src: PDB 1.10.155 (class, base, the virtual slots SetProperty and GetProperty); its members are one gap
            class Object : public GASRefCountBase
            {
            public:
                virtual CheckResult SetProperty(const Multiname&, const Value&);
                virtual CheckResult GetProperty(const Multiname&, Value&);

            private:
                unsigned char unknown028[0x18];
            };

            namespace Instances
            {
                namespace fl
                {
                    class Namespace;
                }
            }

            // src: PDB 1.10.155 (class, members Flags, Bonus and value, the kind enumerators, the union Extra with its
            // constructor, the unions V1U, V2U and VU, the struct VStruct, the default constructor, the constructor from a
            // string, the destructor, GetKind, IsWeakRef, IsRefCounted, ReleaseInternal, ReleaseWeakRef, Release)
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
                    kString = 10
                };

                // the library's own force-inline marker
                __forceinline Value() : Flags(kUndefined) {}

                Value(const ASString&);

                ~Value()
                {
                    Release();
                }

                // the kind lives in the low five flag bits (a literal, the PDB lacks the mask enumerator)
                // the library declares GetKind force-inlined
                __forceinline KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }

                // the weak-reference bit is 0x200 (a literal, the PDB lacks the enumerator)
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }

                static bool IsRefCounted(const KindType kind) { return kind > kClassTraits; }
                bool IsRefCounted() const { return IsRefCounted(GetKind()); }

            private:
                void ReleaseInternal();
                void ReleaseWeakRef();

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

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (class, base)
                    class Object : public AS3::Object
                    {
                    };
                }

                namespace fl_events
                {
                    // src: PDB 1.10.155 (class, base); its members are left out
                    class EventDispatcher : public fl::Object
                    {
                    };
                }

                namespace fl_display
                {
                    // src: PDB 1.10.155 (class, base); its members are left out
                    class DisplayObject : public fl_events::EventDispatcher
                    {
                    };
                }
            }

            // src: PDB 1.10.155 (enumeration, enumerator AS3Builtin_empty_; 65 entries in all)
            enum BuiltinType
            {
                AS3Builtin_empty_ = 0
            };

            // src: PDB 1.10.155 (class, base)
            class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65>
            {
            };

            // src: PDB 1.10.155 (class, member PublicNamespace, GetPublicNamespace); the members around it are gaps
            class VM
            {
            public:
                Instances::fl::Namespace& GetPublicNamespace() const { return *PublicNamespace; }

            private:
                unsigned char unknown000[0x1a8];
                SPtr<Instances::fl::Namespace> PublicNamespace;
                unsigned char unknown1b0[0x120];
            };

            // src: PDB 1.10.155 (class, base)
            class ASVM : public VM
            {
            };

            // src: PDB 1.10.155 (class, member BuiltinsMgr, GetStringManager); the members before it are one gap
            class MovieRoot
            {
            public:
                // the library's own force-inline marker
                __forceinline StringManager* GetStringManager() { return &BuiltinsMgr; }

            private:
                unsigned char unknown000[0x160];
                StringManager BuiltinsMgr;
            };

            // src: PDB 1.10.155 (class, base, members pAS3CollectiblePtr and pAS3RawPtr, GetAS3Root, GetAS3Obj, GetAVM)
            class AvmDisplayObj : public AvmDisplayObjBase
            {
            public:
                MovieRoot* GetAS3Root() const;
                inline Instances::fl_display::DisplayObject* GetAS3Obj() const;
                ASVM* GetAVM();

            private:
                SPtr<Instances::fl_display::DisplayObject> pAS3CollectiblePtr;
                Instances::fl_display::DisplayObject* pAS3RawPtr;
            };

            // the script object: the raw pointer, else the collectible one, without the low marker bit (the library's
            // own force-inline marker)
            __forceinline Instances::fl_display::DisplayObject* AvmDisplayObj::GetAS3Obj() const
            {
                union
                {
                    unsigned __int64 bits;
                    Instances::fl_display::DisplayObject* object;
                } held;
                held.object = (pAS3RawPtr) ? pAS3RawPtr : pAS3CollectiblePtr.GetPtr();
                if (held.bits & 1)
                    held.bits -= 1;
                return held.object;
            }

            // src: PDB 1.10.155 (class, base)
            class AvmInteractiveObj : public AvmDisplayObj
            {
            };

            // src: PDB 1.10.155 (class, base)
            class AvmDisplayObjContainer : public AvmInteractiveObj
            {
            };

            // src: PDB 1.10.155 (class, base)
            class AvmSprite : public AvmDisplayObjContainer
            {
            };

            // the AS-side sprite of a display object (the library's own force-inline marker)
            __forceinline AvmSprite* ToAvmSprite(InteractiveObject* display)
            {
                return static_cast<AvmSprite*>(static_cast<AvmDisplayObj*>(display->GetAvmObjImpl()));
            }

            // src: PDB 1.10.155 (class, base, the virtual slots HandleFocus and IsCandidateList, GetCandidateListSprite)
            class IMEManager : public ASIMEManager
            {
            public:
                virtual InteractiveObject* HandleFocus(Movie* pmovie, InteractiveObject* poldFocusedItem, InteractiveObject* pnewFocusingItem, InteractiveObject* ptopMostItem);
                virtual bool IsCandidateList(const char*);

                Sprite* GetCandidateListSprite();
            };

            // written after the Scaleform GFx 4.3 source: the focus moving between display objects while the IME is in
            // use; a click on the candidate list, the status window or the language bar keeps the old focus, a text
            // field gets the candidate list font, and the IME is finalized and switched to the new focus
            InteractiveObject* IMEManager::HandleFocus(Movie* pmovie, InteractiveObject* poldFocusedItem, InteractiveObject* pnewFocusingItem, InteractiveObject* ptopMostItem)
            {
                IMEManagerBase* imeBase = GetIMEManager();

                if (!imeBase)
                    return pnewFocusingItem;

                if (imeBase->IsMovieActive(pmovie))
                {
                    // the item under the mouse: a part of the IME's own movie keeps the focus where it was
                    if (ptopMostItem)
                    {
                        String path;
                        ptopMostItem->GetAbsolutePath(&path);
                        if (IsCandidateList(path))
                        {
                            return poldFocusedItem;
                        }

                        InteractiveObject* item = ptopMostItem;
                        Value val;
                        while (item != 0)
                        {
                            Sprite* asSprite = item->CharToSprite();
                            if (asSprite)
                            {
                                AvmSprite* avm = ToAvmSprite(asSprite);
                                Instances::fl_display::DisplayObject* scriptObj = avm->GetAS3Obj();
                                Value result;

                                if (scriptObj)
                                {
                                    if (scriptObj->GetProperty(Multiname(avm->GetAVM()->GetPublicNamespace(),
                                            avm->GetAS3Root()->GetStringManager()->CreateString("IsCandidateList")), result)
                                        || scriptObj->GetProperty(Multiname(avm->GetAVM()->GetPublicNamespace(),
                                            avm->GetAS3Root()->GetStringManager()->CreateString("IsStatusWindow")), result)
                                        || scriptObj->GetProperty(Multiname(avm->GetAVM()->GetPublicNamespace(),
                                            avm->GetAS3Root()->GetStringManager()->CreateString("isLanguageBar")), result))
                                    {
                                        return poldFocusedItem;
                                    }
                                }
                            }

                            item = item->GetParent();
                        }
                    }
                    if (pnewFocusingItem && pnewFocusingItem->GetType() == CharacterDef::TextField)
                    {
                        Sprite* listSprite = GetCandidateListSprite();
                        if (listSprite)
                            ((TextField*)pnewFocusingItem)->SetCandidateListFont(listSprite);
                    }

                    if (poldFocusedItem && poldFocusedItem->GetType() == CharacterDef::TextField)
                    {
                        if (!pnewFocusingItem)
                        {
                            // something else was clicked
                            imeBase->DoFinalize();
                        }
                        else
                        {
                            if (pnewFocusingItem->GetType() == CharacterDef::TextField)
                            {
                                // another text field was clicked
                            }
                            imeBase->DoFinalize();
                        }
                    }

                    bool imeOn = false;
                    bool toText = false;

                    if (pnewFocusingItem)
                    {
                        toText = pnewFocusingItem->GetType() == CharacterDef::TextField;
                        imeOn = toText ? static_cast<TextField*>(pnewFocusingItem)->IsIMEEnabled() : false;
                    }
                    imeBase->EnableIME(pnewFocusingItem && imeOn && toText);
                }
                return pnewFocusingItem;
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_IMEManager_HandleFocus

// @f4 0x14241b370  Scaleform/gfx/as3/ime/AS3_IMEManager.cpp:224
namespace ns_Scaleform_GFx_AS3_NotifyLoadInitCandidateList_InitEventCallback {
namespace Scaleform {
template <class T> struct Ptr {
    T *pObject;
    T *operator->() const { return pObject; }
};
template <class T> struct AutoPtr {
    T *pObject;
    bool Owner;
    T *operator->() const { return pObject; }
};
namespace GFx {
class ASStringManager;
struct ASStringNode {
    const char *pData;
    ASStringManager *pManager;
    union {
        ASStringNode *pLower;
        ASStringNode *pNextAlloc;
    };
    unsigned long RefCount;
    unsigned long HashFlags;
    unsigned int Size;
    void ReleaseNode();
};
class ASString {
  public:
    ASStringNode *pNode;
    ASString(const ASString &other) : pNode(other.pNode) { ++pNode->RefCount; }
    explicit ASString(ASStringNode *node) : pNode(node) { ++pNode->RefCount; }
    ~ASString() {
        ASStringNode *node = pNode;
        if (--node->RefCount == 0)
            node->ReleaseNode();
    }
};
class ASStringManager {
  public:
    ASStringNode *CreateStringNode(const char *text);
    ASString CreateString(const char *text) { return ASString(CreateStringNode(text)); }
};
class FunctionHandler;
class Value {
  public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Null = 1,
        VT_DisplayObject = 10,
        VT_ManagedBit = 64,
        VT_TypeMask = 0x8f
    };
    class ObjectInterface {
      public:
        void ObjectRelease(Value *value, void *object);
        bool SetMember(void *object, const char *name, const Value &value, bool isDisplayObject);
        bool Invoke(void *object, Value *result, const char *name, const Value *args,
                    unsigned __int64 count, bool isDisplayObject);
    };
    ObjectInterface *pObjectInterface;
    ValueType Type;
    union ValueUnion {
        long IValue;
        unsigned long UIValue;
        double NValue;
        bool BValue;
        const char *pString;
        const char **pStringManaged;
        const wchar_t *pStringW;
        void *pData;
    } mValue;
    unsigned __int64 DataAux;
    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    ValueType GetType() const { return static_cast<ValueType>(Type & VT_TypeMask); }
    bool IsManagedValue() const { return ((static_cast<unsigned int>(Type) >> 6) & 1) != 0; }
    bool IsNull() const { return GetType() == VT_Null; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    void ReleaseManagedValue() {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }
    ~Value() {
        if (IsManagedValue())
            ReleaseManagedValue();
        Type = VT_Undefined;
    }
    bool SetMember(const char *name, const Value &value) {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool Invoke(const char *name, Value *result, const Value *args, unsigned __int64 count) {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, count, IsDisplayObject());
    }
};
class Movie {
  public:
    void CreateFunction(Value *result, FunctionHandler *handler, void *userData);
};
class DisplayObjectBase {
  public:
    unsigned char m_unmodeledDisplayState[104];
    unsigned short ClipDepth;
    unsigned short Flags;
    unsigned char BlendMode;
    unsigned char AvmObjOffset;
};
class DisplayObject : public DisplayObjectBase {};
class AvmDisplayObjContainerBase {
  public:
    void **VirtualMethods;
};
class AvmSpriteBase;
class AvmButtonBase;
class AvmTextFieldBase;
class AvmInteractiveObjBase;
class AvmDisplayObjBase {
  public:
    virtual ~AvmDisplayObjBase();
    virtual AvmInteractiveObjBase *ToAvmInteractiveObjBase();
    virtual AvmSpriteBase *ToAvmSpriteBase();
    virtual AvmButtonBase *ToAvmButttonBase();
    virtual AvmTextFieldBase *ToAvmTextFieldBase();
    virtual AvmDisplayObjContainerBase *ToAvmDispContainerBase();
};
class AvmInteractiveObjBase {
  public:
    void **VirtualMethods;
};
class ASIMEManager {
  public:
    class IMEFuncHandler;
    void **VirtualMethods;
    unsigned char m_unmodeledReferenceAndStrings[24];
    Movie *pMovie;
    Value pLangContext;
    DisplayObject *pLangContext2;
    DisplayObject *pStatusContext2;
    Value pStatusContext;
    Movie *pMovieContext;
    void *pTextField;
    Ptr<IMEFuncHandler> CustomFuncCandList;
    Ptr<IMEFuncHandler> CustomFuncLanguageBar;
    void *pimeManager;
};
namespace AS3 {
class Value;
class Multiname;
class Object;
class ASVM;
class MovieRoot;
namespace Instances {
namespace fl {
class Namespace;
}
} // namespace Instances
class CheckResult {
  public:
    bool Result;
    CheckResult() : Result(false) {}
    ~CheckResult() {}
    operator bool() const { return Result; }
};
template <int Stat> class RefCountCollector;
template <int Stat> class RefCountBaseGC {
  public:
    virtual void ForEachChild_GC(RefCountCollector<Stat> *,
                                 void (*)(RefCountCollector<Stat> *,
                                          const RefCountBaseGC<Stat> **)) const;
    virtual ~RefCountBaseGC();
    virtual void Finalize_GC();
    void *pRCC;
    const RefCountBaseGC *pNext;
    const RefCountBaseGC *pPrev;
    unsigned long RefCount;

  private:
    void ReleaseInternal() const;

  public:
    void Release() const {
        if (RefCount & 0x3fffff) {
            --const_cast<RefCountBaseGC *>(this)->RefCount;
            ReleaseInternal();
        }
    }
};
class GASRefCountBase : public RefCountBaseGC<328> {};
template <class T> class SPtr {
  public:
    T *pObject;
    SPtr(const SPtr &other);
    T *operator->() const { return pObject; }
    ~SPtr() {
        if (pObject) {
            if (reinterpret_cast<unsigned __int64>(pObject) & 1)
                pObject = reinterpret_cast<T *>(reinterpret_cast<unsigned __int64>(pObject) - 1);
            else
                pObject->Release();
        }
    }
};
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(Value *);
class Value {
  public:
    unsigned long Flags;
    union Extra {
        void *pWeakProxy;
    } Bonus;
    union VU {
        double VNumber;
        struct VStruct {
            Object *VObj;
            const void *pTraits;
        } VS;
    } value;
    enum Kind { kLastValueWithoutRefCount = 9, kKindMask = 31 };
    Kind GetKind() const { return static_cast<Kind>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kLastValueWithoutRefCount; }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    Value() : Flags(0) { Bonus.pWeakProxy = 0; }
    Value(const ASString &string);
    Value(const Value &other);

  private:
    void ReleaseWeakRef();

  public:
    ~Value() {
        if (IsRefCounted()) {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
        }
    }
    Object *GetObject() const { return value.VS.VObj; }
};
namespace Abc {
enum MultinameKind { Multiname_Unknown = 0 };
}
class Multiname {
  public:
    Abc::MultinameKind Kind;
    SPtr<GASRefCountBase> Obj;
    Value Name;
    Multiname(Instances::fl::Namespace &ns, const Value &name);
};
class Object : public GASRefCountBase {
  public:
    virtual CheckResult SetProperty(const Multiname &name, const Value &value);
    virtual CheckResult GetProperty(const Multiname &name, Value &value);
    unsigned char m_unmodeledObjectState[24];
};
namespace Instances {
namespace fl_display {
class LoaderInfo;
class Loader : public Object {
  public:
    unsigned char m_unmodeledEventState[24];
    SPtr<LoaderInfo> pLoaderInfo;
    Ptr<GFx::DisplayObject> pDispObj;
    void *pReleaseProxy;
    void *m_unmodeledContainerState;
    void *pContentLoaderInfo;
};
} // namespace fl_display
} // namespace Instances
class VM {
  public:
    unsigned char m_unmodeledVMState[424];
    SPtr<Instances::fl::Namespace> PublicNamespace;
};
class ASVM : public VM {};
class StringManager {
  public:
    ASStringNode *Builtins[65];
    ASStringManager *pStringManager;
    const char **pStaticStrings;
    ASString CreateString(const char *text) const { return pStringManager->CreateString(text); }
};
class AvmDisplayObj : public AvmDisplayObjBase {
  public:
    unsigned char m_unmodeledAvmDisplayState[48];
};
class AvmInteractiveObj : public AvmDisplayObj, public AvmInteractiveObjBase {
  public:
    unsigned char MouseOverCnt;
    unsigned char Flags;
};
class AvmDisplayObjContainer : public AvmInteractiveObj, public AvmDisplayObjContainerBase {
  public:
    void AddChild(DisplayObjectBase *child);
};
class MovieRoot {
  public:
    unsigned char m_unmodeledRootBases[72];
    AutoPtr<ASVM> pAVM;
    unsigned char m_unmodeledRootState[256];
    Ptr<GFx::DisplayObject> pStage;
    StringManager BuiltinsMgr;
    void ASValue2GFxValue(const Value &value, GFx::Value *result) const;
};
class IMEManager : public ASIMEManager {
  public:
    unsigned int UnsupportedIMEWindowsFlag;
    void *pLog;
    long CandidateListState;
    GFx::Value CandListVal;
    Ptr<ASIMEManager::IMEFuncHandler> pCustomFunc;
};
class NotifyLoadInitC {
  public:
    virtual ~NotifyLoadInitC();
    unsigned long RefCount;
    virtual void InitEventCallback();
};
class NotifyLoadInitCandidateList : public NotifyLoadInitC {
  public:
    MovieRoot *pMovieRoot;
    SPtr<Instances::fl_display::Loader> pLoader;
    Ptr<IMEManager> pASIMEManager;
    virtual void InitEventCallback();
};

inline Multiname MakePublicMultiname(MovieRoot *const &root, const char *text) {
    ASString string = root->BuiltinsMgr.CreateString(text);
    Value name(string);
    Multiname result(*root->pAVM->PublicNamespace.pObject, name);
    return result;
}

// src: PC_PDB_2019 0x14241b370
void NotifyLoadInitCandidateList::InitEventCallback() {
    GFx::Value result;
    GFx::Value args;
    Value val;
    Value val2;
    Multiname mn = MakePublicMultiname(pMovieRoot, "contentLoaderInfo");
    if (pLoader->GetProperty(mn, val) && pASIMEManager->CandListVal.IsNull()) {
        Multiname mn2 = MakePublicMultiname(pMovieRoot, "content");
        if (val.GetObject()->GetProperty(mn2, val2)) {
            pMovieRoot->ASValue2GFxValue(val2, &pASIMEManager->CandListVal);
            if (!pASIMEManager->CandListVal.IsNull()) {
                GFx::Value func;
                pASIMEManager->pMovie->CreateFunction(
                    &func,
                    reinterpret_cast<FunctionHandler *>(pASIMEManager->CustomFuncCandList.pObject),
                    0);
                pASIMEManager->CandListVal.SetMember("SendIMEMessage", func);
                pASIMEManager->CandidateListState = 2;
                GFx::DisplayObject *stage = pMovieRoot->pStage.pObject;
                GFx::DisplayObject *child = pLoader->pDispObj.pObject;
                AvmDisplayObjContainer *container;
                if (stage) {
                    AvmDisplayObj *avm = reinterpret_cast<AvmDisplayObj *>(
                        reinterpret_cast<unsigned char *>(stage) +
                        static_cast<unsigned __int64>(stage->AvmObjOffset) * 4);
                    container =
                        static_cast<AvmDisplayObjContainer *>(avm->ToAvmDispContainerBase());
                } else {
                    container = 0;
                }
                container->AddChild(child);
                typedef void (*OnOpenCallback)(IMEManager *);
                reinterpret_cast<OnOpenCallback *>(pASIMEManager->VirtualMethods)[17](
                    pASIMEManager.pObject);
                pASIMEManager->CandListVal.Invoke("Init", 0, 0, 0);
            }
        }
    }
}
static_assert(sizeof(AvmDisplayObjContainer) == 80, "AVM container layout");
static_assert(sizeof(NotifyLoadInitCandidateList) == 40, "callback layout");
static_assert(sizeof(Value) == 32, "runtime value layout");
static_assert(sizeof(GFx::Value) == 32, "player value layout");
static_assert(sizeof(Multiname) == 48, "multiname layout");
static_assert(sizeof(IMEManager) == 224, "IME layout");
static_assert(offsetof(MovieRoot, pStage) == 344, "stage layout");
static_assert(offsetof(Instances::fl_display::Loader, pDispObj) == 96, "display layout");
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_NotifyLoadInitCandidateList_InitEventCallback

// @f4 0x14241ba60  Scaleform/gfx/as3/ime/AS3_IMEManager.cpp:48
namespace ns_Scaleform_GFx_AS3_IMEManager_IsCandidateListLoaded {
namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies.  src: modding community (Buffout 4 PDB)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Null = 1,
        VT_Boolean = 2,
        VT_Int = 3,
        VT_UInt = 4,
        VT_Number = 5,
        VT_String = 6,
        VT_StringW = 7,
        VT_Object = 8,
        VT_Array = 9,
        VT_DisplayObject = 10,
        VT_Closure = 11,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F
    };

    // The movie side of a managed value.  src: modding community (Buffout 4 PDB)
    class ObjectInterface {
    public:
        // Scaleform::GFx::Value::ObjectInterface::SetMember  // src: modding community (Buffout 4 PDB)
        bool Scaleform_GFx_Value_ObjectInterface_SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::GetMember  // src: modding community (Buffout 4 PDB)
        bool Scaleform_GFx_Value_ObjectInterface_GetMember(void* data, const char* name, Value* value, bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::Invoke  // src: modding community (Buffout 4 PDB)
        bool Scaleform_GFx_Value_ObjectInterface_Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t count,
                           bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::GetElement  // src: modding community (Buffout 4 PDB)
        bool Scaleform_GFx_Value_ObjectInterface_GetElement(void* data, uint32_t index, Value* value);
        // Scaleform::GFx::Value::ObjectInterface::ObjectAddRef  // src: modding community (Buffout 4 PDB)
        void Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: modding community (Buffout 4 PDB)
        void ObjectRelease(Value* value, void* data);
    };

    union ValueUnion {
        int32_t IValue;
        uint32_t UIValue;
        double NValue;
        bool BValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(int32_t v) : pObjectInterface(0), Type(VT_Int) { mValue.IValue = v; }
    Value(uint32_t v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(double v) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }

    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool IsArray() const { return (Type & VTC_TypeMask) == VT_Array; }
    bool IsNull() const { return (Type & VTC_TypeMask) == VT_Null; }
    bool IsObject() const
    {
        uint32_t type = Type & VTC_TypeMask;
        return type == VT_Object || type == VT_Array || type == VT_DisplayObject || type == VT_Closure;
    }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    bool GetBool() const { return mValue.BValue; }
    const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    void SetNumber(double v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Number;
        mValue.NValue = v;
    }

    void SetBoolean(bool v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Boolean;
        mValue.BValue = v;
    }

    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(this, mValue.pData);
    }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->Scaleform_GFx_Value_ObjectInterface_SetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t count)
    {
        return pObjectInterface->Scaleform_GFx_Value_ObjectInterface_Invoke(mValue.pData, result, name, args, count, IsDisplayObject());
    }
    bool GetElement(uint32_t index, Value* value) const { return pObjectInterface->Scaleform_GFx_Value_ObjectInterface_GetElement(mValue.pData, index, value); }
    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->Scaleform_GFx_Value_ObjectInterface_GetMember(mValue.pData, name, value, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;  // src: reasoned (copied at +0x18)
};

}  // namespace GFx
}  // namespace Scaleform

namespace Scaleform {
namespace GFx {
// A loaded Flash movie.  src: modding community (Buffout 4 PDB)
class Movie {
public:
    // Scaleform::GFx::Movie::GetVariable  // src: modding community (Buffout 4 PDB)
    bool GetVariable(Value* value, const char* path);
};

namespace AS3 {
// The path of the movie variable ("_global.gfx_ime_candidate_list_state").  src: reasoned
extern const char str_global_gfx_ime_candidate_list_state[];

// The text input method support of the movies.  src: modding community (Buffout 4 PDB)
class IMEManager {
public:
    // Scaleform::GFx::AS3::IMEManager::IsCandidateListLoaded  // src: modding community (Buffout 4 PDB)
    bool IsCandidateListLoaded();

    uint8_t pad000[0x20];  // src: reasoned (the movie is at +0x20)
    Movie* movie;
};

// Reads the movie's candidate list state (0 when the movie has none); false without a movie.
bool IMEManager::IsCandidateListLoaded()
{
    if (movie) {
        Value v;
        if (!movie->GetVariable(&v, str_global_gfx_ime_candidate_list_state)) {
            v.SetNumber(0.0);
        }
        return true;
    }
    return false;
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_IMEManager_IsCandidateListLoaded

// @f4 0x14241bb30  Scaleform/gfx/as3/ime/AS3_IMEManager.cpp:101
namespace ns_Scaleform_GFx_AS3_IMEManager_IsTextFieldFocused_InteractiveObject {
namespace Scaleform {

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
    virtual void v11();
    virtual void Free(void* ptr); // +0x60
};

class RefCountNTSImpl {
public:
    virtual ~RefCountNTSImpl();
    mutable int RefCount; // +0x08

    void AddRef() const { ++RefCount; }
    bool AddRef_NotZero() const {
        if (RefCount != 0) {
            ++RefCount;
            return true;
        }
        return false;
    }
    void Release() const;
};

} // namespace Scaleform

extern "C" Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {
namespace GFx {

class InteractiveObject : public RefCountNTSImpl {
public:
    virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8();
    virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12();
    virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16();
    virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20();
    virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28();
    virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32();
    virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36();
    virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40();
    virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44();
    virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48();
    virtual void v49(); virtual void v50(); virtual void v51(); virtual void v52();
    virtual void v53(); virtual void v54(); virtual void v55(); virtual void v56();
    virtual void v57(); virtual void v58(); virtual void v59(); virtual void v60();
    virtual void v61(); virtual void v62(); virtual void v63(); virtual void v64();
    virtual void v65(); virtual void v66(); virtual void v67(); virtual void v68();
    virtual void v69(); virtual void v70(); virtual void v71(); virtual void v72();
    virtual void v73(); virtual void v74(); virtual void v75(); virtual void v76();
    virtual void v77(); virtual void v78(); virtual void v79(); virtual void v80();
    virtual int GetType() const; // +0x288 (index 81)
};

class TextField : public InteractiveObject {
public:
    bool IsIMEEnabled() const;
};

struct WeakPtrProxy {
    int RefCount;
    InteractiveObject* pObject;

    void Release() {
        if (--RefCount == 0)
            Scaleform_Memory_pGlobalHeap->Free(this);
    }
};

template <typename T>
class Ptr {
public:
    T* pObject;
    Ptr(T* p) : pObject(p) {
        if (pObject)
            pObject->AddRef();
    }
    ~Ptr() {
        if (pObject)
            pObject->Release();
    }
    T* GetPtr() const { return pObject; }
    operator bool() const { return pObject != 0; }
};

struct WeakPtr {
    WeakPtrProxy* pProxy;

    Ptr<InteractiveObject> GetPtr() {
        InteractiveObject* p = 0;
        if (pProxy) {
            if (pProxy->pObject) {
                p = pProxy->pObject;
                if (p->RefCount == 0)
                    p = 0;
                else
                    ++p->RefCount;
            } else {
                pProxy->Release();
                pProxy = 0;
            }
        }
        Ptr<InteractiveObject> res(p);
        if (p)
            p->Release();
        return res;
    }
};

struct FocusGroup {
    WeakPtr FocusedElem; // +0x00
    unsigned char pad8[0x58]; // total 0x60
};

struct MovieImpl2 {
    unsigned char pad0[0x2978];
    FocusGroup FocusGroups[1]; // +0x2978
    unsigned char pad29D8[0x2f54 - 0x2978 - 0x60];
    unsigned char ActiveFocusGroup; // +0x2f54
};

class IMEManager {
public:
    unsigned char pad0[0x20];
    MovieImpl2* pMovie; // +0x20

    bool IsTextFieldFocused(InteractiveObject* ptf) const;
};

bool IMEManager::IsTextFieldFocused(InteractiveObject* ptextfield) const {
    if (pMovie) {
        Ptr<InteractiveObject> pfocused = pMovie->FocusGroups[pMovie->ActiveFocusGroup].FocusedElem.GetPtr();
        if (pfocused && pfocused.GetPtr()->GetType() == 4 && static_cast<TextField*>(pfocused.GetPtr())->IsIMEEnabled() && pfocused.GetPtr() == ptextfield)
            return true;
        return false;
    }
    return false;
}

} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_IMEManager_IsTextFieldFocused_InteractiveObject

// @f4 0x14241bc10  Scaleform/gfx/as3/ime/AS3_IMEManager.cpp:91
namespace ns_Scaleform_GFx_AS3_IMEManager_IsTextFieldFocused {
namespace Scaleform {

typedef size_t UPInt;

// src: Scaleform (MemoryHeap, reduced to Free: vtable slot 12)
class MemoryHeap
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Free(void* ptr);
};

} // namespace Scaleform

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

// src: Scaleform (RefCountNTSImpl: non-thread-safe reference count)
class RefCountNTSImpl
{
public:
    virtual ~RefCountNTSImpl();

    void AddRef() const { RefCount++; }
    void Release() const;

    mutable int RefCount;  // 08
};

// src: Scaleform (WeakPtrProxy)
class WeakPtrProxy
{
public:
    void operator delete(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }

    RefCountNTSImpl* GetObject() const { return pObject; }
    void Release()
    {
        if (--RefCount == 0)
            delete this;
    }

    int              RefCount;  // 00
    RefCountNTSImpl* pObject;   // 08
};

// src: Scaleform (Ptr<C>)
template <class C>
class Ptr
{
public:
    Ptr(C* pobj)
    {
        if (pobj)
            pobj->AddRef();
        pObject = pobj;
    }
    Ptr(C& robj) { pObject = &robj; }
    Ptr(const Ptr<C>& src)
    {
        if (src.pObject)
            src.pObject->AddRef();
        pObject = src.pObject;
    }
    ~Ptr() { if (pObject) pObject->Release(); }

    operator C*() const { return pObject; }

    C* pObject;
};

// src: Scaleform (WeakPtr<C>)
template <class C>
class WeakPtr
{
public:
    operator Ptr<C>() const
    {
        C* p = 0;
        if (pProxy)
        {
            if (pProxy->GetObject())
            {
                p = static_cast<C*>(pProxy->GetObject());
                if (p->RefCount == 0)
                    p = 0;
                else
                    p->AddRef();
            }
            else
            {
                pProxy->Release();
                pProxy = 0;
            }
        }
        return Ptr<C>(*p);
    }

    mutable WeakPtrProxy* pProxy;
};

namespace GFx {

class InteractiveObject : public RefCountNTSImpl
{
};

// src: PC_PDB_2019 (Scaleform::GFx::MovieImpl::FocusGroupDescr, the field used here)
struct FocusGroupDescr
{
    WeakPtr<InteractiveObject> LastFocused;    // 00
    char                       Rest[0x58];
};

// src: PC_PDB_2019 (Scaleform::GFx::MovieImpl, the fields used here)
class MovieImpl
{
public:
    __forceinline Ptr<InteractiveObject> GetFocusedCharacter(unsigned controllerIdx) const
    {
        return FocusGroups[FocusGroupIndexes[controllerIdx]].LastFocused;
    }

    char            Header[0x2978];
    FocusGroupDescr FocusGroups[15];          // 2978
    char            Gap[0x3c];
    unsigned char   FocusGroupIndexes[16];    // 2f54
};

// src: PC_PDB_2019 (Scaleform::GFx::ASIMEManager, the field used here)
class ASIMEManager
{
public:
    virtual ~ASIMEManager();

    char       Base[0x18];
    MovieImpl* pMovie;      // 20
};

namespace AS3 {

// src: PC_PDB_2019 (Scaleform::GFx::AS3::IMEManager)
class IMEManager : public ASIMEManager
{
public:
    bool IsTextFieldFocused(InteractiveObject* ptextfield) const;
    virtual bool IsTextFieldFocused() const;
};

// src: PC_PDB_2019 0x14241bc10
bool IMEManager::IsTextFieldFocused() const
{
    if (pMovie)
    {
        Ptr<InteractiveObject> pfocusedCh = pMovie->GetFocusedCharacter(0);
        return IsTextFieldFocused(pfocusedCh);
    }
    return false;
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_IMEManager_IsTextFieldFocused
