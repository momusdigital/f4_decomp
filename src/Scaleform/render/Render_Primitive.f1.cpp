// Functions of Scaleform/render/Render_Primitive in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x14232f270  Scaleform/render/Render_Primitive.cpp:1037
namespace ns_Scaleform_Render_FilterPrimitive_uncachePrimitive {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Primitive.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14232f270
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef short               SInt16;
typedef unsigned long       UInt32;
}
namespace Scaleform {
template<class T>
class AtomicValueBase
{
};
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
class SysAllocBase
{
};
}
namespace Scaleform {
struct AllocInfo
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
class RefCountImplCore
{
protected:
    int    RefCount;
public:
     virtual ~RefCountImplCore();
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountVImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseV : public RefCountBaseStatImpl<RefCountVImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ValueType*  Data;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    ValueType& operator [] (UPInt index)
    {
        return Data.Data[index];
    }
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
 public:
    static Matrix2x4    Scaleform_Render_Matrix2x4_float_Identity;
    inline Matrix2x4();
     void     SetIdentity();
     void     SetZero();
};
template<typename T>
inline Matrix2x4<T>::Matrix2x4()
{
    SetIdentity();
}
template<typename T>
void    Matrix2x4<T>::SetIdentity()
{
    M[0][0] = 1.0f;
    M[0][1] = 0.0f;
    M[0][2] = 0.0f;
    M[0][3] = 0.0f;
    M[1][0] = 0.0f;
    M[1][1] = 1.0f;
    M[1][2] = 0.0f;
    M[1][3] = 0.0f;
}
template<typename T>
void Matrix2x4<T>::SetZero()
{
    M[0][0] = 0.0f;
    M[0][1] = 0.0f;
    M[0][2] = 0.0f;
    M[0][3] = 0.0f;
    M[1][0] = 0.0f;
    M[1][1] = 0.0f;
    M[1][2] = 0.0f;
    M[1][3] = 0.0f;
}
typedef Matrix2x4<float> Matrix2F;
template<>
class Matrix2x4Data<float>
{
public:
    static const unsigned Rows = 2;
    __declspec(align(16)) float M[Rows][4];
};
}}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform { namespace Render {
    template <typename T>
    class Matrix4x4;
}}
namespace Scaleform { namespace Render {
namespace MatrixPoolImpl {
    class HMatrix;
}
    using MatrixPoolImpl::HMatrix;
}}
namespace Scaleform { namespace Render { namespace MatrixPoolImpl {
class  DataHeader;
enum {
    Pool_DataUnitSize   = 16,
    Pool_DataUnitAlign  = 16,
    Pool_DataUnitMask   = Pool_DataUnitAlign - 1,
    Pool_UserDataUnits  = 4,
    Pool_UserDataSize   = Pool_DataUnitSize * Pool_UserDataUnits
};
class HMatrixConstants
{
public:
    enum ElementIndex
    {
        Element_Cxform      = 0,
        Element_T0          = 1,
        Element_T1          = 2,
        Element_UserData    = 3,
        Element_Matrix      = 4,
        Element_Last_Index  = Element_Matrix
    };
    enum {
        Has_TableSize = 1 << Element_Last_Index,
        Has_TableMask = Has_TableSize - 1
    };
    struct ElementsInfo
    {
        UByte Offsets[Element_Last_Index+1];
    };
    static ElementsInfo Scaleform_Render_MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable[Has_TableSize];
};
struct EntryHandle
{
    typedef HMatrixConstants::ElementIndex ElementIndex;
    union {
        DataHeader*  pHeader;
        EntryHandle* pNext;
    };
    inline Matrix2F* GetTextureMatrixPtr(ElementIndex e);
    inline bool      FormatHasElement(ElementIndex index) const;
};
class DataHeader : public HMatrixConstants
{
public:
    EntryHandle* pHandle;
    UInt32       RefCount;
    SInt16       DataPageOffset;
    UByte        UnitSize;
    UByte        Format;
    UByte*       GetDataStart()
    { return ((UByte*)this + Pool_DataUnitSize); }
    void*       GetData(ElementIndex index)
    { return (GetDataStart() + GetElementInfo().Offsets[index] * Pool_DataUnitSize); }
    Matrix2F*   GetTextureMatrixPtr(ElementIndex e) { return (Matrix2F*)GetData(e); }
    const ElementsInfo& GetElementInfo() const
    { return Scaleform_Render_MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable[Format & Has_TableMask]; }
    bool FormatHasElement(ElementIndex index)
    {
        return (Format & (1<<index)) != 0;
    }
};
inline Matrix2F* EntryHandle::GetTextureMatrixPtr(ElementIndex e)
{ return pHeader->GetTextureMatrixPtr(e); }
inline bool      EntryHandle::FormatHasElement(ElementIndex index) const
{ return pHeader->FormatHasElement(index); }
class HMatrix : public HMatrixConstants
{
    EntryHandle *pHandle;
    static EntryHandle NullHandle;
    static ElementIndex toTextureElementIndex(unsigned index)
    {
        return (ElementIndex)(Element_T0 + index);
    }
public:
    bool IsNull() const { return pHandle == &NullHandle; }
    void            SetMatrix2D(const Matrix2F& m);
    void            SetTextureMatrix(const Matrix2F& m, unsigned index);
    const Matrix2F& GetTextureMatrix(unsigned index) const
    {
        ElementIndex e = toTextureElementIndex(index);
        if (!pHandle->FormatHasElement(e))
            return Matrix2F::Scaleform_Render_Matrix2x4_float_Identity;
        return *pHandle->GetTextureMatrixPtr(e);
    }
    bool HasTextureMatrix(unsigned index) const
    {
        return pHandle->FormatHasElement(toTextureElementIndex(index));
    }
};
}}}
namespace Scaleform { namespace Render {
class Image;
class ImageBase : public RefCountBaseV<Image, Stat_Image_Mem>
{
};
class Image : public ImageBase
{
};
}}
namespace Scaleform { namespace Render {
class GradientData : public RefCountBase<GradientData, StatGroup_GFxMovieData+1>
{
};
struct GradientKey
{
};
class GradientImage : public Image
{
};
}}
namespace Scaleform { namespace Render {
struct AttributeType
{
};
struct VertexElement
{
};
}}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
}
    using ContextImpl::Context;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class RenderNotify
{
};
class Context
{
};
}}}
namespace Scaleform { namespace Render {
class RenderBuffer : public NewOverrideBase<StatRender_TextureManager_Mem>, public RefCountVImpl
{
};
class RenderTarget : public RenderBuffer
{
};
}}
namespace Scaleform { namespace Render {
struct MeshStagingNode : public ListNode<MeshStagingNode>
{
};
class RenderQueueProcessor;
class RenderQueueItem
{
public:
    class Interface
    {
    public:
        virtual void             EmitToHAL(RenderQueueItem&, RenderQueueProcessor&) ;
    };
};
class CacheablePrimitive : public RefCountBase<CacheablePrimitive, StatRender_RenderPipeline_Mem>,
                           public RenderQueueItem::Interface
{
public:
    enum CacheState
    {
        Cache_Uncached,
        Cache_PreTarget,
        Cache_Target,
        Cache_Count
    };
    static const unsigned   MaximumCachedResults = 2;
protected:
    CacheState              Caching;
    Ptr<RenderTarget>       CacheResults[MaximumCachedResults];
    ArrayLH<HMatrix>        PrimitiveArea;
};
class FilterPrimitive : public CacheablePrimitive
{
protected:
    virtual void             uncachePrimitive(UPInt index =0);
};
}}
namespace Scaleform { namespace Render {
class HALNotify : public ListNode<HALNotify>
{
};
}}
namespace Scaleform { namespace Render {
void FilterPrimitive::uncachePrimitive(UPInt index)
{
    if (!PrimitiveArea[index].IsNull())
    {
        if(PrimitiveArea[index].HasTextureMatrix(0))
        {
            const Matrix2F& m = PrimitiveArea[index].GetTextureMatrix(0);
            PrimitiveArea[index].SetMatrix2D(m);
        }
        Matrix2F zero;
        zero.SetZero();
        PrimitiveArea[index].SetTextureMatrix(zero, 1);
    }
}
}}
}   // namespace ns_Scaleform_Render_FilterPrimitive_uncachePrimitive

// @f4 0x14232f330  Scaleform/render/Render_Primitive.cpp:875
namespace ns_Scaleform_Render_ComplexMesh_updateFillMatrixCache {
// src: PC_PDB_2019 0x14232f330 (function name, class names)
// src: PDB 1.10.155 (member, parameter and helper names, layouts, base classes, template arguments, virtual slots)
namespace Scaleform
{
    // src: PDB 1.10.155 (member)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    template <class T, int Id>
    struct AllocatorLH
    {
    };

    // src: PDB 1.10.155 (members)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataBase
    {
        T* Data;
        unsigned __int64 Size;
        Sizing Policy;
    };

    // src: PDB 1.10.155 (base, Resize)
    template <class T, class Allocation, class Sizing>
    struct ArrayData : public ArrayDataBase<T, Allocation, Sizing>
    {
        void Resize(unsigned __int64 newSize);
    };

    template <class Storage> class ArrayBase;

    // src: PDB 1.10.155 (member, GetSize, operator[], Resize)
    template <class T, class Allocation, class Sizing>
    class ArrayBase<ArrayData<T, Allocation, Sizing> >
    {
    public:
        unsigned __int64 GetSize() const { return Data.Size; }
        T& operator[](unsigned __int64 index) { return Data.Data[index]; }
        void Resize(unsigned __int64 newSize) { Data.Resize(newSize); }

        ArrayData<T, Allocation, Sizing> Data;
    };

    template <class T, int Id, class Sizing>
    class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, Id>, Sizing> >
    {
    };

    // src: PDB 1.10.155 (member, conversion)
    template <class T>
    class Ptr
    {
    public:
        operator T*() const { return pObject; }

        T* pObject;
    };

    namespace Render
    {
        template <class T> class Matrix2x4Data;
        template <class T> class Matrix2x4;

        // src: PDB 1.10.155 (member; 16-byte alignment as the library declares it)
        template <>
        class Matrix2x4Data<float>
        {
        public:
            __declspec(align(16)) float M[2][4];
        };

        // src: PDB 1.10.155 (base, copy constructor, SetMatrix, Prepend)
        template <>
        class Matrix2x4<float> : public Matrix2x4Data<float>
        {
        public:
            Matrix2x4(const Matrix2x4& m) { SetMatrix(m); }

            void SetMatrix(const Matrix2x4& m)
            {
                M[0][0] = m.M[0][0];
                M[0][1] = m.M[0][1];
                M[0][2] = m.M[0][2];
                M[0][3] = m.M[0][3];
                M[1][0] = m.M[1][0];
                M[1][1] = m.M[1][1];
                M[1][2] = m.M[1][2];
                M[1][3] = m.M[1][3];
            }

            // m is applied first, then this matrix
            Matrix2x4& Prepend(const Matrix2x4& m)
            {
                Matrix2x4 original = *this;
                M[0][0] = original.M[0][0] * m.M[0][0] + original.M[0][1] * m.M[1][0];
                M[1][0] = original.M[1][0] * m.M[0][0] + original.M[1][1] * m.M[1][0];
                M[0][1] = original.M[0][0] * m.M[0][1] + original.M[0][1] * m.M[1][1];
                M[1][1] = original.M[1][0] * m.M[0][1] + original.M[1][1] * m.M[1][1];
                M[0][2] = M[1][2] = 0;
                M[0][3] = original.M[0][0] * m.M[0][3] + original.M[0][1] * m.M[1][3] + original.M[0][3];
                M[1][3] = original.M[1][0] * m.M[0][3] + original.M[1][1] * m.M[1][3] + original.M[1][3];
                return *this;
            }
        };

        class MeshBase;

        // src: PDB 1.10.155 (slots)
        class MeshProvider
        {
        public:
            virtual ~MeshProvider();
            virtual void unknown008();
            virtual void unknown010();
            virtual void unknown018();
            virtual void unknown020();
            virtual void unknown028();
            virtual void unknown030();
            virtual void unknown038();
            virtual void unknown040();
            virtual void unknown048();
            virtual unsigned int GetFillCount(unsigned int layer, unsigned int meshGenFlags) const;
            virtual void unknown058();
            virtual void GetFillMatrix(MeshBase* mesh, Matrix2x4<float>* matrix, unsigned int layer, unsigned int fillIndex,
                                       unsigned int meshGenFlags);
        };

        // src: PDB 1.10.155 (slot 0, members, GetProvider, GetLayer, GetMeshGenFlags)
        class MeshBase
        {
        public:
            virtual ~MeshBase();

            MeshProvider* GetProvider() const { return pProvider; }
            unsigned int GetLayer() const { return Layer; }
            unsigned int GetMeshGenFlags() const { return MGFlags; }

            uint8_t unknown008[0x50];
            Ptr<MeshProvider> pProvider;
            uint8_t unknown060[0x34];
            unsigned int Layer;
            unsigned int MGFlags;
            uint8_t unknown09c[0x4];
        };

        // src: PDB 1.10.155 (base, member, updateFillMatrixCache)
        class ComplexMesh : public MeshBase
        {
        public:
            uint8_t unknown0a0[0x68];
            ArrayLH<Matrix2x4<float>, 2, ArrayDefaultPolicy> FillMatrixCache;

        private:
            void updateFillMatrixCache(const Matrix2x4<float>& vertexMatrix);
        };

        void ComplexMesh::updateFillMatrixCache(const Matrix2x4<float>& vertexMatrix)
        {
            unsigned int count = GetProvider()->GetFillCount(GetLayer(), GetMeshGenFlags());
            FillMatrixCache.Resize(count);
            // the cache could not grow
            if (FillMatrixCache.GetSize() != count)
            {
                return;
            }

            // each fill's matrix, taken into the vertex space
            for (unsigned int index = 0; index < count; index++)
            {
                GetProvider()->GetFillMatrix(this, &FillMatrixCache[index], GetLayer(), index, GetMeshGenFlags());
                FillMatrixCache[index].Prepend(vertexMatrix);
            }
        }
    }
}
}   // namespace ns_Scaleform_Render_ComplexMesh_updateFillMatrixCache
