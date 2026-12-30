// src: Scaleform GFx 4.3.28, Src/Render/Render_TextPrimitiveBundle.cpp:518, TextPrimitiveBundle::addAndPinBatchLayers
#include <stddef.h>

namespace Scaleform {

typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned short      UInt16;
typedef short               SInt16;
typedef unsigned int        UInt32;
typedef size_t              UPInt;

} // Scaleform

inline void* operator new(Scaleform::UPInt, void* ptr) { return ptr; }
inline void operator delete(void*, void*);

namespace Scaleform {

// src: Kernel/SF_Stats.h:42
enum StatBasicValues
{
    StatGroup_Default = 0,
    StatGroup_Core    = 16,
    Stat_Mem          = StatGroup_Default + 1,
    Stat_Default_Mem  = Stat_Mem + 1,
    StatHeap_Start    = StatGroup_Core,
    Stat_MaxId        = 64 << 6,
    Stat_EntryCount   = 512,
    HeapId_Default    = 1
};

// src: GFx/GFx_Stats.h:38
enum StatGroup
{
    StatGroup_Renderer = 1 << 6
};

// src: Render/Render_Stats.h:24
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

// src: Kernel/SF_AllocInfo.h:33 (non-debug form, Kernel/SF_AllocInfo.h:56)
struct AllocInfo
{
    unsigned StatId;
    AllocInfo() : StatId(Stat_Default_Mem) { }
    AllocInfo(unsigned statId, const char*, unsigned) : StatId(statId) { }
    AllocInfo(const AllocInfo& src) : StatId(src.StatId) { }
};

class MemoryHeap
{
public:
    // Fourteen preceding slots to AllocAutoHeap (call [rax+0x70]).
    // src: Kernel/SF_MemoryHeap.h:418 (AllocAutoHeap)
    virtual void  v00();
    virtual void  v01();
    virtual void  v02();
    virtual void  v03();
    virtual void  v04();
    virtual void  v05();
    virtual void  v06();
    virtual void  v07();
    virtual void  v08();
    virtual void  v09();
    virtual void  v10();
    virtual void  v11();
    virtual void  v12();
    virtual void  v13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

} // Scaleform

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap; // src: Scaleform::Memory::pGlobalHeap, Kernel/SF_Memory.h:107

namespace Scaleform {

// src: Kernel/SF_List.h:35
template<class T>
struct ListNode
{
    union { T* pPrev; void* pVoidPrev; };
    union { T* pNext; void* pVoidNext; };
};

// src: Kernel/SF_List.h (List, Root member)
template<class T, class B = T>
class List
{
public:
    ListNode<B> Root;
};

class RefCountImplCore
{
protected:
    volatile int RefCount; // src: Kernel/SF_RefCount.h:70
public:
    RefCountImplCore() : RefCount(1) { }
    virtual ~RefCountImplCore();
};

class RefCountImpl : public RefCountImplCore
{
public:
    void AddRef();
    void Release();
};

class RefCountNTSImplCore
{
protected:
    mutable int RefCount; // src: Kernel/SF_RefCount.h:106
public:
    RefCountNTSImplCore() : RefCount(1) { }
    virtual ~RefCountNTSImplCore();
};

class RefCountNTSImpl : public RefCountNTSImplCore
{
public:
    void AddRef() const { RefCount++; } // src: Kernel/SF_RefCount.h:169
    void Release() const;
};

// src: Kernel/SF_Memory.h:162
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;

// src: Kernel/SF_Memory.h:165 (placement form at Kernel/SF_Memory.h:172)
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
public:
    RefCountBaseStatImpl() { }
    void* operator new(UPInt sz, MemAddressPtr adr)
    {
        AllocInfo info(StatType, "", 0);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(adr, sz, &info);
    }
    void operator delete(void* p) { }
    void operator delete(void*, MemAddressPtr) { } // src: Kernel/SF_Memory.h:195
};

// src: Kernel/SF_RefCount.h:242
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
public:
    RefCountBase() : RefCountBaseStatImpl<RefCountImpl, Stat>() { }
};

// src: Kernel/SF_RefCount.h:272
template<class C, int Stat>
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
{
public:
    RefCountBaseNTS() : RefCountBaseStatImpl<RefCountNTSImpl, Stat>() { }
};

// src: Kernel/SF_RefCount.h:364
template<class C>
class Ptr
{
protected:
    C* pObject;
public:
    Ptr() : pObject(0) { }
    Ptr(C& robj) : pObject(&robj) { }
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
    const Ptr<C>& operator = (const Ptr<C>& src)
    {
        if (src.pObject) src.pObject->AddRef();
        if (pObject) pObject->Release();
        pObject = src.pObject;
        return *this;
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
    C* GetPtr() const { return pObject; }
    C& operator * () const { return *pObject; }
    C* operator -> () const { return pObject; }
    operator C* () const { return pObject; }
};

// src: Kernel/SF_Allocator.h:75
template<class T, class S>
T* ConstructAlt(void* p, const S& source)
{
    return ::new(p) T(source);
}

// src: Kernel/SF_Allocator.h:261
template<class T>
class ConstructorPOD
{
public:
    static void Construct(void* p, const T& source) { *p = source; }
    static void DestructArray(T*, UPInt) { }
    static bool IsMovable() { return true; }
};

// src: Kernel/SF_Allocator.h:313
template<class T>
class ConstructorMov
{
public:
    static void Construct(void* p, const T& source) { ::new(p) T(source); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
    static bool IsMovable() { return true; }
};

template<int SID> struct AllocatorBaseLH { };
template<int SID> struct AllocatorBaseDH { };

// src: Kernel/SF_Allocator.h:466
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH : AllocatorBaseLH<SID>, ConstructorMov<T> { };
// src: Kernel/SF_Allocator.h:465
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> { };
// src: Kernel/SF_Allocator.h:467
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH : AllocatorBaseDH<SID>, ConstructorMov<T> { };
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH_POD : AllocatorBaseDH<SID>, ConstructorPOD<T> { };

// src: Kernel/SF_Array.h:33
struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) { }
    UPInt GetMinCapacity() const { return 0; }
    UPInt GetGranularity() const { return 4; }
    bool  NeverShrinking() const { return false; }
    UPInt GetCapacity() const { return Capacity; }
    void  SetCapacity(UPInt capacity) { Capacity = capacity; }
private:
    UPInt Capacity;
};

// src: Kernel/SF_Array.h:78
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    ArrayDataBase() : Data(0), Size(0), Policy() { }
    UPInt GetCapacity() const { return Policy.GetCapacity(); }
    void Reserve(const void* pheapAddr, UPInt newCapacity);
    // src: Kernel/SF_Array.h:173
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
    T*         Data;
    UPInt      Size;
    SizePolicy Policy;
};

// src: Kernel/SF_Array.h:208
template<class T, class Allocator, class SizePolicy> struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef T ValueType;
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;
    ArrayData() : BaseType() { }
    // src: Kernel/SF_Array.h:239
    void PushBack(const T& val)
    {
        BaseType::ResizeNoConstruct(this, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }
};

// src: Kernel/SF_Array.h:272
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef T ValueType;
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;
    ArrayDataDH(MemoryHeap* heap) : BaseType(), pHeap(heap) { }
    MemoryHeap* pHeap;
};

// src: Kernel/SF_Array.h:418
template<class ArrayData> class ArrayBase
{
    typedef typename ArrayData::ValueType ValueType;
public:
    ArrayBase() : Data() { }
    ArrayBase(MemoryHeap* heap) : Data(heap) { }
    UPInt GetSize() const { return Data.Size; }
    ValueType& operator [] (UPInt index) { return Data.Data[index]; }
    const ValueType& operator [] (UPInt index) const { return Data.Data[index]; }
    void PushBack(const ValueType& val) { Data.PushBack(val); }
    ArrayData Data;
};

// src: Kernel/SF_Array.h:862
template<class T, int SID = Stat_Default_Mem, class SizePolicy = ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
public:
    ArrayLH() : ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >() { }
};

// src: Kernel/SF_Array.h:908
template<class T, int SID = Stat_Default_Mem, class SizePolicy = ArrayDefaultPolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >
{
public:
    ArrayDH(MemoryHeap* heap) : ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >(heap) { }
};

// src: Kernel/SF_Array.h:932
template<class T, int SID = Stat_Default_Mem, class SizePolicy = ArrayDefaultPolicy>
class ArrayDH_POD : public ArrayBase<ArrayDataDH<T, AllocatorDH_POD<T, SID>, SizePolicy> >
{
public:
    ArrayDH_POD(MemoryHeap* heap) : ArrayBase<ArrayDataDH<T, AllocatorDH_POD<T, SID>, SizePolicy> >(heap) { }
};

} // Scaleform

// src: Kernel/SF_HeapNew.h:45
#define SF_HEAP_AUTO_NEW(addr) new((Scaleform::MemAddressPtr)((void*)(addr)))

namespace Scaleform { namespace Render {

class HAL;
class Mesh;
class MeshKey;
class VectorGlyphShape;
class PrimitiveFill;
class GlyphCache;
class Renderer2DImpl;
class RenderQueueProcessor;
class TreeCacheNode;
class MeshBase;
class VertexOutput;
class FillData;
struct StrokeGenerator;
struct ToleranceParams;
class PrimitiveBatch;
struct TextNotifier;
struct TextMeshEntry;
class TextPrimitiveBundle;

// src: Render/Render_GlyphParam.h:30
enum TextLayerType
{
    TextLayer_Background,
    TextLayer_Selection,
    TextLayer_Shadow,
    TextLayer_ShadowText,
    TextLayer_RasterText,
    TextLayer_PackedText,
    TextLayer_PackedDFAText,
    TextLayer_Images,
    TextLayer_Shapes,
    TextLayer_Underline,
    TextLayer_Cursor,
    TextLayer_Mask,
    TextLayer_Shapes_Masked,
    TextLayer_Underline_Masked
};

struct RectF { float x1, y1, x2, y2; };
struct Matrix2F { float elements[6]; };

namespace MatrixPoolImpl {

class DataHeader;

// src: Render/Render_MatrixPool.h:145
struct EntryHandle
{
    union {
        DataHeader*  pHeader;
        EntryHandle* pNext;
    };
    void AddRef();
    void Release();
};

// src: Render/Render_MatrixPool.h:205
class DataHeader
{
public:
    EntryHandle* pHandle;
    UInt32       RefCount;
    SInt16       DataPageOffset;
    UByte        UnitSize;
    UByte        Format;
    void AddRef() { RefCount++; } // src: Render/Render_MatrixPool.h:215
    void Release();
};

inline void EntryHandle::AddRef() { pHeader->AddRef(); } // src: Render/Render_MatrixPool.h:249
inline void EntryHandle::Release() { pHeader->Release(); } // src: Render/Render_MatrixPool.h:250

extern EntryHandle Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle; // src: Render/Render_MatrixPool.h:283 (NullHandle)

// src: Render/Render_MatrixPool.h:276
class HMatrix
{
    EntryHandle* pHandle;
public:
    HMatrix() : pHandle(&Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle) { }
    HMatrix(const HMatrix& other) : pHandle(other.pHandle) // src: Render/Render_MatrixPool.h:295
    {
        if (pHandle != &Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle)
            pHandle->AddRef();
    }
    ~HMatrix() // src: Render/Render_MatrixPool.h:300
    {
        if (pHandle != &Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle)
            pHandle->Release();
    }
};

} // namespace MatrixPoolImpl

using MatrixPoolImpl::HMatrix;

// src: Render/Render_Primitive.h:807
class RenderQueueItem
{
public:
    enum QIPrepareResult
    {
        QIP_Done,
        QIP_NeedCache
    };
    // src: Render/Render_Primitive.h:818
    class Interface
    {
    public:
        virtual ~Interface();
        virtual QIPrepareResult Prepare(RenderQueueItem&, RenderQueueProcessor&, bool);
        virtual void            EmitToHAL(RenderQueueItem&, RenderQueueProcessor&);
    };
};

// src: Render/Render_Primitive.h:139
class MeshProvider
{
public:
    virtual ~MeshProvider();
    virtual void     AddRef();
    virtual void     Release();
    virtual bool     GetData(MeshBase* mesh, VertexOutput* out, unsigned meshGenFlags);
    virtual void     OnEvict(MeshBase* mesh);
    virtual RectF    GetIdentityBounds() const;
    virtual RectF    GetBounds(const Matrix2F& m) const;
    virtual RectF    GetCorrectBounds(const Matrix2F& m, float morphRatio, StrokeGenerator* gen, const ToleranceParams* tol) const;
    virtual bool     HitTestShape(const Matrix2F& m, float x, float y, float morphRatio, StrokeGenerator* gen, const ToleranceParams* tol) const;
    virtual unsigned GetLayerCount() const;
    virtual unsigned GetFillCount(unsigned layer, unsigned meshGenFlags) const;
    virtual void     GetFillData(FillData* data, unsigned layer, unsigned fillIndex, unsigned meshGenFlags);
    virtual void     GetFillMatrix(MeshBase* mesh, Matrix2F* matrix, unsigned layer, unsigned fillIndex, unsigned meshGenFlags);
    virtual bool     IsValid() const;
};

class SortKey
{
public:
    void* pImpl;
    void* Data;
};

class Bundle;

// src: Render/Render_Bundle.h:316
class BundleEntry
{
public:
    BundleEntry*  pNextPattern;
    BundleEntry*  pChain;
    UInt16        ChainHeight;
    UInt16        IndexHint;
    SortKey       Key;
    Ptr<Bundle>   pBundle;
    bool          Removed;
    TreeCacheNode* pSourceNode;
};

// src: Render/Render_Bundle.h:521
class Bundle : public RefCountBaseNTS<Bundle, StatRender_RenderPipeline_Mem>
{
protected:
    ArrayLH<BundleEntry*> Entries;
    BundleEntry* pTop;
    bool         NeedUpdate;
public:
    unsigned FrameId;
    Bundle(BundleEntry* top);
    virtual void InsertEntry(UPInt index, BundleEntry* shape);
    virtual void RemoveEntries(UPInt index, UPInt count);
    virtual void UpdateMesh(BundleEntry* entry);
};

// src: Render/Render_TreeCacheNode.h:215 (layout to SorterShapeNode verified from the code)
class TreeCacheNode
{
public:
    char pad[0x70 - 8];
    virtual ~TreeCacheNode();
    HAL* GetHAL() const; // src: Render/Render_TreeCacheNode.h:298
};

// src: Render/Render_TreeCacheNode.h:545
class TreeCacheMeshBase : public TreeCacheNode
{
public:
    BundleEntry SorterShapeNode;
    HMatrix     M;
};

// src: Render/Render_TreeCacheText.h:30
class TreeCacheText : public TreeCacheMeshBase
{
};

// src: Render/Render_TextMeshProvider.h:263
struct TextMeshLayer
{
    TextLayerType       Type;
    unsigned            Start;
    unsigned            Count;
    Ptr<Mesh>           pMesh;
    Ptr<MeshKey>        pMeshKey;
    Ptr<VectorGlyphShape> pShape;
    HMatrix             M;
    Ptr<PrimitiveFill>  pFill;
    float               SizeScale;
};

// src: Render/Render_TextMeshProvider.h:309 (MeshProvider first base: vptr at offset 0)
class TextMeshProvider : public MeshProvider, public ListNode<TextMeshProvider>
{
public:
    // src: Render/Render_TextMeshProvider.h:312
    enum BatchFlags
    {
        BF_Valid           = 0x0001,
        BF_InUseList       = 0x0002,
        BF_InPinList       = 0x0004,
        BF_Clip            = 0x0008,
        BF_Creating        = 0x0010,
        BF_Created         = 0x0020,
        BF_HasVectorGlyphs = 0x0040,
        BF_HasUnderlines   = 0x0080,
        BF_HasMask         = 0x0100,
        BF_DistField       = 0x0200
    };
    virtual unsigned GetLayerCount() const; // src: Render/Render_TextMeshProvider.h:383
    const TextMeshLayer& GetLayer(unsigned idx) const { return Layers[idx]; } // src: Render/Render_TextMeshProvider.h:337
          TextMeshLayer& GetLayer(unsigned idx)       { return Layers[idx]; }
    void Pin() { PinCount++; } // src: Render/Render_TextMeshProvider.h:403
    bool HasMask() const { return (Flags & BF_HasMask) != 0; } // src: Render/Render_TextMeshProvider.h:415
    HMatrix UpdateMaskClearBounds(HMatrix viewMat); // src: Render/Render_TextMeshProvider.h:421
private:
    GlyphCache*                   pCache;
    unsigned                      Flags;
    ArrayDH_POD<TextNotifier*>    Notifiers;
    ArrayDH<TextMeshEntry>        Entries;
    ArrayDH<TextMeshLayer>        Layers;
    UPInt                         PinCount;
    TextPrimitiveBundle*          pBundle;
    BundleEntry*                  pBundleEntry;
};

// src: Render/Render_Primitive.h:881
class Primitive : public RefCountBase<Primitive, StatRender_RenderPipeline_Mem>,
                  public RenderQueueItem::Interface
{
public:
    HAL*                    pHAL;
    Ptr<PrimitiveFill>      pFill;
    List<PrimitiveBatch>    Batches;
    const UByte             MatricesPerMesh;
    struct MeshEntry
    {
        HMatrix    M;
        Ptr<Mesh>  pMesh;
    };
    ArrayLH<MeshEntry> Meshes;
    unsigned           ModifyIndex;
    Primitive(HAL* phal, PrimitiveFill* pfill);
    ~Primitive();
    PrimitiveFill* GetFill() const { return pFill; } // src: Render/Render_Primitive.h:909
    bool           Insert(unsigned index, Mesh* pmesh, const HMatrix& m);
    unsigned       GetMeshCount() const { return (unsigned)Meshes.GetSize(); } // src: Render/Render_Primitive.h:916
    virtual RenderQueueItem::QIPrepareResult Prepare(RenderQueueItem&, RenderQueueProcessor&, bool);
    virtual void EmitToHAL(RenderQueueItem&, RenderQueueProcessor&);
};

// src: Render/Render_TextPrimitiveBundle.h:33
struct TextLayerPrimitive : public Primitive
{
    TextLayerType Type;
    ArrayLH<BundleEntry*> Entries;
    TextLayerPrimitive(HAL* hal, TextLayerType type, PrimitiveFill* fill)
        : Primitive(hal, fill), Type(type)
    {
    }
    // src: Render/Render_TextPrimitiveBundle.cpp:337
    bool AddEntry(BundleEntry* e, Mesh* pmesh, const HMatrix& m)
    {
        if (Insert(GetMeshCount(), pmesh, m))
        {
            Entries.PushBack(e);
            return true;
        }
        return false;
    }
};

// src: Render/Render_Primitive.h:1207
class MaskPrimitive : public RefCountBase<MaskPrimitive, StatRender_RenderPipeline_Mem>,
                      public RenderQueueItem::Interface
{
public:
    MaskPrimitive() { } // src: Render/Render_Primitive.h:1211
    UPInt GetMaskCount() const { return MaskAreas.GetSize(); } // src: Render/Render_Primitive.h:1213
    void  Insert(UPInt index, const HMatrix& m);
    virtual void EmitToHAL(RenderQueueItem&, RenderQueueProcessor&);
private:
    ArrayLH<HMatrix> MaskAreas;
};

// src: Render/Render_Containers.h:1125
template<class C, int InternalSize = 2>
class ArrayReserveLH_Mov
{
    UPInt   Size;
    struct AllocData
    {
        C*    pData;
        UPInt Reserve;
    };
    union {
        AllocData AD;
        UByte     Raw[InternalSize * sizeof(C)];
    };
    C* insertSpot(UPInt index); // src: Render/Render_Containers.h:1162
public:
    ArrayReserveLH_Mov() : Size(0) { }
    // src: Render/Render_Containers.h:1235
    bool InsertAt(UPInt index, const C& val)
    {
        C* p = insertSpot(index);
        if (p)
        {
            ConstructAlt<C>(p, val);
            return true;
        }
        return false;
    }
    // src: Render/Render_Containers.h:1295
    UPInt    GetSize() const { return Size; }
    const C* GetBuffer() const { return (Size > InternalSize) ? AD.pData : Raw; }
          C* GetBuffer()       { return (Size > InternalSize) ? AD.pData : (C*)Raw; }
    // src: Render/Render_Containers.h:1299
    const C& operator [] (UPInt index) const { return GetBuffer()[index]; }
          C& operator [] (UPInt index)       { return GetBuffer()[index]; }
};

// src: Render/Render_TextPrimitiveBundle.h:64
class TextPrimitiveBundle : public Bundle, public RenderQueueItem::Interface
{
public:
    TextPrimitiveBundle();
    ~TextPrimitiveBundle();
private:
    bool addAndPinBatchLayers(TreeCacheText* textCache, TextMeshProvider* tm); // src: Render/Render_TextPrimitiveBundle.h:93
    ArrayReserveLH_Mov<Ptr<TextLayerPrimitive> > Layers;
    Ptr<MaskPrimitive> pMaskPrimitive;
};

// src: Render/Render_TextPrimitiveBundle.cpp:518
bool TextPrimitiveBundle::addAndPinBatchLayers(TreeCacheText* textCache, TextMeshProvider* tm)
{
    BundleEntry* entry = &textCache->SorterShapeNode;
    unsigned tfLayerCount = tm->GetLayerCount();
    unsigned tfLayerIndex;
    UPInt    layerIndex;

    for (tfLayerIndex = 0, layerIndex = 0; tfLayerIndex < tfLayerCount; tfLayerIndex ++)
    {
        const TextMeshLayer&  layer = tm->GetLayer(tfLayerIndex);
        TextLayerPrimitive*   primitive = 0;

        while(layerIndex < Layers.GetSize())
        {
            TextLayerPrimitive* p = Layers[layerIndex];
            if (p->Type >= layer.Type)
            {
                if ((p->Type == layer.Type) &&
                    (p->GetFill() == layer.pFill.GetPtr()))
                {
                    primitive = p;
                    break;
                }

                if ((p->Type > layer.Type) ||
                    (p->GetFill() > layer.pFill.GetPtr()))
                {
                    break;
                }
            }
            layerIndex++;
        }

        if (!primitive)
        {
            primitive = SF_HEAP_AUTO_NEW(this)
                TextLayerPrimitive(textCache->GetHAL(), layer.Type, layer.pFill);
            if (!primitive)
                return false;
            Layers.InsertAt(layerIndex, primitive);
            primitive->Release();
        }

        primitive->AddEntry(entry, layer.pMesh, layer.M);
        tm->Pin();
    }

    if (tm->HasMask())
    {
        if (!pMaskPrimitive)
        {
            pMaskPrimitive = *SF_HEAP_AUTO_NEW(this) MaskPrimitive();
        }
        if (pMaskPrimitive)
        {
            pMaskPrimitive->Insert(pMaskPrimitive->GetMaskCount(),
                                   tm->UpdateMaskClearBounds(textCache->M));
        }
    }

    return true;
}

}} // Scaleform::Render
