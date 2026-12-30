// Functions of Scaleform/render/Render_TreeCacheText in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x1424583b0  Scaleform/render/Render_TreeCacheText.cpp:252
// src: PC_PDB_2019 0x1424583b0 (function name, class names)
// src: PDB 1.10.155 (members, parameter and helper names, layouts, base classes, template arguments, virtual slots, enum values)
namespace Scaleform
{
    // src: PDB 1.10.155 (slot 0, member, AddRef, Release)
    class RefCountNTSImpl
    {
    public:
        virtual ~RefCountNTSImpl();

        void AddRef() const { RefCount++; }
        void Release() const;

        mutable int RefCount;
    };

    // src: PDB 1.10.155 (member, constructor, destructor, operator->, GetPtr, Clear)
    template <class T>
    class Ptr
    {
    public:
        Ptr(const Ptr& src)
        {
            if (src.pObject)
            {
                src.pObject->AddRef();
            }
            pObject = src.pObject;
        }
        ~Ptr()
        {
            if (pObject)
            {
                pObject->Release();
            }
        }

        T* operator->() const { return pObject; }
        T* GetPtr() const { return pObject; }
        operator T*() const { return pObject; }

        void Clear()
        {
            if (pObject)
            {
                pObject->Release();
            }
            pObject = 0;
        }

        T* pObject;
    };

    namespace Render
    {
        class BundleEntry;

        // src: PDB 1.10.155 (enum value)
        enum SortKeyTextType
        {
            SortKeyText = 0
        };

        // src: PDB 1.10.155 (slots)
        class SortKeyInterface
        {
        public:
            virtual ~SortKeyInterface();
            virtual void AddRef(void* data);
            virtual void Release(void* data);
        };

        // src: PDB 1.10.155 (members, constructor, destructor, operator=, addRef, release)
        class SortKey
        {
        public:
            SortKey(SortKeyTextType type, bool is3D);
            ~SortKey() { release(); }

            SortKey& operator=(const SortKey& src)
            {
                src.addRef();
                release();
                pImpl = src.pImpl;
                Data = src.Data;
                return *this;
            }

            void addRef() const { pImpl->AddRef(Data); }
            void release() { pImpl->Release(Data); }

            SortKeyInterface* pImpl;
            void* Data;
        };

        // src: PDB 1.10.155 (base, slots, RemoveEntry)
        class Bundle : public RefCountNTSImpl
        {
        public:
            virtual void unknown008();
            virtual void unknown010();
            virtual void UpdateMesh(BundleEntry* entry);

            void RemoveEntry(BundleEntry* entry);
        };

        // src: PDB 1.10.155 (members, ClearBundle, clearBundlePtr)
        class BundleEntry
        {
        public:
            void ClearBundle()
            {
                if (pBundle)
                {
                    // the bundle stays alive while the entry leaves it
                    Ptr<Bundle> oldBundle = pBundle;
                    oldBundle->RemoveEntry(this);
                }
                clearBundlePtr();
            }
            void clearBundlePtr()
            {
                pBundle.Clear();
                IndexHint = 0;
            }

            uint8_t unknown000[0x12];
            unsigned short IndexHint;
            uint8_t unknown014[0x4];
            SortKey Key;
            Ptr<Bundle> pBundle;
            uint8_t unknown030[0x10];
        };

        // src: PDB 1.10.155 (Clear)
        class TextMeshProvider
        {
        public:
            void Clear();
        };

        // src: PDB 1.10.155 (slot 0, member)
        class TreeCacheMeshBase
        {
        public:
            virtual ~TreeCacheMeshBase();

            uint8_t unknown008[0x68];
            BundleEntry SorterShapeNode;
        };

        // src: PDB 1.10.155 (base, members, propagate3DFlag)
        class TreeCacheText : public TreeCacheMeshBase
        {
        public:
            uint8_t unknown0b0[0x10];
            TextMeshProvider TMProvider;

        protected:
            virtual void propagate3DFlag(unsigned int parent3D);
        };

        void TreeCacheText::propagate3DFlag(unsigned int parent3D)
        {
            // re-sort the text as 3D or not (0x200: the parent's 3D flag)
            SorterShapeNode.ClearBundle();
            SorterShapeNode.Key = SortKey(SortKeyText, (parent3D & 0x200) != 0);
            Bundle* bundle = SorterShapeNode.pBundle.GetPtr();
            if (bundle)
            {
                bundle->UpdateMesh(&SorterShapeNode);
            }
            TMProvider.Clear();
        }
    }
}
