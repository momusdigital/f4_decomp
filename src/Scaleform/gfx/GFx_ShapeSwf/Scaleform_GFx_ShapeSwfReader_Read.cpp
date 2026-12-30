// src: Scaleform GFx 4.3.28, Src/GFx/GFx_ShapeSwf.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14231b6c0
extern "C" void* memmove(void* dst, const void* src, size_t count);
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned short      UInt16;
typedef long                SInt32;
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
    inline C* operator -> ()  const        { return pObject; }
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
public:
    inline Rect( )                                         { SetRect(0, 0, 0, 0); }
    inline void SetRect(T l, T t, T r, T b)                      { x1=l; y1=t; x2=r; y2=b; }
};
typedef Rect<float>  RectF;
template<>
class RectData<float>
{
public:
    __declspec(align(16)) float x1;
    float y1, x2, y2;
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
};
}}
namespace Scaleform { namespace GFx {
enum StatMovieData
{
    StatMD_Default = StatGroup_GFxMovieData,
    StatMD_Mem,
      StatMD_CharDefs_Mem,
      StatMD_ShapeData_Mem,
      StatMD_Tags_Mem,
      StatMD_Fonts_Mem,
      StatMD_Images_Mem,
      StatMD_ASBinaryData_Mem,
      StatMD_Other_Mem,
    StatMD_Time,
      StatMD_Load_Tks,
      StatMD_Bind_Tks
};
}}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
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
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH     : AllocatorBaseGH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<int MinCapacity=0, int Granularity=4, bool NeverShrink=false>
struct ArrayConstPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
public:
    UPInt   GetSize()       const       { return Data.Size;  }
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class Array : public ArrayBase<ArrayData<T, AllocatorGH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
class String
{
protected:
    struct DataDesc
    {
        UPInt   Size;
        SInt32 RefCount;
        char    Data[1];
    };
    enum HeapType
    {
        HT_Global   = 0,
        HT_Local    = 1,
        HT_Dynamic  = 2,
        HT_Mask     = 3
    };
    union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    };
    typedef union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    } DataDescUnion;
    inline DataDesc*   GetData() const
    {
        DataDescUnion u;
        u.pData    = pData;
        u.HeapTypeBits = (u.HeapTypeBits & ~(UPInt)HT_Mask);
        return u.pData;
    }
public:
    const char* ToCStr() const          { return GetData()->Data; }
};
class StringDH : public String
{
    MemoryHeap* pHeap;
};
}
namespace Scaleform {
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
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
namespace Scaleform { namespace GFx {
class FileTypeConstants
{
public:
    enum FileFormatType
    {
        File_Unopened,
        File_Unknown,
        File_SWF,
        File_GFX,
        File_JPEG   = 10,
        File_PNG    = 11,
        File_GIF    = 12,
        File_TGA    = 13,
        File_DDS    = 14,
        File_HDR    = 15,
        File_BMP    = 16,
        File_DIB    = 17,
        File_PFM    = 18,
        File_TIFF   = 19,
        File_WAVE   = 20,
        File_PVR    = 21,
        File_ETC    = 22,
        File_SIF    = 23,
        File_GXT    = 24,
        File_GTX    = 25,
        File_GNF    = 26,
        File_KTX    = 27,
        File_NextAvail,
        File_DDSBC       = 65533,
        File_MultiFormat = 65534,
        File_Original  = 65535
    };
};
class ResourceLibBase : public RefCountBase<ResourceLibBase, Stat_Default_Mem>
{
};
class Resource : public NewOverrideBase<Stat_Default_Mem>
{
};
class ResourceReport
{
};
}}
namespace Scaleform {
namespace GFx {
class ExecuteTag;
class CharacterDef : public Resource
{
};
class TimelineDef : public CharacterDef
{
};
class TimelineIODef : public TimelineDef
{
};
}}
namespace Scaleform {
class Log : public RefCountBase<Log, Stat_Default_Mem>
{
};
}
namespace Scaleform {
    class File;
}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
}
    using ContextImpl::Context;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class Entry
{
};
class Context
{
};
}}}
namespace Scaleform { namespace Render {
class StateData
{
};
class State : public StateData
{
};
class StateBag : private StateData
{
};
}}
namespace Scaleform { namespace Render {
struct ShapePosInfo
{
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
struct FillStyleType
{
};
struct StrokeStyleType
{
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
    virtual void SkipPathData(ShapePosInfo* pos) const;
};
}}
namespace Scaleform { namespace GFx {
using namespace Render;
class PathAllocator : public NewOverrideBase<StatMD_CharDefs_Mem>
{
public:
    UByte* AllocRawPath(UInt32 sizeInBytes);
    bool   ReallocLastBlock(UByte* ptr, UInt32 oldSize, UInt32 newSize);
};
}}
namespace Scaleform { namespace GFx {
enum TagType
{
    Tag_End                      = 0,
    Tag_EndFrame                 = 1,
    Tag_DefineShape              = 2,
    Tag_PlaceObject              = 4,
    Tag_RemoveObject             = 5,
    Tag_DefineBitsJpeg           = 6,
    Tag_ButtonCharacter          = 7,
    Tag_JpegTables               = 8,
    Tag_SetBackgroundColor       = 9,
    Tag_DefineFont               = 10,
    Tag_DefineText               = 11,
    Tag_DoAction                 = 12,
    Tag_DefineFontInfo           = 13,
    Tag_DefineSound              = 14,
    Tag_StartSound               = 15,
    Tag_ButtonSound              = 17,
    Tag_SoundStreamHead          = 18,
    Tag_SoundStreamBlock         = 19,
    Tag_DefineBitsLossless       = 20,
    Tag_DefineBitsJpeg2          = 21,
    Tag_DefineShape2             = 22,
    Tag_Protect                  = 24,
    Tag_PlaceObject2             = 26,
    Tag_RemoveObject2            = 28,
    Tag_DefineShape3             = 32,
    Tag_DefineText2              = 33,
    Tag_DefineEditText           = 37,
    Tag_ButtonCharacter2         = 34,
    Tag_DefineBitsJpeg3          = 35,
    Tag_DefineBitsLossless2      = 36,
    Tag_Sprite                   = 39,
    Tag_FrameLabel               = 43,
    Tag_SoundStreamHead2         = 45,
    Tag_DefineShapeMorph         = 46,
    Tag_DefineFont2              = 48,
    Tag_Export                   = 56,
    Tag_Import                   = 57,
    Tag_DoInitAction             = 59,
    Tag_DefineVideoStream        = 60,
    Tag_DefineFontInfo2          = 62,
    Tag_DebugID					 = 63,
    Tag_SetTabIndex              = 66,
    Tag_FileAttributes           = 69,
    Tag_PlaceObject3             = 70,
    Tag_Import2                  = 71,
    Tag_CSMTextSettings          = 74,
    Tag_DefineFont3              = 75,
    Tag_SymbolClass              = 76,
    Tag_Metadata                 = 77,
    Tag_DefineScale9Grid         = 78,
    Tag_DoAbc                    = 82,
    Tag_DefineShape4             = 83,
    Tag_DefineShapeMorph2        = 84,
    Tag_DefineSceneAndFrameLabelData = 86,
    Tag_DefineBinaryData         = 87,
    Tag_DefineFontName           = 88,
    Tag_StartSound2              = 89,
    Tag_DefineBitsJpeg4          = 90,
    Tag_DefineFont4              = 91,
    Tag_SWF_TagTableEnd,
    Tag_ExporterInfo             = 1000,
    Tag_FontTextureInfo          = 1002,
    Tag_DefineExternalGradient   = 1003,
    Tag_DefineGradientMap        = 1004,
    Tag_DefineCompactedFont      = 1005,
    Tag_DefineExternalSound      = 1006,
    Tag_DefineExternalStreamSound = 1007,
    Tag_DefineSubImage           = 1008,
    Tag_DefineExternalImage      = 1009,
    Tag_GFX_TagTableEnd,
    Tag_GFX_TagTableBegin        = 1000,
};
}}
namespace Scaleform {
namespace GFx {
typedef Array<FillStyleType, StatMD_ShapeData_Mem> FillStyleArrayTemp;
typedef Array<StrokeStyleType, StatMD_ShapeData_Mem> StrokeStyleArrayTemp;
class ShapeDataBase : public ShapeDataInterface
{
    friend class ShapeSwfReader;
public:
    enum
    {
        Flags_TexturedFill       = 1,
        Flags_Sfactor20          = 2,
        Flags_NeedsResolving     = 4,
        Flags_NonZeroFill        = 8,
        Flags_ValidBounds        = 0x10,
        Flags_StylesSupport      = 0x40,
        Flags_S9GSupport         = 0x80
    };
    virtual RectF   GetBoundsLocal() const          ;
    virtual void    SetBoundsLocal(const RectF&)    ;
    virtual RectF   GetRectBoundsLocal() const ;
    virtual void    SetRectBoundsLocal(const RectF&) ;
    void            SetValidBoundsFlag(bool flag)   { (flag) ? Flags |= Flags_ValidBounds : Flags &= ~Flags_ValidBounds; }
private:
    const UByte*    Paths;
    UByte           Flags;
};
}}
namespace Scaleform {
namespace GFx {
class URLBuilder : public State
{
public:
    friend class LoadStates;
};
class ParseControl : public State
{
};
struct ExporterInfo
{
    FileTypeConstants::FileFormatType Format;
    const char*     pPrefix;
    const char*     pSWFName;
    UInt16          Version;
};
}}
namespace Scaleform { namespace GFx {
template<class Derived>
class LogBase
{
public:
    virtual ~LogBase () ;
public:
    inline void LogWarning(const char* pfmt, ...) const ;
    inline void LogParse(const char* pfmt, ...) const ;
    inline void LogParseShape(const char* pfmt, ...) const ;
};
}}
namespace Scaleform {
namespace GFx {
class Stream : public LogBase<Stream>
{
public:
    Stream(const UByte* pbuffer, unsigned bufSize, MemoryHeap* pheap,
           Log *plog, ParseControl *pparseControl);
    ~Stream();
    void            Align()  { UnusedBits = 0; }
    unsigned        ReadUInt(unsigned bitcount);
    int             ReadSInt(unsigned bitcount);
    unsigned        ReadUInt1();
    inline UByte   ReadU8();
    inline int   Tell();
    void            SetPosition(int pos);
    String& GetFileName() {return FileName;}
    void            ReadRect(RectF *pr);
    int             ReadToBuffer(UByte* pdestBuf, unsigned sz);
    Log*            GetLog() const;
    bool            IsVerboseParseShape() const;
    ParseControl*      GetParseControl() const { return pParseControl; }
private:
    Log*            pLog;
    ParseControl*   pParseControl;
    unsigned        ParseFlags;
    Ptr<File>       pInput;
    UByte           CurrentByte;
    UByte           UnusedBits;
    StringDH        FileName;
    enum {
        Stream_TagStackSize = 2,
        Stream_BufferSize   = 512,
    };
    int             TagStack[Stream_TagStackSize];
    unsigned        TagStackEntryCount;
    unsigned        Pos;
    unsigned        DataSize;
    unsigned        FilePos;
    bool            ResyncFile;
    UByte*          pBuffer;
    unsigned        BufferSize;
    UByte           BuiltinBuffer[Stream_BufferSize];
    inline bool  EnsureBufferSize1();
    bool            PopulateBuffer1();
};
bool    Stream::EnsureBufferSize1()
{
    Align();
    if (((int)DataSize-(int)Pos) < 1)
        return PopulateBuffer1();
    return true;
}
UByte       Stream::ReadU8()
{
    EnsureBufferSize1();
    return pBuffer[Pos++];
}
int         Stream::Tell()
{
    return FilePos - DataSize + Pos;
}
}}
namespace Scaleform { namespace GFx {
class Task : public RefCountBase<Task, Stat_Default_Mem>
{
public:
    enum TaskType
    {
        Type_Computation    = 0x00010000,
        Type_IO             = 0x00020000,
        Type_Mask           = 0x00FF0000,
    };
    enum TaskId
    {
        Id_Unknown          = Type_Computation | 1,
        Id_MovieDecoding    = Type_Computation | 2,
        Id_MovieDataLoad    = Type_IO | 1,
        Id_MovieImageLoad   = Type_IO | 2,
        Id_MovieBind        = Type_IO | 3,
    };
protected:
    TaskId               ThisTaskId;
};
}}
namespace Scaleform {
namespace GFx {
class ExporterInfoImpl
{
    ExporterInfo SI;
    String Prefix;
    String SWFName;
public:
    Array<UInt32> CodeOffsets;
};
struct MovieHeaderData
{
    UInt32              FileLength;
    RectF               FrameRect;
    float               FPS;
    unsigned            FrameCount;
    unsigned            SWFFlags;
    ExporterInfoImpl    mExporterInfo;
};
struct SWFProcessInfo
{
    GFx::Stream      Stream;
    UInt32           FileStartPos;
    MovieHeaderData  Header;
    UInt16           FileAttributes;
};
class LoaderTask : public Task
{
protected:
    Ptr<LoadStates>         pLoadStates;
};
}}
namespace Scaleform {
namespace GFx {
class MovieDef : public Resource, public StateBag
{
};
}}
namespace Scaleform { namespace Render {
namespace JPEG {
struct ExtraData : public RefCountBase<ExtraData, Stat_Default_Mem>
{
};
struct TablesHeader : public ExtraData
{
};
}}}
namespace Scaleform {
namespace GFx {
class ImportData
{
};
struct ResourceDataNode
{
};
struct FontDataUseNode
{
};
class DataAllocator
{
    struct Block
    {
    };
    UByte*          pCurrent;
    UPInt           BytesLeft;
    Block*          pAllocations;
    MemoryHeap*     pHeap;
};
class MovieDataDef : public GFx::TimelineDef, public ResourceReport
{
public:
    class LoadTaskDataBase : public RefCountBase<LoadTaskDataBase, StatMD_Other_Mem>
    {
    protected:
        DataAllocator        TagMemAllocator;
        class PathAllocator* pPathAllocator;
    };
    class LoadTaskData : public LoadTaskDataBase
    {
        MemoryHeap*         pHeap;
    public:
        MemoryHeap*         GetHeap() const             { return pHeap; }
        PathAllocator*      GetPathAllocator()          { return pPathAllocator; }
    };
};
class MovieDefImpl : public MovieDef
{
public:
    class BindTaskData : public RefCountBase<BindTaskData, Stat_Default_Mem>
    {
        friend class MovieBindProcess;
    };
};
}}
namespace Scaleform {
namespace GFx {
struct TempBindData : public NewOverrideBase<Stat_Default_Mem>
{
};
class LoadProcess : public LoaderTask, public LogBase<LoadProcess>
{
public:
    typedef MovieDataDef::LoadTaskData LoadTaskData;
private:
    unsigned                ParseFlags;
    Ptr<MovieBindProcess>   pBindProcess;
    Ptr<LoadTaskData>       pLoadData;
    MovieDataDef*           pDataDef_Unsafe;
    SWFProcessInfo          ProcessInfo;
    Ptr<Render::JPEG::TablesHeader> pJpegTables;
    unsigned                LoadFlags;
    TempBindData*           pTempBindData;
    unsigned                ImportDataCount;
    unsigned                ResourceDataCount;
    unsigned                FontDataCount;
    ImportData*          pImportDataLast;
    ImportData*          pImportData;
    ResourceDataNode*    pResourceData;
    ResourceDataNode*    pResourceDataLast;
    FontDataUseNode*     pFontData;
    FontDataUseNode*     pFontDataLast;
    enum LoadStateType
    {
        LS_LoadingRoot      = 0,
        LS_LoadingSprite    = 1,
        LS_LoadState_Count
    };
    LoadStateType           LoadState;
    TimelineIODef*           pTimelineDef;
    typedef ArrayConstPolicy<32, 16, false> SizePolicyType;
    typedef Array<ExecuteTag*, Stat_Default_Mem, SizePolicyType> ExecuteTagArrayType;
    ExecuteTagArrayType     FrameTags[LS_LoadState_Count];
    ExecuteTagArrayType     InitActionTags;
    unsigned                ASInitActionTagsNum;
    Stream*                 pAltStream;
public:
    inline  Stream* GetStream()          { return !pAltStream ? &ProcessInfo.Stream : pAltStream; }
    inline  void       SetAltStream(Stream* ns) { pAltStream = ns; }
    MemoryHeap*     GetLoadHeap() const             { return pLoadData->GetHeap(); }
    PathAllocator*  GetPathAllocator() const        { return pLoadData->GetPathAllocator(); }
};
}}
namespace Scaleform { namespace GFx {
class ShapeSwfReader
{
    ShapeDataBase&       Shape;
    PathAllocator*       pAllocator;
    FillStyleArrayTemp   FillStyles;
    StrokeStyleArrayTemp StrokeStyles;
private:
    int ReadFillStyles(LoadProcess* p, TagType tagType);
    int ReadStrokeStyles(LoadProcess* p, TagType tagType);
public:
    bool Read(LoadProcess* p, TagType tagType, unsigned lenInBytes, bool withStyle);
};
bool    ShapeSwfReader::Read(LoadProcess* p, TagType tagType, unsigned lenInBytes, bool withStyle)
{
    PathAllocator* ppathAllocator = pAllocator? pAllocator : p->GetPathAllocator();
    Stream*  in = p->GetStream();
    Shape.Flags = 0;
    int stylesLen;
    if (withStyle)
    {
        int curOffset = in->Tell();
        Shape.SetValidBoundsFlag(true);
        RectF bounds;
        in->ReadRect(&bounds);
        Shape.SetBoundsLocal(bounds);
        if ((tagType == Tag_DefineShape4) || (tagType == Tag_DefineFont3))
        {
            RectF rectBound;
            in->ReadRect(&rectBound);
            Shape.SetRectBoundsLocal(rectBound);
            in->ReadU8();
        }
        else
            Shape.SetRectBoundsLocal(bounds);
        ReadFillStyles(p, tagType);
        ReadStrokeStyles(p, tagType);
        stylesLen = in->Tell() - curOffset;
    }
    else
        stylesLen = 0;
    unsigned shapeLen = (unsigned)lenInBytes - stylesLen;
    unsigned memBlockSize = shapeLen;
    unsigned originalShapeLen = shapeLen;
    UByte *pmemBlock = ppathAllocator->AllocRawPath(memBlockSize);
    if (!pmemBlock)
    {
        in->LogWarning("Corrupted shape detected in file %s",
            in->GetFileName().ToCStr());
        return false;
    }
    UByte *ptr = pmemBlock;
    in->Align();
    in->ReadToBuffer(ptr, shapeLen);
    float sfactor = 1.0f;
    if (tagType == Tag_DefineFont3)
    {
        sfactor = 1.0f / 20.0f;
        Shape.Flags |= ShapeDataBase::Flags_Sfactor20;
    }
    Stream* poriginalStream = in;
    Stream ss(ptr, shapeLen, p->GetLoadHeap(), in->GetLog(), in->GetParseControl());
    in = &ss;
    p->SetAltStream(in);
    in->Align();
    int numFillBits = in->ReadUInt(4);
    int numLineBits = in->ReadUInt(4);
    if (withStyle)
        in->LogParse("  ShapeCharacter read: nfillbits = %d, nlinebits = %d\n", numFillBits, numLineBits);
    int fillBase = 0;
    int lineBase = 0;
    int moveX = 0, moveY = 0;
    int numMoveBits = 0;
    unsigned totalPathsCount = 0;
    unsigned totalShapesCount = 0;
    int curEdgesCount = 0;
    int curPathsCount = 0;
    bool shapeIsCorrupted = false;
    while(!shapeIsCorrupted)
    {
        int typeFlag = in->ReadUInt1();
        if (typeFlag == 0)
        {
            int flags = in->ReadUInt(5);
            if (flags == 0)
            {
                if (curEdgesCount > 0)
                {
                    ++totalPathsCount;
                    curEdgesCount = 0;
                    ++curPathsCount;
                }
                break;
            }
            if (flags & 0x01)
            {
                if (curEdgesCount > 0)
                {
                    ++totalPathsCount;
                    curEdgesCount = 0;
                    ++curPathsCount;
                }
                numMoveBits = in->ReadUInt(5);
                moveX = in->ReadSInt(numMoveBits);
                moveY = in->ReadSInt(numMoveBits);
                if (in->IsVerboseParseShape())
                    in->LogParseShape("  ShapeCharacter read: moveto %4g %4g\n", (float) moveX * sfactor, (float) moveY * sfactor);
            }
            if ((flags & 0x02) && numFillBits > 0)
            {
                if (curEdgesCount > 0)
                {
                    ++totalPathsCount;
                    curEdgesCount = 0;
                    ++curPathsCount;
                }
                int style = in->ReadUInt(numFillBits);
                if (in->IsVerboseParseShape())
                {
                    if (style > 0)
                    {
                        style += fillBase;
                    }
                    in->LogParseShape("  ShapeCharacter read: fill0 = %d\n", style);
                }
            }
            if ((flags & 0x04) && numFillBits > 0)
            {
                if (curEdgesCount > 0)
                {
                    ++totalPathsCount;
                    curEdgesCount = 0;
                    ++curPathsCount;
                }
                int style = in->ReadUInt(numFillBits);
                if (in->IsVerboseParseShape())
                {
                    if (style > 0)
                    {
                        style += fillBase;
                    }
                    in->LogParseShape("  ShapeCharacter read: fill1 = %d\n", style);
                }
            }
            if ((flags & 0x08) && numLineBits > 0)
            {
                if (curEdgesCount > 0)
                {
                    ++totalPathsCount;
                    curEdgesCount = 0;
                    ++curPathsCount;
                }
                int style = in->ReadUInt(numLineBits);
                if (style > 0)
                {
                    style += lineBase;
                }
                if (in->IsVerboseParseShape())
                    in->LogParseShape("  ShapeCharacter read: line = %d\n", style);
            }
            if (flags & 0x10)
            {
                in->LogParse("  ShapeCharacter read: more fill styles\n");
                if (curPathsCount > 0)
                {
                    ++totalShapesCount;
                    curPathsCount = 0;
                }
                if (curEdgesCount > 0)
                {
                    ++totalPathsCount;
                    curEdgesCount = 0;
                    ++curPathsCount;
                }
                fillBase = (int)FillStyles.GetSize();
                lineBase = (int)StrokeStyles.GetSize();
                int fsoff = in->Tell();
                int foff = ReadFillStyles(p, tagType);
                int moff = in->Tell();
                int loff = ReadStrokeStyles(p, tagType);
                int eoff = in->Tell();
                if (moff != foff)
                {
                    if (foff > moff || unsigned(moff) > originalShapeLen)
                    {
                        shapeIsCorrupted = true;
                        break;
                    }
                    else
                    {
                        if ((int)FillStyles.GetSize() > fillBase)
                        {
                            *(ptr + fsoff) = 0xFF;
                            *(ptr + fsoff + 1) = UByte((fillBase >> 16) & 0xFF);
                            *(ptr + fsoff + 2) = UByte((fillBase >> 8) & 0xFF);
                            *(ptr + fsoff + 3) = UByte((fillBase) & 0xFF);
                            foff += 4 - (foff - fsoff);
                        }
                        memmove(ptr + foff, ptr + moff, loff - moff);
                        loff -= moff - foff;
                        moff = foff;
                    }
                }
                if (loff != eoff)
                {
                    if (loff > eoff || unsigned(eoff) > originalShapeLen)
                    {
                        shapeIsCorrupted = true;
                        break;
                    }
                    else
                    {
                        if ((int)StrokeStyles.GetSize() > lineBase)
                        {
                            *(ptr + moff) = 0xFF;
                            *(ptr + moff + 1) = UByte((lineBase >> 16) & 0xFF);
                            *(ptr + moff + 2) = UByte((lineBase >> 8) & 0xFF);
                            *(ptr + moff + 3) = UByte((lineBase) & 0xFF);
                            loff += 4 - (loff - moff);
                        }
                        memmove(ptr + loff, ptr + eoff, shapeLen - eoff);
                        shapeLen -= eoff - loff;
                    }
                }
                in->SetPosition(loff);
                numFillBits = in->ReadUInt(4);
                numLineBits = in->ReadUInt(4);
            }
        }
        else
        {
            int edgeFlag = in->ReadUInt1();
            ++curEdgesCount;
            if (edgeFlag == 0)
            {
                unsigned numbits = 2 + in->ReadUInt(4);
                int cx = in->ReadSInt(numbits);
                int cy = in->ReadSInt(numbits);
                int ax = in->ReadSInt(numbits);
                int ay = in->ReadSInt(numbits);
                if (in->IsVerboseParseShape())
                {
                    in->LogParseShape("  ShapeCharacter read: curved edge   = %4g %4g - %4g %4g - %4g %4g\n",
                        (float) moveX * sfactor, (float) moveY * sfactor,
                        (float) (moveX + cx) * sfactor, (float) (moveY + cy) * sfactor,
                        (float) (moveX + cx + ax ) * sfactor, (float) (moveY + cy + ay ) * sfactor);
                }
                moveX += ax + cx;
                moveY += ay + cy;
            }
            else
            {
                unsigned numbits = 2 + in->ReadUInt(4);
                int lineFlag = in->ReadUInt1();
                int dx = 0, dy = 0;
                if (lineFlag)
                {
                    dx = in->ReadSInt(numbits);
                    dy = in->ReadSInt(numbits);
                }
                else
                {
                    int vertFlag = in->ReadUInt1();
                    if (vertFlag == 0) {
                        dx = in->ReadSInt(numbits);
                    } else {
                        dy = in->ReadSInt(numbits);
                    }
                }
                if (in->IsVerboseParseShape())
                {
                    in->LogParseShape("  ShapeCharacter read: straight edge = %4g %4g - %4g %4g\n",
                        (float)moveX * sfactor, (float)moveY * sfactor,
                        (float)(moveX + dx) * sfactor, (float)(moveY + dy) * sfactor);
                }
                moveX += dx;
                moveY += dy;
            }
        }
        shapeIsCorrupted = ((unsigned)in->Tell() > originalShapeLen);
    }
    unsigned newMemBlockSize = memBlockSize - (originalShapeLen - shapeLen);
    if (!shapeIsCorrupted && newMemBlockSize < (1L << 21))
    {
        if (memBlockSize > newMemBlockSize)
        {
            ppathAllocator->ReallocLastBlock(pmemBlock, memBlockSize, newMemBlockSize);
        }
    }
    else
    {
        shapeIsCorrupted = true;
        in->LogWarning("Corrupted shape detected in file %s",
                       poriginalStream->GetFileName().ToCStr());
        unsigned offset = 0;
        unsigned newMemBlockSize = 1 + 1 ;
        pmemBlock[offset++] = 0;
        pmemBlock[offset++] = 0;
        if (memBlockSize > newMemBlockSize)
        {
            ppathAllocator->ReallocLastBlock(pmemBlock, memBlockSize, newMemBlockSize);
        }
    }
    Shape.Paths = pmemBlock;
    p->SetAltStream(0);
    return !shapeIsCorrupted;
}
}}
