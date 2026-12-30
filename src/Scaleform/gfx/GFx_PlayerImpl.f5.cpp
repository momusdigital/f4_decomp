// Functions of Scaleform/gfx/GFx_PlayerImpl in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <string.h>

// @f4 0x1420fbe60  Scaleform/gfx/GFx_PlayerImpl.cpp:4729
namespace ns_Scaleform_GFx_MovieImpl_AddTopmostLevelCharacter {
// src: PC_PDB_2019 0x1420fbe60 (function name, parameter name)
// src: PDB 1.10.155 (class, struct, member and layout of the stand-in types; the gaps and virtual slots are named by offset)
namespace Scaleform
{
    // src: PDB 1.10.155 (class, the non-threadsafe reference count core: the count at 0x8)
    class RefCountNTSImplCore
    {
    public:
        virtual ~RefCountNTSImplCore();

        int RefCount;
    };

    // src: PDB 1.10.155 (class, the non-threadsafe reference count base: AddRef inline, Release out of line)
    class RefCountNTSImpl : public RefCountNTSImplCore
    {
    public:
        virtual ~RefCountNTSImpl();

        void AddRef() const { const_cast<RefCountNTSImpl*>(this)->RefCount++; }
        void Release() const;
    };

    // src: PDB 1.10.155 (class, the reference count core: the volatile count at 0x8)
    class RefCountImplCore
    {
    public:
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    // src: PDB 1.10.155 (class, the reference count base)
    class RefCountImpl : public RefCountImplCore
    {
    public:
        virtual ~RefCountImpl();
    };

    class WeakPtrProxy;

    // src: PDB 1.10.155 (class, the reference count base with a weak proxy pointer at 0x10)
    class RefCountWeakSupportImpl : public RefCountNTSImpl
    {
    public:
        virtual ~RefCountWeakSupportImpl();

        WeakPtrProxy* pWeakProxy;
    };

    // src: PDB 1.10.155 (class template, the statistics wrapper of the reference count base)
    template <class ParentT, int Tag>
    class RefCountBaseStatImpl : public ParentT
    {
    public:
        virtual ~RefCountBaseStatImpl();
    };

    // src: PDB 1.10.155 (class template, the weak-supporting reference counted base)
    template <class OwnerT, int Tag>
    class RefCountBaseWeakSupport : public RefCountBaseStatImpl<RefCountWeakSupportImpl, Tag>
    {
    public:
        virtual ~RefCountBaseWeakSupport();
    };

    // src: PDB 1.10.155 (class template, the reference counted base)
    template <class OwnerT, int Tag>
    class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Tag>
    {
    public:
        virtual ~RefCountBase();
    };

    // src: PDB 1.10.155 (struct, the allocation statistics tag)
    struct AllocInfo
    {
        AllocInfo(unsigned int statId, const char*, unsigned int) : StatId(statId) {}

        unsigned int StatId;
    };

    // src: PDB 1.10.155 (class, the heap interface: the virtual Free slot at 0x60; the earlier slots are the heap's own)
    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void unknown008() = 0;
        virtual void unknown010() = 0;
        virtual void unknown018() = 0;
        virtual void unknown020() = 0;
        virtual void unknown028() = 0;
        virtual void unknown030() = 0;
        virtual void unknown038() = 0;
        virtual void unknown040() = 0;
        virtual void unknown048() = 0;
        virtual void* Alloc(size_t size, const AllocInfo* info) = 0;
        virtual void* Realloc(void* p, size_t newSize) = 0;
        virtual void Free(void* p) = 0;
    };

    // The library's global heap pointer has no name in the shared map.
    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

    // The library's Memory class wraps the global heap; its pointer has no name in the shared map.
    class Memory
    {
    public:
        static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
        static void* Realloc(void* p, size_t newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
        static void* AllocInHeap(MemoryHeap* pheap, size_t size, const AllocInfo& info) { return pheap->Alloc(size, &info); }
    };

    // src: PDB 1.10.155 (class template, the smart pointer)
    template <class ObjT>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        Ptr(ObjT* pobj)
        {
            if (pobj)
                pobj->AddRef();
            pObject = pobj;
        }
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

        ObjT* GetPtr() const { return pObject; }
        operator ObjT*() const { return pObject; }
        ObjT* operator->() const { return pObject; }

        ObjT* pObject;
    };

    // src: PDB 1.10.155 (struct, the array policy: the capacity member)
    struct ArrayDefaultPolicy
    {
        ArrayDefaultPolicy() : Capacity(0) {}
        ArrayDefaultPolicy(const ArrayDefaultPolicy&) : Capacity(0) {}

        size_t GetMinCapacity() const { return 0; }
        size_t GetGranularity() const { return 4; }
        bool NeverShrinking() const { return 0; }

        size_t GetCapacity() const { return Capacity; }
        void SetCapacity(size_t capacity) { Capacity = capacity; }

    private:
        size_t Capacity;
    };

    // src: PDB 1.10.155 (class template, the dynamic-heap allocator base: Free goes to the global heap)
    template <int Tag>
    class AllocatorBaseDH
    {
    public:
        enum { StatId = Tag };

        static void* Alloc(const void* pheap, size_t size, const char*, unsigned)
        {
            return Memory::AllocInHeap((MemoryHeap*)pheap, size, AllocInfo(StatId, 0, 0));
        }

        static void* Realloc(void* p, size_t newSize, const char*, unsigned)
        {
            return Memory::Realloc(p, newSize);
        }

        static void Free(void* p) { Memory::Free(p); }
    };

    // src: PDB 1.10.155 (class template, the local-heap allocator base: Free goes to the global heap)
    template <int Tag>
    class AllocatorBaseLH
    {
    public:
        enum { StatId = Tag };

        static void* Alloc(const void* pheap, size_t size, const char*, unsigned);

        static void* Realloc(void* p, size_t newSize, const char*, unsigned)
        {
            return Memory::Realloc(p, newSize);
        }

        static void Free(void* p) { Memory::Free(p); }
    };

    // src: PDB 1.10.155 (class template, construction and destruction of movable objects)
    template <class ElemT>
    class ConstructorMov
    {
    public:
        static void Construct(void* p) { ::new (p) ElemT; }

        static void Construct(void* p, const ElemT& source) { ::new (p) ElemT(source); }

        static void ConstructArray(void* p, size_t count)
        {
            for (size_t i = 0; i < count; ++i)
                Construct(static_cast<ElemT*>(p) + i);
        }

        static void Destruct(ElemT* p) { p->~ElemT(); }

        static void DestructArray(ElemT* p, size_t count)
        {
            p += count - 1;
            for (size_t i = 0; i < count; ++i, --p)
                p->~ElemT();
        }

        static void CopyArrayBackward(ElemT* dst, const ElemT* src, size_t count)
        {
            memmove(dst, src, count * sizeof(ElemT));
        }

        static bool IsMovable() { return true; }
    };

    // src: PDB 1.10.155 (struct template, the dynamic-heap allocator of movable objects)
    template <class ElemT, int Tag>
    struct AllocatorDH : AllocatorBaseDH<Tag>, ConstructorMov<ElemT>
    {
    };

    // src: PDB 1.10.155 (struct template, the local-heap allocator of movable objects)
    template <class ElemT, int Tag>
    struct AllocatorLH : AllocatorBaseLH<Tag>, ConstructorMov<ElemT>
    {
    };

    // src: PDB 1.10.155 (struct template, the array data base: Data, Size and Policy)
    template <class ElemT, class AllocT, class PolicyT>
    struct ArrayDataBase
    {
        typedef ElemT ValueType;
        typedef AllocT AllocatorType;
        typedef PolicyT SizePolicyType;

        ArrayDataBase() : Data(0), Size(0), Policy() {}

        ~ArrayDataBase()
        {
            AllocT::DestructArray(Data, Size);
            AllocT::Free(Data);
        }

        size_t GetCapacity() const { return Policy.GetCapacity(); }

        void Reserve(const void* pheapAddr, size_t newCapacity)
        {
            if (Policy.NeverShrinking() && newCapacity < GetCapacity())
                return;

            if (newCapacity < Policy.GetMinCapacity())
                newCapacity = Policy.GetMinCapacity();

            if (newCapacity == 0)
            {
                if (Data)
                {
                    AllocT::Free(Data);
                    Data = 0;
                }
                Policy.SetCapacity(0);
            }
            else
            {
                size_t gran = Policy.GetGranularity();
                newCapacity = (newCapacity + gran - 1) / gran * gran;
                if (Data)
                {
                    if (AllocT::IsMovable())
                    {
                        Data = (ElemT*)AllocT::Realloc(Data, sizeof(ElemT) * newCapacity, "", 0);
                    }
                    else
                    {
                        ElemT* newData = (ElemT*)AllocT::Alloc(pheapAddr, sizeof(ElemT) * newCapacity, "", 0);
                        size_t i, s;
                        s = (Size < newCapacity) ? Size : newCapacity;
                        for (i = 0; i < s; ++i)
                        {
                            AllocT::Construct(&newData[i], Data[i]);
                            AllocT::Destruct(&Data[i]);
                        }
                        for (i = s; i < Size; ++i)
                        {
                            AllocT::Destruct(&Data[i]);
                        }
                        AllocT::Free(Data);
                        Data = newData;
                    }
                }
                else
                {
                    Data = (ElemT*)AllocT::Alloc(pheapAddr, sizeof(ElemT) * newCapacity, "", 0);
                }
                Policy.SetCapacity(newCapacity);
            }
        }

        void ResizeNoConstruct(const void* pheapAddr, size_t newSize)
        {
            size_t oldSize = Size;

            if (newSize < oldSize)
            {
                AllocT::DestructArray(Data + newSize, oldSize - newSize);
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

        ElemT* Data;
        size_t Size;
        PolicyT Policy;
    };

    // src: PDB 1.10.155 (struct template, the general array data: Resize constructs the new elements)
    template <class ElemT, class AllocT, class PolicyT>
    struct ArrayData : ArrayDataBase<ElemT, AllocT, PolicyT>
    {
        typedef ArrayDataBase<ElemT, AllocT, PolicyT> BaseType;

        void Resize(size_t newSize)
        {
            size_t oldSize = this->Size;
            BaseType::ResizeNoConstruct(this, newSize);
            if (newSize > oldSize)
                AllocT::ConstructArray(this->Data + oldSize, newSize - oldSize);
        }
    };

    // src: PDB 1.10.155 (struct template, the array data with a heap pointer)
    template <class ElemT, class AllocT, class PolicyT>
    struct ArrayDataDH : ArrayDataBase<ElemT, AllocT, PolicyT>
    {
        typedef ArrayDataBase<ElemT, AllocT, PolicyT> BaseType;

        ArrayDataDH(MemoryHeap* heap) : BaseType(), pHeap(heap) {}

        void Resize(size_t newSize)
        {
            size_t oldSize = this->Size;
            BaseType::ResizeNoConstruct(pHeap, newSize);
            if (newSize > oldSize)
                AllocT::ConstructArray(this->Data + oldSize, newSize - oldSize);
        }

        void PushBack(const ElemT& val)
        {
            BaseType::ResizeNoConstruct(pHeap, this->Size + 1);
            AllocT::Construct(this->Data + this->Size - 1, val);
        }

        const MemoryHeap* pHeap;
    };

    // src: PDB 1.10.155 (class template, the resizable array over its data)
    template <class ArrayDataT>
    class ArrayBase
    {
    public:
        typedef typename ArrayDataT::ValueType ValueType;
        typedef typename ArrayDataT::AllocatorType AllocatorType;

        ArrayBase() : Data() {}
        ArrayBase(MemoryHeap* heap) : Data(heap) {}

        size_t GetSize() const { return Data.Size; }

        void Resize(size_t newSize) { Data.Resize(newSize); }

        void PushBack(const ValueType& val) { Data.PushBack(val); }

        ValueType& operator[](size_t index) { return Data.Data[index]; }

        void InsertAt(size_t index, const ValueType& val = ValueType())
        {
            Data.Resize(Data.Size + 1);
            if (index < Data.Size - 1)
            {
                AllocatorType::CopyArrayBackward(Data.Data + index + 1, Data.Data + index, Data.Size - 1 - index);
            }
            AllocatorType::Construct(Data.Data + index, val);
        }

        ArrayDataT Data;
    };

    // src: PDB 1.10.155 (class template, the local-heap array)
    template <class ElemT, int Tag, class PolicyT>
    class ArrayLH : public ArrayBase<ArrayData<ElemT, AllocatorLH<ElemT, Tag>, PolicyT> >
    {
    };

    // src: PDB 1.10.155 (class template, the dynamic-heap array: constructed over a heap)
    template <class ElemT, int Tag, class PolicyT>
    class ArrayDH : public ArrayBase<ArrayDataDH<ElemT, AllocatorDH<ElemT, Tag>, PolicyT> >
    {
    public:
        ArrayDH(MemoryHeap* heap) : ArrayBase<ArrayDataDH<ElemT, AllocatorDH<ElemT, Tag>, PolicyT> >(heap) {}
    };

    namespace Render
    {
        class EntryData;
        class TreeCacheNode;

        // src: PDB 1.10.155 (class, the render context: only the entry type is used)
        class ContextImpl
        {
        public:
            // src: PDB 1.10.155 (class, the render tree entry: the count at 0x8)
            class Entry
            {
            public:
                // src: PDB 1.10.155 (struct, the propagation list node: opaque, 0x10 bytes)
                struct PropagateNode
                {
                    unsigned char unknown000[0x10];
                };

                void AddRef() { RefCount++; }
                void Release()
                {
                    if (--RefCount == 0)
                        destroyHelper();
                }

                Entry* pPrev;
                unsigned __int64 RefCount;
                EntryData* pNative;
                TreeCacheNode* pRenderer;
                Entry* pParent;
                PropagateNode PNode;

            protected:
                void destroyHelper();
            };
        };

        // src: PDB 1.10.155 (class, the render tree node)
        class TreeNode : public ContextImpl::Entry
        {
        };

        // src: PDB 1.10.155 (class, the render tree container)
        class TreeContainer : public TreeNode
        {
        public:
            bool Insert(unsigned __int64 index, TreeNode* pnode);
        };
    }

    namespace GFx
    {
        class ASMovieRootBase;
        class CharacterHandle;
        class MovieDefImpl;
        class TimelineDef;
        class DrawingContext;
        class MovieDefRootNode;
        class InteractiveObject;
        class Sprite;

        // src: PDB 1.10.155 (class, the resource id: one 32-bit value)
        class ResourceId
        {
        public:
            unsigned int Id;
        };

        // src: PDB 1.10.155 (class template, the log base: the log interface pointer slot)
        template <class OwnerT>
        class LogBase
        {
        public:
            virtual ~LogBase();
        };

        // src: PDB 1.10.155 (class, the display object base: parent at 0x38, Flags at 0x6a)
        class DisplayObjectBase : public RefCountBaseWeakSupport<DisplayObjectBase, 322>, public LogBase<DisplayObjectBase>
        {
        public:
            struct GeomDataType;
            struct PerspectiveDataType;
            struct IndirectTransformDataType;

            enum
            {
                Mask_Sprite = 0x400
            };

            virtual ~DisplayObjectBase();

            InteractiveObject* GetParent() const { return pParent; }
            int GetDepth() const { return Depth; }
            bool IsSprite() const { return (Flags & Mask_Sprite) != 0; }

            Sprite* CharToSprite();
            Sprite* CharToSprite_Unsafe() { return (Sprite*)this; }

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

        protected:
            friend class MovieImpl;

            Ptr<Render::TreeNode> SetIndirectTransform(Render::TreeNode* pnode);
        };

        // src: PDB 1.10.155 (class, the display object)
        class DisplayObject : public DisplayObjectBase
        {
        public:
            struct ScrollRectInfo;

            virtual ~DisplayObject();

            Ptr<CharacterHandle> pNameHandle;
            DisplayObject* pMaskCharacter;
            ScrollRectInfo* pScrollRect;
            unsigned short Flags;
        };

        // src: PDB 1.10.155 (class, the interactive object)
        class InteractiveObject : public DisplayObject
        {
        public:
            virtual ~InteractiveObject();

            InteractiveObject* pPlayNext;
            InteractiveObject* pPlayPrev;
            InteractiveObject* pPlayNextOpt;
            InteractiveObject* pPlayPrevOpt;
            Ptr<MovieDefImpl> pDefImpl;
            unsigned long Flags;
            short TabIndex;
            unsigned short FocusGroupMask;
            unsigned char RollOverCnt;
            void (*pDisplayCallback)(void*);
            void* DisplayCallbackUserPtr;
        };

        // src: PDB 1.10.155 (class, the display list of a container: opaque, 0x30 bytes)
        class DisplayList
        {
        public:
            unsigned char unknown000[0x30];
        };

        // src: PDB 1.10.155 (class, the container display object)
        class DisplayObjContainer : public InteractiveObject
        {
        public:
            virtual ~DisplayObjContainer();

            DisplayList mDisplayList;
            MovieDefRootNode* pRootNode;
        };

        // src: PDB 1.10.155 (enum, the play state of a timeline)
        enum PlayState
        {
            State_Playing = 0,
            State_Stopped = 1
        };

        // src: PDB 1.10.155 (class, the three-way boolean: one byte)
        class Bool3W
        {
        public:
            unsigned char Value;
        };

        // src: PDB 1.10.155 (class, the sprite: IsLevelMovie and GetLevel are plain members)
        class Sprite : public DisplayObjContainer
        {
        public:
            virtual ~Sprite();

            enum MouseState
            {
                UP = 0,
                DOWN = 1,
                OVER = 2
            };

            bool IsLevelMovie() const;
            int GetLevel() const;

            Ptr<TimelineDef> pDef;
            PlayState PlayStatePriv;
            unsigned int CurrentFrame;
            Ptr<DrawingContext> pDrawingAPI;
            Ptr<CharacterHandle> pHitAreaHandle;
            Sprite* pHitAreaHolder;
            unsigned char Flags;
            Bool3W FocusEnabled;
            MouseState MouseStatePriv;
        };

        // src: PDB 1.10.155 (DisplayObjectBase::CharToSprite: the object as a sprite when it is one, else null)
        inline Sprite* DisplayObjectBase::CharToSprite()
        {
            return IsSprite() ? (Sprite*)this : 0;
        }

        // src: PDB 1.10.155 (class, the file type constants base of the state bag: empty)
        class FileTypeConstants
        {
        };

        // src: PDB 1.10.155 (class, the state bag interface)
        class StateBag : public FileTypeConstants
        {
        public:
            virtual StateBag* GetStateBagImpl() const;
            virtual ~StateBag();
        };

        // src: PDB 1.10.155 (class, the movie: reference counted base, the state bag base at 0x10, the script root at 0x18)
        class Movie : public RefCountBase<Movie, 327>, public StateBag
        {
        public:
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

            Ptr<ASMovieRootBase> pASMovieRoot;
        };

        // src: PDB 1.10.155 (class, the movie implementation: the top-most root at 0x98 and the top-most level characters at 0x2900)
        class MovieImpl : public Movie
        {
        public:
            virtual MemoryHeap* GetHeap() const;

            void AddTopmostLevelCharacter(InteractiveObject* pch);

            unsigned char unknown020[0x98 - 0x20];
            Ptr<Render::TreeContainer> pTopMostRoot;
            unsigned char unknown0a0[0x2900 - 0xa0];
            ArrayLH<Ptr<InteractiveObject>, 327, ArrayDefaultPolicy> TopmostLevelCharacters;
        };

        // src: PC_PDB_2019 0x1420fbe60 (function name)
        void MovieImpl::AddTopmostLevelCharacter(InteractiveObject* pch)
        {
            if (pch->IsSprite() && pch->CharToSprite()->IsLevelMovie())
                return;

            size_t insertPos = 0;
            if (TopmostLevelCharacters.GetSize() > 0)
            {
                ArrayDH<DisplayObject*, 2, ArrayDefaultPolicy> chParents(GetHeap());
                ArrayDH<DisplayObject*, 2, ArrayDefaultPolicy> curParents(GetHeap());

                InteractiveObject* pchTopPar = 0;
                for (InteractiveObject* ppar = pch; ppar; ppar = ppar->GetParent())
                {
                    chParents.PushBack(ppar);
                    pchTopPar = ppar;
                }

                for (size_t n = TopmostLevelCharacters.GetSize(); insertPos < n; ++insertPos)
                {
                    if (TopmostLevelCharacters[insertPos] == pch)
                        return;

                    curParents.Resize(0);
                    InteractiveObject* pcurTopPar = 0;
                    for (InteractiveObject* ppar = TopmostLevelCharacters[insertPos]; ppar; ppar = ppar->GetParent())
                    {
                        curParents.PushBack(ppar);
                        pcurTopPar = ppar;
                    }

                    if (pcurTopPar == pchTopPar)
                    {
                        ptrdiff_t chParIdx = (ptrdiff_t)chParents.GetSize() - 1;
                        ptrdiff_t curParIdx = (ptrdiff_t)curParents.GetSize() - 1;
                        bool found = false, cancelIteration = false;
                        for (; chParIdx >= 0 && curParIdx >= 0; --chParIdx, --curParIdx)
                        {
                            if (chParents[chParIdx] != curParents[curParIdx])
                            {
                                if (chParents[chParIdx]->GetDepth() < curParents[curParIdx]->GetDepth())
                                    found = true;
                                else
                                    cancelIteration = true;
                                break;
                            }
                        }
                        if (found)
                            break;
                        else if (cancelIteration)
                            continue;
                    }
                    else
                    {
                        if (pcurTopPar->CharToSprite_Unsafe()->GetLevel() > pchTopPar->CharToSprite_Unsafe()->GetLevel())
                            break;
                    }
                }
            }
            TopmostLevelCharacters.InsertAt(insertPos, pch);

            Ptr<Render::TreeNode> node = pch->SetIndirectTransform(pTopMostRoot);
            if (node)
                pTopMostRoot->Insert(insertPos, node);
        }
    }
}
}   // namespace ns_Scaleform_GFx_MovieImpl_AddTopmostLevelCharacter

// @f4 0x142107270  Scaleform/gfx/GFx_PlayerImpl.cpp:3407
namespace ns_Scaleform_GFx_MovieImpl_ReleaseLevelMovie {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_PlayerImpl.cpp:3361 (MovieImpl::ReleaseLevelMovie)
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_PlayerImpl.cpp:2255 (MovieImpl::StopAllDrags, inlined),
//      Src/GFx/GFx_PlayerImpl.h:1279 (MovieLevels), Src/GFx/GFx_PlayerImpl.h:324 (LevelInfo),
//      Src/Kernel/SF_Array.h:575 (ArrayBase::RemoveAt), Src/Kernel/SF_Array.h:173 (ArrayDataBase::ResizeNoConstruct),
//      Src/Kernel/SF_RefCount.h:364 (Ptr), Src/Kernel/SF_RefCount.h:166 (RefCountNTSImpl)
// src: PC_PDB_2019 0x142107270

namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef __int64          SPInt;
typedef unsigned long    UInt32;

class MemoryHeap;

// Src/Kernel/SF_RefCount.h:103 (RefCountNTSImplCore) and :166 (RefCountNTSImpl).
// The refcount field sits at offset 0x8 (behind the vtable pointer); AddRef is
// inline, Release is the shared out-of-line RefCountNTSImpl::Release.
class RefCountNTSImpl
{
public:
    void AddRef() const { RefCount++; }
    void Release() const;
    virtual ~RefCountNTSImpl();
protected:
    mutable int RefCount;
    mutable void* pWeakProxy;
};

enum PickType { PickValue };

template<typename T>
class Pickable
{
public:
    Pickable(T* v) : pV(v) {}
    T* GetPtr() const { return pV; }
private:
    T* pV;
};

// Src/Kernel/SF_RefCount.h:364 (Ptr)
template<class C>
class Ptr
{
protected:
    C* pObject;
public:
    Ptr() : pObject(0) {}
    Ptr(C& robj) : pObject(&robj) {}
    Ptr(Pickable<C> v) : pObject(v.GetPtr()) {}
    Ptr(Ptr<C>& other, PickType) : pObject(other.pObject)
    {
        other.pObject = 0;
    }
    Ptr(C* pobj)
    {
        if (pobj) pobj->AddRef();
        pObject = pobj;
    }
    Ptr(const Ptr<C>& src)
    {
        if (src.pObject) src.pObject->AddRef();
        pObject = src.pObject;
    }
    ~Ptr()
    {
        if (pObject) pObject->Release();
    }
    const Ptr<C>& operator = (C* psrc)
    {
        if (psrc) psrc->AddRef();
        if (pObject) pObject->Release();
        pObject = psrc;
        return *this;
    }
    const Ptr<C>& operator = (C& src)
    {
        if (pObject) pObject->Release();
        pObject = &src;
        return *this;
    }
    Ptr<C>& operator = (Pickable<C> src)
    {
        return Pick(src);
    }
    template<class R>
    Ptr<C>& SetPtr(const Ptr<R>& src)
    {
        if (src) src->AddRef();
        if (pObject) pObject->Release();
        pObject = src;
        return *this;
    }
    Ptr<C>& SetPtr(const Ptr<C>& src)
    {
        if (src) src->AddRef();
        if (pObject) pObject->Release();
        pObject = src;
        return *this;
    }
    void NullWithoutRelease() { pObject = 0; }
    void Clear()
    {
        if (pObject) pObject->Release();
        pObject = 0;
    }
    C*& GetRawRef() { return pObject; }
    C* GetPtr() const { return pObject; }
    C& operator * () const { return *pObject; }
    C* operator -> () const { return pObject; }
    operator C* () const { return pObject; }
    Ptr<C>& Pick(Ptr<C>& other)
    {
        if (&other != this)
        {
            if (pObject) pObject->Release();
            pObject = other.pObject;
            other.pObject = 0;
        }
        return *this;
    }
};

// Src/Kernel/SF_Array.h:33 (ArrayDefaultPolicy)
struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    ArrayDefaultPolicy(const ArrayDefaultPolicy&) : Capacity(0) {}
    UPInt GetMinCapacity() const { return 0; }
    UPInt GetGranularity() const { return 4; }
    bool  NeverShrinking() const { return 0; }
    UPInt GetCapacity() const { return Capacity; }
    void  SetCapacity(UPInt capacity) { Capacity = capacity; }
private:
    UPInt Capacity;
};

// Src/Kernel/SF_Allocator.h (AllocatorLH) -- only the statics the array ops use.
enum { StatMV_Other_Mem = 327 };
enum { Stat_Default_Mem = 2 };

template<class C, int SID>
struct AllocatorLH
{
    enum { StatId = SID };
    static void Destruct(void* p) { ((C*)p)->~C(); }
    static void DestructArray(C* p, UPInt n)
    {
        for (UPInt i = 0; i < n; ++i)
            (p + i)->~C();
    }
    static void CopyArrayForward(void* dest, const void* src, UPInt n)
    {
        memmove(dest, src, n * sizeof(C));
    }
};

// Src/Kernel/SF_Array.h:78 (ArrayDataBase)
template<class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    typedef T ValueType;
    typedef Allocator AllocatorType;
    typedef SizePolicy SizePolicyType;
    T*          Data;
    UPInt       Size;
    SizePolicy  Policy;
    void        Reserve(const void* pheapAddr, UPInt newCapacity);
    void        ResizeNoConstruct(const void* pheapAddr, UPInt newSize);
};

// Src/Kernel/SF_Array.h:208 (ArrayData)
template<class T, class Allocator, class SizePolicy>
struct ArrayData : public ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;
    void Resize(UPInt newSize)
    {
        this->ResizeNoConstruct(this, newSize);
    }
    void PushBack(const T& val);
};

// Src/Kernel/SF_Array.h:418 (ArrayBase)
template<class ArrayData>
class ArrayBase
{
public:
    typedef typename ArrayData::ValueType ValueType;
    ArrayData Data;
    UPInt   GetSize() const { return Data.Size; }
    ValueType& operator [] (UPInt index) { return Data.Data[index]; }
    const ValueType& operator [] (UPInt index) const { return Data.Data[index]; }
    void    Clear() { Data.Resize(0); }
    void    RemoveAt(UPInt index)
    {
        if (Data.Size == 1)
        {
            Clear();
        }
        else
        {
            ArrayData::AllocatorType::Destruct(Data.Data + index);
            ArrayData::AllocatorType::CopyArrayForward(
                Data.Data + index,
                Data.Data + index + 1,
                Data.Size - 1 - index);
            --Data.Size;
        }
    }
};

} // namespace Scaleform

namespace Scaleform { namespace Render {

class TreeNode
{
    char pad_00[0x20];
public:
    TreeNode* pParent;
};

class TreeContainer : public TreeNode
{
public:
    UPInt GetSize() const;
    void  Remove(UPInt index, UPInt count);
};

} } // namespace Scaleform::Render

namespace Scaleform { namespace GFx {

class InteractiveObject;

// Src/GFx/GFx_Types.h:121 (G_SetFlag)
template <UInt32 mask>
inline void G_SetFlag(UInt32& pvalue, bool state)
{
    (state) ? (pvalue |= mask) : (pvalue &= (~mask));
}

// DoActions is vtable slot 7 (offset 0x38) in the game's MovieRoot layout.
class MovieRoot
{
public:
    virtual void vt_000();
    virtual void vt_001();
    virtual void vt_002();
    virtual void vt_003();
    virtual void vt_004();
    virtual void vt_005();
    virtual void vt_006();
    virtual void DoActions();
};

// Vtable slot positions are taken from the game's image: ForceShutdown is slot 60
// (offset 0x1e0) and OnEventUnload is slot 75 (offset 0x258). The refcount field
// sits at offset 0x8 (AddRef inline), the vtable pointer at 0. The leading slots
// are the inherited DisplayObject/DisplayObjectBase interface, kept anonymous.
// GetRenderNode is declared on DisplayObjectBase (Src/GFx/GFx_DisplayObject.h:523).
class DisplayObjectBase : public RefCountNTSImpl
{
public:
    virtual void vt_002(); virtual void vt_003(); virtual void vt_003b();
    virtual void vt_004(); virtual void vt_005(); virtual void vt_006(); virtual void vt_007();
    virtual void vt_008(); virtual void vt_009(); virtual void vt_010(); virtual void vt_011();
    virtual void vt_012(); virtual void vt_013(); virtual void vt_014(); virtual void vt_015();
    virtual void vt_016(); virtual void vt_017(); virtual void vt_018(); virtual void vt_019();
    virtual void vt_020(); virtual void vt_021(); virtual void vt_022(); virtual void vt_023();
    virtual void vt_024(); virtual void vt_025(); virtual void vt_026(); virtual void vt_027();
    virtual void vt_028(); virtual void vt_029(); virtual void vt_030(); virtual void vt_031();
    virtual void vt_032(); virtual void vt_033(); virtual void vt_034(); virtual void vt_035();
    virtual void vt_036(); virtual void vt_037(); virtual void vt_038(); virtual void vt_039();
    virtual void vt_040(); virtual void vt_041(); virtual void vt_042(); virtual void vt_043();
    virtual void vt_044(); virtual void vt_045(); virtual void vt_046(); virtual void vt_047();
    virtual void vt_048(); virtual void vt_049(); virtual void vt_050(); virtual void vt_051();
    virtual void vt_052(); virtual void vt_053(); virtual void vt_054(); virtual void vt_055();
    virtual void vt_056(); virtual void vt_057(); virtual void vt_058(); virtual void vt_059();
    virtual void ForceShutdown();
    virtual void vt_061(); virtual void vt_062(); virtual void vt_063(); virtual void vt_064();
    virtual void vt_065(); virtual void vt_066(); virtual void vt_067(); virtual void vt_068();
    virtual void vt_069(); virtual void vt_070(); virtual void vt_071(); virtual void vt_072();
    virtual void vt_073(); virtual void vt_074();
    virtual void OnEventUnload();

    Render::TreeNode* GetRenderNode() const;
};

class InteractiveObject : public DisplayObjectBase
{
};

class MovieImpl
{
public:
    struct LevelInfo
    {
        int                     Level;
        Ptr<InteractiveObject>  pSprite;
    };
    typedef ArrayDefaultPolicy                                   LevelPolicy;
    typedef ArrayData<LevelInfo, AllocatorLH<LevelInfo, StatMV_Other_Mem>, LevelPolicy> LevelArrayData;
    typedef ArrayBase<LevelArrayData>                            LevelArray;

    bool ReleaseLevelMovie(int level);
    void ShutdownTimers();

    char pad_00_18[0x18];
    MovieRoot*                  pASMovieRoot;            // 0x18
    char pad_20_50[0x30];
    InteractiveObject*          pMainMovie;              // 0x50
    LevelArray                  MovieLevels;             // 0x58
    char pad_70_25c[0x1ec];
    float                       FrameTime;               // 0x25c
    char pad_260_28c8[0x2668];
    InteractiveObject*          Drag0_pCharacter;        // 0x28c8
    InteractiveObject*          Drag0_pTopmostEntity;    // 0x28d0
    char pad_28d8_28f4[0x1c];
    unsigned                    Drag1_MouseIndex;        // 0x28f4
    char pad_28f8_2f80[0x688];
    UInt32                      Flags;                   // 0x2f80
};

bool MovieImpl::ReleaseLevelMovie(int level)
{
    if (level == 0)
    {
        // StopAllDrags() (inlined)
        Drag0_pCharacter     = 0;
        Drag0_pTopmostEntity = 0;
        Drag1_MouseIndex     = ~0u;

        ShutdownTimers();

        Ptr<InteractiveObject> level0 = (MovieLevels.GetSize()) ?
            MovieLevels[0].pSprite.GetPtr() :
            0;

        while (MovieLevels.GetSize())
        {
            InteractiveObject* plevel = MovieLevels[MovieLevels.GetSize() - 1].pSprite;
            plevel->OnEventUnload();
            pASMovieRoot->DoActions();
            plevel->ForceShutdown();
            MovieLevels.RemoveAt(MovieLevels.GetSize() - 1);
        }

        Render::TreeNode* treeNode = level0->GetRenderNode();
        if (treeNode)
        {
            Render::TreeContainer* parentNode = static_cast<Render::TreeContainer*>(treeNode->pParent);
            if (parentNode)
            {
                parentNode->Remove(0, parentNode->GetSize());
            }
        }
        level0 = 0;

        pMainMovie = 0;
        FrameTime  = 1.0f / 12.0f;
        G_SetFlag<0x100>(Flags, true);

        return 1;
    }

    for (unsigned i = 0; i < MovieLevels.GetSize(); i++)
    {
        if (MovieLevels[i].Level == level)
        {
            Ptr<InteractiveObject> plevel = MovieLevels[i].pSprite;

            plevel->OnEventUnload();
            pASMovieRoot->DoActions();
            plevel->ForceShutdown();

            MovieLevels.RemoveAt(i);

            G_SetFlag<0x100>(Flags, true);

            Render::TreeNode* treeNode = plevel->GetRenderNode();
            if (treeNode)
            {
                Render::TreeContainer* parentNode = static_cast<Render::TreeContainer*>(treeNode->pParent);
                if (parentNode)
                {
                    parentNode->Remove(i, 1);
                }
            }
            return 1;
        }
    }
    return 0;
}

} } // namespace Scaleform::GFx
}   // namespace ns_Scaleform_GFx_MovieImpl_ReleaseLevelMovie
