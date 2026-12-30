// src: Scaleform GFx 4.3.28, Src/GFx/GFx_SpriteDef.cpp, PlaceObject3Tag::Unpack
// src: PC_PDB_2019 0x142317830

namespace Scaleform { class MemoryHeap; }
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap
extern float real_477fff00;                    // 65535.0f

namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef unsigned char  UByte;
typedef unsigned char  UInt8;
typedef unsigned short UInt16;
typedef unsigned int   UInt32;

class MemoryHeap
{
public:
    virtual ~MemoryHeap() {}
    virtual void  Slot1() {}
    virtual void  Slot2() {}
    virtual void  Slot3() {}
    virtual void  Slot4() {}
    virtual void  Slot5() {}
    virtual void  Slot6() {}
    virtual void  Slot7() {}
    virtual void  Slot8() {}
    virtual void  Slot9() {}
    virtual void* Alloc(UPInt size, const void* info = 0);
};

class RefCountVImpl
{
public:
    virtual ~RefCountVImpl() {}
    void AddRef();
    void Release();
};

template<class T>
class Pickable
{
public:
    Pickable() : pV(0) {}
    explicit Pickable(T* p) : pV(p) {}
    T* GetPtr() const { return pV; }
    T* operator->() const { return pV; }
    T& operator*() const { return *pV; }
private:
    T* pV;
};

template<class C>
class Ptr
{
protected:
    C* pObject;
public:
    inline Ptr() : pObject(0) {}
    inline Ptr(C& robj) : pObject(&robj) {}
    inline Ptr(Pickable<C> v) : pObject(v.GetPtr()) {}
    inline Ptr(C* pobj)
    {
        if (pobj) pobj->AddRef();
        pObject = pobj;
    }
    inline Ptr(const Ptr<C>& src)
    {
        if (src.pObject) src.pObject->AddRef();
        pObject = src.pObject;
    }
    inline ~Ptr()
    {
        if (pObject) pObject->Release();
    }
    inline const Ptr<C>& operator = (const Ptr<C>& src)
    {
        if (src) src->AddRef();
        if (pObject) pObject->Release();
        pObject = src;
        return *this;
    }
    inline const Ptr<C>& operator = (C* psrc)
    {
        if (psrc) psrc->AddRef();
        if (pObject) pObject->Release();
        pObject = psrc;
        return *this;
    }
    inline const Ptr<C>& operator = (C& src)
    {
        if (pObject) pObject->Release();
        pObject = &src;
        return *this;
    }
    inline Ptr<C>& operator = (Pickable<C> src)
    {
        return Pick(src);
    }
    inline Ptr<C>& Pick(Pickable<C> v)
    {
        if (v.GetPtr() != pObject)
        {
            if (pObject) pObject->Release();
            pObject = v.GetPtr();
        }
        return *this;
    }
    inline C* GetPtr() const { return pObject; }
    inline C& operator * () const { return *pObject; }
    inline C* operator -> () const { return pObject; }
    inline operator C* () const { return pObject; }
};

namespace Render {

class Filter;

template<class T>
class Matrix2x4
{
public:
    __declspec(align(16)) T M[2][4];
};
typedef Matrix2x4<float> Matrix2F;

class Cxform
{
public:
    __declspec(align(16)) float M[2][4];
};

class FilterSet : public RefCountVImpl
{
public:
    FilterSet(Filter* filter = 0);
    void SetCacheAsBitmap(bool cache);

    void* operator new(UPInt sz, MemoryHeap* heap, int blocktype)
    {
        void* p = heap->Alloc(sz); return p;
    }
    void operator delete(void*, MemoryHeap*, int) {}

    char pad[0x38 - 8];
};

} // Render

namespace GFx {

struct StreamContext
{
    const UByte*    pData;
    UPInt           DataSize;
    UPInt           CurByteIndex;
    unsigned        CurBitIndex;

    StreamContext(const UByte* pdata, UPInt sz = ~(UPInt)0) :
    pData(pdata), DataSize(sz), CurByteIndex(0), CurBitIndex(0) {}

    UInt16      ReadU16();
    UInt8       ReadU8();
    void        ReadMatrix(Render::Matrix2F *pm);
    void        ReadCxformRgba(Render::Cxform *pcxform);
    void        Align();
    void        Skip(UInt32 d);
};

inline void StreamContext::Align()
{
    if (CurBitIndex != 0)
        ++CurByteIndex;
    CurBitIndex = 0;
}

inline UInt16 StreamContext::ReadU16()
{
    Align();
    UInt16 v = (UInt16((pData[CurByteIndex]) | (UInt32(pData[CurByteIndex+1])<<8)));
    CurByteIndex += sizeof(UInt16);
    return v;
}

inline UInt8 StreamContext::ReadU8()
{
    Align();
    return pData[CurByteIndex++];
}

inline void StreamContext::Skip(UInt32 d)
{
    Align();
    CurByteIndex += d;
}

template <class T>
unsigned LoadFilters(T* pin, Render::FilterSet* filters);

class ResourceId
{
    UInt32 Id;
public:
    ResourceId(UInt32 resId) { Id = resId; }
    ResourceId& operator = (ResourceId src) { Id = src.Id; return *this; }
};

struct CharPosInfoFlags
{
    enum
    {
        Flags_HasDepth          = 0x001,
        Flags_HasCharacterId    = 0x002,
        Flags_HasMatrix         = 0x004,
        Flags_HasCxform         = 0x008,
        Flags_HasRatio          = 0x010,
        Flags_HasFilters        = 0x020,
        Flags_HasClipDepth      = 0x040,
        Flags_HasBlendMode      = 0x080,
        Flags_HasClassName      = 0x100,
        Flags_HasVisibility     = 0x200,
    };
    UInt16 Flags;
    inline void SetMatrixFlag()        { Flags |= Flags_HasMatrix; }
    inline void SetCxFormFlag()        { Flags |= Flags_HasCxform; }
    inline void SetBlendModeFlag()     { Flags |= Flags_HasBlendMode; }
    inline void SetFiltersFlag()       { Flags |= Flags_HasFilters; }
    inline void SetClipDepthFlag()     { Flags |= Flags_HasClipDepth; }
    inline void SetRatioFlag()         { Flags |= Flags_HasRatio; }
    inline void SetCharacterIdFlag()   { Flags |= Flags_HasCharacterId; }
    inline void SetClassNameFlag()     { Flags |= Flags_HasClassName; }
    inline void SetVisibilityFlag()    { Flags |= Flags_HasVisibility; }
};

class CharPosInfo
{
public:
    Render::Cxform          ColorTransform;
    Render::Matrix2F        Matrix_1;
    Ptr<Render::FilterSet>  pFilters;
    float               Ratio;
    int                 Depth;
    ResourceId          CharacterId;
    const char*         ClassName;
    UInt16              ClipDepth;
    CharPosInfoFlags    Flags;
    UInt8               BlendMode;
    UInt8               Visible;

    inline void SetMatrixFlag()        { Flags.SetMatrixFlag(); }
    inline void SetCxFormFlag()        { Flags.SetCxFormFlag(); }
    inline void SetBlendModeFlag()     { Flags.SetBlendModeFlag(); }
    inline void SetFiltersFlag()       { Flags.SetFiltersFlag(); }
    inline void SetClipDepthFlag()     { Flags.SetClipDepthFlag(); }
    inline void SetRatioFlag()         { Flags.SetRatioFlag(); }
    inline void SetCharacterIdFlag()   { Flags.SetCharacterIdFlag(); }
    inline void SetClassNameFlag()     { Flags.SetClassNameFlag(); }
    inline void SetVisibilityFlag()    { Flags.SetVisibilityFlag(); }
};

class SwfEvent;
template<class T, int SID, class P> class ArrayLH;
struct ArrayDefaultPolicy;

class ExecuteTag
{
public:
    virtual ~ExecuteTag() {}
    virtual void V1() {}
    virtual void V2() {}
    virtual void V3() {}
    virtual void V4() {}
    virtual void V5() {}
    virtual void V6() {}
    virtual void V7() {}
};

class GFxPlaceObjectBase : public ExecuteTag
{
public:
    typedef ArrayLH<SwfEvent*, 260, ArrayDefaultPolicy> EventArrayType;
    enum PlaceActionType
    {
        Place_Add       = 0x00,
        Place_Move      = 0x01,
        Place_Replace   = 0x02,
    };
    struct UnpackedData
    {
        CharPosInfo         Pos;
        EventArrayType*     pEventHandlers;
        const char*         Name;
        PlaceActionType     PlaceType;
    };
    virtual void Unpack(UnpackedData& data) = 0;
    virtual void V9() {}
    virtual void V10() {}
};

class PlaceObject2Tag : public GFxPlaceObjectBase
{
public:
    enum PlaceObject2Flags
    {
        PO2_HasActions      = 0x80,
        PO2_HasClipBracket  = 0x40,
        PO2_HasName         = 0x20,
        PO2_HasRatio        = 0x10,
        PO2_HasCxform       = 0x08,
        PO2_HasMatrix       = 0x04,
        PO2_HasChar         = 0x02,
        PO2_FlagMove        = 0x01
    };
};

class PlaceObject3Tag : public GFxPlaceObjectBase
{
public:
    enum PlaceObject3Flags
    {
        PO3_Invisible       = 0x20,
        PO3_HasImage        = 0x10,
        PO3_HasClassName    = 0x08,
        PO3_BitmapCaching   = 0x04,
        PO3_HasBlendMode    = 0x02,
        PO3_HasFilters      = 0x01,
    };

    UByte pData[1];

    void Unpack(GFxPlaceObjectBase::UnpackedData& data);
protected:
    virtual void ProcessEventHandlers
        (UnpackedData& data, StreamContext& sc, const UByte* prawdata);
};

enum { StatMD_Tags_Mem = 260 };

void PlaceObject3Tag::Unpack(GFxPlaceObjectBase::UnpackedData& data)
{
    StreamContext    sc(pData);
    UByte   po2Flags = sc.ReadU8();
    if (po2Flags & PlaceObject2Tag::PO2_HasActions)
        sc.Skip(sizeof(GFxPlaceObjectBase::EventArrayType*));
    UByte   po3Flags = sc.ReadU8();
    data.Pos.Depth   = sc.ReadU16();
    if (po3Flags & PlaceObject3Tag::PO3_HasClassName)
    {
        data.Pos.SetClassNameFlag();
        sc.Align();
        data.Pos.ClassName = (const char*)pData + sc.CurByteIndex;
        char c;
        while ( (c=sc.ReadU8()) != 0) {}
    }
    if (po2Flags & PlaceObject2Tag::PO2_HasChar)
    {
        data.Pos.SetCharacterIdFlag();
        data.Pos.CharacterId = ResourceId(sc.ReadU16());
    }
    if (po2Flags & PlaceObject2Tag::PO2_HasMatrix)
    {
        data.Pos.SetMatrixFlag();
        sc.ReadMatrix(&data.Pos.Matrix_1);
    }
    if (po2Flags & PlaceObject2Tag::PO2_HasCxform)
    {
        data.Pos.SetCxFormFlag();
        sc.ReadCxformRgba(&data.Pos.ColorTransform);
    }
    if (po2Flags & PlaceObject2Tag::PO2_HasRatio)
    {
        data.Pos.SetRatioFlag();
        data.Pos.Ratio = (float)sc.ReadU16() / real_477fff00;
    }
    if (po2Flags & PlaceObject2Tag::PO2_HasName)
    {
        sc.Align();
        data.Name = (const char*)pData + sc.CurByteIndex;
        char c;
        while ( (c=sc.ReadU8()) != 0) {}
    }
    else
        data.Name = 0;
    if (po2Flags & PlaceObject2Tag::PO2_HasClipBracket)
    {
        data.Pos.ClipDepth = sc.ReadU16();
        data.Pos.SetClipDepthFlag();
    }
    if (po3Flags & PO3_HasFilters)
    {
        data.Pos.SetFiltersFlag();
        Ptr<Render::FilterSet> filters =
            *new(Scaleform_Memory_pGlobalHeap, StatMD_Tags_Mem) Render::FilterSet;
        if (LoadFilters(&sc, filters.GetPtr()))
            data.Pos.pFilters = filters;
    }
    if (po3Flags & PO3_HasBlendMode)
    {
        data.Pos.SetBlendModeFlag();
        UByte   blendMode = sc.ReadU8();
        if ((blendMode < 1) || (blendMode > 14))
        {
            blendMode = 1;
        }
        data.Pos.BlendMode = (UInt8) blendMode;
    }
    if (po3Flags & PO3_BitmapCaching)
    {
        UByte cabProperty = sc.ReadU8();
        Ptr<Render::FilterSet> pfilters = data.Pos.pFilters;
        if (cabProperty == 1)
        {
            if (!pfilters)
            {
                pfilters = *new(Scaleform_Memory_pGlobalHeap, StatMD_Tags_Mem) Render::FilterSet;
                data.Pos.pFilters = pfilters;
            }
            pfilters->SetCacheAsBitmap(true);
        }
        else if (pfilters)
        {
            pfilters->SetCacheAsBitmap(false);
        }
    }
    if (po3Flags & PlaceObject3Tag::PO3_Invisible)
    {
        data.Pos.Visible = sc.ReadU8();
        data.Pos.SetVisibilityFlag();
    }
    if (po2Flags & PlaceObject2Tag::PO2_HasActions)
    {
        ProcessEventHandlers(data, sc, pData);
    }
    else
        data.pEventHandlers = 0;

    bool    hasChar         = (po2Flags & PlaceObject2Tag::PO2_HasChar) != 0;
    bool    flagMove        = (po2Flags & PlaceObject2Tag::PO2_FlagMove) != 0;
    data.PlaceType = GFxPlaceObjectBase::Place_Add;
    if (hasChar && flagMove)
    {
        data.PlaceType = GFxPlaceObjectBase::Place_Replace;
    }
    else if (!hasChar && flagMove)
    {
        data.PlaceType = GFxPlaceObjectBase::Place_Move;
    }
}

}} // Scaleform::GFx
