// Functions of Scaleform/render/Render_TreeCacheText in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>

// @f4 0x1424574d0  Scaleform/render/Render_TreeCacheText.cpp:284
namespace ns_Scaleform_Render_TreeCacheText_CreateMeshProvider {
namespace Scaleform {
namespace Render {

class Renderer2DImpl;
class TextLayout;
class TreeCacheRoot;
class BundleEntryRange;
enum EdgeAAMode : unsigned;
enum TransformFlags : unsigned;
struct TransformArgs;

namespace ContextImpl {
class EntryData;
struct EntryPage;

class Entry {
    unsigned char Storage[0x38];

protected:
    const EntryData* GetDisplayData() const;
};

struct DisplaySnapshot {
    unsigned char Header[0x28];
    uintptr_t TaggedEntries[72];
};

struct EntryPage {
    unsigned char Header[0x28];
    const DisplaySnapshot* pDisplaySnapshot;
    unsigned char Reserved[8];
    Entry Entries[72];
};

inline const EntryData* Entry::GetDisplayData() const {
    const EntryPage* page = reinterpret_cast<const EntryPage*>(reinterpret_cast<uintptr_t>(this) & ~uintptr_t(4095));
    const unsigned index = static_cast<unsigned>(this - page->Entries);
    return reinterpret_cast<const EntryData*>(page->pDisplaySnapshot->TaggedEntries[index] & ~uintptr_t(1));
}
}  // namespace ContextImpl

class Viewport {
public:
    int BufferWidth;
    int BufferHeight;
    int Left;
    int Top;
    int Width;
    int Height;
    int ScissorLeft;
    int ScissorTop;
    int ScissorWidth;
    int ScissorHeight;
    unsigned Flags;

    Viewport() {
        BufferWidth = BufferHeight = 0;
        Left = Top = 0;
        Width = Height = 1;
        ScissorLeft = ScissorTop = ScissorWidth = ScissorHeight = 0;
        Flags = 0;
    }
};

template <class T>
class Matrix3x4 {
    T M[3][4];
};

template <class T>
class __declspec(align(16)) Matrix4x4 {
    T M[4][4];

public:
    Matrix4x4() {
        memset(M, 0, sizeof(M));
        M[0][0] = T(1);
        M[1][1] = T(1);
        M[2][2] = T(1);
        M[3][3] = T(1);
    }
    void MultiplyMatrix(const Matrix4x4& viewProjection, const Matrix3x4<T>& model);
};

namespace MatrixPoolImpl {
struct DataHeader {
    unsigned char Storage[0xf];
    unsigned char Format;
};

struct FormatInfo {
    unsigned char MatrixOffset;
    unsigned char OtherOffsets[4];
};

extern "C" const Matrix3x4<float> Scaleform_Render_Matrix3x4_float_Identity;
extern "C" const FormatInfo Scaleform_Render_MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable_0_Offsets_4[16];

class HMatrix {
    DataHeader* const* pHandle;

public:
    bool Has3D() const { return ((*pHandle)->Format & 0x10) != 0; }

    const Matrix3x4<float>& GetMatrix3D() const {
        const DataHeader* data = *pHandle;
        if (!Has3D())
            return Scaleform_Render_Matrix3x4_float_Identity;
        return GetStoredMatrix3D(data);
    }

private:
    static const Matrix3x4<float>& GetStoredMatrix3D(const DataHeader* data) {
        const int offset = Scaleform_Render_MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable_0_Offsets_4[data->Format & 0xf].MatrixOffset * 16;
        const unsigned char* payload = reinterpret_cast<const unsigned char*>(data + 1);
        return *reinterpret_cast<const Matrix3x4<float>*>(payload + offset);
    }
};
}  // namespace MatrixPoolImpl

class TreeNode : public ContextImpl::Entry {
public:
    class NodeData;
};

class TreeText : public TreeNode {
public:
    struct NodeData {
        unsigned char BaseData[0x98];
        const TextLayout* pLayout;
    };

    const NodeData* GetDisplayData() const {
        return reinterpret_cast<const NodeData*>(Entry::GetDisplayData());
    }
};

class TreeRoot : public TreeNode {
public:
    struct NodeData {
        unsigned char BaseData[0xa0];
        Viewport View;
    };

    const NodeData* GetDisplayData() const {
        return reinterpret_cast<const NodeData*>(Entry::GetDisplayData());
    }

    const Viewport& GetViewport() const { return GetDisplayData()->View; }
};

class TextMeshProvider {
public:
    bool CreateMeshData(const TextLayout* layout, Renderer2DImpl* renderer, const MatrixPoolImpl::HMatrix& transform,
                        const Matrix4x4<float>& modelViewProjection, const Viewport& viewport, unsigned flags);
    bool IsCreated() const { return Created; }

private:
    unsigned char ProviderData[0x20];
    unsigned FlagsBeforeCreated : 5;
    unsigned Created : 1;
    unsigned FlagsAfterCreated : 26;
};

class TreeCacheNode {
public:
    virtual ~TreeCacheNode();
    virtual void HandleChanges(unsigned changes);
    virtual void UpdateChildSubtree(const TreeNode::NodeData* nodeData, unsigned short flags);
    virtual void HandleRemoveNode();
    virtual void UpdateTransform(const TreeNode::NodeData* nodeData, const TransformArgs& args, TransformFlags flags);
    virtual void propagateMaskFlag(unsigned flags);
    virtual void propagateScale9Flag(unsigned flags);
    virtual void propagateEdgeAA(EdgeAAMode mode);
    virtual void propagate3DFlag(unsigned flags);
    virtual void UpdatePattern();
    virtual bool GetPatternChain(BundleEntryRange* pattern, unsigned flags);
    virtual bool IsPatternChainValid() const;

    Matrix4x4<float> GetViewProj() const;

protected:
    unsigned char NodeLinks[0x10];
    TreeCacheRoot* pRoot;
    TreeNode* pNode;
    Renderer2DImpl* pRenderer;
    unsigned char NodeState[0x1a];
    unsigned short Flags;
    unsigned char BoundsState[0x24];
};

class TreeCacheRoot : public TreeCacheNode {
public:
    const TreeRoot* GetTreeRoot() const { return static_cast<const TreeRoot*>(pNode); }
};

class TreeCacheMeshBase : public TreeCacheNode {
protected:
    virtual void UpdateMesh();
    virtual void ComputeFinalMatrix(const TransformArgs& args, TransformFlags flags);

    unsigned char BundleState[0x40];
    MatrixPoolImpl::HMatrix M;
};

class TreeCacheText : public TreeCacheMeshBase {
public:
    TextMeshProvider* CreateMeshProvider();
    virtual void GetMesh();
    virtual void InvalidateMesh();
    virtual void UpdateDistanceFieldUniforms();

private:
    enum {
        EdgeAAModeMask = 0x0c,
        EdgeAAOn = 0x04,
        PartOfMask = 0x40,
        PartOfScale9 = 0x80,
        MeshGenEdgeAA = 1,
        MeshGenMask = 2,
        MeshGenScale9 = 8
    };

    void getMatrix4F(Matrix4x4<float>* matrix, const Matrix4x4<float>& viewProjection) const {
        matrix->MultiplyMatrix(viewProjection, M.GetMatrix3D());
    }

    const TreeText* GetTreeText() const { return static_cast<const TreeText*>(pNode); }

    void* pTextState;
    TextMeshProvider MeshProvider;
};

// src: PC_PDB_2019 0x1424574d0
TextMeshProvider* TreeCacheText::CreateMeshProvider() {
    const TextLayout* layout = GetTreeText()->GetDisplayData()->pLayout;
    if (layout && pRoot) {
        Matrix4x4<float> m4;
        Viewport vp;
        if (M.Has3D()) {
            const Matrix4x4<float> viewProj = GetViewProj();
            getMatrix4F(&m4, viewProj);
            vp = pRoot->GetTreeRoot()->GetViewport();
        }

        unsigned meshFlags = 0;
        if (Flags & PartOfMask)
            meshFlags = MeshGenMask;
        else if ((Flags & EdgeAAModeMask) == EdgeAAOn)
            meshFlags = MeshGenEdgeAA;
        if (Flags & PartOfScale9)
            meshFlags |= MeshGenScale9;

        MeshProvider.CreateMeshData(layout, pRenderer, M, m4, vp, meshFlags);
    }

    if (MeshProvider.IsCreated())
        UpdateDistanceFieldUniforms();
    return MeshProvider.IsCreated() ? &MeshProvider : 0;
}

}  // namespace Render
}  // namespace Scaleform
}   // namespace ns_Scaleform_Render_TreeCacheText_CreateMeshProvider

// @f4 0x142457a30  Scaleform/render/Render_TreeCacheText.cpp:83
namespace ns_Scaleform_Render_TreeCacheText_UpdateDistanceFieldUniforms {
// src: PC_PDB_2019 0x142457a30 (function name, class names)
// src: PDB 1.10.155 (member, local and helper names, layouts, base classes, virtual slots, enum values, template arguments)
namespace Scaleform
{
    namespace Alg
    {
        // src: PDB 1.10.155 (header helper Min)
        template <class T>
        inline const T Min(const T a, const T b)
        {
            return (a < b) ? a : b;
        }
    }

    // src: PDB 1.10.155 (member, operator->)
    template <class T>
    class Ptr
    {
    public:
        T* operator->() const { return pObject; }

        T* pObject;
    };

    namespace Render
    {
        // src: PDB 1.10.155 (header helper TwipsToPixels)
        template <class T> T TwipsToPixels(T value);

        template <>
        inline float TwipsToPixels<float>(float value)
        {
            return value * 0.05f;
        }

        // src: PDB 1.10.155 (members)
        template <class T>
        class Point
        {
        public:
            T x;
            T y;
        };

        // src: PDB 1.10.155 (member, GetRGBAFloat)
        class Color
        {
        public:
            void GetRGBAFloat(float* red, float* green, float* blue, float* alpha) const;
            void GetRGBAFloat(float* rgba) const { GetRGBAFloat(&rgba[0], &rgba[1], &rgba[2], &rgba[3]); }

            unsigned long Raw;
        };

        // src: PDB 1.10.155 (members)
        struct BlurFilterParams
        {
            unsigned int Mode;
            unsigned int Passes;
            float BlurX;
            float BlurY;
            Point<float> Offset;
            float Strength;
            Color Colors[2];
        };

        // src: PDB 1.10.155 (members, constructor)
        struct DistFieldUniforms
        {
            DistFieldUniforms()
            {
                Width = 9.0f;
                ShadowWidth = 0;
                ShadowOffset[0] = ShadowOffset[1] = ShadowOffset[2] = ShadowOffset[3] = 0;
                ShadowEnable = 0;
            }

            float ShadowColor[4];
            float ShadowEnable;
            uint8_t unknown014[0xc];
            float ShadowOffset[4];
            float ShadowWidth;
            uint8_t unknown034[0x8];
            float Width;
        };

        namespace Text
        {
            // src: PDB 1.10.155 (member, layout)
            struct TextFilter
            {
                uint8_t unknown000[0x1c];
                BlurFilterParams ShadowParams;
            };

            // src: PDB 1.10.155 (member, GetFilters)
            class DocView
            {
            public:
                const TextFilter& GetFilters() const { return Filter; }

                uint8_t unknown000[0xe0];
                TextFilter Filter;
            };
        }

        namespace ContextImpl
        {
            class EntryData
            {
            };

            // src: PDB 1.10.155 (members, GetCleanData)
            struct SnapshotPage
            {
                EntryData* GetCleanData(unsigned int index)
                {
                    return (EntryData*)(((unsigned __int64)pData[index]) & ~(unsigned __int64)1);
                }

                uint8_t unknown000[0x28];
                EntryData* pData[72];
            };

            // src: PDB 1.10.155 (members)
            struct EntryPageBase
            {
                uint8_t unknown000[0x28];
                SnapshotPage* pDisplaySnapshotPage;
                uint8_t unknown030[0x8];
            };

            // src: PDB 1.10.155 (layout, GetDisplayDataBase)
            class Entry
            {
            public:
                const EntryData* GetDisplayDataBase() const;

                uint8_t unknown000[0x38];
            };

            // src: PDB 1.10.155 (base, member)
            struct EntryPage : public EntryPageBase
            {
                Entry Entries[72];
            };

            // src: PDB 1.10.155 (members, constructor, GetDisplayData)
            class EntryRef
            {
            public:
                EntryRef(const Entry* pentry)
                {
                    pPage = (EntryPage*)(((unsigned __int64)pentry) & ~(unsigned __int64)(0x1000 - 1));
                    Index = unsigned(pentry - &pPage->Entries[0]);
                }

                EntryData* GetDisplayData() const { return pPage->pDisplaySnapshotPage->GetCleanData(Index); }

                EntryPage* pPage;
                unsigned int Index;
            };

            inline const EntryData* Entry::GetDisplayDataBase() const
            {
                return EntryRef(this).GetDisplayData();
            }
        }

        class TreeNode : public ContextImpl::Entry
        {
        };

        // src: PDB 1.10.155 (NodeData and its member, GetDisplayData)
        class TreeText : public TreeNode
        {
        public:
            class NodeData : public ContextImpl::EntryData
            {
            public:
                uint8_t unknown000[0x90];
                Ptr<Text::DocView> pDocView;
            };

            const NodeData* GetDisplayData() const { return (const NodeData*)Entry::GetDisplayDataBase(); }
        };

        namespace MatrixPoolImpl
        {
            // src: PDB 1.10.155 (member, SetUserData)
            class HMatrix
            {
            public:
                void SetUserData(const void* data, unsigned __int64 size);

                void* pHandle;
            };
        }

        // src: PDB 1.10.155 (BatchFlags value, member, HasDistanceField)
        class TextMeshProvider
        {
        public:
            enum BatchFlags
            {
                BF_DistField = 0x200
            };

            bool HasDistanceField() const { return (Flags & BF_DistField) != 0; }

            uint8_t unknown000[0x20];
            unsigned int Flags;
            uint8_t unknown024[0xcc];
        };

        // src: PDB 1.10.155 (slots, member)
        class TreeCacheNode
        {
        public:
            virtual ~TreeCacheNode();
            virtual void unknownVirtual008();
            virtual void unknown010();
            virtual void unknown018();
            virtual void unknown020();
            virtual void unknownVirtual028();
            virtual void unknown030();
            virtual void unknown038();
            virtual void unknown040();
            virtual void unknown048();
            virtual void unknown050();
            virtual void unknown058();
            virtual void unknown060();

            uint8_t unknown008[0x18];
            TreeNode* pNode;
            uint8_t unknown028[0x48];
        };

        // src: PDB 1.10.155 (base, slots, member)
        class TreeCacheMeshBase : public TreeCacheNode
        {
        public:
            virtual void unknown068();
            virtual void unknownVirtual070();
            virtual void unknown078();

            uint8_t unknown070[0x40];
            MatrixPoolImpl::HMatrix M;
        };

        // src: PDB 1.10.155 (base, slot, members, GetNode, GetNodeData)
        class TreeCacheText : public TreeCacheMeshBase
        {
        public:
            virtual void UpdateDistanceFieldUniforms();

            TreeText* GetNode() const { return (TreeText*)pNode; }
            const TreeText::NodeData* GetNodeData() const { return GetNode()->GetDisplayData(); }

            uint8_t unknown0b8[0x8];
            TextMeshProvider TMProvider;
        };

        void TreeCacheText::UpdateDistanceFieldUniforms()
        {
            if (TMProvider.HasDistanceField())
            {
                // one set of shadow uniforms serves every batch of this text field
                DistFieldUniforms df;
                const Text::TextFilter& filter = GetNodeData()->pDocView->GetFilters();

                if (filter.ShadowParams.BlurX > 0)
                {
                    df.ShadowEnable = 1;
                    df.ShadowWidth = df.Width * 2 * Alg::Min(3.f, TwipsToPixels(filter.ShadowParams.BlurX));
                    df.ShadowOffset[0] = -TwipsToPixels(filter.ShadowParams.Offset.x);
                    df.ShadowOffset[1] = -TwipsToPixels(filter.ShadowParams.Offset.y);
                    float lengthSquared = df.ShadowOffset[0] * df.ShadowOffset[0] + df.ShadowOffset[1] * df.ShadowOffset[1];
                    if (lengthSquared > 4)
                    {
                        // the offset is limited to two pixels
                        float length = sqrtf(lengthSquared);
                        df.ShadowOffset[0] *= (2.f / length);
                        df.ShadowOffset[1] *= (2.f / length);
                    }

                    filter.ShadowParams.Colors[0].GetRGBAFloat(df.ShadowColor);
                }
                M.SetUserData(&df, sizeof(df));
            }
        }
    }
}
}   // namespace ns_Scaleform_Render_TreeCacheText_UpdateDistanceFieldUniforms
