// src: Scaleform GFx 4.3.28, Src/GFx/GFx_MovieDef.cpp:409 (MovieDataDef::LoadTaskData::InitImageFileMovieDef),
//      Src/GFx/GFx_MovieDef.cpp:100 (DataAllocator::AllocIndividual),
//      Src/GFx/GFx_MovieDef.h (LoadTaskData, DataAllocator, GFxPlaceObjectUnpacked),
//      Src/GFx/GFx_CharPosInfo.h (CharPosInfo, CharPosInfoFlags),
//      Src/GFx/GFx_Resource.h (ResourceId, Resource),
//      Src/GFx/GFx_ImageCreator.h (ImageCreateInfo, ImageCreator),
//      Src/Render/Render_CxForm.h (Cxform), Src/Render/Render_Matrix2x4.h (Matrix2x4),
//      Src/Kernel/SF_RefCount.h (RefCountImpl, RefCountVImpl, Ptr),
//      Src/Kernel/SF_Atomic.h (Lock, Lock::Locker), Src/Kernel/SF_Array.h (ArrayLH)
// src: PC_PDB_2019 0x1421fba80
#include "f4_common.h"

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);

inline void* operator new(size_t, void* where) { return where; }
inline void  operator delete(void*, void*) {}

namespace Scaleform {

typedef size_t         UPInt;
typedef unsigned char  UByte;
typedef unsigned char  UInt8;
typedef unsigned short UInt16;
typedef unsigned int   UInt32;

struct AllocInfo
{
    unsigned StatId;
    AllocInfo(unsigned statId, const char* = 0, unsigned = 0) : StatId(statId) {}
};

class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void        CreateArena() = 0;
    virtual void        DestroyArena() = 0;
    virtual bool        ArenaIsEmpty() = 0;
    virtual MemoryHeap* CreateHeap() = 0;
    virtual void        SetLimitHandler() = 0;
    virtual void        SetLimit() = 0;
    virtual void        AddRef() = 0;
    virtual void        Release() = 0;
    virtual void*       Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void*       Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void*       Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void        Free(void* ptr) = 0;
};

class Memory
{
public:
    static void* AllocInHeap(MemoryHeap* heap, UPInt size) { return heap->Alloc(size); }
};

class Lock
{
    void* cs[5];
public:
    inline void DoLock() { ::EnterCriticalSection(&cs); }
    inline void Unlock() { ::LeaveCriticalSection(&cs); }

    class Locker
    {
    public:
        Lock* pLock;
        inline Locker(Lock* plock)
        {
            pLock = plock;
            pLock->DoLock();
        }
        inline ~Locker()
        {
            pLock->Unlock();
        }
    };
};

class RefCountImplCore
{
protected:
    int RefCount;
public:
    RefCountImplCore() : RefCount(1) {}
    virtual ~RefCountImplCore();
};

class RefCountImpl : public RefCountImplCore
{
public:
    void AddRef();
    void Release();
};

class RefCountVImpl : public RefCountImplCore
{
public:
    virtual void AddRef();
    virtual void Release();
};

template<int Stat>
class NewOverrideBase
{
public:
    void* operator new(UPInt sz, MemoryHeap* pheap)
    {
        return Memory::AllocInHeap(pheap, sz);
    }
    void operator delete(void*, MemoryHeap*) {}
};

template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
public:
    void* operator new(UPInt sz, MemoryHeap* pheap)
    {
        return Memory::AllocInHeap(pheap, sz);
    }
    void operator delete(void*, MemoryHeap*) {}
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
    C* pObject;
public:
    inline Ptr() : pObject(0) {}
    inline Ptr(C& robj) : pObject(&robj) {}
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
    inline const Ptr<C>& operator=(const Ptr<C>& src)
    {
        if (src) src->AddRef();
        if (pObject) pObject->Release();
        pObject = src;
        return *this;
    }
    inline C* GetPtr() const { return pObject; }
    inline C* operator->() const { return pObject; }
    inline operator C*() const { return pObject; }
};

template<class T>
inline T* Construct(void* p)
{
    return ::new(p) T;
}

class Log
{
public:
    void LogError(const char* pfmt, ...);
};

struct ArrayDefaultPolicy
{
    UPInt Capacity;
};

template<class T, int SID = 2>
struct AllocatorLH
{
};

template<class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    T*         Data;
    UPInt      Size;
    SizePolicy Policy;
};

template<class T, class Allocator, class SizePolicy>
struct ArrayData : public ArrayDataBase<T, Allocator, SizePolicy>
{
    void Resize(UPInt newSize);
};

template<class ArrayDataType>
class ArrayBase
{
public:
    ArrayDataType Data;

    typedef typename ArrayDataType::ValueType ValueType;
};

template<class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
class ArrayLH
{
public:
    ArrayData<T, AllocatorLH<T, SID>, SizePolicy> Data;

    void Resize(UPInt newSize) { Data.Resize(newSize); }
    T& operator[](UPInt i) { return Data.Data[i]; }
};

namespace Render {

enum BlendMode
{
    Blend_None = 0
};

class Image;

class ImageBase : public RefCountBaseV<Image, 66>
{
public:
    enum ImageType
    {
        Type_ImageBase,
        Type_Image,
        Type_RawImage,
        Type_DrawableImage,
        Type_Other
    };
    virtual ImageType GetImageType() const;
};

class Image : public ImageBase
{
};

class ImageSource : public ImageBase
{
};

class Cxform
{
public:
    __declspec(align(16)) float M[2][4];
    Cxform();
};

template<typename T>
class Matrix2x4Data
{
public:
    static const unsigned Rows = 2;
    T M[Rows][4];
};

template<>
class Matrix2x4Data<float>
{
public:
    static const unsigned Rows = 2;
    __declspec(align(16)) float M[Rows][4];
};

template<typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
public:
    using Matrix2x4Data<T>::M;

    inline Matrix2x4() { SetIdentity(); }
    inline Matrix2x4(const Matrix2x4& m) { SetMatrix(m); }

    inline void SetMatrix(const Matrix2x4& m)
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

    inline void SetIdentity()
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

    inline const Matrix2x4& operator=(const Matrix2x4& m)
    {
        SetMatrix(m);
        return *this;
    }
};

typedef Matrix2x4<float> Matrix2F;

class FilterSet : public RefCountBase<FilterSet, 2>
{
};

} // namespace Render

namespace GFx {

using Render::Matrix2F;
using Render::Cxform;
using Render::Image;
using Render::ImageSource;
using Render::ImageBase;

class ResourceId
{
    UInt32 Id;
public:
    enum IdTypeConstants
    {
        IdType_Bit_SWF       = 0x00000,
        IdType_Bit_TypeShift = 18,
        InvalidId            = (1 << IdType_Bit_TypeShift) | IdType_Bit_SWF
    };

    inline explicit ResourceId() { Id = InvalidId; }
    inline explicit ResourceId(UInt32 resId) { Id = resId; }
    inline ResourceId(const ResourceId& src) { Id = src.Id; }
    inline ResourceId operator=(const ResourceId& src) { Id = src.Id; return *this; }
};

class Resource : public NewOverrideBase<2>
{
    int   RefCount;
    void* pLib;
public:
    enum ResourceUse
    {
        Use_None   = 0,
        Use_Bitmap = 1
    };

    virtual ~Resource();
    void Release();
};

class CharacterDef : public Resource
{
    ResourceId Id;
public:
    enum
    {
        CharId_ImageMovieDef_ImageResource = 0,
        CharId_ImageMovieDef_ShapeDef      = 1
    };

    void SetId(ResourceId id) { Id = id; }
};

class ExecuteTag
{
public:
    virtual ~ExecuteTag();
};

class TimelineDef : public CharacterDef
{
public:
    struct Frame
    {
        ExecuteTag** pTagPtrList;
        unsigned     TagCount;
    };
};

class ImageResource : public Resource
{
protected:
    Render::ImageBase* pImage;
    char               pad_20[0x48];
public:
    Render::ImageBase* GetImage() { return pImage; }
    ImageResource(Render::Image* pimage, ResourceUse use = Use_Bitmap);
};

class ImageCreateInfo
{
public:
    enum CreateType
    {
        Create_Protocol,
        Create_FileImage
    };

    CreateType            Type;
    MemoryHeap*           pHeap;
    unsigned              Use;
    Resource::ResourceUse RUse;
    Log*                  pLog;
    void*                 pFileOpener;
    void*                 pIFHRegistry;
    void*                 pMovie;

    ImageCreateInfo(CreateType type, MemoryHeap* heap = 0, unsigned imageUse = 1,
                    Resource::ResourceUse resourceUse = Resource::Use_Bitmap)
        : Type(type), pHeap(heap), Use(imageUse), RUse(resourceUse),
          pLog(0), pFileOpener(0), pIFHRegistry(0), pMovie(0)
    {
    }
};

class ImageCreator : public RefCountBase<ImageCreator, 2>
{
    void* pTextureManager;
public:
    virtual Image* LoadProtocolImage();
    virtual Image* LoadImageFile();
    virtual Image* LoadExportedImage();
    virtual Image* CreateImage(const ImageCreateInfo& info, ImageSource* source);
};

class ShapeBaseCharacterDef : public CharacterDef
{
protected:
    void* pShapeMeshProvider;
};

class ImageShapeCharacterDef : public ShapeBaseCharacterDef
{
    void* pShape;
public:
    ImageShapeCharacterDef(ImageResource* pimage, ImageCreator* imgCreator, bool bilinear);
};

struct CharPosInfoFlags
{
    enum
    {
        Flags_HasDepth       = 0x001,
        Flags_HasCharacterId = 0x002,
        Flags_HasMatrix      = 0x004,
        Flags_HasCxform      = 0x008,
        Flags_HasRatio       = 0x010,
        Flags_HasFilters     = 0x020,
        Flags_HasClipDepth   = 0x040,
        Flags_HasBlendMode   = 0x080,
        Flags_HasClassName   = 0x100,
        Flags_HasVisibility  = 0x200
    };

    UInt16 Flags;

    CharPosInfoFlags() : Flags(0) {}
    CharPosInfoFlags(UInt16 flags) : Flags(flags) {}

    inline void SetMatrixFlag()    { Flags |= Flags_HasMatrix; }
    inline void SetCxFormFlag()    { Flags |= Flags_HasCxform; }
    inline void SetBlendModeFlag() { Flags |= Flags_HasBlendMode; }
};

class CharPosInfo
{
public:
    Cxform                 ColorTransform;
    Matrix2F               Matrix_1;
    Ptr<Render::FilterSet> pFilters;
    float                  Ratio;
    int                    Depth;
    ResourceId             CharacterId;
    const char*            ClassName;
    UInt16                 ClipDepth;
    CharPosInfoFlags       Flags;
    UInt8                  BlendMode;
    UInt8                  Visible;

    CharPosInfo(ResourceId chId, int depth,
        bool hasCxform, const Cxform& cxform,
        bool hasMatrix, const Matrix2F& matrix,
        const char* className = 0,
        float ratio = 0.0f, UInt16 clipDepth = 0,
        bool hasBlendMode = false, Render::BlendMode blend = Render::Blend_None)
        : ColorTransform(cxform), Matrix_1(matrix), CharacterId(chId)
    {
        Ratio       = ratio;
        if (hasMatrix)
            Flags.SetMatrixFlag();
        if (hasCxform)
            Flags.SetCxFormFlag();
        if (hasBlendMode)
            Flags.SetBlendModeFlag();
        Depth       = depth;
        CharacterId = chId;
        ClipDepth   = clipDepth;
        BlendMode   = (UInt8)blend;
        ClassName   = className;
        Visible     = 1;
    }
};

class GFxPlaceObjectBase : public ExecuteTag
{
};

class GFxPlaceObjectUnpacked : public GFxPlaceObjectBase
{
private:
    GFxPlaceObjectUnpacked(const GFxPlaceObjectUnpacked& o);
    GFxPlaceObjectUnpacked& operator=(const GFxPlaceObjectUnpacked& o);
public:
    CharPosInfo Pos;

    GFxPlaceObjectUnpacked();
    ~GFxPlaceObjectUnpacked() {}

    void InitializeToAdd(const CharPosInfo& posInfo)
    {
        Pos = posInfo;
    }
};

class DataAllocator
{
    struct Block
    {
        Block* pNext;
    };

    UByte*      pCurrent;
    UPInt       BytesLeft;
    Block*      pAllocations;
    MemoryHeap* pHeap;

public:
    inline void* AllocIndividual(UPInt bytes)
    {
        Block* pblock = (Block*)Memory::AllocInHeap(pHeap, bytes + sizeof(Block));
        if (!pblock)
            return 0;
        pblock->pNext = pAllocations;
        pAllocations = pblock;
        return (pblock + 1);
    }
};

struct MovieHeaderData
{
    UInt32   FileLength;
    int      Version;
    char     pad_08[0x1c];
    unsigned FrameCount;
    char     pad_28[0x58];
};

class MovieDataDef
{
public:
    enum MovieLoadState
    {
        LS_Uninitialized,
        LS_LoadingFrames,
        LS_LoadFinished,
        LS_LoadCanceled,
        LS_LoadError
    };

    class LoadTaskDataBase : public RefCountBase<LoadTaskDataBase, 264>
    {
    protected:
        DataAllocator TagMemAllocator;
        void*         pPathAllocator;
    };

    class LoadTaskData : public LoadTaskDataBase
    {
        MemoryHeap*                                    pHeap;
        Ptr<MemoryHeap>                                pImageHeap;
        void*                                          FileURL;
        MovieHeaderData                                Header;
        char                                           pad_d0[0xc0];
        mutable Lock                                   PlaylistLock;
        ArrayLH<TimelineDef::Frame, 2>                 Playlist;
        ArrayLH<TimelineDef::Frame, 2>                 InitActionList;
        int                                            InitActionsCnt;

    public:
        bool InitImageFileMovieDef(unsigned fileLength, ImageResource* pimageResource,
                                   ImageCreator* imgCreator, Log* plog, bool bilinear);
        void AddResource(ResourceId rid, Resource* pres);
        void AddCharacter(ResourceId rid, CharacterDef* c)
        {
            c->SetId(rid);
            AddResource(rid, c);
        }
        void UpdateLoadState(unsigned loadingFrame, MovieLoadState loadState);
    };
};

bool MovieDataDef::LoadTaskData::InitImageFileMovieDef(
    unsigned fileLength, ImageResource* pimageResource, ImageCreator* imgCreator,
    Log* plog, bool bilinear)
{
    Header.FileLength = fileLength;

    if (imgCreator && pimageResource->GetImage()->GetImageType() == Render::ImageBase::Type_ImageBase)
    {
        ImageCreateInfo icreateInfo(ImageCreateInfo::Create_FileImage, pHeap);

        Ptr<Render::Image> img = *imgCreator->CreateImage(icreateInfo, static_cast<ImageSource*>(pimageResource->GetImage()));
        if (img)
        {
            Ptr<ImageResource> pch = *new(icreateInfo.pHeap) ImageResource(img.GetPtr());
            AddResource(ResourceId(CharacterDef::CharId_ImageMovieDef_ImageResource), pch);
            pimageResource = pch;
        }
        else
        {
            pimageResource = 0;
            if (plog)
                plog->LogError("Can't create or decode image.");
        }
    }
    else
        AddResource(ResourceId(CharacterDef::CharId_ImageMovieDef_ImageResource), pimageResource);

    if (pimageResource)
    {
        Ptr<ImageShapeCharacterDef> shapeDef = *new(pHeap) ImageShapeCharacterDef(pimageResource, imgCreator, bilinear);
        AddCharacter(ResourceId(CharacterDef::CharId_ImageMovieDef_ShapeDef), shapeDef);

        {
            Lock::Locker lock(&PlaylistLock);
            Playlist.Resize(Header.FrameCount);
            InitActionList.Resize(Header.FrameCount);
            InitActionsCnt = 0;

            void* ptagMem = TagMemAllocator.AllocIndividual(
                sizeof(GFxPlaceObjectUnpacked) + sizeof(ExecuteTag*));
            if (ptagMem)
            {
                ExecuteTag**            pptagArray = (ExecuteTag**)ptagMem;
                GFxPlaceObjectUnpacked* ptag       = (GFxPlaceObjectUnpacked*)(pptagArray + 1);
                Construct<GFxPlaceObjectUnpacked>(ptag);

                int         depth = 1;
                CharPosInfo pos(ResourceId(CharacterDef::CharId_ImageMovieDef_ShapeDef),
                    depth, 0, Cxform(), 1, Matrix2F());
                ptag->InitializeToAdd(pos);

                pptagArray[0] = ptag;
                Playlist[0].pTagPtrList = pptagArray;
                Playlist[0].TagCount = 1;
            }
        }
    }

    UpdateLoadState(Header.FrameCount, LS_LoadFinished);

    return !!pimageResource;
}

}} // namespace Scaleform::GFx
