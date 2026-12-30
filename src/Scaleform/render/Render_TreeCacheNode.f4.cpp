// Functions of Scaleform/render/Render_TreeCacheNode in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x14235f690  Scaleform/render/Render_TreeCacheNode.cpp:948
#pragma push_macro("SF_NOVTABLE")
namespace ns_Scaleform_Render_TreeCacheContainer_dtor {
#define SF_NOVTABLE __declspec(novtable)

// Scaleform::Render::TreeCacheContainer vftable (unnamed in the symbol map)
extern const void* const Scaleform_Render_TreeCacheContainer_vftable[];

namespace Scaleform
{
    template <class T>
    struct ListNode
    {
        union
        {
            T* pPrev;
            void* pVoidPrev;
        };
        union
        {
            T* pNext;
            void* pVoidNext;
        };
    };

    template <class T, class B = T>
    class List
    {
    public:
        typedef T ValueType;

        ValueType* GetFirst() const { return Root.pNext; }
        bool IsNull(const ValueType* p) const { return p == (const ValueType*)&Root; }

        ListNode<B> Root;
    };

    namespace Render
    {
        class TreeCacheRoot;
        class TreeCacheContainer;

        class TreeCacheNode : public ListNode<TreeCacheNode>
        {
        public:
            virtual ~TreeCacheNode();
            virtual void vf08();
            virtual void vf10();
            virtual void HandleRemoveNode();

            TreeCacheRoot* pRoot;
            void* unk20;
            void* unk28;
            TreeCacheContainer* pParent;
            void* unk38;
            void* unk40;
            void* unk48;
            void* unk50;
            void* unk58;
            void* unk60;
            void* unk68;
        };

        struct BundleEntryRange
        {
            void* pFirst;
            void* pLast;
            int Length;
        };

        class SF_NOVTABLE TreeCacheContainer : public TreeCacheNode
        {
        public:
            virtual ~TreeCacheContainer();

            List<TreeCacheNode> Children;
            BundleEntryRange CachedChildPattern;
        };

        // src: PC_PDB_2019 0x14235f690
        TreeCacheContainer::~TreeCacheContainer()
        {
            *reinterpret_cast<const void* const**>(this) = Scaleform_Render_TreeCacheContainer_vftable;
            TreeCacheNode* p = Children.GetFirst();
            while (!Children.IsNull(p))
            {
                TreeCacheNode* next = p->pNext;
                p->pParent = 0;
                p->pPrev = 0;
                p->pNext = 0;
                if (p->pRoot)
                    p->HandleRemoveNode();
                p = next;
            }
        }
    }
}
}   // namespace ns_Scaleform_Render_TreeCacheContainer_dtor
#pragma pop_macro("SF_NOVTABLE")

// @f4 0x14235f710  Scaleform/render/Render_TreeCacheNode.cpp:2030
#pragma push_macro("SF_NOVTABLE")
namespace ns_Scaleform_Render_TreeCacheMeshBase_dtor {
#define SF_NOVTABLE __declspec(novtable)

// Scaleform::Render::TreeCacheMeshBase vftable (unnamed in the symbol map)
extern const void* const Scaleform_Render_TreeCacheMeshBase_vftable[];

namespace Scaleform
{
    class RefCountNTSImpl
    {
    public:
        void AddRef() const { RefCount++; }
        void Release() const;

        void* vfptr;
        mutable int RefCount;
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr(C* p) : pObject(p)
        {
            if (p)
                p->AddRef();
        }
        Ptr(const Ptr<C>& src)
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

    template <class T>
    struct ListNode
    {
        T* pPrev;
        T* pNext;
    };

    namespace Render
    {
        class BundleEntry;

        class Bundle : public RefCountNTSImpl
        {
        public:
            void RemoveEntry(BundleEntry* entry);
        };

        // stand-in: only the data release (slot 2) is reached here
        class SortKeyInterface
        {
        public:
            virtual void vf00();
            virtual void vf08();
            virtual void Release(void* data);
        };

        class SortKey
        {
        public:
            ~SortKey() { pImpl->Release(pData); }

            SortKeyInterface* pImpl;
            void* pData;
        };

        class BundleEntry
        {
        public:
            ~BundleEntry()
            {
                if (pBundle)
                {
                    Ptr<Bundle> bundle = pBundle;
                    bundle->RemoveEntry(this);
                }
            }

            BundleEntry* pNextPattern;
            BundleEntry* pChain;
            unsigned ChainHeight;
            SortKey Key;
            Ptr<Bundle> pBundle;
            void* unk30;
            void* unk38;
        };

        class MatrixPoolImpl
        {
        public:
            class DataHeader
            {
            public:
                void Release();
            };

            struct HMatrixHandle
            {
                DataHeader* pHeader;
            };

            class HMatrix
            {
            public:
                ~HMatrix()
                {
                    if (pHandle != &GetNullHandle())
                        pHandle->pHeader->Release();
                }

                static HMatrixHandle& GetNullHandle();

                HMatrixHandle* pHandle;
            };
        };

        class TreeCacheRoot;

        class TreeCacheNode : public ListNode<TreeCacheNode>
        {
        public:
            virtual ~TreeCacheNode();

            TreeCacheRoot* pRoot;
            void* unk20;
            void* unk28;
            void* unk30;
            void* unk38;
            void* unk40;
            void* unk48;
            void* unk50;
            void* unk58;
            void* unk60;
            void* unk68;
        };

        class SF_NOVTABLE TreeCacheMeshBase : public TreeCacheNode
        {
        public:
            virtual ~TreeCacheMeshBase();

            BundleEntry SorterShapeNode;
            MatrixPoolImpl::HMatrix M;
            void* unkB8;
        };
    }
}

// Scaleform::Render::MatrixPoolImpl::HMatrix::NullHandle
extern Scaleform::Render::MatrixPoolImpl::HMatrixHandle Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle;

namespace Scaleform
{
    namespace Render
    {
        inline MatrixPoolImpl::HMatrixHandle& MatrixPoolImpl::HMatrix::GetNullHandle()
        {
            return Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle;
        }

        // src: PC_PDB_2019 0x14235f710
        TreeCacheMeshBase::~TreeCacheMeshBase()
        {
            *reinterpret_cast<const void* const**>(this) = Scaleform_Render_TreeCacheMeshBase_vftable;
        }
    }
}
}   // namespace ns_Scaleform_Render_TreeCacheMeshBase_dtor
#pragma pop_macro("SF_NOVTABLE")
