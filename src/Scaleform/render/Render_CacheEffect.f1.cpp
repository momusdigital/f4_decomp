// Functions of Scaleform/render/Render_CacheEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <math.h>

// @f4 0x1424504e0  Scaleform/render/Render_CacheEffect.cpp:388
// src: Scaleform GFx 4.3.28, Src/Render/Render_CacheEffect.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1424504e0
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef short               SInt16;
typedef unsigned short      UInt16;
typedef unsigned long       UInt32;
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
namespace Scaleform { namespace Alg {
template <typename T> inline bool    ToleranceEqual(const T a, const T b, const T tolerance)
{
    return (a + tolerance >= b) && (a - tolerance <= b);
}
}}
namespace Scaleform {
class RefCountImplCore
{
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
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
};
}
namespace Scaleform { namespace Render {
template <class T>
class RectData
{
};
}}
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
    inline Matrix2x4(const Matrix2x4 &m);
    inline Matrix2x4(const T *d);
    const T &Tx()   const   { return M[0][3]; }
    const T &Ty()   const   { return M[1][3]; }
    inline void        SetMatrix(const Matrix2x4 &m);
    inline void        SetMatrix(const T *d);
     void     SetIdentity();
     void     SetZero();
     void     SetInverse(const Matrix2x4& m);
     Matrix2x4&  Append        (const Matrix2x4& m);
    inline Matrix2x4&      Invert();
     T       GetXScale() const;
     T       GetYScale() const;
     T       GetRotation() const;
    inline friend bool                operator == (const Matrix2x4 &m1, const Matrix2x4 &m2)
	{
        return memcmp(m1.M, m2.M, sizeof(Matrix2x4<T>)) == 0;
	}
    inline friend bool                operator != (const Matrix2x4 &m1, const Matrix2x4 &m2)
	{
		return  !(m1 == m2);
	}
private:
	static float _atan2(float arg1, float arg2)
	{
		return atan2f(arg1, arg2);
	}
	static float _sqrt(float arg)
	{
		return sqrtf(arg);
	}
};
template<typename T>
inline Matrix2x4<T>::Matrix2x4()
{
    SetIdentity();
}
template<typename T>
inline Matrix2x4<T>::Matrix2x4(const Matrix2x4<T> &m)
{
    SetMatrix(m);
}
template<typename T>
inline Matrix2x4<T>::Matrix2x4(const T *d)
{
    SetMatrix(d);
}
template<typename T>
inline void    Matrix2x4<T>::SetMatrix(const Matrix2x4<T> &m)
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
template<typename T>
inline void    Matrix2x4<T>::SetMatrix(const T *d)
{
    M[0][0] = d[0];
    M[0][1] = d[1];
    M[0][2] = d[2];
    M[0][3] = d[3];
    M[1][0] = d[4];
    M[1][1] = d[5];
    M[1][2] = d[6];
    M[1][3] = d[7];
}
template<typename T>
inline Matrix2x4<T>&      Matrix2x4<T>::Invert()
{
    SetInverse( Matrix2x4<T>(*this) );
    return *this;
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
template<typename T>
void    Matrix2x4<T>::SetInverse(const Matrix2x4& m)
{
    T   det = m.M[0][0] * m.M[1][1] - m.M[0][1] * m.M[1][0];
    if (det == 0.0f)
    {
        SetIdentity();
        M[0][3] = -m.M[0][3];
        M[1][3] = -m.M[1][3];
    }
    else
    {
        T   invDet = 1.0f / det;
        M[0][0] =  m.M[1][1] * invDet;
        M[1][1] =  m.M[0][0] * invDet;
        M[0][1] = -m.M[0][1] * invDet;
        M[1][0] = -m.M[1][0] * invDet;
        M[0][3] = -(M[0][0] * m.M[0][3] + M[0][1] * m.M[1][3]);
        M[1][3] = -(M[1][0] * m.M[0][3] + M[1][1] * m.M[1][3]);
    }
}
template<typename T>
T  Matrix2x4<T>::GetXScale() const
{
    return _sqrt((M[0][0]) * (M[0][0]) + (M[1][0]) * (M[1][0]));
}
template<typename T>
T  Matrix2x4<T>::GetYScale() const
{
    return _sqrt((M[1][1]) * (M[1][1]) + (M[0][1]) * (M[0][1]));
}
template<typename T>
T  Matrix2x4<T>::GetRotation() const
{
    return _atan2((M[1][0]), (M[0][0]));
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
class Matrix4x4Data
{
};
template <typename T>
class Matrix4x4 : public Matrix4x4Data<T>
{
};
}}
namespace Scaleform { namespace Render {
namespace MatrixPoolImpl {
    class HMatrix;
    class MatrixPool;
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
    inline void*     GetUserDataPtr();
    inline Matrix2F* GetMatrixPtr();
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
    void*       GetUserDataPtr()    { return GetData(Element_UserData); }
    Matrix2F*   GetMatrixPtr()      { return (Matrix2F*)GetData(Element_Matrix); }
    Matrix2F*   GetTextureMatrixPtr(ElementIndex e) { return (Matrix2F*)GetData(e); }
    const ElementsInfo& GetElementInfo() const
    { return Scaleform_Render_MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable[Format & Has_TableMask]; }
    bool FormatHasElement(ElementIndex index)
    {
        return (Format & (1<<index)) != 0;
    }
};
inline void*     EntryHandle::GetUserDataPtr()      { return pHeader->GetUserDataPtr(); }
inline Matrix2F* EntryHandle::GetMatrixPtr()        { return pHeader->GetMatrixPtr(); }
inline Matrix2F* EntryHandle::GetTextureMatrixPtr(ElementIndex e)
{ return pHeader->GetTextureMatrixPtr(e); }
inline bool      EntryHandle::FormatHasElement(ElementIndex index) const
{ return pHeader->FormatHasElement(index); }
class HMatrix : public HMatrixConstants
{
    EntryHandle *pHandle;
    static ElementIndex toTextureElementIndex(unsigned index)
    {
        return (ElementIndex)(Element_T0 + index);
    }
public:
    void            SetMatrix2D(const Matrix2F& m);
    void            SetTextureMatrix(const Matrix2F& m, unsigned index);
    void            SetUserData(const void* data, UPInt size);
    void            SetUserDataFloat(const float *data, UPInt count)
    { SetUserData(data, count * sizeof(float)); }
    const Matrix2F& GetMatrix2D() const
    {
        return *pHandle->GetMatrixPtr();
    }
    const Matrix2F& GetTextureMatrix(unsigned index) const
    {
        ElementIndex e = toTextureElementIndex(index);
        if (!pHandle->FormatHasElement(e))
            return Matrix2F::Scaleform_Render_Matrix2x4_float_Identity;
        return *pHandle->GetTextureMatrixPtr(e);
    }
    const void*     GetUserData() const
    {
        if (!pHandle->FormatHasElement(Element_UserData))
            return 0;
        return pHandle->GetUserDataPtr();
    }
    const float*    GetUserDataFloat() const
    {
        return (const float*)GetUserData();
    }
    bool HasTextureMatrix(unsigned index) const
    {
        return pHandle->FormatHasElement(toTextureElementIndex(index));
    }
};
}}}
namespace Scaleform { namespace Render {
class TreeCacheNode;
}}
namespace Scaleform { namespace Render {
enum StateType
{
    State_None,
    State_BlendMode,
    State_Scale9,
    State_Filter,
    State_MaskNode,
    State_ViewMatrix3D,
    State_ProjectionMatrix3D,
    State_UserData,
    State_OrigScale9Parent,
    State_Internal_MaskOwner,
    State_OrigNodeBounds,
    State_Type_Count
};
class StateData
{
};
}}
namespace Scaleform { namespace Render {
class FilterSet : public RefCountBase<FilterSet, Stat_Default_Mem>
{
public:
    bool          CanCacheAcrossTransform(bool deltaTrans, bool deltaRot, bool deltaScale) const;
};
}}
namespace Scaleform { namespace Render {
typedef void* SortKeyData;
struct SortKeyInterface
{
};
class SortKey
{
protected:
    SortKeyInterface* pImpl;
    SortKeyData       Data;
public:
    SortKeyData GetData() const { return Data; }
};
class BundleEntry
{
    friend class Bundle;
private:
    BundleEntry*  pNextPattern;
public:
    BundleEntry*  pChain;
    UInt16        ChainHeight;
    SortKey       Key;
    Ptr<Bundle>   pBundle;
    bool          Removed;
    TreeCacheNode* pSourceNode;
};
}}
namespace Scaleform { namespace Render {
class CacheEffect : public NewOverrideBase<StatRender_TreeCache_Mem>
{
protected:
    CacheEffect* pNext;
    UInt32       Length;
};
class FilterEffect : public CacheEffect
{
public:
    bool                    Contributing;
    BundleEntry             StartEntry, EndEntry;
    HMatrix                 BoundsMatrix;
    bool                   UpdateMatrix(const Matrix2F& boundsMatrix, const Matrix2F& nodeMatrix, bool forceUncache = false);
    virtual StateType      GetType() const ;
};
}}
namespace Scaleform { namespace Render {
bool FilterEffect::UpdateMatrix(const Matrix2F& boundsMatrix, const Matrix2F& newNodeMatrix, bool forceUncache)
{
    bool willCache = false;
    const Matrix2F& nodeMatrix = BoundsMatrix.GetTextureMatrix(1);
    Matrix2F zero;
    zero.SetZero();
    if (!forceUncache && BoundsMatrix.HasTextureMatrix(1) && nodeMatrix != zero)
    {
        const float tolerance = 0.0001f;
        bool deltaTrans = !Alg::ToleranceEqual(newNodeMatrix.Tx(), nodeMatrix.Tx(), tolerance) ||
                          !Alg::ToleranceEqual(newNodeMatrix.Ty(), nodeMatrix.Ty(), tolerance);
        bool deltaScale = !Alg::ToleranceEqual(newNodeMatrix.GetXScale(), nodeMatrix.GetXScale(), tolerance) ||
                          !Alg::ToleranceEqual(newNodeMatrix.GetYScale(), nodeMatrix.GetYScale(), tolerance);
        bool deltaRot   = !Alg::ToleranceEqual(newNodeMatrix.GetRotation(), nodeMatrix.GetRotation(), tolerance);
        const Matrix2F& oldBoundsMtx = BoundsMatrix.GetMatrix2D();
        deltaTrans |=   !Alg::ToleranceEqual(boundsMatrix.Tx(), oldBoundsMtx.Tx(), tolerance) ||
                        !Alg::ToleranceEqual(boundsMatrix.Ty(), oldBoundsMtx.Ty(), tolerance);
        deltaScale |=   !Alg::ToleranceEqual(boundsMatrix.GetXScale(), oldBoundsMtx.GetXScale(), tolerance) ||
                        !Alg::ToleranceEqual(boundsMatrix.GetYScale(), oldBoundsMtx.GetYScale(), tolerance);
        deltaRot   |=   !Alg::ToleranceEqual(boundsMatrix.GetRotation(), oldBoundsMtx.GetRotation(), tolerance);
        const FilterSet* filters = reinterpret_cast<const FilterSet*>(StartEntry.Key.GetData());
        willCache = filters->CanCacheAcrossTransform(deltaTrans, deltaRot, deltaScale);
    }
    if (willCache)
    {
        Matrix2F finalBounds(BoundsMatrix.GetUserDataFloat());
        Matrix2F deltaMatrix = BoundsMatrix.GetTextureMatrix(1);
        deltaMatrix.Invert();
        deltaMatrix.Append(newNodeMatrix);
        finalBounds.Append(deltaMatrix);
        BoundsMatrix.SetMatrix2D(finalBounds);
        BoundsMatrix.SetTextureMatrix(boundsMatrix, 0);
    }
    else
    {
        BoundsMatrix.SetTextureMatrix(newNodeMatrix, 1);
        BoundsMatrix.SetUserDataFloat(&(boundsMatrix.M[0][0]), 8);
        BoundsMatrix.SetMatrix2D(boundsMatrix);
        BoundsMatrix.SetTextureMatrix(boundsMatrix, 0);
    }
    return !willCache;
}
}}
