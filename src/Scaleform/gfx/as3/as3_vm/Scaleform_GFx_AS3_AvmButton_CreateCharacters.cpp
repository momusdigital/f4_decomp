#include "f4_common.h"

// src: PC_PDB_2019 0x1420899b0 (function name, the locals ccinfo and pos)
// src: PDB 1.10.155 (class, struct, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)

// the library's placement form of new and its matching delete
__forceinline void* operator new(size_t, void* place) { return place; }
__forceinline void operator delete(void*, void*) {}

namespace Scaleform
{
    class String;

    // src: PDB 1.10.155 (class, the count of the objects that are not shared between threads)
    class RefCountNTSImplCore
    {
    protected:
        mutable int RefCount;

    public:
        virtual ~RefCountNTSImplCore();
    };

    // src: PDB 1.10.155 (class, base, AddRef, Release)
    class RefCountNTSImpl : public RefCountNTSImplCore
    {
    public:
        __forceinline void AddRef() const { RefCount++; }
        void Release() const;
    };

    class WeakPtrProxy;

    // src: PDB 1.10.155 (class, base, member pWeakProxy)
    class RefCountWeakSupportImpl : public RefCountNTSImpl
    {
    protected:
        mutable WeakPtrProxy* pWeakProxy;

    public:
        virtual ~RefCountWeakSupportImpl();
    };

    // src: PDB 1.10.155 (class, the reference count with its virtual destructor)
    class RefCountImplCore
    {
    public:
        virtual ~RefCountImplCore();

    protected:
        volatile int RefCount;
    };

    // src: PDB 1.10.155 (class, base, AddRef, Release)
    class RefCountImpl : public RefCountImplCore
    {
    public:
        void AddRef();
        void Release();
    };

    // src: PDB 1.10.155 (class template, base)
    template <class ParentT, int StatTag>
    class RefCountBaseStatImpl : public ParentT
    {
    };

    // src: PDB 1.10.155 (class template, base)
    template <class Subject, int StatTag>
    class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, StatTag>
    {
    };

    // src: PDB 1.10.155 (class template, base)
    template <class Subject, int StatTag>
    class RefCountBaseWeakSupport : public RefCountBaseStatImpl<RefCountWeakSupportImpl, StatTag>
    {
    };

    // src: PDB 1.10.155 (class template)
    template <int Tag>
    class NewOverrideBase
    {
    };

    // src: PDB 1.10.155 (class template, member pObject, the constructors, the destructor, the assignments, the member
    // access and the conversion to a pointer)
    template <class Held>
    class Ptr
    {
    protected:
        Held* pObject;

    public:
        __forceinline Ptr() : pObject(0) {}
        __forceinline Ptr(Held& object) : pObject(&object) {}
        __forceinline Ptr(Held* object)
        {
            if (object)
                object->AddRef();
            pObject = object;
        }
        __forceinline Ptr(const Ptr<Held>& source)
        {
            if (source.pObject)
                source.pObject->AddRef();
            pObject = source.pObject;
        }
        __forceinline ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }

        __forceinline const Ptr<Held>& operator=(const Ptr<Held>& source)
        {
            if (source)
                source->AddRef();
            if (pObject)
                pObject->Release();
            pObject = source;
            return *this;
        }
        __forceinline const Ptr<Held>& operator=(Held* source)
        {
            if (source)
                source->AddRef();
            if (pObject)
                pObject->Release();
            pObject = source;
            return *this;
        }

        __forceinline Held* operator->() const { return pObject; }
        __forceinline operator Held*() const { return pObject; }
    };

    // src: PDB 1.10.155 (class template, the construction of movable objects)
    template <class Elem>
    class ConstructorMov
    {
    public:
        static void Construct(void* place, const Elem& source)
        {
            ::new (place) Elem(source);
        }
    };

    // src: PDB 1.10.155 (class template, the local-heap allocation base)
    template <int StatTag>
    class AllocatorBaseLH
    {
    };

    // src: PDB 1.10.155 (struct template, bases: the local-heap allocator of movable objects)
    template <class Elem, int StatTag>
    struct AllocatorLH : AllocatorBaseLH<StatTag>, ConstructorMov<Elem>
    {
    };

    // src: PDB 1.10.155 (struct, the array policy: the capacity member)
    struct ArrayDefaultPolicy
    {
        ArrayDefaultPolicy() : Capacity(0) {}
        size_t GetCapacity() const { return Capacity; }

    private:
        size_t Capacity;
    };

    // src: PDB 1.10.155 (struct template, members Data, Size and Policy, ResizeNoConstruct)
    template <class Elem, class Alloc, class Pol>
    struct ArrayDataBase
    {
        typedef Elem ValueType;

        void ResizeNoConstruct(const void*, size_t);

        ValueType* Data;
        size_t Size;
        Pol Policy;
    };

    // src: PDB 1.10.155 (struct template, base, PushBack)
    template <class Elem, class Alloc, class Pol>
    struct ArrayData : ArrayDataBase<Elem, Alloc, Pol>
    {
        typedef Elem ValueType;
        typedef ArrayDataBase<Elem, Alloc, Pol> BaseType;

        void PushBack(const ValueType& item)
        {
            BaseType::ResizeNoConstruct(this, this->Size + 1);
            Alloc::Construct(this->Data + this->Size - 1, item);
        }
    };

    // src: PDB 1.10.155 (class template, member Data, GetSize, the subscripts, PushBack)
    template <class Store>
    class ArrayBase
    {
    public:
        typedef typename Store::ValueType ValueType;

        size_t GetSize() const { return Data.Size; }

        ValueType& operator[](size_t index) { return Data.Data[index]; }
        const ValueType& operator[](size_t index) const { return Data.Data[index]; }

        void PushBack(const ValueType& item) { Data.PushBack(item); }

        Store Data;
    };

    // src: PDB 1.10.155 (class template, base)
    template <class Elem, int StatTag = 2, class Pol = ArrayDefaultPolicy>
    class ArrayLH : public ArrayBase<ArrayData<Elem, AllocatorLH<Elem, StatTag>, Pol> >
    {
    };

    namespace Render
    {
        // src: PDB 1.10.155 (enumeration, the first value)
        enum BlendMode
        {
            Blend_None = 0
        };

        // src: PDB 1.10.155 (class template, member)
        template <class Coord>
        class Matrix2x4Data
        {
        public:
            Coord M[2][4];
        };

        // src: PDB 1.10.155 (member; 16-byte alignment as the library declares it)
        template <>
        class Matrix2x4Data<float>
        {
        public:
            __declspec(align(16)) float M[2][4];
        };

        // src: PDB 1.10.155 (class template, base, the constructor, SetIdentity, SetMatrix, the assignment)
        template <class Coord>
        class Matrix2x4 : public Matrix2x4Data<Coord>
        {
        public:
            Matrix2x4() { SetIdentity(); }

            void SetIdentity()
            {
                this->M[0][0] = 1.0f;
                this->M[0][1] = 0.0f;
                this->M[0][2] = 0.0f;
                this->M[0][3] = 0.0f;
                this->M[1][0] = 0.0f;
                this->M[1][1] = 1.0f;
                this->M[1][2] = 0.0f;
                this->M[1][3] = 0.0f;
            }

            void SetMatrix(const Matrix2x4& other)
            {
                this->M[0][0] = other.M[0][0];
                this->M[0][1] = other.M[0][1];
                this->M[0][2] = other.M[0][2];
                this->M[0][3] = other.M[0][3];
                this->M[1][0] = other.M[1][0];
                this->M[1][1] = other.M[1][1];
                this->M[1][2] = other.M[1][2];
                this->M[1][3] = other.M[1][3];
            }

            const Matrix2x4& operator=(const Matrix2x4& other)
            {
                SetMatrix(other);
                return *this;
            }
        };

        typedef Matrix2x4<float> Matrix2F;

        // src: PDB 1.10.155 (class, member; 16-byte alignment as the library declares it; the constructor)
        class Cxform
        {
        public:
            Cxform();

            __declspec(align(16)) float M[2][4];
        };

        // src: PDB 1.10.155 (class, base)
        class FilterSet : public RefCountBase<FilterSet, 2>
        {
        };

        namespace ContextImpl
        {
            struct EntryPage;

            // src: PDB 1.10.155 (class, slot 0, members)
            class EntryData
            {
            public:
                virtual ~EntryData();

                unsigned short Type;
                unsigned short Flags;
            };

            // src: PDB 1.10.155 (class, members, AddRef, Release, GetParent, destroyHelper, GetReadOnlyDataBase)
            class Entry
            {
            public:
                // src: PDB 1.10.155 (struct, members)
                struct PropagateNode
                {
                    PropagateNode* pPrev;
                    PropagateNode* pNext;
                };

                inline Entry* GetParent() const { return pParent; }

                inline void AddRef() { RefCount++; }
                inline void Release()
                {
                    if (--RefCount == 0)
                        destroyHelper();
                }

            protected:
                void destroyHelper();

                inline const EntryData* GetReadOnlyDataBase() const;

                void* pPrev;
                size_t RefCount;
                EntryData* pNative;
                void* pRenderer;
                Entry* pParent;
                PropagateNode PNode;
            };

            // src: PDB 1.10.155 (struct, members)
            struct EntryPageBase
            {
                EntryPageBase* pPrev;
                EntryPageBase* pNext;
                unsigned int UseCount;
                void* pSnapshot;
                struct SnapshotPage* pSnapshotPage;
                struct SnapshotPage* pDisplaySnapshotPage;
                struct SnapshotPage* pTempPage;
            };

            // src: PDB 1.10.155 (struct, base, members)
            struct EntryPage : public EntryPageBase
            {
                Entry Entries[72];
            };

            // src: PDB 1.10.155 (struct, members)
            struct SnapshotPage
            {
                SnapshotPage* pPrev;
                SnapshotPage* pNext;
                EntryPage* pEntryPage;
                SnapshotPage* pOlderSnapshotPage;
                SnapshotPage* pNewerSnapshotPage;
                EntryData* pData[72];
            };

            // src: PDB 1.10.155 (class, members, the constructor, GetData)
            class EntryRef
            {
                EntryPage* pPage;
                unsigned int Index;

            public:
                inline EntryRef(const Entry* item);

                inline EntryData* GetData() const;
            };

            // the entry's data is read through its page's current snapshot
            const EntryData* Entry::GetReadOnlyDataBase() const
            {
                return EntryRef(this).GetData();
            }

            // entries live in pages aligned to 4 KB
            EntryRef::EntryRef(const Entry* item)
            {
                pPage = (EntryPage*)(((size_t)item) & ~(size_t)(0x1000 - 1));
                Index = unsigned(item - &pPage->Entries[0]);
            }

            EntryData* EntryRef::GetData() const
            {
                return pPage->pSnapshotPage->pData[Index];
            }
        }

        class TreeNode;

        // src: PDB 1.10.155 (class, the array data, the member union, GetSize)
        class TreeNodeArray
        {
        public:
            // src: PDB 1.10.155 (struct, members)
            struct ArrayData
            {
                volatile int RefCount;
                size_t Size;
                TreeNode* pNodes[2];
            };

            union
            {
                TreeNode* pNodes[2];
                size_t pData[2];
            };

            static bool hasArrayDataBit(size_t data) { return (data & 1) != 0; }
            static ArrayData* toArrayData(size_t data) { return (ArrayData*)(data & ~(size_t)1); }

            bool hasArrayData() const { return hasArrayDataBit(pData[0]); }
            ArrayData* getArrayData() const { return toArrayData(pData[0]); }

            size_t GetSize() const
            {
                if (!pNodes[0])
                    return 0;
                if (hasArrayData())
                    return getArrayData()->Size;
                return pNodes[1] ? 2 : 1;
            }
        };

        // src: PDB 1.10.155 (class, base, the node data, GetParent)
        class TreeNode : public ContextImpl::Entry
        {
        public:
            // src: PDB 1.10.155 (class, base; its members are one gap)
            class NodeData : public ContextImpl::EntryData
            {
            public:
                unsigned char unknown010[0x80];
            };

            inline TreeNode* GetParent() const;
        };

        // src: PDB 1.10.155 (class, base, the node data with Children, GetReadOnlyData, Insert, Add, GetSize)
        class TreeContainer : public TreeNode
        {
        public:
            // src: PDB 1.10.155 (class, base, member Children)
            class NodeData : public TreeNode::NodeData
            {
            public:
                TreeNodeArray Children;
            };

            inline const NodeData* GetReadOnlyData() const { return (const NodeData*)Entry::GetReadOnlyDataBase(); }

            bool Insert(size_t, TreeNode*);
            bool Add(TreeNode* node) { return Insert(GetSize(), node); }

            size_t GetSize() const
            {
                return GetReadOnlyData()->Children.GetSize();
            }
        };

        // the parent of a node is the entry's parent
        inline TreeNode* TreeNode::GetParent() const
        {
            return static_cast<TreeNode*>(ContextImpl::Entry::GetParent());
        }
    }

    namespace GFx
    {
        class ASStringManager;
        class MovieImpl;
        class MovieDefImpl;
        class InteractiveObject;
        class DisplayObjContainer;
        class Sprite;
        class SwfEvent;
        class EventId;
        class DisplayObjectBase;

        // src: PDB 1.10.155 (enumeration)
        enum FocusMovedType
        {
            GFx_FocusMovedByMouse = 1,
            GFx_FocusMovedByKeyboard = 2,
            GFx_FocusMovedByAS = 3
        };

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

        // src: PDB 1.10.155 (class, base, the constructor from a node, the destructor)
        class ASString : public ASConstString
        {
        public:
            explicit ASString(ASStringNode* node) : ASConstString(node) { pNode->AddRef(); }
            ASString(const ASString& source) : ASConstString(source.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }
        };

        // src: PDB 1.10.155 (class, members EmptyStringNode and NullStringNode, GetEmptyStringNode)
        class ASStringManager
        {
            friend class ASString;

            unsigned char unknown000[0x40];
            ASStringNode EmptyStringNode;
            ASStringNode NullStringNode;
            unsigned char unknown090[0x10];

        public:
            ASStringNode* GetEmptyStringNode() { return &EmptyStringNode; }
        };

        // src: PDB 1.10.155 (class template, members Builtins, pStringManager and pStaticStrings, CreateEmptyString)
        template <class Builtin, unsigned int Count>
        class ASStringBuiltinManagerT
        {
            ASStringNodeHolder Builtins[Count];
            ASStringManager* pStringManager;
            const char** pStaticStrings;

        public:
            ASString CreateEmptyString() const { return ASString(pStringManager->GetEmptyStringNode()); }
        };

        // src: PDB 1.10.155 (class, member Id, the enumerations, the constructors, the assignment)
        class ResourceId
        {
            unsigned long Id;

        public:
            enum IdTypeConstants
            {
                InvalidId = 0x40000
            };

            enum IdType
            {
                IdType_None = 0,
                IdType_InternalConstant = 0x10000
            };

            inline explicit ResourceId() { Id = InvalidId; }
            inline explicit ResourceId(unsigned long value) { Id = value; }
            inline ResourceId(const ResourceId& source) { Id = source.Id; }
            inline ResourceId operator=(const ResourceId& source)
            {
                Id = source.Id;
                return *this;
            }
        };

        // src: PDB 1.10.155 (class, slot 0, the character type enumeration; the members are one gap)
        class CharacterDef
        {
        public:
            enum CharacterDefType
            {
                Unknown = 0
            };

            virtual ~CharacterDef();

            unsigned char unknown008[0x18];
        };

        class Resource;

        // src: PDB 1.10.155 (struct, members, the constructor)
        struct CharacterCreateInfo
        {
            CharacterDef* pCharDef;
            MovieDefImpl* pBindDefImpl;
            Resource* pResource;

            CharacterCreateInfo() : pCharDef(0), pBindDefImpl(0), pResource(0) {}
        };

        // src: PDB 1.10.155 (class, GetCharacterCreateInfo)
        class MovieDefImpl
        {
        public:
            CharacterCreateInfo GetCharacterCreateInfo(ResourceId);
        };

        // src: PDB 1.10.155 (struct, member Flags, the constructors)
        struct CharPosInfoFlags
        {
            unsigned short Flags;

            CharPosInfoFlags() : Flags(0) {}
            CharPosInfoFlags(unsigned short flags) : Flags(flags) {}
        };

        // src: PDB 1.10.155 (class, members, the constructor)
        class CharPosInfo
        {
        public:
            Render::Cxform ColorTransform;
            Render::Matrix2F Matrix_1;
            Ptr<Render::FilterSet> pFilters;
            float Ratio;
            int Depth;
            ResourceId CharacterId;
            const char* ClassName;
            unsigned short ClipDepth;
            CharPosInfoFlags Flags;
            unsigned char BlendMode;
            unsigned char Visible;

            CharPosInfo()
            {
                Ratio = 0.0f;
                Depth = 0;
                ClipDepth = 0;
                BlendMode = Render::Blend_None;
                ClassName = 0;
                Visible = 1;
            }
        };

        // src: PDB 1.10.155 (class, the add-flags enumeration)
        class DisplayList
        {
        public:
            enum AddFlags
            {
                Flags_ReplaceIfDepthIsOccupied = 1,
                Flags_DeadOnArrival = 2,
                Flags_PlaceObject = 4
            };
        };

        // src: PDB 1.10.155 (class, base, the next slots)
        class State : public RefCountBase<State, 2>
        {
        public:
            virtual ~State();
        };

        // src: PDB 1.10.155 (class, base, the first slots, CreateCharacterInstance)
        class ASSupport : public State
        {
        public:
            virtual void unknown008();
            virtual void unknown010();
            virtual void unknown018();
            virtual DisplayObjectBase* CreateCharacterInstance(MovieImpl*, const CharacterCreateInfo&, InteractiveObject*, ResourceId, CharacterDef::CharacterDefType = CharacterDef::Unknown) = 0;
        };

        // src: PDB 1.10.155 (class, base, members pMovieImpl and pASSupport, GetASSupport, GetMovieImpl); the members
        // after them are one gap
        class ASMovieRootBase : public RefCountBase<ASMovieRootBase, 327>
        {
        public:
            virtual ~ASMovieRootBase();

            __forceinline ASSupport* GetASSupport() const { return pASSupport; }
            __forceinline MovieImpl* GetMovieImpl() const { return pMovieImpl; }

        protected:
            MovieImpl* pMovieImpl;
            Ptr<ASSupport> pASSupport;
            unsigned char unknown020[0x8];
        };

        // src: PDB 1.10.155 (class template, slot 0)
        template <class Owner>
        class LogBase
        {
        public:
            virtual ~LogBase();
        };

        // src: PDB 1.10.155 (class, bases, members, slots, GetParent, SetParent, the scale-9 and sprite flags,
        // CharToSprite, GetRenderNode, GetMovieImpl)
        class DisplayObjectBase : public RefCountBaseWeakSupport<DisplayObjectBase, 322>, public LogBase<DisplayObjectBase>
        {
        public:
            struct GeomDataType;
            struct PerspectiveDataType;
            struct IndirectTransformDataType;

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
            virtual void PropagateScale9GridExists() {}
            virtual void unknown0a8();
            virtual void unknown0b0();
            virtual void unknown0b8();
            virtual void unknown0c0();
            virtual void unknown0c8();
            virtual void unknown0d0();
            virtual void unknown0d8();
            virtual void unknown0e0();
            virtual void unknown0e8();
            virtual void unknown0f0();
            virtual void unknown0f8();
            virtual void unknown100();
            virtual void unknown108();
            virtual void unknown110();
            virtual void unknown118();
            virtual void unknown120();
            virtual void unknown128();
            virtual void unknown130();
            virtual void unknown138();
            virtual void unknown140();
            virtual void unknown148();
            virtual void unknown150();
            virtual void unknown158();
            virtual void unknown160();
            virtual void unknown168();
            virtual void unknown170();
            virtual void unknown178();
            virtual void unknown180();
            virtual void unknown188();
            virtual void unknown190();
            virtual void unknown198();
            virtual void unknown1a0();
            virtual void unknown1a8();
            virtual void unknown1b0();
            virtual void unknown1b8();
            virtual void SetFilters(const Render::FilterSet*);
            virtual void unknown1c8();
            virtual void unknown1d0();
            virtual void unknown1d8();
            virtual void unknown1e0();
            virtual void unknown1e8();
            virtual void unknown1f0();
            virtual void unknown1f8();
            virtual void unknown200();
            virtual void unknown208();
            virtual void unknown210();
            virtual void unknown218();
            virtual void unknown220();
            virtual Render::TreeContainer* GetRenderContainer() { return 0; }
            virtual void unknown230();
            virtual void unknown238();
            virtual void unknown240();
            virtual void unknown248();
            virtual void unknown250();
            virtual void unknown258();
            virtual void unknown260();
            virtual void unknown268();
            virtual void unknown270();
            virtual void unknown278();
            virtual void unknown280();
            virtual void unknown288();

            InteractiveObject* GetParent() const { return pParent; }
            void SetParent(InteractiveObject* parent) { pParent = parent; }

            // the flag masks are literals (0x01 the scale-9 grid exists, 0x400 a sprite): the PDB lacks the library's
            // enumerators
            void SetScale9GridExists(bool exists)
            {
                (exists) ? Flags |= 0x01 : Flags &= (~0x01);
            }
            bool DoesScale9GridExist() const { return (Flags & 0x01) != 0; }

            bool IsSprite() const
            {
                return (Flags & 0x400) != 0;
            }
            Sprite* CharToSprite();

            Render::TreeNode* GetRenderNode() const;

            MovieImpl* GetMovieImpl() const { return pASRoot->GetMovieImpl(); }
            ASMovieRootBase* GetASMovieRoot() const { return pASRoot; }

        protected:
            ASMovieRootBase* pASRoot;
            ResourceId Id;
            int Depth;
            unsigned int CreateFrame;
            InteractiveObject* pParent;
            float LastHitTestX;
            float LastHitTestY;
            Ptr<Render::TreeNode> pRenNode;
            GeomDataType* pGeomData;
            PerspectiveDataType* pPerspectiveData;
            IndirectTransformDataType* pIndXFormData;
            unsigned short ClipDepth;
            unsigned short Flags;
            unsigned char BlendMode;
            unsigned char AvmObjOffset;
        };

        // src: PDB 1.10.155 (class, base, its slots, GetASMovieRoot; the members are one gap)
        class DisplayObject : public DisplayObjectBase
        {
        public:
            virtual void unknown290();
            virtual void unknown298();
            virtual void unknown2a0();

            ASMovieRootBase* GetASMovieRoot() const { return pASRoot; }

            unsigned char unknown070[0x20];
        };

        // src: PDB 1.10.155 (class, base, members pDefImpl and Flags, slots, CheckAdvanceStatus, the play-list flags,
        // GetDefImpl, AddToOptimizedPlayList, ModifyOptimizedPlayList); the other members are gaps
        class InteractiveObject : public DisplayObject
        {
        public:
            enum FocusEventType
            {
                KillFocus = 0,
                SetFocus = 1
            };

            virtual void unknown2a8();
            virtual void unknown2b0();
            virtual void unknown2b8();
            virtual void unknown2c0();
            virtual void unknown2c8();
            virtual void unknown2d0();
            virtual void unknown2d8();
            virtual void unknown2e0();
            virtual void unknown2e8();
            virtual void unknown2f0();
            virtual void unknown2f8();
            virtual void unknown300();
            virtual void unknown308();
            virtual void unknown310();
            virtual void unknown318();
            virtual void unknown320();
            virtual void unknown328();
            virtual void unknown330();
            virtual int CheckAdvanceStatus(bool) { return 0; }
            virtual void unknown340();
            virtual void unknown348();
            virtual void unknown350();
            virtual void unknown358();
            virtual void unknown360();
            virtual void unknown368();
            virtual void unknown370();
            virtual void unknown378();
            virtual void unknown380();
            virtual void unknown388();
            virtual void unknown390();
            virtual void unknown398();
            virtual void unknown3a0();
            virtual void unknown3a8();

            // the flag masks are literals (0x200000 in the optimized play list, 0x400000 marked for removal from it):
            // the PDB lacks the library's enumerators
            bool IsOptAdvListFlagSet() const { return (Flags & 0x200000) != 0; }
            void MarkToRemoveFromOptimizedPlayList() { Flags |= 0x400000; }
            bool IsMarkedToRemoveFromOptimizedPlayList() const { return (Flags & 0x400000) != 0; }

            // the object enters or leaves the optimized play list as its advance status says
            void ModifyOptimizedPlayList()
            {
                switch (CheckAdvanceStatus(IsOptAdvListFlagSet() && !IsMarkedToRemoveFromOptimizedPlayList()))
                {
                case 1:
                    AddToOptimizedPlayList();
                    break;
                case -1:
                    MarkToRemoveFromOptimizedPlayList();
                    break;
                }
            }

            void AddToOptimizedPlayList();

            MovieDefImpl* GetDefImpl() const { return pDefImpl; }

        protected:
            unsigned char unknown090[0x20];
            Ptr<MovieDefImpl> pDefImpl;
            unsigned long Flags;
            unsigned char unknown0bc[0x1c];
        };

        // The library's InteractiveObject::AddToPlayList is out of line and has no name in the shared map.
        // src: PC_PDB_2019 Scaleform_GFx_InteractiveObject_AddToPlayList (no map name; PDB 1.10.155: InteractiveObject::AddToPlayList())
        void Scaleform_GFx_InteractiveObject_AddToPlayList(InteractiveObject* self);

        // src: PDB 1.10.155 (class, base, AddDisplayObject; the members are one gap)
        class DisplayObjContainer : public InteractiveObject
        {
        public:
            virtual DisplayObjectBase* AddDisplayObject(const CharPosInfo&, const ASString&, const ArrayLH<SwfEvent*, 260>*, const void*, unsigned int = 0xffffffff, unsigned long = 0, CharacterCreateInfo* = 0, InteractiveObject* = 0);

            unsigned char unknown0d8[0x38];
        };

        // src: PDB 1.10.155 (class, base)
        class Sprite : public DisplayObjContainer
        {
        };

        // src: PDB 1.10.155 (CharToSprite); the library declares it force-inlined and defines it after Sprite
        __forceinline Sprite* DisplayObjectBase::CharToSprite()
        {
            return IsSprite() ? static_cast<Sprite*>(this) : 0;
        }

        // src: PDB 1.10.155 (class, members, the mouse-state and record-flag enumerations, GetFlags)
        class ButtonRecord
        {
        public:
            enum MouseState
            {
                MouseUp = 0,
                MouseDown = 1,
                MouseOver = 2
            };

            Render::Matrix2F ButtonMatrix;
            Render::Cxform ButtonCxform;

            Ptr<Render::FilterSet> pFilters;

            ResourceId CharacterId;
            unsigned short Depth;

            Render::BlendMode BlendMode;

            enum RecordFlags
            {
                Mask_HitTest = 1,
                Mask_Down = 2,
                Mask_Over = 4,
                Mask_Up = 8,
                Mask_All = 15
            };

            unsigned char Flags;

            unsigned char GetFlags() const { return Flags; }
        };

        // src: PDB 1.10.155 (class, base, member ButtonRecords, GetRecordAt, GetRecordsCount)
        class ButtonDef : public CharacterDef
        {
            friend class Button;

        protected:
            ArrayLH<ButtonRecord, 258> ButtonRecords;

        public:
            const ButtonRecord& GetRecordAt(size_t index) const { return ButtonRecords[index]; }
            size_t GetRecordsCount() const { return ButtonRecords.GetSize(); }
        };

        // src: PDB 1.10.155 (class, base, the state enumeration, CharToRec, StateCharacters, members, GetButtonDef,
        // GetCharacters, GetStateRenderContainer, CreateStateRenderContainer, GetCurrentState, GetButtonState)
        class Button : public InteractiveObject
        {
        public:
            enum ButtonState
            {
                Up = 0,
                Over = 1,
                Down = 2,
                Hit = 3,
                StatesCount = 4
            };

            // src: PDB 1.10.155 (struct, members, the constructor)
            struct CharToRec
            {
                Ptr<DisplayObjectBase> Char;
                const ButtonRecord* Record;

                CharToRec(DisplayObjectBase* character, const ButtonRecord* owner) : Char(character), Record(owner) {}
            };

            typedef ArrayLH<CharToRec> StateCharArray;

        protected:
            ButtonDef* pDef;

            // src: PDB 1.10.155 (struct, members)
            struct StateCharacters
            {
                Ptr<Render::TreeContainer> pRenNode;
                StateCharArray Characters;
            } States[StatesCount];

            int LastMouseFlags;
            int mMouseFlags;
            ButtonRecord::MouseState MouseState;

        public:
            ButtonDef* GetButtonDef() const { return pDef; }

            StateCharacters& GetCharacters(ButtonState buttonState)
            {
                return States[buttonState];
            }
            Render::TreeContainer* GetStateRenderContainer(ButtonState buttonState) const
            {
                return States[buttonState].pRenNode;
            }
            Ptr<Render::TreeContainer> CreateStateRenderContainer(ButtonState);

            ButtonState GetCurrentState() const { return GetButtonState(MouseState); }
            static ButtonState GetButtonState(ButtonRecord::MouseState);
        };

        class AvmSpriteBase;
        class AvmButtonBase;
        class AvmTextFieldBase;
        class AvmDisplayObjContainerBase;
        class AvmInteractiveObjBase;

        // src: PDB 1.10.155 (class, the first twelve slots)
        class AvmDisplayObjBase
        {
        public:
            virtual ~AvmDisplayObjBase();
            virtual AvmInteractiveObjBase* ToAvmInteractiveObjBase() = 0;
            virtual AvmSpriteBase* ToAvmSpriteBase() = 0;
            virtual AvmButtonBase* ToAvmButttonBase() = 0;
            virtual AvmTextFieldBase* ToAvmTextFieldBase() = 0;
            virtual AvmDisplayObjContainerBase* ToAvmDispContainerBase() = 0;
            virtual const char* GetAbsolutePath(String*) const = 0;
            virtual bool HasEventHandler(const EventId&) const = 0;
            virtual bool OnEvent(const EventId&) = 0;
            virtual void OnEventLoad() = 0;
            virtual void OnEventUnload() = 0;
            virtual bool OnUnloading(bool) = 0;
        };

        // src: PDB 1.10.155 (class, base, the next ten slots)
        class AvmInteractiveObjBase : public AvmDisplayObjBase
        {
        public:
            virtual bool ActsAsButton() const = 0;
            virtual unsigned int GetCursorType() const = 0;
            virtual void CloneInternalData(const InteractiveObject*) = 0;
            virtual void CopyPhysicalProperties(const InteractiveObject*) = 0;
            virtual void OnFocus(InteractiveObject::FocusEventType, InteractiveObject*, unsigned int, FocusMovedType) = 0;
            virtual void OnGettingKeyboardFocus(unsigned int, FocusMovedType) = 0;
            virtual bool OnKeyEvent(const EventId&, int*) = 0;
            virtual bool OnLosingKeyboardFocus(InteractiveObject*, unsigned int, FocusMovedType) = 0;
            virtual bool IsFocusEnabled(FocusMovedType) const = 0;
            virtual bool IsTabable() const = 0;
        };

        // src: PDB 1.10.155 (class, base, the next four slots)
        class AvmButtonBase : public AvmInteractiveObjBase
        {
        public:
            virtual void CreateCharacters() = 0;
            virtual bool OnMouseEvent(const EventId&) = 0;
            virtual bool OnButtonKeyEvent(const EventId&, int*) = 0;
            virtual void SwitchState(ButtonRecord::MouseState) = 0;
        };

        namespace AS3
        {
            // src: PDB 1.10.155 (enumeration)
            enum BuiltinType
            {
                AS3Builtin_textInput = 62
            };

            // src: PDB 1.10.155 (class, base)
            class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65>
            {
            };

            // src: PDB 1.10.155 (class, base, member BuiltinsMgr, GetStringManager, AddScriptableMovieClip; the members
            // before it are one gap)
            class MovieRoot : public ASMovieRootBase
            {
            public:
                __forceinline StringManager* GetStringManager() { return &BuiltinsMgr; }

                void AddScriptableMovieClip(DisplayObjContainer* clip);

            private:
                unsigned char unknown028[0x138];
                StringManager BuiltinsMgr;
            };

            // src: PC_PDB_2019 0x14207dbd0 (function name)
            // @f4-second-body 0x14207dbd0
            // A clip without a parent joins the play list here
            void MovieRoot::AddScriptableMovieClip(DisplayObjContainer* clip)
            {
                if (!clip->GetParent())
                {
                    Scaleform_GFx_InteractiveObject_AddToPlayList(clip);
                    clip->ModifyOptimizedPlayList();
                }
            }

            // src: PDB 1.10.155 (class, bases, members pDispObj, pClassName, AppDomain and Flags, GetAS3Root); the
            // members before them are one gap
            class AvmDisplayObj : public AvmDisplayObjBase, public NewOverrideBase<323>
            {
            public:
                MovieRoot* GetAS3Root() const;

                unsigned char unknown008[0x10];
                GFx::DisplayObject* pDispObj;
                const char* pClassName;
                void* AppDomain;
                unsigned char Flags;
            };

            // src: PDB 1.10.155 (class, base, GetIntObj, GetDefImpl, GetMovieImpl); the members are one gap
            class AvmInteractiveObj : public AvmDisplayObj
            {
            public:
                InteractiveObject* GetIntObj() const { return static_cast<InteractiveObject*>(pDispObj); }

                MovieDefImpl* GetDefImpl() const { return GetIntObj()->GetDefImpl(); }
                MovieImpl* GetMovieImpl() const { return GetIntObj()->GetMovieImpl(); }

                unsigned char unknown038[0x10];
            };

            // src: PDB 1.10.155 (class, bases, CreateCharacters, GetButtonDef, GetButton)
            class AvmButton : public AvmInteractiveObj, public AvmButtonBase
            {
            public:
                virtual void CreateCharacters();

            private:
                ButtonDef* GetButtonDef() const;
                Button* GetButton() const { return static_cast<Button*>(pDispObj); }
            };

            // The button's definition is its display object's
            ButtonDef* AvmButton::GetButtonDef() const
            {
                return static_cast<Button*>(pDispObj)->GetButtonDef();
            }

            // src: PC_PDB_2019 0x1420899b0 (function name, the locals ccinfo and pos)
            // written after the Scaleform GFx 4.3 source
            void AvmButton::CreateCharacters()
            {
                // every state's characters are created at once, when the button loads
                Button* owner = GetButton();
                ButtonDef* def = GetButtonDef();
                Button::ButtonState shownState = owner->GetCurrentState();
                for (size_t index = 0, count = def->GetRecordsCount(); index < count; index++)
                {
                    const ButtonRecord& record = def->GetRecordAt(index);

                    unsigned char recordFlags = record.GetFlags();

                    for (unsigned char bit = 1; bit & ButtonRecord::Mask_All; bit <<= 1)
                    {
                        if (!(bit & recordFlags))
                            continue;

                        Button::ButtonState state = Button::Up;
                        Button::StateCharArray* stateChars = 0;
                        if (bit & ButtonRecord::Mask_Up)
                            state = Button::Up;
                        else if (bit & ButtonRecord::Mask_Down)
                            state = Button::Down;
                        else if (bit & ButtonRecord::Mask_Over)
                            state = Button::Over;
                        else if (bit & ButtonRecord::Mask_HitTest)
                            state = Button::Hit;

                        stateChars = &owner->GetCharacters(state).Characters;
                        Ptr<Render::TreeContainer> container = owner->GetStateRenderContainer(state);
                        if (!container)
                            container = owner->CreateStateRenderContainer(state);

                        Ptr<Sprite> holder;
                        if (stateChars->GetSize() == 0)
                        {
                            // an empty movie clip (internal constant 1) holds the state's characters
                            CharacterCreateInfo ccinfo = GetDefImpl()->GetCharacterCreateInfo(ResourceId(ResourceId::IdType_InternalConstant | 1));

                            Ptr<DisplayObjectBase> created = *GetAS3Root()->GetASSupport()->CreateCharacterInstance(GetMovieImpl(), ccinfo, 0, record.CharacterId);

                            holder = created->CharToSprite();

                            stateChars->PushBack(Button::CharToRec(holder, &record));
                            GetAS3Root()->AddScriptableMovieClip(holder);

                            container->Add(created->GetRenderNode());
                        }
                        else
                        {
                            // the state's holder exists already
                            holder = (*stateChars)[0].Char->CharToSprite();
                        }

                        // the record's character is created as a child of the holder
                        CharacterCreateInfo ccinfo = GetDefImpl()->GetCharacterCreateInfo(record.CharacterId);

                        if (ccinfo.pCharDef)
                        {
                            const Render::Matrix2F& matrix = record.ButtonMatrix;
                            const Render::Cxform& colors = record.ButtonCxform;

                            CharPosInfo pos;
                            pos.ColorTransform = colors;
                            pos.Matrix_1 = matrix;
                            pos.CharacterId = record.CharacterId;
                            pos.BlendMode = static_cast<unsigned char>(record.BlendMode);
                            pos.Depth = record.Depth;
                            // the color transform, matrix, character id, blend mode and depth are set
                            pos.Flags = 0x8f;

                            DisplayObjectBase* child = holder->AddDisplayObject(pos,
                                GetAS3Root()->GetStringManager()->CreateEmptyString(), 0, 0,
                                0, DisplayList::Flags_PlaceObject);

                            if (child && record.pFilters)
                                child->SetFilters(record.pFilters);

                            if (owner->DoesScale9GridExist())
                            {
                                holder->SetScale9GridExists(true);
                                holder->PropagateScale9GridExists();
                            }
                        }

                        // the hit state's characters need a parent for the scale-9 hit test
                        if (state == Button::Hit)
                            holder->SetParent(owner);

                        if (shownState == state && !container->GetParent())
                            owner->GetRenderContainer()->Add(container);
                    }
                }
            }

            // src: PC_PDB_2019 0x1420a0940 (function name)
            // @f4-second-body 0x1420a0940
            MovieRoot* AvmDisplayObj::GetAS3Root() const
            {
                return static_cast<MovieRoot*>(pDispObj->GetASMovieRoot());
            }
        }
    }
}
