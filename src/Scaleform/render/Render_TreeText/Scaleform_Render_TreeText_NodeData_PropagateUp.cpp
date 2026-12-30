#include "f4_common.h"
#include <new>

// src: PC_PDB_2019 0x1423f2ad0 (function name, parameter name)
// src: PDB 1.10.155 (class, struct, member and layout of the stand-in types; the gaps are named by offset)
// Written after the Scaleform GFx 4.3 source (TreeText::NodeData::PropagateUp), in our own words.
namespace Scaleform
{
    typedef size_t UPInt;

    // src: PDB 1.10.155 (struct, the allocation request's statistics id)
    struct AllocInfo
    {
        explicit AllocInfo(unsigned statId) : StatId(statId) {}

        unsigned StatId;
    };

    // src: PDB 1.10.155 (class and its virtual slots; the slots before Realloc are named by their vtable offset)
    class MemoryHeap
    {
    public:
        virtual void unknown000() = 0;
        virtual void unknown008() = 0;
        virtual void unknown010() = 0;
        virtual void unknown018() = 0;
        virtual void unknown020() = 0;
        virtual void unknown028() = 0;
        virtual void unknown030() = 0;
        virtual void unknown038() = 0;
        virtual void unknown040() = 0;
        virtual void unknown048() = 0;
        virtual void unknown050() = 0;
        virtual void* Realloc(void* oldPtr, size_t newSize) = 0;
        virtual void Free(void* ptr) = 0;
        // the compiler lays overloaded virtuals out in reverse declaration order: the three-argument form comes first so that it takes the later slot
        virtual void* AllocAutoHeap(const void* thisPtr, size_t size, const AllocInfo* info) = 0;
        virtual void* AllocAutoHeap(const void* thisPtr, size_t size, size_t align, const AllocInfo* info) = 0;
    };

    // The library's global heap pointer has no name in the shared map.
    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

    // src: PDB 1.10.155 (class, the static allocation entry points)
    class Memory
    {
    public:
        static MemoryHeap* GetGlobalHeap() { return Scaleform_Memory_pGlobalHeap; }
        static void* AllocAutoHeap(const void* thisPtr, size_t size, const AllocInfo& info) { return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(thisPtr, size, &info); }
    };

    // src: PDB 1.10.155 (class, the reference counted base)
    class RefCountImpl
    {
    public:
        void AddRef();
        void Release();

        unsigned char unknownField000[0x10];
    };

    // src: PDB 1.10.155 (class template, the smart pointer; the operations are forced inline in the library)
    template <class ObjT>
    class Ptr
    {
    public:
        __forceinline Ptr& operator=(ObjT& robj)
        {
            if (pObject)
                pObject->Release();
            pObject = &robj;
            return *this;
        }
        ObjT* GetPtr() const { return pObject; }
        operator ObjT*() const { return pObject; }
        ObjT* operator->() const { return pObject; }

        ObjT* pObject;
    };

    namespace Render
    {
        // src: PDB 1.10.155 (class template Rect, written after the Scaleform GFx 4.3 source: the data sits in a base so the float form can be 16-byte aligned)
        template <class T>
        class RectData
        {
        public:
            T x1, y1, x2, y2;
        };

        template <>
        class RectData<float>
        {
        public:
            __declspec(align(16)) float x1;
            float y1, x2, y2;
        };

        template <class T>
        class Rect : public RectData<T>
        {
        public:
            using RectData<T>::x1;
            using RectData<T>::y1;
            using RectData<T>::x2;
            using RectData<T>::y2;

            Rect() { SetRect(0, 0, 0, 0); }
            Rect(const Rect<T>& rc) { SetRect(rc); }

            void SetRect(T l, T t, T r, T b)
            {
                x1 = l;
                y1 = t;
                x2 = r;
                y2 = b;
            }
            void SetRect(const Rect<T>& rc) { SetRect(rc.x1, rc.y1, rc.x2, rc.y2); }

            const Rect<T>& operator=(const Rect<T>& rc)
            {
                SetRect(rc);
                return *this;
            }

            bool operator!=(const Rect<T>& r) const { return ((x1 != r.x1) || (x2 != r.x2) || (y1 != r.y1) || (y2 != r.y2)); }
        };

        typedef Rect<float> RectF;

        // src: PDB 1.10.155 (class template Matrix2x4, the transform entry used here)
        template <class T>
        class Matrix2x4Data
        {
        public:
            T M[2][4];
        };

        template <>
        class Matrix2x4Data<float>
        {
        public:
            __declspec(align(16)) float M[2][4];
        };

        template <class T>
        class Matrix2x4 : public Matrix2x4Data<T>
        {
        public:
            void EncloseTransform(Rect<T>* pr, const Rect<T>& r) const;
        };

        // src: PDB 1.10.155 (class template Matrix3x4, the transform entry used here)
        template <class T>
        class Matrix3x4Data
        {
        public:
            T M[3][4];
        };

        template <>
        class Matrix3x4Data<float>
        {
        public:
            __declspec(align(16)) float M[3][4];
        };

        template <class T>
        class Matrix3x4 : public Matrix3x4Data<T>
        {
        public:
            void EncloseTransform(Rect<T>* pr, const Rect<T>& r) const;
        };

        typedef Matrix2x4<float> Matrix2F;

        // src: PDB 1.10.155 (enum, the change bits used here)
        enum ChangeBits
        {
            Change_AproxBounds = 0x00000008,
            Change_Shape = 0x00000400,
            Change_TextLayout = Change_Shape
        };

        // src: PDB 1.10.155 (class, the text layout and its builder)
        class TextLayout : public RefCountImpl
        {
        public:
            class Builder
            {
            public:
                Builder(MemoryHeap* heap);
                ~Builder();

                unsigned char unknownField000[0x7f0];
            };

            TextLayout(const Builder& bld);

            const RectF& GetBounds() const { return Bounds; }

            unsigned char unknownField010[0x40];
            RectF Bounds;                           // +0x50
            unsigned char unknownField060[0x60];
        };

        namespace Text
        {
            // src: PDB 1.10.155 (class)
            class DocView
            {
            public:
                enum RTFlags
                {
                    RTFlags_ReformatReq = 0x1,
                    RTFlags_CompleteReformatReq = 0x2
                };

                bool IsReformatReq() const { return (RTFlags & (RTFlags_ReformatReq | RTFlags_CompleteReformatReq)) != 0; }
                void Format();
                void CreateVisibleTextLayout(TextLayout::Builder& builder);

                unsigned char unknownField000[0x14b];
                unsigned char RTFlags;              // +0x14b
            };
        }

        namespace ContextImpl
        {
            // src: PDB 1.10.155 (class)
            class EntryData
            {
            public:
                virtual void unknown000();
                virtual void unknown008();
                virtual void unknown010();
                virtual void unknown018();
                virtual void unknown020();
                virtual bool PropagateUp(class Entry* entry) const;

                unsigned short Type;                // +0x8
                unsigned short Flags;               // +0xa
            };

            // src: PDB 1.10.155 (class)
            class Entry
            {
            protected:
                EntryData* getWritableData(unsigned changeBits);
            };
        }

        // src: PDB 1.10.155 (class)
        class TreeNode : public ContextImpl::Entry
        {
        public:
            // src: PDB 1.10.155 (enum, the node flags used here)
            enum NodeFlags
            {
                NF_Visible = 0x0001,
                NF_3D = 0x0200
            };

            // src: PDB 1.10.155 (class)
            class NodeData : public ContextImpl::EntryData
            {
            public:
                Matrix3x4<float> M34;               // +0x10
                unsigned char unknownField040[0x30];    // the state bag and the color transform
                RectF AproxLocalBounds;             // +0x70
                RectF AproxParentBounds;            // +0x80

                bool expandByFilterBounds(RectF* bounds, bool boundsEmpty) const;
                void updateOriginalBoundState(const RectF& bounds);

                bool IsVisible() const { return (Flags & NF_Visible) != 0; }
                bool Is3D() const { return (Flags & NF_3D) != 0; }

                const Matrix2F& M2D() const { return *(const Matrix2F*)(const void*)&M34; }
                const Matrix3x4<float>& M3D() const { return M34; }
            };
        };

        // src: PDB 1.10.155 (class)
        class TreeText : public TreeNode
        {
        public:
            enum TextFlagBits
            {
                TextFlags_RebuildLayout = 0x01
            };

            // src: PDB 1.10.155 (class)
            class NodeData : public TreeNode::NodeData
            {
            public:
                virtual bool PropagateUp(ContextImpl::Entry* entry) const;

                Ptr<Text::DocView> pDocView;        // +0x90
                Ptr<TextLayout> pLayout;            // +0x98
                unsigned char TextFlags;            // +0xa0
            };

            NodeData* GetWritableData(unsigned changeBits) { return static_cast<NodeData*>(getWritableData(changeBits)); }
        };

        bool TreeText::NodeData::PropagateUp(ContextImpl::Entry* entry) const
        {
            RectF bounds, parentBounds, orgBounds;

            if (pDocView)
            {
                if (pDocView->IsReformatReq())
                    pDocView->Format();

                if ((TextFlags & TextFlags_RebuildLayout) != 0)
                {
                    TextLayout::Builder bld(Memory::GetGlobalHeap());
                    pDocView->CreateVisibleTextLayout(bld);

                    TreeText* pc = (TreeText*)entry;
                    NodeData* data = pc->GetWritableData(Change_TextLayout);
                    data->pLayout = *new (Memory::AllocAutoHeap(this, sizeof(TextLayout), AllocInfo(74))) TextLayout(bld);
                    data->TextFlags &= ~TextFlags_RebuildLayout;
                }
            }

            if (pLayout)
            {
                bounds = pLayout->GetBounds();

                orgBounds = bounds;
                expandByFilterBounds(&bounds, false);
                if (!Is3D())
                    M2D().EncloseTransform(&parentBounds, bounds);
                else
                    M3D().EncloseTransform(&parentBounds, bounds);
            }

            if ((bounds != AproxLocalBounds) || (parentBounds != bounds))
            {
                TreeText* pc = (TreeText*)entry;
                NodeData* d = pc->GetWritableData(Change_AproxBounds);

                d->AproxLocalBounds = bounds;
                d->AproxParentBounds = parentBounds;
                d->updateOriginalBoundState(orgBounds);
                return IsVisible();
            }
            return false;
        }
    }
}
