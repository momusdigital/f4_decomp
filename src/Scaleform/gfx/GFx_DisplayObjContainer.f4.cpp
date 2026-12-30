// Functions of Scaleform/gfx/GFx_DisplayObjContainer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>

// @f4 0x142208a60  Scaleform/gfx/GFx_DisplayObjContainer.cpp:53
namespace ns_Scaleform_GFx_DisplayObjContainer_AssignRootNode {
// src: PC_PDB_2019 0x142208a60 (function name, class names)
// src: PDB 1.10.155 (member and parameter names, layouts, base classes, virtual slots, template arguments, helpers)
namespace Scaleform
{
    class SysAllocPaged;
    struct AllocInfo;

    // src: PDB 1.10.155 (class and its first slots)
    class MemoryHeap
    {
    public:
        struct HeapDesc;
        class LimitHandler;

        virtual ~MemoryHeap();
        virtual void CreateArena(size_t arena, SysAllocPaged* allocator) = 0;
        virtual void DestroyArena(size_t arena) = 0;
        virtual bool ArenaIsEmpty(size_t arena) = 0;
        virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
        virtual void SetLimitHandler(LimitHandler* handler) = 0;
        virtual void SetLimit(size_t limit) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(size_t size, const AllocInfo* info) = 0;
        virtual void* Alloc(size_t size, size_t align, const AllocInfo* info) = 0;
        virtual void* Realloc(void* old, size_t newSize) = 0;
        virtual void Free(void* memory) = 0;
    };

    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (class)
    class RefCountImpl
    {
    public:
        virtual ~RefCountImpl();

        void Release();   // RefCountImpl::Release (src: PDB 1.10.155)

        int RefCount;
    };

    template <class Base, int Stat> class RefCountBaseStatImpl;

    // src: PDB 1.10.155 (base, operator new and delete in a heap)
    template <>
    class RefCountBaseStatImpl<RefCountImpl, 74> : public RefCountImpl
    {
    public:
        static void* operator new(unsigned __int64 size, MemoryHeap* heap) { return heap->Alloc(size, 0); }
        static void operator delete(void* memory, MemoryHeap* heap) { Scaleform_Memory_pGlobalHeap->Free(memory); }
    };

    template <class C, int Stat> class RefCountBase;

    namespace Render
    {
        namespace Text
        {
            class FontManagerBase;
        }
    }

    template <>
    class RefCountBase<Render::Text::FontManagerBase, 74> : public RefCountBaseStatImpl<RefCountImpl, 74>
    {
    };

    namespace Render
    {
        namespace Text
        {
            class FontManagerBase : public RefCountBase<FontManagerBase, 74>
            {
            };
        }
    }

    // src: PDB 1.10.155 (member, operator->, conversion)
    template <class T>
    class Ptr
    {
    public:
        T* operator->() const { return pObject; }
        operator T*() const { return pObject; }

        T* pObject;
    };

    namespace GFx
    {
        class MovieImpl;
        class MovieDefImpl;
        class FontManagerStates;
        class MovieDefRootNode;

        // src: PDB 1.10.155 (base, constructor)
        class FontManager : public Render::Text::FontManagerBase
        {
        public:
            FontManager(MovieImpl* movie, MovieDefImpl* pdefImpl, FontManagerStates* pstate);

            uint8_t unknown010[0x60];
        };
    }

    // src: PDB 1.10.155 (member, operator= from a reference)
    template <>
    class Ptr<GFx::FontManager>
    {
    public:
        const Ptr& operator=(GFx::FontManager& robj)
        {
            if (pObject)
            {
                pObject->Release();
            }
            pObject = &robj;
            return *this;
        }

        GFx::FontManager* pObject;
    };

    template <class T> struct ListNode;

    // src: PDB 1.10.155 (members)
    template <>
    struct ListNode<GFx::MovieDefRootNode>
    {
        GFx::MovieDefRootNode* pPrev;
        GFx::MovieDefRootNode* pNext;
    };

    template <class T, class B> class List;

    // src: PDB 1.10.155 (member, GetFirst, IsNull, PushFront)
    template <>
    class List<GFx::MovieDefRootNode, GFx::MovieDefRootNode>
    {
    public:
        GFx::MovieDefRootNode* GetFirst() { return Root.pNext; }
        bool IsNull(const GFx::MovieDefRootNode* p) const;
        void PushFront(GFx::MovieDefRootNode* e);

        ListNode<GFx::MovieDefRootNode> Root;
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (slot 0, bases, members)
        class MovieDefRootNode : public ListNode<MovieDefRootNode>
        {
        public:
            virtual ~MovieDefRootNode();

            unsigned int SpriteRefCount;
            MovieDefImpl* pDefImpl;
            unsigned int LoadingFrame;
            unsigned long BytesLoaded;
            bool ImportFlag;
            Ptr<FontManager> pFontManager;
        };
    }

    inline bool List<GFx::MovieDefRootNode, GFx::MovieDefRootNode>::IsNull(const GFx::MovieDefRootNode* p) const
    {
        return p == static_cast<const GFx::MovieDefRootNode*>(&Root);
    }

    inline void List<GFx::MovieDefRootNode, GFx::MovieDefRootNode>::PushFront(GFx::MovieDefRootNode* e)
    {
        e->pNext = Root.pNext;
        e->pPrev = static_cast<GFx::MovieDefRootNode*>(&Root);
        Root.pNext->pPrev = e;
        Root.pNext = e;
    }

    namespace GFx
    {
        // src: PDB 1.10.155 (slots, members, BindTaskData with its volatile byte count, GetBytesLoaded)
        class MovieDefImpl
        {
        public:
            class BindTaskData
            {
            public:
                unsigned long GetBytesLoaded() const { return BytesLoaded; }

                uint8_t unknown000[0xf4];
                volatile unsigned long BytesLoaded;
                uint8_t unknown0f8[0x8];
            };

            virtual ~MovieDefImpl();
            virtual void unknownVirtual008();
            virtual void unknown010();
            virtual void unknown018();
            virtual void unknown020();
            virtual unsigned int GetLoadingFrame() const;

            unsigned long GetBytesLoaded() const { return pBindData->GetBytesLoaded(); }

            uint8_t unknown008[0x30];
            Ptr<BindTaskData> pBindData;
        };

        // src: PDB 1.10.155 (members, GetMovieHeap)
        class MovieImpl
        {
        public:
            MemoryHeap* GetMovieHeap() const { return pHeap; }

            uint8_t unknown000[0x40];
            MemoryHeap* pHeap;
            uint8_t unknown048[0x28];
            List<MovieDefRootNode, MovieDefRootNode> RootMovieDefNodes;
            uint8_t unknown080[0x1c0];
            Ptr<FontManagerStates> pFontManagerStates;
        };

        // src: PDB 1.10.155 (slots, member, GetMovieImpl)
        class ASMovieRootBase
        {
        public:
            virtual ~ASMovieRootBase();
            virtual void unknownVirtual008();
            virtual void unknown010();
            virtual void unknown018();
            virtual void unknown020();
            virtual void unknown028();
            virtual MovieDefRootNode* CreateMovieDefRootNode(MemoryHeap* heap, MovieDefImpl* defImpl,
                                                             bool importFlag) = 0;

            MovieImpl* GetMovieImpl() const { return pMovieImpl; }

            uint8_t unknown008[0x8];
            MovieImpl* pMovieImpl;
        };

        // src: PDB 1.10.155 (member, GetMovieImpl)
        class DisplayObjectBase
        {
        public:
            MovieImpl* GetMovieImpl() const { return pASRoot->GetMovieImpl(); }

            uint8_t unknown000[0x20];
            ASMovieRootBase* pASRoot;
        };

        // src: PDB 1.10.155 (base, member)
        class InteractiveObject : public DisplayObjectBase
        {
        public:
            uint8_t unknown028[0x88];
            Ptr<MovieDefImpl> pDefImpl;
        };

        // src: PDB 1.10.155 (base, member, GetMovieHeap)
        class DisplayObjContainer : public InteractiveObject
        {
        public:
            MemoryHeap* GetMovieHeap() const { return GetMovieImpl()->GetMovieHeap(); }

        protected:
            void AssignRootNode(bool importFlag);

        public:
            uint8_t unknown0b8[0x50];
            MovieDefRootNode* pRootNode;
        };

        void DisplayObjContainer::AssignRootNode(bool importFlag)
        {
            if (!pRootNode)
            {
                MovieDefRootNode* node = GetMovieImpl()->RootMovieDefNodes.GetFirst();
                while (!GetMovieImpl()->RootMovieDefNodes.IsNull(node))
                {
                    if (node->pDefImpl == pDefImpl && node->ImportFlag == importFlag)
                    {
                        node->SpriteRefCount++;
                        pRootNode = node;
                        break;
                    }
                    node = node->pNext;
                }

                if (!pRootNode)
                {
                    MemoryHeap* heap = GetMovieHeap();

                    pRootNode = pASRoot->CreateMovieDefRootNode(heap, pDefImpl, importFlag);
                    pRootNode->BytesLoaded = pDefImpl->GetBytesLoaded();
                    pRootNode->LoadingFrame = importFlag ? 0 : pDefImpl->GetLoadingFrame();

                    pRootNode->pFontManager =
                        *new (heap) FontManager(GetMovieImpl(), pDefImpl, pASRoot->GetMovieImpl()->pFontManagerStates);
                    pASRoot->GetMovieImpl()->RootMovieDefNodes.PushFront(pRootNode);
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_DisplayObjContainer_AssignRootNode

// @f4 0x142208e70  Scaleform/gfx/GFx_DisplayObjContainer.cpp:144
namespace ns_Scaleform_GFx_DisplayObjContainer_CreateAndReplaceDisplayObject {
// src: PC_PDB_2019 0x142208e70 (function name, class names)
// src: PDB 1.10.155 (member, parameter, local and helper names, layouts, base classes, template arguments, virtual slots, enum values)
namespace Scaleform
{
    // src: PDB 1.10.155 (member, GetRefCount)
    class RefCountNTSImplCore
    {
    public:
        virtual ~RefCountNTSImplCore();

        int GetRefCount() const { return RefCount; }

        mutable int RefCount;
    };

    // src: PDB 1.10.155 (base, AddRef, Release)
    class RefCountNTSImpl : public RefCountNTSImplCore
    {
    public:
        void AddRef() const { RefCount++; }
        void Release() const;
    };

    // src: PDB 1.10.155 (base, layout)
    class RefCountWeakSupportImpl : public RefCountNTSImpl
    {
    public:
        uint8_t unknown010[0x8];
    };

    // src: PDB 1.10.155 (member, constructors, destructor, GetPtr, operator->, conversion)
    template <class T>
    class Ptr
    {
    public:
        Ptr(T* object) : pObject(object)
        {
            if (object)
            {
                object->AddRef();
            }
        }
        // takes over the reference the caller hands in
        Ptr(T& object) : pObject(&object) {}
        ~Ptr()
        {
            if (pObject)
            {
                pObject->Release();
            }
        }

        T* GetPtr() const { return pObject; }
        T* operator->() const { return pObject; }
        operator T*() const { return pObject; }

        T* pObject;
    };

    namespace GFx
    {
        class MovieImpl;
        class InteractiveObject;
        class DisplayObjectBase;
        class ASString;

        // src: PDB 1.10.155 (member, copy constructor, GetIdIndex)
        class ResourceId
        {
        public:
            ResourceId(const ResourceId& source) : Id(source.Id) {}

            // the low 16 bits are the index
            unsigned int GetIdIndex() const { return Id & 0xffff; }

            unsigned long Id;
        };

        // src: PDB 1.10.155 (enum value)
        class CharacterDef
        {
        public:
            enum CharacterDefType
            {
                Unknown = 0
            };
        };

        // src: PDB 1.10.155 (members)
        struct CharacterCreateInfo
        {
            CharacterDef* pCharDef;
            uint8_t unknown008[0x10];
        };

        // src: PDB 1.10.155 (GetCharacterCreateInfo)
        class MovieDefImpl
        {
        public:
            CharacterCreateInfo GetCharacterCreateInfo(ResourceId rid);
        };

        // src: PDB 1.10.155 (members)
        class CharPosInfo
        {
        public:
            uint8_t unknown000[0x4c];
            int Depth;
            ResourceId CharacterId;
            uint8_t unknown054[0x1c];
        };

        class State
        {
        public:
            virtual ~State();
        };

        // src: PDB 1.10.155 (base, slots)
        class ASSupport : public State
        {
        public:
            virtual void unknown008();
            virtual void unknown010();
            virtual void unknown018();
            virtual DisplayObjectBase* CreateCharacterInstance(MovieImpl* movie, const CharacterCreateInfo& info,
                                                               InteractiveObject* parent, ResourceId id,
                                                               CharacterDef::CharacterDefType type = CharacterDef::Unknown) = 0;
        };

        // src: PDB 1.10.155 (members, GetASSupport, GetMovieImpl)
        class ASMovieRootBase
        {
        public:
            ASSupport* GetASSupport() const { return pASSupport; }
            MovieImpl* GetMovieImpl() const { return pMovieImpl; }

            uint8_t unknown000[0x10];
            MovieImpl* pMovieImpl;
            Ptr<ASSupport> pASSupport;
        };

        // src: PDB 1.10.155 (slots, LogError)
        template <class T>
        class LogBase
        {
        public:
            virtual ~LogBase();
            virtual bool IsVerboseActionErrors() const;

            void LogError(const char* format, ...) const;
        };

        // src: PDB 1.10.155 (bases, members, slots, IsUnloadQueuedUp, GetMovieImpl)
        class DisplayObjectBase : public RefCountWeakSupportImpl, public LogBase<DisplayObjectBase>
        {
        public:
            virtual ~DisplayObjectBase();
            virtual void unknown008();
            virtual void unknown010();
            virtual void unknown018();
            virtual void unknown020();
            virtual void unknown028();
            virtual void unknownVirtual030();
            virtual void unknown038();
            virtual void unknown040();
            virtual void unknown048();
            virtual void unknown050();
            virtual void unknown058();
            virtual void unknown060();
            virtual void unknown068();
            virtual void unknownVirtual070();
            virtual void unknown078();
            virtual void unknown080();
            virtual void unknown088();
            virtual void unknownVirtual090();
            virtual void unknown098();
            virtual void unknown0a0();
            virtual void unknown0a8();
            virtual void unknown0b0();
            virtual void unknownVirtual0b8();
            virtual void unknown0c0();
            virtual void unknown0c8();
            virtual void unknown0d0();
            virtual void unknown0d8();
            virtual void unknown0e0();
            virtual void unknown0e8();
            virtual void unknown0f0();
            virtual void unknown0f8();
            virtual void unknown100();
            virtual void unknownVirtual108();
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
            virtual void unknown1c0();
            virtual void unknown1c8();
            virtual void SetVisible(bool visible);
            virtual bool GetVisible() const;

            // a character waiting to be unloaded sits below depth -1
            bool IsUnloadQueuedUp() const { return Depth < -1; }
            MovieImpl* GetMovieImpl() const { return pASRoot->GetMovieImpl(); }

            ASMovieRootBase* pASRoot;
            ResourceId Id;
            int Depth;
            uint8_t unknown030[0x40];
        };

        // src: PDB 1.10.155 (base, layout)
        class DisplayObject : public DisplayObjectBase
        {
        public:
            uint8_t unknown070[0x20];
        };

        // src: PDB 1.10.155 (base, members)
        class InteractiveObject : public DisplayObject
        {
        public:
            uint8_t unknown090[0x20];
            Ptr<MovieDefImpl> pDefImpl;
            uint8_t unknown0b8[0x20];
        };

        // src: PDB 1.10.155 (GetCharacterAtDepth)
        class DisplayList
        {
        public:
            DisplayObjectBase* GetCharacterAtDepth(int depth, ResourceId id, unsigned __int64* index = 0) const;

            uint8_t unknown000[0x30];
        };

        // src: PDB 1.10.155 (base, members, CreateAndReplaceDisplayObject, ReplaceDisplayObject)
        class DisplayObjContainer : public InteractiveObject
        {
        public:
            virtual void CreateAndReplaceDisplayObject(const CharPosInfo& pos, const ASString& name, DisplayObjectBase** newChar);

            void ReplaceDisplayObject(const CharPosInfo& pos, DisplayObjectBase* ch, const ASString& name);

            DisplayList mDisplayList;
            uint8_t unknown108[0x8];
        };

        void DisplayObjContainer::CreateAndReplaceDisplayObject(const CharPosInfo& pos, const ASString& name,
                                                                DisplayObjectBase** newChar)
        {
            CharacterCreateInfo ccinfo = pDefImpl->GetCharacterCreateInfo(pos.CharacterId);
            if (ccinfo.pCharDef == 0)
            {
                LogError("DisplayObjContainer::ReplaceDisplayObject() - unknown cid = %d", pos.CharacterId.GetIdIndex());
                return;
            }

            // a character already at this depth hands its visibility on to the new one
            Ptr<DisplayObjectBase> existing = mDisplayList.GetCharacterAtDepth(pos.Depth, pos.CharacterId);
            int visible = -1;
            if (existing && !existing->IsUnloadQueuedUp())
            {
                visible = existing->GetVisible();
            }

            Ptr<DisplayObjectBase> character = *pASRoot->GetASSupport()->CreateCharacterInstance(GetMovieImpl(), ccinfo, this,
                                                                                                 pos.CharacterId);

            ReplaceDisplayObject(pos, character, name);

            if (visible > -1)
            {
                character->SetVisible(visible != 0);
            }

            if (newChar)
            {
                *newChar = (character.GetPtr()->GetRefCount() > 1) ? character.GetPtr() : 0;
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_DisplayObjContainer_CreateAndReplaceDisplayObject

// @f4 0x142209110  Scaleform/gfx/GFx_DisplayObjContainer.cpp:673
namespace ns_Scaleform_GFx_DisplayObjContainer_GetChildDescTree {
// Scaleform::AmpMovieObjectDesc vftable
extern const void* const Scaleform_AmpMovieObjectDesc_vftable[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    class MemoryHeap
    {
    public:
        virtual void vf00();
        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual void vf20();
        virtual void vf28();
        virtual void vf30();
        virtual void vf38();
        virtual void vf40();
        virtual void vf48();
        virtual void* Alloc(UPInt size, UPInt align);
    };

    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    class RefCountVImpl : public RefCountImplCore
    {
    public:
        RefCountVImpl() {}

        void AddRef();
        // the out-of-line release reached here has no symbol-map name
        void Scaleform_RefCountImpl_Release();
        void Release() { Scaleform_RefCountImpl_Release(); }
    };

    template <class Base, int StatType>
    class RefCountBaseStatImpl : public Base
    {
    public:
        RefCountBaseStatImpl() {}
    };

    template <class C, int StatType>
    class RefCountBase : public RefCountBaseStatImpl<RefCountVImpl, StatType>
    {
    public:
        RefCountBase() {}
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr(C& robj) : pObject(&robj) {}
        Ptr(const Ptr& src)
        {
            if (src.pObject)
                src.pObject->AddRef();
            pObject = src.pObject;
        }
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }
        C* operator->() const { return pObject; }
        operator C*() const { return pObject; }

        C* pObject;
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;
    };

    template <class T, int SID>
    struct AllocatorLH
    {
    };

    template <class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

        T* Data;
        UPInt Size;
        SizePolicy Policy;
    };

    template <class T, int SID = 2>
    class ArrayLH
    {
    public:
        ArrayLH() { Data.Data = 0; Data.Size = 0; Data.Policy.Capacity = 0; }

        UPInt GetSize() const { return Data.Size; }
        void PushBack(const T& val)
        {
            Data.ResizeNoConstruct(&Data, Data.Size + 1);
            ::new (&Data.Data[Data.Size - 1]) T(val);
        }

        ArrayDataBase<T, AllocatorLH<T, SID>, ArrayDefaultPolicy> Data;
    };

    class String
    {
    public:
        void operator=(const char* pstr);

        void* pData;
    };

    class StringLH : public String
    {
    public:
        StringLH();
        using String::operator=;
    };

    class AmpMovieObjectDesc;

    // The AmpMovieObjectDesc vftable (Scaleform_AmpMovieObjectDesc_vftable, no symbol-map name) is stored by hand right after
    // the refcount base is built, where the compiler would store the real one.
    template <>
    inline RefCountBase<AmpMovieObjectDesc, 2>::RefCountBase()
    {
        *reinterpret_cast<const void* const**>(this) = Scaleform_AmpMovieObjectDesc_vftable;
    }

    class __declspec(novtable) AmpMovieObjectDesc : public RefCountBase<AmpMovieObjectDesc, 2>
    {
    public:
        void* operator new(UPInt size, MemoryHeap* heap) { return heap->Alloc(size, 0); }
        void operator delete(void* p, MemoryHeap* heap);

        StringLH Name;
        ArrayLH<Ptr<AmpMovieObjectDesc> > Children;
    };

    namespace GFx
    {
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
            void* unk08[2];
            unsigned RefCount;
        };

        class ASString
        {
        public:
            ~ASString() { pNode->Release(); }

            const char* ToCStr() const { return pNode->pData; }

            ASStringNode* pNode;
        };

        class DisplayObject;
        class DisplayObjContainer;

        // stand-in: only the flags are reached here
        class DisplayObjectBase
        {
        public:
            enum
            {
                Mask_DisplayObject = 0x100,
                Mask_DisplayObjContainer = 0x200
            };

            bool IsDisplayObject() const { return (Flags & Mask_DisplayObject) != 0; }
            bool IsDisplayObjContainer() const { return (Flags & Mask_DisplayObjContainer) != 0; }
            DisplayObject* CharToDisplayObject() { return IsDisplayObject() ? reinterpret_cast<DisplayObject*>(this) : 0; }

            char unk00[0x6a];
            unsigned short Flags;
        };

        class DisplayObject : public DisplayObjectBase
        {
        public:
            ASString GetName() const;
        };

        struct DisplayEntry
        {
            DisplayObjectBase* pCharacter;
            void* unk08;
        };

        class DisplayList
        {
        public:
            UPInt GetCount() const { return Count; }
            DisplayObjectBase* GetDisplayObject(UPInt index) const { return Entries[index].pCharacter; }

            DisplayEntry* Entries;
            UPInt Count;
        };

        // stand-in: only the display list is reached here
        class DisplayObjContainer
        {
        public:
            void GetChildDescTree(AmpMovieObjectDesc* parent, MemoryHeap* heap) const;

            char unk00[0xd8];
            DisplayList mDisplayList;
        };

        // src: PC_PDB_2019 0x142209110
        void DisplayObjContainer::GetChildDescTree(AmpMovieObjectDesc* parent, MemoryHeap* heap) const
        {
            for (UPInt i = 0; i < mDisplayList.GetCount(); ++i)
            {
                DisplayObjectBase* pch = mDisplayList.GetDisplayObject(i);
                AmpMovieObjectDesc* childDesc = new (heap) AmpMovieObjectDesc();
                DisplayObject* pdo = pch->CharToDisplayObject();
                if (pdo)
                    childDesc->Name = pdo->GetName().ToCStr();
                else
                    childDesc->Name = "Unnamed";
                parent->Children.PushBack(*childDesc);
                if (pch->IsDisplayObjContainer())
                    reinterpret_cast<DisplayObjContainer*>(pch)->GetChildDescTree(childDesc, heap);
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_DisplayObjContainer_GetChildDescTree
