// src: Scaleform GFx 4.3.28, Src/Render/Render_ShapeMeshProvider.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1421dd520
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned short      UInt16;
typedef unsigned long       UInt32;
}
inline void*   operator new        (Scaleform::UPInt n, void *ptr)   ;
inline void    operator delete     (void *ptr, void *ptr2)           ;
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
template<class T>
class AtomicValueBase
{
};
template<class T>
class AtomicPtr : public AtomicValueBase<T*>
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
class SysAllocBase
{
};
class SysAllocPaged : public SysAllocBase
{
};
}
namespace Scaleform {
struct AllocInfo
{
    unsigned    StatId;
    AllocInfo(unsigned statId, const char*, unsigned) : StatId(statId)
    { }
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    struct HeapDesc
    {
    };
    struct LimitHandler
    {
    };
protected:
    virtual ~MemoryHeap() ;
public:
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name,
                                   const HeapDesc& desc) = 0;
    virtual void    SetLimitHandler(LimitHandler* handler) = 0;
    virtual void    SetLimit(UPInt newLimit) = 0;
    virtual void    AddRef() = 0;
    virtual void    Release() = 0;
    virtual void*   Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void*   Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void*   Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void    Free(void* ptr) = 0;
    virtual void*   AllocAutoHeap(const void *thisPtr, UPInt size,
                                  const AllocInfo* info = 0) = 0;
    virtual void*   AllocAutoHeap(const void *thisPtr, UPInt size, UPInt align,
                                  const AllocInfo* info = 0) = 0;
};
}
namespace Scaleform {
class Memory
{
public:
    static MemoryHeap *Scaleform_Memory_pGlobalHeap;
    static void* __stdcall AllocAutoHeap(const void *p, UPInt size, const AllocInfo& info)              { return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(p, size, &info); }
    static void* __stdcall Realloc(void *p, UPInt newSize)         { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void         __stdcall Free(void *p)                    { return Scaleform_Memory_pGlobalHeap->Free(p); }
};
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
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
public:
     void    Release();
};
class RefCountVImpl : public RefCountImplCore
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
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline Ptr() : pObject(0)
    { }
    inline ~Ptr()
    {
        if (pObject) pObject->Release();
    }
    inline C* GetPtr() const               { return pObject; }
    inline C* operator -> ()  const        { return pObject; }
    inline operator C* () const            { return pObject; }
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
public:
    enum { StatId = SID };
    static void*   Alloc(const void* pheapAddr, UPInt size, const char*, unsigned)
    {
        return Memory::AllocAutoHeap(pheapAddr, size, AllocInfo(StatId, 0, 0));
    }
    static void*   Realloc(void* p, UPInt newSize, const char*, unsigned)
    {
        return Memory::Realloc(p, newSize);
    }
    static void Free(void *p)
    {
        Memory::Free(p);
    }
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<class T>
class ConstructorPOD
{
public:
    static void Construct(void *p, const T& source)
    {
        *(T*)p = source;
    }
    static void ConstructArray(void*, UPInt) {}
    static void Destruct(T*) {}
    static void DestructArray(T*, UPInt) {}
    static bool IsMovable() { return true; }
};
template<class T>
class ConstructorMov
{
public:
    static void Construct(void* p)
    {
        ::new(p) T;
    }
    static void Construct(void* p, const T& source);
    static void ConstructArray(void* p, UPInt count)
    {
        UByte* pdata = (UByte*)p;
        for (UPInt i=0; i< count; ++i, pdata += sizeof(T))
            Construct(pdata);
    }
    static void Destruct(T* p);
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i=0; i<count; ++i, --p)
            p->~T();
    }
    static bool IsMovable() ;
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
    UPInt GetMinCapacity() const { return 0; }
    UPInt GetGranularity() const { return 4; }
    bool  NeverShrinking() const { return 0; }
    UPInt GetCapacity()    const      { return Capacity; }
    void  SetCapacity(UPInt capacity) { Capacity = capacity; }
private:
    UPInt Capacity;
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    UPInt GetCapacity() const
    {
        return Policy.GetCapacity();
    }
    void Reserve(const void* pheapAddr, UPInt newCapacity)
    {
        if (Policy.NeverShrinking() && newCapacity < GetCapacity())
            return;
        if (newCapacity < Policy.GetMinCapacity())
            newCapacity = Policy.GetMinCapacity();
        if (newCapacity == 0)
        {
            if (Data)
            {
                Allocator::Free(Data);
                Data = 0;
            }
            Policy.SetCapacity(0);
        }
        else
        {
            UPInt gran = Policy.GetGranularity();
            newCapacity = (newCapacity + gran - 1) / gran * gran;
            if (Data)
            {
                if (Allocator::IsMovable())
                {
                    Data = (T*)Allocator::Realloc(Data, sizeof(T) * newCapacity, "c:\\users\\chaosen3\\f4decomp\\ext\\scaleform_gfx_4328\\src\\kernel\\SF_Array.h", 137);
                }
                else
                {
                    T* newData = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity, "c:\\users\\chaosen3\\f4decomp\\ext\\scaleform_gfx_4328\\src\\kernel\\SF_Array.h", 142);
                    UPInt i, s;
                    s = (Size < newCapacity) ? Size : newCapacity;
                    for (i = 0; i < s; ++i)
                    {
                        Allocator::Construct(&newData[i], Data[i]);
                        Allocator::Destruct(&Data[i]);
                    }
                    for (i = s; i < Size; ++i)
                    {
                        Allocator::Destruct(&Data[i]);
                    }
                    Allocator::Free(Data);
                    Data = newData;
                }
            }
            else
            {
                Data = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity, "c:\\users\\chaosen3\\f4decomp\\ext\\scaleform_gfx_4328\\src\\kernel\\SF_Array.h", 161);
            }
            Policy.SetCapacity(newCapacity);
        }
    }
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize)
        {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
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
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy>     BaseType;
    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(this, newSize);
        if(newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }
    void PushBack(const ValueType& val)
    {
        BaseType::ResizeNoConstruct(this, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    void    Clear()                     { Data.Resize(0); }
    void    PushBack(const ValueType& val)
    {
        Data.PushBack(val);
    }
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, SID>, SizePolicy> >
{
};
}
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
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
{
};
typedef Rect<float>  RectF;
template<>
class RectData<float>
{
public:
    __declspec(align(16)) float x1;
};
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
}}
namespace Scaleform { namespace Render {
class Image;
}}
namespace Scaleform { namespace Render {
class GradientRecord
{
};
class GradientData : public RefCountBase<GradientData, StatGroup_GFxMovieData+1>
{
public:
    void                SetMorphTo(const GradientData* morphTo) { pMorphTo = morphTo; }
    bool        operator == (const GradientData& other) const;
private:
    UInt16              RecordCount;
    GradientRecord*     pRecords;
    float               FocalRatio;
    const GradientData* pMorphTo;
};
}}
namespace Scaleform { namespace Render {
class StateData
{
};
}}
namespace Scaleform { namespace Render {
struct ShapePosInfo
{
    unsigned Pos;
    int StartX, StartY;
    int LastX, LastY;
    unsigned FillBase, StrokeBase;
    unsigned NumFillBits, NumStrokeBits;
    unsigned Fill0, Fill1, Stroke;
    float Sfactor;
    bool Initialized;
    ShapePosInfo(unsigned pos) : Pos(pos), StartX(0), StartY(0),
        LastX(0), LastY(0),         FillBase(0), StrokeBase(0), NumFillBits(0), NumStrokeBits(0),
        Fill0(0), Fill1(0), Stroke(0), Sfactor(1.0f), Initialized(false) {}
};
enum ShapePathType
{
    Shape_NewPath  = 1,
    Shape_NewLayer = 2,
    Shape_EndShape = 0
};
enum PathEdgeType
{
    Edge_LineTo  = 1,
    Edge_QuadTo  = 2,
    Edge_CubicTo = 3,
    Edge_EndPath = 0,
    Edge_MaxCoord = 6
};
struct ComplexFill : public RefCountBase<ComplexFill, StatRender_TreeCache_Mem>
{
    Ptr<Image>          pImage;
    Ptr<GradientData>   pGradient;
};
struct FillStyleType
{
    UInt32              Color;
    Ptr<ComplexFill>    pFill;
};
struct DashArray : public RefCountBase<DashArray, StatRender_TreeCache_Mem>
{
};
struct StrokeStyleType
{
    float               Width;
    float               Units;
    unsigned            Flags;
    float               Miter;
    UInt32              Color;
    Ptr<ComplexFill>    pFill;
    Ptr<DashArray>      pDashes;
};
class ShapeDataInterface : public RefCountBase<ShapeDataInterface, StatRender_TreeCache_Mem>
{
public:
    virtual bool     IsEmpty() const ;
    virtual unsigned GetFillStyleCount()   const = 0;
    virtual unsigned GetStrokeStyleCount() const = 0;
    virtual void GetFillStyle(unsigned idx, FillStyleType* p) const = 0;
    virtual void GetStrokeStyle(unsigned idx, StrokeStyleType* p) const = 0;
    virtual unsigned GetStartingPos() const = 0;
    virtual void Rewind() const ;
    virtual ShapePathType ReadPathInfo(ShapePosInfo* pos, float* coord, unsigned* styles) const = 0;
    virtual PathEdgeType ReadEdge(ShapePosInfo* pos, float* coord) const = 0;
};
}}
namespace Scaleform { namespace Render {
class MeshProvider
{
public:
    virtual unsigned    GetLayerCount() const ;
};
class MeshProvider_RCImpl : public RefCountBase<MeshProvider_RCImpl, Stat_Default_Mem>,
    public MeshProvider
{
};
}}
namespace Scaleform { namespace Render {
class MeshKeySet;
class MeshKeySetHandle
{
    friend class MeshKeyManager;
    AtomicPtr<MeshKeyManager> pManager;
    MeshKeySet* pKeySet;
};
class MeshProvider_KeySupport : public MeshProvider_RCImpl
{
    MeshKeySetHandle hKeySet;
};
}}
namespace Scaleform { namespace Render {
struct PathDataPackerTypes
{
};
template<class ContainerType> class PathDataEncoder : public PathDataPackerTypes
{
public:
    PathDataEncoder(ContainerType& data);
    void WriteChar(char v) { Data->PushBack(UInt8(v)); }
private:
    ContainerType*  Data;
};
template<class ContainerType>
PathDataEncoder<ContainerType>::PathDataEncoder(ContainerType& data) :
    Data(&data)
{
}
}}
namespace Scaleform { namespace Render {
template<class ContainerType>
class ShapeDataFloatTempl : public ShapeDataInterface
{
    enum DataStatus
    {
        Status_Clean,
        Status_StartLayer,
        Status_StartPath,
        Status_MoveTo,
        Status_EdgeTo,
        Status_EndPath,
        Status_EndShape
    };
    enum DataTags
    {
        Tag_NewLayer,
        Tag_NewPath,
        Tag_MoveTo,
        Tag_LineTo,
        Tag_QuadTo,
        Tag_CubicTo,
        Tag_EndPath,
        Tag_EndShape
    };
public:
    void Clear()
    {
        Status = Status_Clean;
        Fills.Clear();
        Strokes.Clear();
        Data->Clear();
        StartX = 0; StartY = 0;
        LastX = 0; LastY = 0;
    }
    void StartLayer()
    {
        PathDataEncoder<ContainerType> encoder(*Data);
        encoder.WriteChar(Tag_NewLayer);
        Status = Status_StartLayer;
    }
    void StartPath(unsigned leftStyle, unsigned rightStyle, unsigned strokeStyle);
    void MoveTo(float x, float y);
    void LineTo(float x, float y);
    void QuadTo(float cx, float cy, float ax, float ay);
    void CubicTo(float cx1, float cy1, float cx2, float cy2, float ax, float ay);
    void EndPath()
    {
        PathDataEncoder<ContainerType> encoder(*Data);
        encoder.WriteChar(Tag_EndPath);
        Status = Status_EndPath;
    }
    void EndShape()
    {
        if (Status != Status_EndShape)
        {
            if (Status == Status_Clean)
                return;
            if (Status != Status_EndPath)
                EndPath();
            PathDataEncoder<ContainerType> encoder(*Data);
            encoder.WriteChar(Tag_EndShape);
            Status = Status_EndShape;
        }
    }
    virtual unsigned        GetFillStyleCount()   const ;
    virtual unsigned        GetStrokeStyleCount() const ;
    virtual void            GetFillStyle(unsigned idx, FillStyleType* p) const ;
    virtual void            GetStrokeStyle(unsigned idx, StrokeStyleType* p) const ;
    virtual unsigned        GetStartingPos() const ;
    virtual ShapePathType   ReadPathInfo(ShapePosInfo* pos, float* coord, unsigned* styles) const;
    virtual PathEdgeType    ReadEdge(ShapePosInfo* pos, float* coord) const;
private:
    DataStatus                  Status;
    ArrayLH<FillStyleType>      Fills;
    ArrayLH<StrokeStyleType>    Strokes;
    ContainerType*              Data;
    unsigned                    StartingPos;
    float                       StartX, StartY;
    float                       LastX, LastY;
};
}}
namespace Scaleform { namespace Render {
struct MorphShapeData : public RefCountBase<MorphShapeData, StatRender_TreeCache_Mem>
{
    typedef ArrayLH_POD<UByte> ContainerType;
    Ptr<ShapeDataInterface>             pMorphTo;
    ArrayLH_POD<UByte>                  Container1;
    ArrayLH_POD<UByte>                  Container2;
    ShapeDataFloatTempl<ContainerType>  ShapeData1;
    ShapeDataFloatTempl<ContainerType>  ShapeData2;
};
class ShapeMeshProvider : public MeshProvider_KeySupport
{
public:
    struct DrawLayerType
    {
    };
private:
    void createMorphData();
    ArrayLH_POD<DrawLayerType>  DrawLayers;
    ArrayLH_POD<unsigned>       FillToStyleTable;
    Ptr<ShapeDataInterface>     pShapeData;
    Ptr<MorphShapeData>         pMorphData;
    RectF                       IdentityBounds;
    bool                        GradientMorph;
};
}}
namespace Scaleform { namespace Render {
void ShapeMeshProvider::createMorphData()
{
    ShapeDataInterface* morph1 = pShapeData;
    ShapeDataInterface* morph2 = pMorphData->pMorphTo;
    unsigned i;
    for(i = 0; i < morph1->GetFillStyleCount(); ++i)
    {
        FillStyleType fs1;
        morph1->GetFillStyle(i+1, &fs1);
        if (fs1.pFill.GetPtr() && fs1.pFill->pGradient.GetPtr())
        {
            FillStyleType fs2;
            morph2->GetFillStyle(i+1, &fs2);
            bool equals = (*fs1.pFill->pGradient) == (*fs2.pFill->pGradient);
            if (!equals)
            {
                fs1.pFill->pGradient->SetMorphTo(fs2.pFill->pGradient);
                GradientMorph = true;
            }
        }
    }
    for(i = 0; i < morph1->GetStrokeStyleCount(); ++i)
    {
        StrokeStyleType ss1;
        morph1->GetStrokeStyle(i+1, &ss1);
        if (ss1.pFill.GetPtr() && ss1.pFill->pGradient.GetPtr())
        {
            StrokeStyleType ss2;
            morph2->GetStrokeStyle(i+1, &ss2);
            bool equals = (*ss1.pFill->pGradient) == (*ss2.pFill->pGradient);
            if (!equals)
            {
                ss1.pFill->pGradient->SetMorphTo(ss2.pFill->pGradient);
                GradientMorph = true;
            }
        }
    }
    unsigned startPos1 = morph1->GetStartingPos();
    unsigned startPos2 = morph2->GetStartingPos();
    ShapePosInfo posInfo1(startPos1);
    ShapePosInfo posInfo2(startPos2);
    ShapePathType pathType1;
    ShapePathType pathType2;
    PathEdgeType  edgeType1;
    PathEdgeType  edgeType2;
    float coord1[Edge_MaxCoord];
    float coord2[Edge_MaxCoord];
    float start1[2];
    float start2[2];
    unsigned styles1[3];
    unsigned styles2[3];
    pMorphData->ShapeData1.Clear();
    pMorphData->ShapeData2.Clear();
    bool done = false;
    bool first = true;
    while(!done)
    {
        pathType1 = morph1->ReadPathInfo(&posInfo1, coord1, styles1);
        pathType2 = morph2->ReadPathInfo(&posInfo2, coord2, styles2);
        if (pathType1 == Shape_EndShape || pathType2 == Shape_EndShape)
        {
            pMorphData->ShapeData1.EndShape();
            pMorphData->ShapeData2.EndShape();
            break;
        }
        if (pathType1 == Shape_NewLayer || first)
        {
            pMorphData->ShapeData1.StartLayer();
            pMorphData->ShapeData2.StartLayer();
            first = false;
        }
        pMorphData->ShapeData1.StartPath(styles1[0], styles1[1], styles1[2]);
        pMorphData->ShapeData2.StartPath(styles1[0], styles1[1], styles1[2]);
        pMorphData->ShapeData1.MoveTo(coord1[0], coord1[1]);
        pMorphData->ShapeData2.MoveTo(coord2[0], coord2[1]);
        start1[0] = coord1[0]; start1[1] = coord1[1];
        start2[0] = coord2[0]; start2[1] = coord2[1];
        for(;;)
        {
            ShapePosInfo prevPos1 = posInfo1;
            ShapePosInfo prevPos2 = posInfo2;
            edgeType1 = morph1->ReadEdge(&posInfo1, coord1);
            edgeType2 = morph2->ReadEdge(&posInfo2, coord2);
            if (edgeType1 == Edge_EndPath && edgeType2 == Edge_EndPath)
            {
                pMorphData->ShapeData1.EndPath();
                pMorphData->ShapeData2.EndPath();
                break;
            }
            else
            if (edgeType1 == Edge_EndPath)
            {
                posInfo2 = prevPos2;
                pMorphData->ShapeData1.EndPath();
                pMorphData->ShapeData2.EndPath();
                pathType1 = morph1->ReadPathInfo(&posInfo1, coord1, styles1);
                if (pathType1 == Shape_EndShape)
                {
                    pMorphData->ShapeData1.EndShape();
                    pMorphData->ShapeData2.EndShape();
                    done = true;
                    break;
                }
                pMorphData->ShapeData1.StartPath(styles1[0], styles1[1], styles1[2]);
                pMorphData->ShapeData2.StartPath(styles1[0], styles1[1], styles1[2]);
                pMorphData->ShapeData1.MoveTo(coord1[0], coord1[1]);
                pMorphData->ShapeData2.MoveTo(start2[0], start2[1]);
                start1[0] = coord1[0]; start1[1] = coord1[1];
            }
            else
            if (edgeType2 == Edge_EndPath)
            {
                posInfo1 = prevPos1;
                pMorphData->ShapeData1.EndPath();
                pMorphData->ShapeData2.EndPath();
                pathType2 = morph2->ReadPathInfo(&posInfo2, coord2, styles2);
                if (pathType2 == Shape_EndShape)
                {
                    pMorphData->ShapeData1.EndShape();
                    pMorphData->ShapeData2.EndShape();
                    done = true;
                    break;
                }
                pMorphData->ShapeData1.StartPath(styles1[0], styles1[1], styles1[2]);
                pMorphData->ShapeData2.StartPath(styles1[0], styles1[1], styles1[2]);
                pMorphData->ShapeData1.MoveTo(start1[0], start1[1]);
                pMorphData->ShapeData2.MoveTo(coord2[0], coord2[1]);
                start2[0] = coord2[0]; start2[1] = coord2[1];
            }
            else
            {
                if (edgeType1 != edgeType2)
                {
                    if (edgeType1 == Edge_LineTo && edgeType2 == Edge_QuadTo)
                    {
                        coord1[2] = coord1[0];
                        coord1[3] = coord1[1];
                        coord1[0] = (start1[0] + coord1[2]) / 2;
                        coord1[1] = (start1[1] + coord1[3]) / 2;
                        edgeType1 = Edge_QuadTo;
                    }
                    if (edgeType1 == Edge_QuadTo && edgeType2 == Edge_LineTo)
                    {
                        coord2[2] = coord2[0];
                        coord2[3] = coord2[1];
                        coord2[0] = (start2[0] + coord2[2]) / 2;
                        coord2[1] = (start2[1] + coord2[3]) / 2;
                        edgeType2 = Edge_QuadTo;
                    }
                }
                if (edgeType1 == Edge_LineTo)
                {
                    pMorphData->ShapeData1.LineTo(coord1[0], coord1[1]);
                    pMorphData->ShapeData2.LineTo(coord2[0], coord2[1]);
                    start1[0] = coord1[0]; start1[1] = coord1[1];
                    start2[0] = coord2[0]; start2[1] = coord2[1];
                }
                else
                if (edgeType1 == Edge_QuadTo)
                {
                    pMorphData->ShapeData1.QuadTo(coord1[0], coord1[1], coord1[2], coord1[3]);
                    pMorphData->ShapeData2.QuadTo(coord2[0], coord2[1], coord2[2], coord2[3]);
                    start1[0] = coord1[2]; start1[1] = coord1[3];
                    start2[0] = coord2[2]; start2[1] = coord2[3];
                }
                else
                if (edgeType1 == Edge_CubicTo)
                {
                    pMorphData->ShapeData1.CubicTo(coord1[0], coord1[1], coord1[2], coord1[3], coord1[4], coord1[5]);
                    pMorphData->ShapeData2.CubicTo(coord2[0], coord2[1], coord2[2], coord2[3], coord2[4], coord2[5]);
                    start1[0] = coord1[4]; start1[1] = coord1[5];
                    start2[0] = coord2[4]; start2[1] = coord2[5];
                }
            }
        }
    }
}
}}
