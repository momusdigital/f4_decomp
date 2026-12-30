// Functions of Scaleform/gfx/GFx_TextFieldDef in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x1422f7a60  Scaleform/gfx/GFx_TextFieldDef.cpp:288
namespace ns_Scaleform_GFx_GFx_CSMTextSettings {
namespace Scaleform {
namespace GFx {
class Stream {
public:
  void *streamState;
  void *pLog;
  void *pParseControl;
  unsigned ParseFlags;
  void *pInput;
  unsigned char CurrentByte, UnusedBits;
  void *FileName[2];
  int TagStack[2];
  unsigned TagStackEntryCount, Pos, DataSize, FilePos;
  bool ResyncFile;
  unsigned char *pBuffer;
  unsigned BufferSize;
  unsigned char BuiltinBuffer[512];

private:
  bool PopulateBuffer(int size);

public:
  unsigned ReadUInt(unsigned bitcount);
  bool IsVerboseParse() const;
  void alignAndEnsure(int size) {
    UnusedBits = 0;
    if (int(DataSize - Pos) < size)
      PopulateBuffer(size);
  }
  unsigned short ReadU16() {
    alignAndEnsure(2);
    unsigned short v = (pBuffer[Pos + 1] << 8) | pBuffer[Pos];
    Pos += 2;
    return v;
  }
  void ReadFloat(float &out) {
    alignAndEnsure(4);
    union {
      unsigned bits;
      float value;
    } v;
    v.bits = (((((unsigned(pBuffer[Pos + 3]) << 8) | pBuffer[Pos + 2]) << 8) |
               pBuffer[Pos + 1])
              << 8) |
             pBuffer[Pos];
    Pos += 4;
    out = v.value;
  }
};
class Resource {
public:
  virtual ~Resource();
  virtual void GetKey() const;
  virtual unsigned GetResourceTypeCode() const;
  int RefCount;
  void *pLib;
  void Release();
};
class TextFieldDef : public Resource {
public:
  char textDefinition[104];
  unsigned short Flags;
};
class StaticTextDef : public Resource {
public:
  char textRecords[80];
  unsigned char Flags;
};
class ResourceId {
public:
  unsigned Id;
  ResourceId(unsigned id) : Id(id) {}
  ResourceId(const ResourceId &id) : Id(id.Id) {}
};
class ResourceHandle {
public:
  unsigned HType;
  Resource *pResource;
  ResourceHandle() : HType(0), pResource(0) {}
  ~ResourceHandle() {
    if (HType == 0 && pResource)
      pResource->Release();
  }
  Resource *GetResourcePtr() const { return HType == 0 ? pResource : 0; }
};
class MovieDataDef {
public:
  class LoadTaskData {
  public:
    bool GetResourceHandle(ResourceHandle *, ResourceId) const;
  };
};
class LoaderTask {
public:
  virtual ~LoaderTask();
  char taskState[24];
};
template <class T> class LogBase {
public:
  virtual ~LogBase();
  void LogParse(const char *, ...) const;
};
struct SWFProcessInfo {
  Stream stream;
  char fileMetadata[160];
};
class LoadProcess : public LoaderTask, public LogBase<LoadProcess> {
public:
  unsigned ParseFlags;
  void *pBindProcess;
  MovieDataDef::LoadTaskData *pLoadData;
  MovieDataDef *pDataDef_Unsafe;
  char loadStateAlignment[8];
  SWFProcessInfo ProcessInfo;
  char loadState[184];
  Stream *pAltStream;
  Stream *GetStream() { return pAltStream ? pAltStream : &ProcessInfo.stream; }
};
struct TagInfo;
extern const char str_CSMTextSettings_id_d[], str_FlagType_s_GridFit_s[], str_Thinkness_f_Sharpnesss_f[];
extern const char *gridfittypes[];

// src: PC_PDB_2019 0x1422f7a60
void GFx_CSMTextSettings(LoadProcess *p, const TagInfo &tagInfo) {
  unsigned short textId = p->GetStream()->ReadU16();
  Stream *stream = p->GetStream();
  unsigned useFlashType = stream->ReadUInt(2);
  unsigned gridFit = stream->ReadUInt(3);
  float thickness, sharpness;
  stream->ReadFloat(thickness);
  stream->ReadFloat(sharpness);
  if (stream->IsVerboseParse()) {
    p->LogParse(str_CSMTextSettings_id_d, textId);
    p->LogParse(str_FlagType_s_GridFit_s, useFlashType == 0 ? "System" : "Internal",
                gridfittypes[gridFit]);
    p->LogParse(str_Thinkness_f_Sharpnesss_f, thickness, sharpness);
  }
  ResourceHandle handle;
  if (p->pLoadData->GetResourceHandle(&handle, ResourceId(textId))) {
    if (!handle.GetResourcePtr())
      return;
    Resource *resource = handle.pResource;
    if ((resource->GetResourceTypeCode() & 0xff00) == 0x8300)
      static_cast<TextFieldDef *>(resource)->Flags |= 0x400;
    else if ((resource->GetResourceTypeCode() & 0xff00) == 0x8200)
      static_cast<StaticTextDef *>(resource)->Flags |= 1;
  }
}
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_GFx_CSMTextSettings

// @f4 0x1422f7ce0  Scaleform/gfx/GFx_TextFieldDef.cpp:162
namespace ns_Scaleform_GFx_GFx_DefineEditTextLoader {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_TextFieldDef.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1422f7ce0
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
struct AtomicOpsRawBase
{
};
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
};
template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
template<class T>
class AtomicValueBase
{
};
template<class T>
class AtomicInt : public AtomicValueBase<T>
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
class SysAllocPaged : public SysAllocBase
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
};
}
namespace Scaleform {
class Memory
{
public:
    static void* __stdcall AllocInHeap(MemoryHeap* heap, UPInt size)                                       { return heap->Alloc(size); }
};
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
public:
      void* operator new(UPInt sz, Scaleform::MemoryHeap* heap, int blocktype) { (blocktype); void *p = Scaleform::Memory::AllocInHeap((heap),(sz)); return p; }            void operator delete(void *p, Scaleform::MemoryHeap*, int) ;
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
class RefCountWeakSupportImpl : public RefCountNTSImpl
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
template<class C, int Stat>
class RefCountBaseWeakSupport : public RefCountBaseStatImpl<RefCountWeakSupportImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline Ptr(C &robj) : pObject(&robj)
    { }
    inline ~Ptr()
    {
        if (pObject) pObject->Release();
    }
    inline C* operator -> ()  const        { return pObject; }
    inline operator C* () const            { return pObject; }
};
}
namespace Scaleform { namespace Render {
template <class T>
class Point
{
};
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
enum StatMovieView
{
    StatMV_Default = StatGroup_GFxMovieView,
    StatMV_Mem,
      StatMV_MovieClip_Mem,
      StatMV_ActionScript_Mem,
          StatMV_ASString_Mem,
      StatMV_Text_Mem,
      StatMV_XML_Mem,
      StatMV_Other_Mem,
      StatMV_VM,
        StatMV_VM_VM_Mem,
        StatMV_VM_CallFrame_Mem,
        StatMV_VM_VTable_Mem,
        StatMV_VM_SlotInfo_Mem,
            StatMV_VM_SlotInfoHash_Mem,
        StatMV_VM_CTraits_Mem,
        StatMV_VM_Class_Mem,
        StatMV_VM_ITraits_Mem,
        StatMV_VM_Instance_Mem,
        StatMV_VM_AbcFile_Mem,
        StatMV_VM_AbcConstPool_Mem,
        StatMV_VM_VMAbcFile_Mem,
        StatMV_VM_Tracer_Mem,
    StatMV_Tks,
      StatMV_Advance_Tks,
        StatMV_Action_Tks,
          StatMV_Seek_Tks,
        StatMV_Timeline_Tks,
        StatMV_Input_Tks,
            StatMV_Mouse_Tks,
      StatMV_ScriptCommunication_Tks,
        StatMV_GetVariable_Tks,
        StatMV_SetVariable_Tks,
        StatMV_Invoke_Tks,
          StatMV_InvokeAction_Tks,
      StatMV_Display_Tks,
        StatMV_FontThrash_Tks,
        StatMV_GradientGen_Tks,
        StatMV_FontMiss_Tks,
    StatMV_Counters,
      StatMV_Invoke_Cnt,
      StatMV_MCAdvance_Cnt,
      StatMV_Tessellate_Cnt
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
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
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
template<class ArrayData> class ArrayBase
{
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
    };
    union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    };
};
class StringLH : public String
{
};
class StringDH : public String
{
    MemoryHeap* pHeap;
};
}
namespace Scaleform {
template<class C, class HashF>
class HashsetEntry
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         int SID = Stat_Default_Mem,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetDH : public HashSetBase<C, HashF, AltHashF, AllocatorDH<C, SID>, Entry>
{
};
template<class C, class U, class HashF>
struct HashNode
{
};
template<class C, class HashF>
class HashsetCachedNodeEntry
{
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         class Allocator = AllocatorGH<C>,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF>,
         class Container =  HashSet<HashNode, typename HashNode::NodeHashF,
             typename HashNode::NodeAltHashF, Allocator,
             Entry> >
class Hash
{
};
}
namespace Scaleform { namespace Render {
class Color
{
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
    class Matrix3x4Data
    {
    };
}}
namespace Scaleform {
namespace GFx {
using Render::Color;
using Render::RectF;
}}
namespace Scaleform { namespace GFx {
class ResourceId
{
    UInt32    Id;
public:
    inline explicit ResourceId(UInt32 resId)                  { Id = resId; }
    inline ResourceId(const ResourceId &src)               { Id = src.Id; }
};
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
private:
    AtomicInt<SInt32>  RefCount;
    ResourceLibBase* pLib;
public:
    void        Release();
    virtual ~Resource();
};
class ResourceReport
{
};
}}
namespace Scaleform {
namespace GFx {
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
namespace GFx {
    class LoadProcess;
}
}
namespace Scaleform { namespace Render {
enum ImageTarget
{
    ImageTarget_Any       = 0,
    ImageTarget_X360      = 0x2000,
    ImageTarget_PS3       = 0x3000,
    ImageTarget_Wii       = 0x4000,
    ImageTarget_3DS       = 0x5000,
    ImageTarget_PSVita    = 0x6000,
    ImageTarget_WiiU      = 0x7000,
    ImageTarget_Adreno    = 0x8000,
    ImageTarget_DX11      = 0x9000,
    ImageTarget_Orbis     = 0xA000,
    ImageTarget_Mask      = 0xF000
};
enum ImageStorage
{
    ImageStorage_Linear   = 0,
    ImageStorage_Swizzle  = 0x10000,
    ImageStorage_Tile     = 0x20000,
    ImageStorage_Mask     = 0x30000
};
class Image;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class Entry
{
};
}}}
namespace Scaleform { namespace Render {
class Viewport
{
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
class State :  public RefCountBase<State, Stat_Default_Mem>
{
};
class URLBuilder : public State
{
public:
    friend class LoadStates;
};
class ParseControl : public State
{
};
class FontResource;
class StateBag : public FileTypeConstants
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
class ResourceHandle
{
public:
    enum HandleType
    {
        RH_Pointer,
        RH_Index
    };
protected:
    HandleType  HType;
    union
    {
        unsigned    BindIndex;
        Resource*   pResource;
    };
};
template<class C>
class ResourcePtr : public ResourceHandle
{
};
}}
namespace Scaleform {
namespace GFx {
struct TextFieldDef : public CharacterDef
{
    ResourcePtr<FontResource> pFont;
    ResourceId              FontId;
    StringLH                FontClass;
    RectF                   TextRect;
    float                   TextHeight;
    Color                   ColorV;
    int                     MaxLength;
    float                   LeftMargin;
    float                   RightMargin;
    float                   Indent;
    float                   Leading;
    StringLH                DefaultText;
    StringLH                VariableName;
    UInt16                  Flags;
    TextFieldDef();
    void Read(LoadProcess* p, TagType tagType);
};
}}
namespace Scaleform { namespace GFx {
template<class Derived>
class LogBase
{
public:
    virtual ~LogBase () ;
public:
    inline void LogParse(const char* pfmt, ...) const ;
};
}}
namespace Scaleform {
namespace GFx {
class DisplayObjectBase : public RefCountBaseWeakSupport<DisplayObjectBase, StatMV_MovieClip_Mem>,
                          public LogBase<DisplayObjectBase>
{
};
}}
namespace Scaleform {
namespace GFx {
struct TagInfo
{
    GFx::TagType TagType;
};
class Stream : public LogBase<Stream>
{
public:
    void            Align()  { UnusedBits = 0; }
    inline UInt16  ReadU16();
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
    inline bool  EnsureBufferSize(int size);
    bool            PopulateBuffer(int size);
};
bool    Stream::EnsureBufferSize(int size)
{
    Align();
    if (((int)DataSize-(int)Pos) < size)
        return PopulateBuffer(size);
    return true;
}
UInt16      Stream::ReadU16()
{
    EnsureBufferSize(sizeof(UInt16));
    UInt16 val = (UInt16(pBuffer[Pos])) | (UInt16(pBuffer[Pos+1]<<8));
    Pos += sizeof(UInt16);
    return val;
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
class MovieBindProcess;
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
struct TempBindData;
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
        void                AddResource(ResourceId rid, Resource* pres);
    };
};
class ExecuteTag
{
};
}}
namespace Scaleform {
namespace GFx {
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
    inline UInt16   ReadU16()               { return GetStream()->ReadU16(); }
    MemoryHeap*     GetLoadHeap() const             { return pLoadData->GetHeap(); }
    inline void         AddResource(ResourceId rid, Resource* pres)
    {
        if (LoadState == LS_LoadingRoot)
            pLoadData->AddResource(rid, pres);
    }
};
}}
namespace Scaleform {
namespace GFx {
void    __stdcall GFx_DefineEditTextLoader(LoadProcess* p, const TagInfo& tagInfo)
{
    UInt16  characterId = p->ReadU16();
    Ptr<GFx::TextFieldDef> pch =
        *new(p->GetLoadHeap(),StatMD_CharDefs_Mem) GFx::TextFieldDef();
    p->LogParse("EditTextChar, id = %d\n", characterId);
    pch->Read(p, tagInfo.TagType);
    p->AddResource(ResourceId(characterId), pch);
}
}}
}   // namespace ns_Scaleform_GFx_GFx_DefineEditTextLoader

// @f4 0x1422f8ed0  Scaleform/gfx/GFx_TextFieldDef.cpp:54
namespace ns_Scaleform_GFx_TextFieldDef_Read {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_TextFieldDef.cpp, TextFieldDef::Read
// src: PC_PDB_2019 0x1422f8ed0

namespace Scaleform {

typedef unsigned char  UByte;
typedef unsigned short UInt16;
typedef short          SInt16;
typedef unsigned int   UInt32;
typedef size_t         UPInt;

class String
{
public:
    struct DataDesc
    {
        size_t Size;
        long   RefCount;
        char   Data[1];
    };
    const char* ToCStr() const
    {
        return ((DataDesc*)((UPInt)HeapTypeBits & ~(UPInt)3))->Data;
    }
    UPInt HeapTypeBits;
};

class StringLH : public String
{
};

namespace Render {

template<class T> class __declspec(align(16)) Rect {
public:
    T x1, y1, x2, y2;
};
typedef Rect<float> RectF;

class Color {
public:
    UInt32 Raw;
    Color() {}
    Color(const Color& c) { Raw = c.Raw; }
    Color& operator=(const Color& c) { Raw = c.Raw; return *this; }
};

inline float TwipsToPixels(float x) { return x * 0.05f; }

} // Render

namespace GFx {

enum TagType { Tag_DefineEditText = 37 };

class Resource {
public:
    void AddRef();
    void Release();
};

template<class T> class LogBase {
public:
    void LogParse(const char* pfmt, ...) const;
};

class Stream : public LogBase<Stream>
{
public:
    char     pad0[0x29];
    UByte    UnusedBits;                 // +0x29
    char     pad1[0x4c - 0x2a];
    unsigned Pos;                        // +0x4c
    unsigned DataSize;                   // +0x50
    char     pad2[8];
    UByte*   pBuffer;                    // +0x60

    void Align() { UnusedBits = 0; }
private:
    bool PopulateBuffer(int size);
    bool PopulateBuffer1();
public:
    bool EnsureBufferSize1()
    {
        Align();
        if (((int)DataSize - (int)Pos) < 1)
            return PopulateBuffer1();
        return true;
    }
    bool EnsureBufferSize(int size)
    {
        Align();
        if (((int)DataSize - (int)Pos) < size)
            return PopulateBuffer(size);
        return true;
    }
    UByte ReadU8()
    {
        EnsureBufferSize1();
        return pBuffer[Pos++];
    }
    UInt16 ReadU16()
    {
        EnsureBufferSize(sizeof(UInt16));
        UInt16 val = (UInt16(pBuffer[Pos])) | (UInt16(pBuffer[Pos + 1] << 8));
        Pos += sizeof(UInt16);
        return val;
    }
    SInt16 ReadS16() { return (SInt16)ReadU16(); }
    unsigned ReadUInt(unsigned bitcount);
    bool ReadString(String* pstr);
    void ReadRect(Render::RectF* pr);
    void ReadRgba(Render::Color* pc);
};

class ResourceId {
    UInt32 Id;
public:
    explicit ResourceId(UInt32 v) { Id = v; }
    ResourceId(const ResourceId& s) { Id = s.Id; }
    ResourceId operator=(const ResourceId& s) { Id = s.Id; return *this; }
    unsigned GetIdIndex() const { return Id & 0xFFFFu; }
};

class ResourceHandle
{
public:
    enum HandleType { RH_Pointer, RH_Index };
protected:
    HandleType HType;
    union
    {
        unsigned  BindIndex;
        Resource* pResource;
    };
public:
    ResourceHandle()
    {
        HType = RH_Pointer;
        pResource = 0;
    }
    ResourceHandle(const ResourceHandle& src)
    {
        HType = src.HType;
        pResource = src.pResource;
        if ((HType == RH_Pointer) && pResource)
            pResource->AddRef();
    }
    ~ResourceHandle()
    {
        if ((HType == RH_Pointer) && pResource)
            pResource->Release();
    }
    ResourceHandle& operator=(const ResourceHandle& src)
    {
        if ((src.HType == RH_Pointer) && src.pResource)
            src.pResource->AddRef();
        if ((HType == RH_Pointer) && pResource)
            pResource->Release();
        HType = src.HType;
        pResource = src.pResource;
        return *this;
    }
};

class FontResource;

template<class C> class ResourcePtr : public ResourceHandle
{
public:
    ResourcePtr() : ResourceHandle() {}
    void SetFromHandle(const ResourceHandle& src)
    {
        *((ResourceHandle*)this) = src;
    }
};

class MovieDataDef
{
public:
    class LoadTaskData
    {
    public:
        bool GetResourceHandle(ResourceHandle* phandle, ResourceId rid) const;
    };
};

class LoadProcess
{
public:
    char     pad0[0x38];
    MovieDataDef::LoadTaskData* pLoadData;     // +0x38
    char     pad1[0x50 - 0x40];
    char     ProcessInfoStream[0x418 - 0x50];  // Stream at +0x50
    Stream*  pAltStream;                       // +0x418

    Stream* GetStream() { return !pAltStream ? reinterpret_cast<Stream*>(ProcessInfoStream) : pAltStream; }
    bool GetResourceHandle(ResourceHandle* phandle, ResourceId rid) { return pLoadData->GetResourceHandle(phandle, rid); }
};

class CharacterDef
{
public:
    virtual ~CharacterDef();
    char pad[0x18];
};

struct TextFieldDef : public CharacterDef
{
    ResourcePtr<FontResource> pFont;        // +0x20
    ResourceId              FontId;         // +0x30
    StringLH                FontClass;      // +0x38
    Render::RectF           TextRect;       // +0x40
    float                   TextHeight;     // +0x50
    Render::Color           ColorV;         // +0x54
    int                     MaxLength;      // +0x58
    float                   LeftMargin;
    float                   RightMargin;
    float                   Indent;
    float                   Leading;
    StringLH                DefaultText;    // +0x70
    StringLH                VariableName;   // +0x78

    enum
    {
        Flags_WordWrap      = 0x1,
        Flags_Multiline     = 0x2,
        Flags_Password      = 0x4,
        Flags_ReadOnly      = 0x8,
        Flags_AutoSize      = 0x10,
        Flags_Selectable    = 0x20,
        Flags_Border        = 0x40,
        Flags_Html          = 0x80,
        Flags_UseDeviceFont = 0x100,
        Flags_HasLayout     = 0x200,
        Flags_AAReadability = 0x400,
        Flags_EmptyTextDef  = 0x800,
        Flags_WasStatic     = 0x1000
    };
    UInt16                  Flags;          // +0x80
    enum alignment
    {
        ALIGN_LEFT = 0,
        ALIGN_RIGHT,
        ALIGN_CENTER,
        ALIGN_JUSTIFY
    };
    alignment               Alignment;      // +0x84

    void SetWordWrap(bool v = true)     { (v) ? Flags |= Flags_WordWrap : Flags &= (~Flags_WordWrap); }
    bool IsWordWrap() const             { return (Flags & Flags_WordWrap) != 0; }
    void SetMultiline(bool v = true)    { (v) ? Flags |= Flags_Multiline : Flags &= (~Flags_Multiline); }
    bool IsMultiline() const            { return (Flags & Flags_Multiline) != 0; }
    void SetPassword(bool v = true)     { (v) ? Flags |= Flags_Password : Flags &= (~Flags_Password); }
    bool IsPassword() const             { return (Flags & Flags_Password) != 0; }
    void SetReadOnly(bool v = true)     { (v) ? Flags |= Flags_ReadOnly : Flags &= (~Flags_ReadOnly); }
    bool IsReadOnly() const             { return (Flags & Flags_ReadOnly) != 0; }
    void SetAutoSize(bool v = true)     { (v) ? Flags |= Flags_AutoSize : Flags &= (~Flags_AutoSize); }
    bool IsAutoSize() const             { return (Flags & Flags_AutoSize) != 0; }
    void SetSelectable(bool v = true)   { (v) ? Flags |= Flags_Selectable : Flags &= (~Flags_Selectable); }
    bool IsSelectable() const           { return (Flags & Flags_Selectable) != 0; }
    void SetBorder(bool v = true)       { (v) ? Flags |= Flags_Border : Flags &= (~Flags_Border); }
    bool IsBorder() const               { return (Flags & Flags_Border) != 0; }
    void SetHtml(bool v = true)         { (v) ? Flags |= Flags_Html : Flags &= (~Flags_Html); }
    bool IsHtml() const                 { return (Flags & Flags_Html) != 0; }
    void SetUseDeviceFont(bool v = true){ (v) ? Flags |= Flags_UseDeviceFont : Flags &= (~Flags_UseDeviceFont); }
    bool DoesUseDeviceFont() const      { return (Flags & Flags_UseDeviceFont) != 0; }
    void SetHasLayout(bool v = true)    { (v) ? Flags |= Flags_HasLayout : Flags &= (~Flags_HasLayout); }
    void SetWasStatic(bool v = true)    { (v) ? Flags |= Flags_WasStatic : Flags &= (~Flags_WasStatic); }

    void Read(LoadProcess* p, TagType tagType);
};

void TextFieldDef::Read(LoadProcess* p, TagType tagType)
{
    Stream* in = p->GetStream();

    in->ReadRect(&TextRect);

    in->LogParse("  TextRect = { l: %f, t: %f, r: %f, b: %f }\n",
        (float)TextRect.x1, (float)TextRect.y1, (float)TextRect.x2, (float)TextRect.y2);

    in->Align();
    bool    hasText = in->ReadUInt(1) ? true : false;
    SetWordWrap(in->ReadUInt(1) != 0);
    SetMultiline(in->ReadUInt(1) != 0);
    SetPassword(in->ReadUInt(1) != 0);
    SetReadOnly(in->ReadUInt(1) != 0);

    in->LogParse("  WordWrap = %d, Multiline = %d, Password = %d, ReadOnly = %d\n",
        (int)IsWordWrap(), (int)IsMultiline(), (int)IsPassword(), (int)IsReadOnly());

    bool    hasColor = in->ReadUInt(1) ? true : false;
    bool    hasMaxLength = in->ReadUInt(1) ? true : false;
    bool    hasFont = in->ReadUInt(1) ? true : false;
    bool    hasFontClass = in->ReadUInt(1) ? true : false;

    SetAutoSize(in->ReadUInt(1) != 0);
    bool    hasLayout = in->ReadUInt(1) ? true : false;
    SetSelectable(in->ReadUInt(1) == 0);
    SetBorder(in->ReadUInt(1) != 0);
    SetWasStatic(in->ReadUInt(1) != 0);

    SetHtml(in->ReadUInt(1) != 0);
    SetUseDeviceFont(in->ReadUInt(1) == 0);

    in->LogParse("  AutoSize = %d, Selectable = %d, Border = %d, Html = %d, UseDeviceFont = %d\n",
        (int)IsAutoSize(), (int)IsSelectable(), (int)IsBorder(), (int)IsHtml(), (int)DoesUseDeviceFont());

    if (hasFont)
    {
        FontId = ResourceId(in->ReadU16());
        in->LogParse("  HasFont: font id = %d\n", FontId.GetIdIndex());

        ResourceHandle hres;
        p->GetResourceHandle(&hres, FontId);
        pFont.SetFromHandle(hres);
    }
    else if (hasFontClass)
    {
        in->ReadString(&FontClass);
        in->LogParse("  HasFontClass: font class = %s\n", FontClass.ToCStr());
    }
    if (hasFont || hasFontClass)
    {
        TextHeight = (float) in->ReadU16();
        in->LogParse("  FontHeight = %f\n", Render::TwipsToPixels(TextHeight));
    }

    if (hasColor)
    {
        in->ReadRgba(&ColorV);
        in->LogParse("  HasColor\n");
    }

    if (hasMaxLength)
    {
        MaxLength = in->ReadU16();
        in->LogParse("  HasMaxLength: len = %d\n", MaxLength);
    }

    if (hasLayout)
    {
        SetHasLayout();
        Alignment = (alignment) in->ReadU8();
        LeftMargin = (float) in->ReadU16();
        RightMargin = (float) in->ReadU16();
        Indent = (float) in->ReadS16();
        Leading = (float) in->ReadS16();
        in->LogParse("  HasLayout: alignment = %d, leftmarg = %f, rightmarg = %f, indent = %f, leading = %f\n",
            (int)Alignment, LeftMargin, RightMargin, Indent, Leading);
    }

    in->ReadString(&VariableName);
    if (hasText)
        in->ReadString(&DefaultText);

    in->LogParse("EditTextChar, varname = %s, text = %s\n",
        VariableName.ToCStr(), DefaultText.ToCStr());
}

}}
}   // namespace ns_Scaleform_GFx_TextFieldDef_Read

// @f4 0x1422f9a30  Scaleform/gfx/GFx_TextFieldDef.cpp:378
namespace ns_Scaleform_GFx_Clipboard_SetStyledText {
namespace Scaleform {
class MemoryHeap;
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

// The vtable of Scaleform::Render::Text::Allocator (not in the symbol map).
extern const void* const Scaleform_Render_Text_Allocator_vftable[];

namespace Scaleform {

typedef unsigned __int64 UPInt;

struct AllocInfo;

class MemoryHeap
{
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
};

// The vtable pointer is modelled as a field: the final vtable of the derived class is only known by address.
class RefCountNTSImpl
{
public:
    RefCountNTSImpl() : RefCount(1) {}

    const void* const* vtable;

    void AddRef() const { ++RefCount; }
    void Release() const;

    mutable int RefCount;
};

template <class C, int Stat>
class RefCountBaseNTS : public RefCountNTSImpl
{
public:
    RefCountBaseNTS(const void* const* pvtable) { vtable = pvtable; }

    void* operator new(UPInt size, MemoryHeap* pheap) { return pheap->Alloc(size); }
    void operator delete(void*, MemoryHeap*) {}
    void operator delete(void*) {}
};

template <class C>
class Ptr
{
public:
    // Takes over the reference of a new object (*new T).
    Ptr(C& robj) : pObject(&robj) {}
    ~Ptr()
    {
        if (pObject)
        {
            pObject->Release();
        }
    }

    operator C*() const { return pObject; }

    C* pObject;
};

namespace Render { namespace Text {

// Scaleform::HashSetLH storage: a single table pointer.
struct FormatStorage
{
    FormatStorage() : pTable(0) {}

    void* pTable;
};

class TextFormat
{
public:
    TextFormat(MemoryHeap* pheap);

    char m_data[0x50];
};

class Allocator : public RefCountBaseNTS<Allocator, 74>
{
public:
    Allocator(MemoryHeap* pheap)
        : RefCountBaseNTS<Allocator, 74>(Scaleform_Render_Text_Allocator_vftable), TextFormatStorageCap(100), ParagraphFormatStorageCap(100),
          NewParagraphId(1), pHeap(pheap), DefaultTextFormat(pheap), EasyMode(true)
    {
    }

    FormatStorage TextFormatStorage;       // +0x10
    FormatStorage ParagraphFormatStorage;  // +0x18
    unsigned TextFormatStorageCap;  // +0x20
    unsigned ParagraphFormatStorageCap;  // +0x24
    unsigned NewParagraphId;        // +0x28
    MemoryHeap* pHeap;              // +0x30
    TextFormat DefaultTextFormat;   // +0x38
    bool EasyMode;                  // +0x88
};

class StyledText : public RefCountBaseNTS<StyledText, 74>
{
public:
    StyledText(Allocator* pallocator);

    void CopyStyledText(StyledText* pdest, UPInt startPos, UPInt endPos) const;

    Ptr<Allocator> pTextAllocator;  // +0x10
    void* pParagraphsData;          // +0x18 ArrayLH<ParagraphPtrWrapper>
    UPInt ParagraphsSize;           // +0x20
    UPInt ParagraphsPolicy;         // +0x28
    void* pDefaultParagraphFormat;  // +0x30
    void* pDefaultTextFormat;       // +0x38
    unsigned char RTFlags;          // +0x40
};

} }  // namespace Render::Text

namespace GFx {

class Clipboard
{
public:
    void SetStyledText(Render::Text::StyledText* pstyledText);

    char m_pad00[0x38];
    Render::Text::StyledText* pStyledText;  // +0x38
};

// src: PC_PDB_2019 0x1422f9a30
void Clipboard::SetStyledText(Render::Text::StyledText* pstyledText)
{
    if (pStyledText)
    {
        pStyledText->Release();
    }
    MemoryHeap* pheap = Scaleform_Memory_pGlobalHeap;
    Ptr<Render::Text::Allocator> pallocator = *new (pheap) Render::Text::Allocator(pheap);
    pStyledText = new (pheap) Render::Text::StyledText(pallocator);
    pstyledText->CopyStyledText(pStyledText, 0, (UPInt)-1);
}

}  // namespace GFx
}  // namespace Scaleform
}   // namespace ns_Scaleform_GFx_Clipboard_SetStyledText
