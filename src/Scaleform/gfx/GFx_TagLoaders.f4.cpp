// Functions of Scaleform/gfx/GFx_TagLoaders in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <new>
#include <intrin.h>
#include "enums/Scaleform_GFx.h"

// @f4 0x14212fb40  Scaleform/gfx/GFx_TagLoaders.cpp:300
namespace ns_Scaleform_GFx_GFx_DefineBitsJpegLoader {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_TagLoaders.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14212fb40
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned short      UInt16;
typedef long                SInt32;
typedef unsigned long       UInt32;
typedef unsigned __int64    UInt64;
}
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
public:
     void    AddRef();
     void    Release();
};
class RefCountVImpl : public RefCountImplCore
{
public:
    virtual void      AddRef();
    virtual void      Release();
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
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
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
    inline Ptr() : pObject(0)
    { }
    inline Ptr(C *pobj)
    {
        if (pobj) pobj->AddRef();
        pObject = pobj;
    }
    inline ~Ptr()
    {
        if (pObject) pObject->Release();
    }
    inline const Ptr<C>& operator = (C &src)
    {
        if (pObject) pObject->Release();
        pObject = &src;
        return *this;
    }
    inline C* operator -> ()  const        { return pObject; }
    inline operator C* () const            { return pObject; }
};
}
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
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class Array : public ArrayBase<ArrayData<T, AllocatorGH<T, SID>, SizePolicy> >
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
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
class StringDH : public String
{
    MemoryHeap* pHeap;
};
}
namespace Scaleform {
class   File;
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
class TextureManager;
}}
namespace Scaleform {
class Log : public RefCountBase<Log, Stat_Default_Mem>
{
};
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
enum ImageFormat
{
    Image_None          = 0,
    Image_R8G8B8A8      = 1,
    Image_B8G8R8A8      = 2,
    Image_R8G8B8        = 3,
    Image_B8G8R8        = 4,
    Image_A8            = 9,
    Image_R4G4B4A4      = 20,
    Image_DXT1          = 50,
    Image_DXT3          = 51,
    Image_DXT5          = 52,
    Image_BC1           = Image_DXT1,
    Image_BC2           = Image_DXT3,
    Image_BC3           = Image_DXT5,
    Image_BC7,
    Image_PVRTC_RGB_4BPP,
    Image_PVRTC_RGBA_4BPP,
    Image_PVRTC_RGB_2BPP,
    Image_PVRTC_RGBA_2BPP,
    Image_ETC1_RGB_4BPP,
    Image_ETC1_RGBA_8BPP,
    Image_ETC2_RGB,
    Image_ETC2_RGBA,
    Image_ETC2_RGBA1,
    Image_ATCIC,
    Image_ATCICA,
    Image_ATCICI,
    Image_Compressed_Start = Image_DXT1,
    Image_Compressed_End   = Image_ATCICI,
    Image_P8            = 100,
    Image_VideoFormat_Start = 200,
    Image_Y8_U2_V2      = Image_VideoFormat_Start,
    Image_Y8_U2_V2_A8,
    Image_Y4_U2_V2,
    Image_VideoFormat_End = Image_Y4_U2_V2,
    ImageFormat_Mask    = 0xFFF,
    Image_Begin_HWSpecific     = 0x1000,
    Image_X360_R8G8B8A8        = ImageTarget_X360 | Image_R8G8B8A8 | ImageStorage_Tile,
    Image_X360_A8              = ImageTarget_X360 | Image_A8       | ImageStorage_Tile,
    Image_X360_DXT1            = ImageTarget_X360 | Image_DXT1     | ImageStorage_Tile,
    Image_X360_DXT3            = ImageTarget_X360 | Image_DXT3     | ImageStorage_Tile,
    Image_X360_DXT5            = ImageTarget_X360 | Image_DXT5     | ImageStorage_Tile,
    Image_PS3_R8G8B8A8_SZ      = ImageTarget_PS3 | Image_R8G8B8A8 | ImageStorage_Swizzle,
    Image_PS3_A8_SZ            = ImageTarget_PS3 | Image_A8       | ImageStorage_Swizzle,
    Image_PS3_A8R8G8B8         = ImageTarget_PS3 | Image_R8G8B8A8,
    Image_PS3_R8G8B8           = ImageTarget_PS3 | Image_R8G8B8,
    Image_PS3_A8               = ImageTarget_PS3 | Image_A8,
    Image_PS3_DXT1             = ImageTarget_PS3 | Image_DXT1,
    Image_PS3_DXT3             = ImageTarget_PS3 | Image_DXT3,
    Image_PS3_DXT5             = ImageTarget_PS3 | Image_DXT5,
    Image_Wii_R8G8B8A8         = ImageTarget_Wii | Image_R8G8B8A8 | ImageStorage_Tile,
    Image_Wii_A8               = ImageTarget_Wii | Image_A8       | ImageStorage_Tile,
    Image_Wii_DXT1             = ImageTarget_Wii | Image_DXT1,
    Image_3DS_R8G8B8A8         = ImageTarget_3DS | Image_R8G8B8A8       | ImageStorage_Swizzle,
    Image_3DS_R8G8B8           = ImageTarget_3DS | Image_B8G8R8         | ImageStorage_Swizzle,
    Image_3DS_A8               = ImageTarget_3DS | Image_A8             | ImageStorage_Swizzle,
    Image_3DS_ETC1             = ImageTarget_3DS | Image_ETC1_RGB_4BPP  | ImageStorage_Tile,
    Image_3DS_ETC1_RGBA        = ImageTarget_3DS | Image_ETC1_RGBA_8BPP | ImageStorage_Tile,
    Image_PSVita_DXT1             = ImageTarget_PSVita | Image_DXT1            | ImageStorage_Swizzle,
    Image_PSVita_DXT3             = ImageTarget_PSVita | Image_DXT3            | ImageStorage_Swizzle,
    Image_PSVita_DXT5             = ImageTarget_PSVita | Image_DXT5            | ImageStorage_Swizzle,
    Image_WiiU_DXT1               = ImageTarget_WiiU   | Image_DXT1            | ImageStorage_Swizzle,
    Image_WiiU_DXT3               = ImageTarget_WiiU   | Image_DXT3            | ImageStorage_Swizzle,
    Image_WiiU_DXT5               = ImageTarget_WiiU   | Image_DXT5            | ImageStorage_Swizzle,
    Image_Orbis_BC1             = ImageTarget_Orbis    | Image_BC1            | ImageStorage_Tile,
    Image_Orbis_BC2             = ImageTarget_Orbis    | Image_BC2            | ImageStorage_Tile,
    Image_Orbis_BC3             = ImageTarget_Orbis    | Image_BC3            | ImageStorage_Tile,
    Image_Orbis_BC7             = ImageTarget_Orbis    | Image_BC7            | ImageStorage_Tile,
    ImageFormat_Convertible = 0x100000,
    Image_Conv_R8G8B8A8     = Image_R8G8B8A8 | ImageFormat_Convertible,
    Image_Conv_B8G8R8A8     = Image_B8G8R8A8 | ImageFormat_Convertible,
    Image_Conv_A8           = Image_A8 | ImageFormat_Convertible,
};
class Image;
class ImageUpdateSync
{
};
class ImageBase : public RefCountBaseV<Image, Stat_Image_Mem>
{
};
struct ImageCreateArgs
{
    unsigned          Use;
    MemoryHeap*       pHeap;
    TextureManager*   pManager;
    ImageUpdateSync*  pUpdateSync;
    ImageFormat       Format;
    ImageCreateArgs(ImageFormat format = Image_None,
                    unsigned use = 0, MemoryHeap* heap = 0,
                    TextureManager* manager = 0, ImageUpdateSync* updateSync = 0)
        : Use(use), pHeap(heap),
          pManager(manager), pUpdateSync(updateSync), Format(format)
    { }
};
class ImageSource : public ImageBase
{
};
}}
namespace Scaleform { namespace GFx {
class ResourceId
{
    UInt32    Id;
public:
    enum IdTypeConstants
    {
        IdType_Bit_IndexMask    = 0x0000FFFFu,
        IdType_Bit_TypeMask     = 0x0FFF0000u,
        IdType_Bit_SWF          = 0x00000,
        IdType_Bit_Static       = 0x10000,
        IdType_Bit_Export       = 0x20000,
        IdType_Bit_GenMask      = 0x30000,
        IdType_Bit_TypeShift    = 18,
        InvalidId               = (1 << IdType_Bit_TypeShift) | IdType_Bit_SWF
    };
    inline explicit ResourceId(UInt32 resId)                  { Id = resId; }
    inline ResourceId(const ResourceId &src)               ;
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
struct ResourceFileInfo : public RefCountBaseNTS<ResourceFileInfo, Stat_Default_Mem>
{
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
namespace Scaleform { namespace GFx {
class   LogState;
}}
namespace Scaleform {
namespace GFx {
using Render::RectF;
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
namespace Scaleform { namespace Render {
class ShapeDataInterface : public RefCountBase<ShapeDataInterface, StatRender_TreeCache_Mem>
{
};
}}
namespace Scaleform {
namespace GFx {
class   TaskManager;
class State :  public RefCountBase<State, Stat_Default_Mem>
{
public:
    enum StateType
    {
        State_None,
        State_Translator,
        State_Log,
        State_ActionControl,
        State_UserEventHandler,
        State_FSCommandHandler,
        State_ExternalInterface,
		State_MultitouchInterface,
		State_ExtensionContextInterface,
        State_VirtualKeyboardInterface,
		State_AccelerometerInterface,
		State_GeolocationInterface,
        State_FileOpener,
        State_URLBuilder,
        State_ImageCreator,
        State_ImageFileHandlerRegistry,
        State_ParseControl,
        State_ProgressHandler,
        State_ImportVisitor,
        State_FontPackParams,
        State_FontLib,
        State_DefaultFontLibName,
        State_FontProvider,
        State_FontMap,
        State_TaskManager,
        State_Clipboard,
        State_TextKeyMap,
        State_IMEManager,
        State_XMLSupport,
        State_ZlibSupport,
        State_FontCompactorParams,
        State_ImagePackerParams,
        State_Audio,
        State_Video,
        State_TestStream,
        State_SharedObject,
        State_UrlNavigator,
        State_LocSupport,
        State_AS2Support,
        State_AS3Support
    };
protected:
    StateType       SType;
};
class FileOpenerBase : public State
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
class ProgressHandler : public State
{
};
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
namespace Scaleform { namespace Render {
enum ImageFileFormat
{
    ImageFile_Unopened,
    ImageFile_Unknown,
    ImageFile_JPEG,
    ImageFile_DDS,
    ImageFile_PNG,
    ImageFile_TGA,
    ImageFile_PVR,
    ImageFile_KTX,
    ImageFile_GXT,
    ImageFile_GTX,
    ImageFile_GNF,
    ImageFile_SIF,
    ImageFile_Other
};
class ImageFileHandler
{
public:
    virtual ~ImageFileHandler() ;
    virtual ImageFileFormat GetFormat() const       ;
    virtual bool            IsReader() const        ;
    virtual bool            IsWriter() const        ;
};
class ImageFileReader : public ImageFileHandler
{
public:
    virtual bool    MatchFormat(File* file, UByte* header = 0, UPInt headerSize = 0) const = 0;
    virtual ImageSource* ReadImageSource(File* file, const ImageCreateArgs& args = ImageCreateArgs()) const = 0;
    virtual Image*  Read(File* file, const ImageCreateArgs& args = ImageCreateArgs()) const;
};
class ImageFileHandlerRegistry
{
public:
    ImageFileReader* GetReader(ImageFileFormat format);
};
}}
namespace Scaleform { namespace Render {
namespace JPEG {
struct ExtraData;
class AbstractReader : public ImageFileReader
{
public:
    virtual ImageSource* CreateImageSource(File* file, const ImageCreateArgs& args,
        ExtraData* hdr, UInt64 len, bool withHeaders = false) const =0;
};
struct ExtraData : public RefCountBase<ExtraData, Stat_Default_Mem>
{
};
struct TablesHeader : public ExtraData
{
};
}}}
namespace Scaleform { namespace GFx {
template<class Derived>
class LogBase
{
protected:
    virtual bool    IsVerboseActionErrors() const   ;
public:
    inline void LogError(const char* pfmt, ...) const ;
};
}}
namespace Scaleform { namespace Render {
class MeshProvider
{
};
class MeshProvider_RCImpl : public RefCountBase<MeshProvider_RCImpl, Stat_Default_Mem>,
    public MeshProvider
{
};
}}
namespace Scaleform {
namespace GFx {
class MovieDef : public Resource, public StateBag
{
};
}}
namespace Scaleform {
namespace GFx {
struct TagInfo
{
    GFx::TagType TagType;
    int     TagOffset;
    int     TagLength;
};
class Stream : public LogBase<Stream>
{
public:
    void            Align()  { UnusedBits = 0; }
    inline UInt16  ReadU16();
    inline File* GetUnderlyingFile();
    void            SyncFileStream();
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
File*      Stream::GetUnderlyingFile()
{
    SyncFileStream();
    ResyncFile = true;
    return pInput;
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
    int                 Version;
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
namespace Scaleform { namespace GFx {
class ImageFileHandlerRegistry : public State, public Render::ImageFileHandlerRegistry
{
};
}}
namespace Scaleform {
namespace GFx {
struct TempBindData;
class ImportData
{
public:
    struct Symbol
    {
    };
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
    };
};
class  MovieDefBindStates : public RefCountBase<MovieDefBindStates, Stat_Default_Mem>
{
};
class LoadStates : public RefCountBase<LoadStates, Stat_Default_Mem>
{
public:
    Ptr<MovieDefBindStates> pBindStates;
    Ptr<LogState>           pLog;
    Ptr<ParseControl>       pParseControl;
    Ptr<ProgressHandler>    pProgressHandler;
    Ptr<TaskManager>        pTaskManager;
    Ptr<ImageFileHandlerRegistry> pImageFileHandlerRegistry;
    ImageFileHandlerRegistry* GetImageFileHandlerRegistry() const { return pImageFileHandlerRegistry; }
};
}}
namespace Scaleform { namespace Render {
class MeshProvider_KeySupport : public MeshProvider_RCImpl
{
};
}}
namespace Scaleform { namespace GFx {
using namespace Render;
}}
namespace Scaleform {
namespace GFx {
class ShapeDataBase : public ShapeDataInterface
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
    Render::JPEG::TablesHeader* GetJpegHeader() const           { return pJpegTables; }
    LoadStates*          GetLoadStates() const       { return pLoadStates; }
    inline  Stream* GetStream()          { return !pAltStream ? &ProcessInfo.Stream : pAltStream; }
    inline bool     IsLoadingImageData() const          { return 1; }
    MemoryHeap*     GetLoadHeap() const             { return pLoadData->GetHeap(); }
    void                AddImageResource(ResourceId rid, Render::ImageSource *pimage);
};
}}
namespace Scaleform { namespace GFx {
void    __stdcall GFx_DefineBitsJpegLoader(LoadProcess* p, const TagInfo& tagInfo)
{
    (tagInfo);
    UInt16  bitmapResourceId = p->GetStream()->ReadU16();
    Ptr<Render::ImageSource> pimageSrc;
    if (p->IsLoadingImageData())
    {
        Ptr<ImageFileHandlerRegistry> imageFileReg = p->GetLoadStates()->GetImageFileHandlerRegistry();
        if (!imageFileReg)
            p->LogError("Image file handler registry is not installed - can't load jpeg image data");
        else
        {
            Render::ImageFileHandler* jpegHandler = imageFileReg->GetReader(Render::ImageFile_JPEG);
            if (!jpegHandler)
                p->LogError("Jpeg System is not installed - can't load jpeg image data");
            else
            {
                Render::JPEG::AbstractReader* jpegReader = static_cast<Render::JPEG::AbstractReader*>(jpegHandler);
                p->GetStream()->SyncFileStream();
                Render::JPEG::TablesHeader* pth =  p->GetJpegHeader();
                if (pth)
                {
                    Render::ImageCreateArgs args;
                    args.pHeap = p->GetLoadHeap();
                    pimageSrc = *jpegReader->CreateImageSource(p->GetStream()->GetUnderlyingFile(), args, pth, tagInfo.TagLength - 2);
                }
                else
                {
                    Render::ImageCreateArgs args;
                    args.pHeap = p->GetLoadHeap();
                    pimageSrc = *jpegReader->CreateImageSource(p->GetStream()->GetUnderlyingFile(), args, 0, tagInfo.TagLength - 2);
                }
            }
        }
    }
    else
    {
    }
    p->AddImageResource(ResourceId(bitmapResourceId), pimageSrc);
}
}}
}   // namespace ns_Scaleform_GFx_GFx_DefineBitsJpegLoader

// @f4 0x14212fd70  Scaleform/gfx/GFx_TagLoaders.cpp:363
namespace ns_Scaleform_GFx_GFx_DefineBitsJpeg2Loader {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_TagLoaders.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14212fd70
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned short      UInt16;
typedef long                SInt32;
typedef unsigned long       UInt32;
typedef unsigned __int64    UInt64;
}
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
struct AtomicOpsRawBase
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
public:
     void    AddRef();
     void    Release();
};
class RefCountVImpl : public RefCountImplCore
{
public:
    virtual void      AddRef();
    virtual void      Release();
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
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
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
    inline Ptr() : pObject(0)
    { }
    inline Ptr(C *pobj)
    {
        if (pobj) pobj->AddRef();
        pObject = pobj;
    }
    inline ~Ptr()
    {
        if (pObject) pObject->Release();
    }
    inline const Ptr<C>& operator = (C &src)
    {
        if (pObject) pObject->Release();
        pObject = &src;
        return *this;
    }
    inline C* operator -> ()  const        { return pObject; }
    inline operator C* () const            { return pObject; }
};
}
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
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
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
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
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
class StringDH : public String
{
    MemoryHeap* pHeap;
};
}
namespace Scaleform {
class   File;
}
namespace Scaleform { namespace Render {
template <class T>
class Size
{
};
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
typedef Point<float> PointF;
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
typedef Matrix2x4<float> Matrix2F;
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
class TextureManager;
}}
namespace Scaleform {
class Log : public RefCountBase<Log, Stat_Default_Mem>
{
};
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
enum ImageFormat
{
    Image_None          = 0,
    Image_R8G8B8A8      = 1,
    Image_B8G8R8A8      = 2,
    Image_R8G8B8        = 3,
    Image_B8G8R8        = 4,
    Image_A8            = 9,
    Image_R4G4B4A4      = 20,
    Image_DXT1          = 50,
    Image_DXT3          = 51,
    Image_DXT5          = 52,
    Image_BC1           = Image_DXT1,
    Image_BC2           = Image_DXT3,
    Image_BC3           = Image_DXT5,
    Image_BC7,
    Image_PVRTC_RGB_4BPP,
    Image_PVRTC_RGBA_4BPP,
    Image_PVRTC_RGB_2BPP,
    Image_PVRTC_RGBA_2BPP,
    Image_ETC1_RGB_4BPP,
    Image_ETC1_RGBA_8BPP,
    Image_ETC2_RGB,
    Image_ETC2_RGBA,
    Image_ETC2_RGBA1,
    Image_ATCIC,
    Image_ATCICA,
    Image_ATCICI,
    Image_Compressed_Start = Image_DXT1,
    Image_Compressed_End   = Image_ATCICI,
    Image_P8            = 100,
    Image_VideoFormat_Start = 200,
    Image_Y8_U2_V2      = Image_VideoFormat_Start,
    Image_Y8_U2_V2_A8,
    Image_Y4_U2_V2,
    Image_VideoFormat_End = Image_Y4_U2_V2,
    ImageFormat_Mask    = 0xFFF,
    Image_Begin_HWSpecific     = 0x1000,
    Image_X360_R8G8B8A8        = ImageTarget_X360 | Image_R8G8B8A8 | ImageStorage_Tile,
    Image_X360_A8              = ImageTarget_X360 | Image_A8       | ImageStorage_Tile,
    Image_X360_DXT1            = ImageTarget_X360 | Image_DXT1     | ImageStorage_Tile,
    Image_X360_DXT3            = ImageTarget_X360 | Image_DXT3     | ImageStorage_Tile,
    Image_X360_DXT5            = ImageTarget_X360 | Image_DXT5     | ImageStorage_Tile,
    Image_PS3_R8G8B8A8_SZ      = ImageTarget_PS3 | Image_R8G8B8A8 | ImageStorage_Swizzle,
    Image_PS3_A8_SZ            = ImageTarget_PS3 | Image_A8       | ImageStorage_Swizzle,
    Image_PS3_A8R8G8B8         = ImageTarget_PS3 | Image_R8G8B8A8,
    Image_PS3_R8G8B8           = ImageTarget_PS3 | Image_R8G8B8,
    Image_PS3_A8               = ImageTarget_PS3 | Image_A8,
    Image_PS3_DXT1             = ImageTarget_PS3 | Image_DXT1,
    Image_PS3_DXT3             = ImageTarget_PS3 | Image_DXT3,
    Image_PS3_DXT5             = ImageTarget_PS3 | Image_DXT5,
    Image_Wii_R8G8B8A8         = ImageTarget_Wii | Image_R8G8B8A8 | ImageStorage_Tile,
    Image_Wii_A8               = ImageTarget_Wii | Image_A8       | ImageStorage_Tile,
    Image_Wii_DXT1             = ImageTarget_Wii | Image_DXT1,
    Image_3DS_R8G8B8A8         = ImageTarget_3DS | Image_R8G8B8A8       | ImageStorage_Swizzle,
    Image_3DS_R8G8B8           = ImageTarget_3DS | Image_B8G8R8         | ImageStorage_Swizzle,
    Image_3DS_A8               = ImageTarget_3DS | Image_A8             | ImageStorage_Swizzle,
    Image_3DS_ETC1             = ImageTarget_3DS | Image_ETC1_RGB_4BPP  | ImageStorage_Tile,
    Image_3DS_ETC1_RGBA        = ImageTarget_3DS | Image_ETC1_RGBA_8BPP | ImageStorage_Tile,
    Image_PSVita_DXT1             = ImageTarget_PSVita | Image_DXT1            | ImageStorage_Swizzle,
    Image_PSVita_DXT3             = ImageTarget_PSVita | Image_DXT3            | ImageStorage_Swizzle,
    Image_PSVita_DXT5             = ImageTarget_PSVita | Image_DXT5            | ImageStorage_Swizzle,
    Image_WiiU_DXT1               = ImageTarget_WiiU   | Image_DXT1            | ImageStorage_Swizzle,
    Image_WiiU_DXT3               = ImageTarget_WiiU   | Image_DXT3            | ImageStorage_Swizzle,
    Image_WiiU_DXT5               = ImageTarget_WiiU   | Image_DXT5            | ImageStorage_Swizzle,
    Image_Orbis_BC1             = ImageTarget_Orbis    | Image_BC1            | ImageStorage_Tile,
    Image_Orbis_BC2             = ImageTarget_Orbis    | Image_BC2            | ImageStorage_Tile,
    Image_Orbis_BC3             = ImageTarget_Orbis    | Image_BC3            | ImageStorage_Tile,
    Image_Orbis_BC7             = ImageTarget_Orbis    | Image_BC7            | ImageStorage_Tile,
    ImageFormat_Convertible = 0x100000,
    Image_Conv_R8G8B8A8     = Image_R8G8B8A8 | ImageFormat_Convertible,
    Image_Conv_B8G8R8A8     = Image_B8G8R8A8 | ImageFormat_Convertible,
    Image_Conv_A8           = Image_A8 | ImageFormat_Convertible,
};
class Image;
class ImageUpdateSync
{
};
class ImageBase : public RefCountBaseV<Image, Stat_Image_Mem>
{
};
class Image : public ImageBase
{
};
struct ImageCreateArgs
{
    unsigned          Use;
    MemoryHeap*       pHeap;
    TextureManager*   pManager;
    ImageUpdateSync*  pUpdateSync;
    ImageFormat       Format;
    ImageCreateArgs(ImageFormat format = Image_None,
                    unsigned use = 0, MemoryHeap* heap = 0,
                    TextureManager* manager = 0, ImageUpdateSync* updateSync = 0)
        : Use(use), pHeap(heap),
          pManager(manager), pUpdateSync(updateSync), Format(format)
    { }
};
class ImageSource : public ImageBase
{
};
}}
namespace Scaleform {
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
};
}
namespace Scaleform { namespace GFx {
class ResourceId
{
    UInt32    Id;
public:
    enum IdTypeConstants
    {
        IdType_Bit_IndexMask    = 0x0000FFFFu,
        IdType_Bit_TypeMask     = 0x0FFF0000u,
        IdType_Bit_SWF          = 0x00000,
        IdType_Bit_Static       = 0x10000,
        IdType_Bit_Export       = 0x20000,
        IdType_Bit_GenMask      = 0x30000,
        IdType_Bit_TypeShift    = 18,
        InvalidId               = (1 << IdType_Bit_TypeShift) | IdType_Bit_SWF
    };
    inline explicit ResourceId(UInt32 resId)                  { Id = resId; }
    inline ResourceId(const ResourceId &src)               ;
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
};
class ResourceReport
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
namespace Scaleform { namespace GFx {
class   LogState;
}}
namespace Scaleform {
namespace GFx {
using Render::RectF;
}}
namespace Scaleform { namespace Render { namespace Text {
class WordWrapHelper
{
};
}}}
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
namespace GFx {
class   TaskManager;
class State :  public RefCountBase<State, Stat_Default_Mem>
{
public:
    enum StateType
    {
        State_None,
        State_Translator,
        State_Log,
        State_ActionControl,
        State_UserEventHandler,
        State_FSCommandHandler,
        State_ExternalInterface,
		State_MultitouchInterface,
		State_ExtensionContextInterface,
        State_VirtualKeyboardInterface,
		State_AccelerometerInterface,
		State_GeolocationInterface,
        State_FileOpener,
        State_URLBuilder,
        State_ImageCreator,
        State_ImageFileHandlerRegistry,
        State_ParseControl,
        State_ProgressHandler,
        State_ImportVisitor,
        State_FontPackParams,
        State_FontLib,
        State_DefaultFontLibName,
        State_FontProvider,
        State_FontMap,
        State_TaskManager,
        State_Clipboard,
        State_TextKeyMap,
        State_IMEManager,
        State_XMLSupport,
        State_ZlibSupport,
        State_FontCompactorParams,
        State_ImagePackerParams,
        State_Audio,
        State_Video,
        State_TestStream,
        State_SharedObject,
        State_UrlNavigator,
        State_LocSupport,
        State_AS2Support,
        State_AS3Support
    };
protected:
    StateType       SType;
};
class URLBuilder : public State
{
public:
    friend class LoadStates;
};
class ParseControl : public State
{
};
class ProgressHandler : public State
{
};
class FontCompactorParams : public State
{
};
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
namespace Scaleform { namespace Render {
enum ImageFileFormat
{
    ImageFile_Unopened,
    ImageFile_Unknown,
    ImageFile_JPEG,
    ImageFile_DDS,
    ImageFile_PNG,
    ImageFile_TGA,
    ImageFile_PVR,
    ImageFile_KTX,
    ImageFile_GXT,
    ImageFile_GTX,
    ImageFile_GNF,
    ImageFile_SIF,
    ImageFile_Other
};
class ImageFileHandler
{
public:
    virtual ~ImageFileHandler() ;
    virtual ImageFileFormat GetFormat() const       ;
    virtual bool            IsReader() const        ;
    virtual bool            IsWriter() const        ;
};
class ImageFileReader : public ImageFileHandler
{
public:
    virtual bool    MatchFormat(File* file, UByte* header = 0, UPInt headerSize = 0) const = 0;
    virtual ImageSource* ReadImageSource(File* file, const ImageCreateArgs& args = ImageCreateArgs()) const = 0;
    virtual Image*  Read(File* file, const ImageCreateArgs& args = ImageCreateArgs()) const;
};
class ImageFileHandlerRegistry
{
public:
    ImageFileReader* GetReader(ImageFileFormat format);
};
}}
namespace Scaleform { namespace Render {
namespace JPEG {
struct ExtraData;
class AbstractReader : public ImageFileReader
{
public:
    virtual ImageSource* CreateImageSource(File* file, const ImageCreateArgs& args,
        ExtraData* hdr, UInt64 len, bool withHeaders = false) const =0;
};
struct ExtraData : public RefCountBase<ExtraData, Stat_Default_Mem>
{
};
struct TablesHeader : public ExtraData
{
};
}}}
namespace Scaleform { namespace GFx {
template<class Derived>
class LogBase
{
protected:
    virtual bool    IsVerboseActionErrors() const   ;
public:
    inline void LogError(const char* pfmt, ...) const ;
    inline void LogParse(const char* pfmt, ...) const ;
};
}}
namespace Scaleform { namespace Render {
class MeshProvider
{
};
}}
namespace Scaleform {
namespace GFx {
class MovieDef : public Resource, public StateBag
{
};
}}
namespace Scaleform { namespace GFx {
class ResourceHandle
{
};
}}
namespace Scaleform {
namespace GFx {
struct TagInfo
{
    GFx::TagType TagType;
    int     TagOffset;
    int     TagLength;
};
class Stream : public LogBase<Stream>
{
public:
    void            Align()  { UnusedBits = 0; }
    inline UInt16  ReadU16();
    inline int   Tell();
    inline File* GetUnderlyingFile();
    void            SyncFileStream();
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
int         Stream::Tell()
{
    return FilePos - DataSize + Pos;
}
File*      Stream::GetUnderlyingFile()
{
    SyncFileStream();
    ResyncFile = true;
    return pInput;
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
    int                 Version;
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
namespace Scaleform { namespace GFx {
class ImageFileHandlerRegistry : public State, public Render::ImageFileHandlerRegistry
{
};
}}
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
    };
};
class  MovieDefBindStates : public RefCountBase<MovieDefBindStates, Stat_Default_Mem>
{
};
class LoadStates : public RefCountBase<LoadStates, Stat_Default_Mem>
{
public:
    Ptr<MovieDefBindStates> pBindStates;
    Ptr<LogState>           pLog;
    Ptr<ParseControl>       pParseControl;
    Ptr<ProgressHandler>    pProgressHandler;
    Ptr<TaskManager>        pTaskManager;
    Ptr<ImageFileHandlerRegistry> pImageFileHandlerRegistry;
    ImageFileHandlerRegistry* GetImageFileHandlerRegistry() const { return pImageFileHandlerRegistry; }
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
    LoadStates*          GetLoadStates() const       { return pLoadStates; }
    inline  Stream* GetStream()          { return !pAltStream ? &ProcessInfo.Stream : pAltStream; }
    inline UInt16   ReadU16()               { return GetStream()->ReadU16(); }
    inline int      Tell()                  { return GetStream()->Tell();  }
    inline bool     IsLoadingImageData() const          { return 1; }
    MemoryHeap*     GetLoadHeap() const             { return pLoadData->GetHeap(); }
    void                AddImageResource(ResourceId rid, Render::ImageSource *pimage);
};
}}
namespace Scaleform { namespace GFx {
void    __stdcall GFx_DefineBitsJpeg2Loader(LoadProcess* p, const TagInfo& tagInfo)
{
    (tagInfo);
    UInt16  bitmapResourceId = p->ReadU16();
    p->LogParse("  GFx_DefineBitsJpeg2Loader: charid = %d pos = 0x%x\n",
                bitmapResourceId, p->Tell());
    Ptr<Render::ImageSource> pimageSrc;
    if (p->IsLoadingImageData())
    {
        Ptr<ImageFileHandlerRegistry> imageFileReg = p->GetLoadStates()->GetImageFileHandlerRegistry();
        if (!imageFileReg)
            p->LogError("Image file handler registry is not installed - can't load jpeg image data");
        else
        {
            Render::ImageFileHandler* jpegHandler = imageFileReg->GetReader(Render::ImageFile_JPEG);
            if (!jpegHandler)
                p->LogError("Jpeg System is not installed - can't load jpeg image data");
            else
            {
                Render::JPEG::AbstractReader* jpegReader = static_cast<Render::JPEG::AbstractReader*>(jpegHandler);
                Render::ImageCreateArgs args;
                args.pHeap = p->GetLoadHeap();
                pimageSrc = *jpegReader->CreateImageSource(p->GetStream()->GetUnderlyingFile(), args, 0, tagInfo.TagLength - 2, true);
            }
        }
    }
    else
    {
    }
    p->AddImageResource(ResourceId(bitmapResourceId), pimageSrc);
}
}}
}   // namespace ns_Scaleform_GFx_GFx_DefineBitsJpeg2Loader

// @f4 0x142130290  Scaleform/gfx/GFx_TagLoaders.cpp:699
namespace ns_Scaleform_GFx_GFx_DefineShapeMorphLoader {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_TagLoaders.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142130290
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
namespace Scaleform { namespace GFx {
class LoadProcess;
}}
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
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class Array : public ArrayBase<ArrayData<T, AllocatorGH<T, SID>, SizePolicy> >
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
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
class StringDH : public String
{
    MemoryHeap* pHeap;
};
}
namespace Scaleform {
class   File;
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
namespace Scaleform {
class Log : public RefCountBase<Log, Stat_Default_Mem>
{
};
}
namespace Scaleform { namespace Render {
class Image;
class ImageBase : public RefCountBaseV<Image, Stat_Image_Mem>
{
};
}}
namespace Scaleform {
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
};
}
namespace Scaleform { namespace GFx {
class ResourceId
{
    UInt32    Id;
public:
    enum IdTypeConstants
    {
        IdType_Bit_IndexMask    = 0x0000FFFFu,
        IdType_Bit_TypeMask     = 0x0FFF0000u,
        IdType_Bit_SWF          = 0x00000,
        IdType_Bit_Static       = 0x10000,
        IdType_Bit_Export       = 0x20000,
        IdType_Bit_GenMask      = 0x30000,
        IdType_Bit_TypeShift    = 18,
        InvalidId               = (1 << IdType_Bit_TypeShift) | IdType_Bit_SWF
    };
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
namespace GFx {
using Render::RectF;
}}
namespace Scaleform { namespace Render { namespace Text {
class WordWrapHelper
{
};
}}}
namespace Scaleform {
namespace GFx {
class ExecuteTag;
class CharacterDef : public Resource
{
    ResourceId        Id;
public:
    enum CharacterDefType
    {
        Unknown,
        Shape,
        MovieData,
        Sprite,
        TextField,
        StaticText,
        Button,
        Video,
        Bitmap,
        EmptySprite
    };
};
class TimelineDef : public CharacterDef
{
};
class TimelineIODef : public TimelineDef
{
};
}}
namespace Scaleform { namespace Render {
class ShapeDataInterface : public RefCountBase<ShapeDataInterface, StatRender_TreeCache_Mem>
{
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
namespace Scaleform { namespace Render {
class ImageFileHandler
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
namespace Scaleform { namespace GFx {
template<class Derived>
class LogBase
{
protected:
    virtual bool    IsVerboseActionErrors() const   ;
public:
    inline void LogParse(const char* pfmt, ...) const ;
};
}}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
}
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class Entry
{
};
}}}
namespace Scaleform { namespace Render {
class MeshProvider
{
};
class MeshProvider_RCImpl : public RefCountBase<MeshProvider_RCImpl, Stat_Default_Mem>,
    public MeshProvider
{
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
};
}}
namespace Scaleform {
namespace GFx {
struct TagInfo
{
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
}}
namespace Scaleform { namespace Render {
class MeshProvider_KeySupport : public MeshProvider_RCImpl
{
};
}}
namespace Scaleform { namespace Render {
class ShapeMeshProvider : public MeshProvider_KeySupport
{
};
}}
namespace Scaleform { namespace GFx {
using namespace Render;
class ShapeBaseCharacterDef : public GFx::CharacterDef
{
protected:
    Ptr<Render::ShapeMeshProvider>  pShapeMeshProvider;
};
}}
namespace Scaleform {
namespace GFx {
class ShapeDataBase : public ShapeDataInterface
{
};
class ConstShapeWithStyles : public ShapeDataBase
{
};
}}
namespace Scaleform { namespace GFx {
class MorphCharacterDef : public ShapeBaseCharacterDef
{
public:
    MorphCharacterDef();
    void            Read(LoadProcess* p, const TagInfo& tagInfo, bool withStyle);
private:
    Ptr<ConstShapeWithStyles>   pShape1;
    Ptr<ConstShapeWithStyles>   pShape2;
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
namespace Scaleform { namespace GFx {
void    __stdcall GFx_DefineShapeMorphLoader(LoadProcess* p, const TagInfo& tagInfo)
{
    UInt16 characterId = p->ReadU16();
    p->LogParse("  ShapeMorphLoader: id = %d\n", characterId);
    Ptr<MorphCharacterDef> morph =
        *new(p->GetLoadHeap(),StatMD_CharDefs_Mem) MorphCharacterDef;
    morph->Read(p, tagInfo, true);
    p->AddResource(ResourceId(characterId), morph);
}
}}
}   // namespace ns_Scaleform_GFx_GFx_DefineShapeMorphLoader

// @f4 0x1421307d0  Scaleform/gfx/GFx_TagLoaders.cpp:829
#pragma push_macro("SF_NOVTABLE")
namespace ns_Scaleform_GFx_GFx_PlaceObject2Loader {
#define SF_NOVTABLE __declspec(novtable)

// GFx::PlaceObject2Tag / PlaceObject2Taga vftables (unnamed in the symbol map)
extern const void* const Scaleform_GFx_PlaceObject2Tag_vftable[];
extern const void* const Scaleform_GFx_PlaceObject2Taga_vftable[];
// "  PlaceObject2Tag\n"
extern const char str_PlaceObject2Tag[];
// "GFx_PlaceObject2Loader - AS2 support is not installed. Tag is skipped."
extern const char str_GFx_PlaceObject2Loader_AS2_support_is_no[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    class MemoryHeap
    {
    public:
        virtual void vf00();
        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual void vf20();
        virtual void vf28();
        virtual void vf30();
        virtual void vf38();
        virtual void vf40();
        virtual void vf48();
        virtual void* Alloc(UPInt size, unsigned flags);
    };

    template <class T>
    class AtomicValueBase
    {
    public:
        AtomicValueBase() {}

        volatile T Value;
    };

    template <class T>
    class AtomicInt : public AtomicValueBase<T>
    {
    public:
        AtomicInt() {}
    };

    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    class RefCountVImpl : public RefCountImplCore
    {
    public:
        RefCountVImpl() {}
        void AddRef();
        void Release();
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr(C& robj) : pObject(&robj) {}
        ~Ptr() { if (pObject) pObject->Release(); }
        C* operator->() const { return pObject; }
        operator C*() const { return pObject; }

        C* pObject;
    };

    struct ArrayDefaultPolicy
    {
        ArrayDefaultPolicy() : Capacity(0) {}

        UPInt Capacity;
    };

    template <class T>
    class ArrayLH
    {
    public:
        ArrayLH() : Data(0), Size(0) {}

        T* Data;
        UPInt Size;
        ArrayDefaultPolicy Policy;
    };

    namespace Render
    {
        template <class T>
        class Rect
        {
        public:
            Rect() : x1(0), y1(0), x2(0), y2(0) {}
            Rect(T l, T t, T r, T b) : x1(l), y1(t), x2(r), y2(b) {}

            T x1, y1, x2, y2;
        };

        template <class T>
        class Matrix2x4
        {
        public:
            Matrix2x4() { SetIdentity(); }
            void SetIdentity()
            {
                M[0][0] = 1;
                M[0][1] = 0;
                M[0][2] = 0;
                M[0][3] = 0;
                M[1][0] = 0;
                M[1][1] = 1;
                M[1][2] = 0;
                M[1][3] = 0;
            }

            T M[2][4];
        };
    }

    namespace GFx
    {
        class ResourceLib;
        class LoadProcess;
        class MovieBindProcess;

        enum TagType
        {
            Tag_End
        };

        struct TagInfo
        {
            TagType TagType;
            int TagOffset;
            int TagLength;
            int TagDataOffset;
        };

        template <class Derived>
        class LogBase
        {
        public:
            virtual ~LogBase();

            void LogParse(const char* pfmt, ...) const;
            void LogError(const char* pfmt, ...) const;
        };

        class Stream : public LogBase<Stream>
        {
        public:
            void Align() { UnusedBits = 0; }
            int Tell() const { return (int)(FilePos - DataSize + Pos); }
            unsigned short ReadU16()
            {
                Align();
                if ((int)(DataSize - Pos) < 2)
                    PopulateBuffer(2);
                unsigned short val = (unsigned short)(pBuffer[Pos] | (pBuffer[Pos + 1] << 8));
                Pos += 2;
                return val;
            }

            int ReadToBuffer(unsigned char* pdestBuf, unsigned sz);

        private:
            bool PopulateBuffer(int size);

        public:
            void* pLog;
            void* pParseControl;
            unsigned ParseFlags;
            void* pInput;
            unsigned char CurrentByte;
            unsigned char UnusedBits;
            void* FileName[2];
            int TagStack[2];
            unsigned TagStackEntryCount;
            unsigned Pos;
            unsigned DataSize;
            unsigned FilePos;
            bool ResyncFile;
            unsigned char* pBuffer;
            unsigned BufferSize;
            unsigned char BuiltinBuffer[512];
        };

        class ExecuteTag
        {
        public:
            virtual ~ExecuteTag();
        };

        class SF_NOVTABLE PlaceObject2Tag : public ExecuteTag
        {
        public:
            PlaceObject2Tag() { *reinterpret_cast<const void* const**>(this) = Scaleform_GFx_PlaceObject2Tag_vftable; }

            static bool HasEventHandlers(Stream* pin);
            static void RestructureForEventHandlers(unsigned char* pdata);

            unsigned char pData[1];
        };

        class SF_NOVTABLE PlaceObject2Taga : public PlaceObject2Tag
        {
        public:
            PlaceObject2Taga() { *reinterpret_cast<const void* const**>(this) = Scaleform_GFx_PlaceObject2Taga_vftable; }
        };

        class ASSupport
        {
        public:
            virtual void vf00();
            virtual void vf08();
            virtual void vf10();
            virtual void vf18();
            virtual void vf20();
            virtual void vf28();
            virtual void vf30();
            virtual PlaceObject2Tag* AllocPlaceObject2Tag(LoadProcess* p, UPInt dataSz, unsigned char swfVer);
        };

        class LoadStates
        {
        public:
            ASSupport* GetAS2Support() const { return pAS2Support; }

            char Pad[0x48];
            ASSupport* pAS2Support;
        };

        class DataAllocator
        {
        public:
            void* Alloc(UPInt bytes)
            {
                bytes = (bytes + 7) & ~UPInt(7);
                if (bytes <= BytesLeft)
                {
                    void* pmem = pCurrent;
                    pCurrent += bytes;
                    BytesLeft -= bytes;
                    return pmem;
                }
                return OverflowAlloc(bytes);
            }

        private:
            void* OverflowAlloc(UPInt bytes);

        public:
            unsigned char* pCurrent;
            UPInt BytesLeft;
            void* pAllocations;
            MemoryHeap* pHeap;
        };

        struct MovieHeaderData
        {
            unsigned FileLength;
            unsigned Version;
        };

        class MovieDataDef
        {
        public:
            enum FileAttrFlags
            {
                FileAttr_UseActionScript3 = 0x0008
            };

            class LoadTaskData
            {
            public:
                void* AllocTagMemory(UPInt bytes) { return TagMemAllocator.Alloc(bytes); }

                void* vfptr;
                int RefCount;
                DataAllocator TagMemAllocator;
                char Pad30[0x20];
                MovieHeaderData Header;
                char Pad58[0x78];
                unsigned FileAttributes;
            };
        };

        struct SWFProcessInfo
        {
            Stream Stream;
        };

        class LoaderTask
        {
        public:
            virtual ~LoaderTask();

            int RefCount;
            int ThisTaskId;
            int CurrentState;
            LoadStates* pLoadStates;
        };

        class LoadProcess : public LoaderTask, public LogBase<LoadProcess>
        {
        public:
            Stream* GetStream() { return pAltStream ? pAltStream : &ProcessInfo.Stream; }
            unsigned GetVersion() const { return pLoadData->Header.Version; }
            unsigned GetFileAttributes() const { return pLoadData->FileAttributes; }
            LoadStates* GetLoadStates() const { return pLoadStates; }

            template <class T>
            T* AllocTag(UPInt dataSz)
            {
                return new (pLoadData->AllocTagMemory(sizeof(T) - 1 + dataSz)) T;
            }

            void AddExecuteTag(ExecuteTag* ptag);

            unsigned ParseFlags;
            void* pBindProcess;
            MovieDataDef::LoadTaskData* pLoadData;
            void* pDataDef_Unsafe;
            void* unk48;
            SWFProcessInfo ProcessInfo;
            char Pad[0x418 - 0x50 - sizeof(SWFProcessInfo)];
            Stream* pAltStream;
        };
    }
}

// shares its body with PlaceObject3Tag::ComputeDataSize (identical code); no bound name
Scaleform::UPInt Scaleform_GFx_PlaceObject2Tag_ComputeDataSize(Scaleform::GFx::Stream* pin, unsigned swfVersion);

namespace Scaleform
{
    namespace GFx
    {
        // src: PC_PDB_2019 0x1421307d0
        void GFx_PlaceObject2Loader(LoadProcess* p, const TagInfo& tagInfo)
        {
            p->LogParse(str_PlaceObject2Tag);

            Stream* pin = p->GetStream();
            UPInt dataSz = Scaleform_GFx_PlaceObject2Tag_ComputeDataSize(pin, p->GetVersion());
            bool hasEventHandlers = PlaceObject2Tag::HasEventHandlers(pin);
            PlaceObject2Tag* ptag;
            if (hasEventHandlers)
                dataSz += sizeof(void*);
            if (hasEventHandlers && !(p->GetFileAttributes() & MovieDataDef::FileAttr_UseActionScript3))
            {
                ASSupport* pas2 = p->GetLoadStates()->GetAS2Support();
                if (!pas2)
                {
                    p->LogError(str_GFx_PlaceObject2Loader_AS2_support_is_no);
                    return;
                }
                ptag = pas2->AllocPlaceObject2Tag(p, dataSz, (unsigned char)p->GetVersion());
            }
            else if (p->GetVersion() >= 6)
                ptag = p->AllocTag<PlaceObject2Tag>(dataSz);
            else
                ptag = p->AllocTag<PlaceObject2Taga>(dataSz);

            if (!ptag)
                return;
            if (hasEventHandlers)
            {
                pin->ReadToBuffer(ptag->pData + sizeof(void*), (unsigned)(dataSz - sizeof(void*)));
                PlaceObject2Tag::RestructureForEventHandlers(ptag->pData);
            }
            else
                pin->ReadToBuffer(ptag->pData, (unsigned)dataSz);
            p->AddExecuteTag(ptag);
        }
    }
}
}   // namespace ns_Scaleform_GFx_GFx_PlaceObject2Loader
#pragma pop_macro("SF_NOVTABLE")

// @f4 0x142130a90  Scaleform/gfx/GFx_TagLoaders.cpp:568
namespace ns_Scaleform_GFx_GFx_DefineBitsLossless2Loader {
// Loading a DefineBitsLossless / DefineBitsLossless2 tag: the character id, bitmap format and size are read, and a
// zlib-compressed image source for the tag's remaining data is registered as the character's image resource.

namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef unsigned char UByte;
typedef unsigned short UInt16;
typedef unsigned long UInt32;

struct AllocInfo;

class MemoryHeap
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

class File;

template <class C>
class Ptr
{
public:
    Ptr() : pObject(0) {}
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }
    Ptr& operator=(C& robj)
    {
        if (pObject)
            pObject->Release();
        pObject = &robj;
        return *this;
    }
    C* GetPtr() const { return pObject; }

    C* pObject;
};

namespace Render {

template <class T>
class Size
{
public:
    Size(T w, T h) : Width(w), Height(h) {}

    T Width;
    T Height;
};

typedef Size<UInt32> ImageSize;

enum ImageFormat
{
    Image_None = 0,
    Image_R8G8B8A8 = 1,
    Image_B8G8R8A8 = 2,
    Image_R8G8B8 = 3
};

class ImageSource
{
public:
    virtual ~ImageSource();
    virtual void AddRef();
    virtual void Release();
};

}

namespace GFx {

class ZlibSupportBase;

class ZlibImageSource : public Render::ImageSource
{
public:
    enum SourceBitmapDataFormat
    {
        ColorMappedRGB,
        RGB16,
        RGB24,
        ColorMappedRGBA,
        RGBA
    };

    ZlibImageSource(ZlibSupportBase* zlib, File* file, const Render::ImageSize& sz, SourceBitmapDataFormat bitmapFormat,
                    Render::ImageFormat format, UInt16 colorTableSize, UPInt dataLength);

    static void* operator new(UPInt size) { return Scaleform_Memory_pGlobalHeap->Alloc(size); }
    static void operator delete(void* p);

    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
};

class ResourceId
{
public:
    explicit ResourceId(unsigned id) : Id(id) {}
    ResourceId(const ResourceId& other) : Id(other.Id) {}

    unsigned Id;
};

class Stream
{
public:
    void Align() { UnusedBits = 0; }

    UByte ReadU8()
    {
        Align();
        if ((int)(DataSize - Pos) < 1)
            PopulateBuffer1();
        return pBuffer[Pos++];
    }
    UInt16 ReadU16()
    {
        Align();
        if ((int)(DataSize - Pos) < 2)
            PopulateBuffer(2);
        UInt16 val = UInt16(pBuffer[Pos]) | UInt16(pBuffer[Pos + 1] << 8);
        Pos += 2;
        return val;
    }
    int Tell() const { return FilePos + Pos - DataSize; }

private:
    bool PopulateBuffer(int size);
    bool PopulateBuffer1();

public:
    unsigned char unk00[0x29];
    UByte UnusedBits;
    unsigned char unk2A[0x22];
    unsigned Pos;
    unsigned DataSize;
    int FilePos;
    unsigned char unk58[0x8];
    UByte* pBuffer;
};

struct TagInfo
{
    int TagType;
    int unk04;
    int TagDataOffset;
    int TagLength;
};

template <class D>
class LogBase
{
public:
    void LogParse(const char* fmt, ...) const;
    void LogError(const char* fmt, ...) const;
};

struct LoadStates
{
    unsigned char unk00[0x40];
    ZlibSupportBase* pZlibSupport;
};

extern const char str_DefBitsLossless2_tagInfo_TagType_d_id_d[];
extern const char str_Error_GFxZlibState_is_not_set_can_t_load[];

class LoadProcessBase
{
public:
    virtual ~LoadProcessBase();

    void* unk08;
    void* unk10;
    LoadStates* pLoadStates;
};

class LoadProcess : public LoadProcessBase, public LogBase<LoadProcess>
{
public:
    Stream* GetStream() { return pAltStream ? pAltStream : &ProcessInfoStream; }
    UByte ReadU8() { return GetStream()->ReadU8(); }
    UInt16 ReadU16() { return GetStream()->ReadU16(); }
    int Tell() { return GetStream()->Tell(); }
    File* GetUnderlyingFile();
    void AddImageResource(ResourceId rid, Render::ImageSource* pimgSrc);
    ZlibSupportBase* GetZlibSupport() const { return pLoadStates->pZlibSupport; }

    unsigned char unk020[0x30];
    Stream ProcessInfoStream;
    unsigned char unk0B8[0x360];
    Stream* pAltStream;
};

// src: PC_PDB_2019 0x142130a90
void GFx_DefineBitsLossless2Loader(LoadProcess* p, const TagInfo& tagInfo)
{
    UInt16 characterId = p->ReadU16();
    UByte bitmapFormat = p->ReadU8();
    UInt16 width = p->ReadU16();
    UInt16 height = p->ReadU16();

    p->LogParse(str_DefBitsLossless2_tagInfo_TagType_d_id_d, tagInfo.TagType, characterId, bitmapFormat, width, height);

    Ptr<Render::ImageSource> imgSrc;
    ZlibSupportBase* zlib = p->GetZlibSupport();
    if (!zlib)
    {
        p->LogError(str_Error_GFxZlibState_is_not_set_can_t_load);
    }
    else if (tagInfo.TagType == ::Scaleform::GFx::Tag_DefineBitsLossless)
    {
        if (bitmapFormat == 3)
        {
            UInt16 colorTableSize = UInt16(p->ReadU8()) + 1;
            int dataSize = tagInfo.TagDataOffset + tagInfo.TagLength - p->Tell();
            imgSrc = *new ZlibImageSource(zlib, p->GetUnderlyingFile(), Render::ImageSize(width, height),
                                          ZlibImageSource::ColorMappedRGB, Render::Image_R8G8B8, colorTableSize, dataSize);
        }
        else if (bitmapFormat == 4)
        {
            int dataSize = tagInfo.TagDataOffset + tagInfo.TagLength - p->Tell();
            imgSrc = *new ZlibImageSource(zlib, p->GetUnderlyingFile(), Render::ImageSize(width, height),
                                          ZlibImageSource::RGB16, Render::Image_R8G8B8, 0, dataSize);
        }
        else if (bitmapFormat == 5)
        {
            int dataSize = tagInfo.TagDataOffset + tagInfo.TagLength - p->Tell();
            imgSrc = *new ZlibImageSource(zlib, p->GetUnderlyingFile(), Render::ImageSize(width, height),
                                          ZlibImageSource::RGB24, Render::Image_R8G8B8, 0, dataSize);
        }
    }
    else
    {
        if (bitmapFormat == 3)
        {
            UInt16 colorTableSize = UInt16(p->ReadU8()) + 1;
            int dataSize = tagInfo.TagDataOffset + tagInfo.TagLength - p->Tell();
            imgSrc = *new ZlibImageSource(zlib, p->GetUnderlyingFile(), Render::ImageSize(width, height),
                                          ZlibImageSource::ColorMappedRGBA, Render::Image_R8G8B8A8, colorTableSize, dataSize);
        }
        else if (bitmapFormat == 4)
        {
            int dataSize = tagInfo.TagDataOffset + tagInfo.TagLength - p->Tell();
            imgSrc = *new ZlibImageSource(zlib, p->GetUnderlyingFile(), Render::ImageSize(width, height),
                                          ZlibImageSource::RGB16, Render::Image_R8G8B8A8, 0, dataSize);
        }
        else if (bitmapFormat == 5)
        {
            int dataSize = tagInfo.TagDataOffset + tagInfo.TagLength - p->Tell();
            imgSrc = *new ZlibImageSource(zlib, p->GetUnderlyingFile(), Render::ImageSize(width, height),
                                          ZlibImageSource::RGBA, Render::Image_R8G8B8A8, 0, dataSize);
        }
    }
    p->AddImageResource(ResourceId(characterId), imgSrc.GetPtr());
}

}
}
}   // namespace ns_Scaleform_GFx_GFx_DefineBitsLossless2Loader

// @f4 0x142130fe0  Scaleform/gfx/GFx_TagLoaders.cpp:913
namespace ns_Scaleform_GFx_GFx_SpriteLoader {
namespace Scaleform
{
	typedef unsigned __int64 UPInt;
	typedef unsigned char UByte;
	typedef unsigned short UInt16;

	class MemoryHeap
	{
	public:
		virtual void Pad00();
		virtual void Pad01();
		virtual void Pad02();
		virtual void Pad03();
		virtual void Pad04();
		virtual void Pad05();
		virtual void Pad06();
		virtual void Pad07();
		virtual void Pad08();
		virtual void Pad09();
		virtual void* Alloc(UPInt size, const void* pinfo = 0);
	};

	namespace GFx
	{
		class ResourceId
		{
		public:
			ResourceId(unsigned int aId) : Id(aId) {}
			ResourceId(const ResourceId& arId) : Id(arId.Id) {}

			unsigned int Id;
		};

		class Resource
		{
		public:
			static void* operator new(UPInt size, MemoryHeap* pheap) { return pheap->Alloc(size, 0); }
			static void operator delete(void*, MemoryHeap*) {}
			static void operator delete(void* p);

			void SetId(ResourceId aId) { Id = aId.Id; }
			void Release();

			unsigned char pad00[0x18];
			unsigned int Id;
			unsigned char pad1c[0x60 - 0x1c];
		};

		class Stream
		{
		public:
			void Align() { UnusedBits = 0; }

			UInt16 ReadU16()
			{
				Align();
				if (int(DataSize - Pos) < 2)
				{
					PopulateBuffer(2);
				}
				UInt16 val = static_cast<UInt16>(pBuffer[Pos] | (pBuffer[Pos + 1] << 8));
				Pos += 2;
				return val;
			}

		private:
			bool PopulateBuffer(int size);

		public:
			unsigned char pad00[0x29];
			UByte UnusedBits;
			unsigned char pad2a[0x4c - 0x2a];
			unsigned int Pos;
			unsigned int DataSize;
			unsigned char pad54[0x60 - 0x54];
			UByte* pBuffer;
		};

		class MovieDataDef
		{
		public:
			class LoadTaskData
			{
			public:
				void AddResource(ResourceId rid, Resource* pres);

				unsigned char pad00[0x38];
				MemoryHeap* pHeap;
			};
		};

		class LoadProcess;

		template <class T>
		class LogBase
		{
		public:
			void LogParse(const char* pfmt, ...) const;

			void* pLogVtbl;
		};

		struct SWFProcessInfo
		{
			Stream ProcessStream;
		};

		class LoaderTask
		{
		public:
			virtual ~LoaderTask();

			unsigned char pad08[0x20 - 8];
		};

		class LoadProcess : public LoaderTask, public LogBase<LoadProcess>
		{
		public:
			Stream* GetStream() { return pAltStream ? pAltStream : &ProcessInfo.ProcessStream; }
			UInt16 ReadU16() { return GetStream()->ReadU16(); }
			MemoryHeap* GetLoadHeap() const { return pLoadData->pHeap; }
			MovieDataDef* GetDataDef() const { return pDataDef_Unsafe; }
			void AddResource(ResourceId rid, Resource* pres)
			{
				MovieDataDef::LoadTaskData* pdata = pLoadData;
				pres->SetId(rid);
				pdata->AddResource(rid, pres);
			}

			unsigned int ParseFlags;
			void* pBindProcess;
			MovieDataDef::LoadTaskData* pLoadData;
			MovieDataDef* pDataDef_Unsafe;
			unsigned char pad48[0x50 - 0x48];
			SWFProcessInfo ProcessInfo;
			unsigned char padSWF[0x418 - 0x50 - sizeof(SWFProcessInfo)];
			Stream* pAltStream;
		};

		class SpriteDef : public Resource
		{
		public:
			SpriteDef(MovieDataDef* pmd);

			void Read(LoadProcess* p, ResourceId charId);
		};

		enum TagType
		{
		};

		struct TagInfo
		{
			TagType TagType;
			int TagOffset;
			int TagLength;
			int TagDataOffset;
		};

		void GFx_SpriteLoader(LoadProcess* p, const TagInfo& tagInfo);
	}
}

// src: PC_PDB_2019 0x142130fe0
void Scaleform::GFx::GFx_SpriteLoader(LoadProcess* p, const TagInfo& tagInfo)
{
	UInt16 characterId = p->ReadU16();
	p->LogParse("  sprite\n  char id = %d\n", characterId);

	SpriteDef* ch = new (p->GetLoadHeap()) SpriteDef(p->GetDataDef());
	ResourceId rid(characterId);
	ch->Read(p, rid);
	p->AddResource(rid, ch);
	ch->Release();
}
}   // namespace ns_Scaleform_GFx_GFx_SpriteLoader

// @f4 0x1421311b0  Scaleform/gfx/GFx_TagLoaders.cpp:975
namespace ns_Scaleform_GFx_GFx_RemoveObject2Loader {
// src: PC_PDB_2019 0x1421311b0 (Scaleform/GFx/GFx_TagLoaders.cpp)

extern const void* const Scaleform_GFx_RemoveObject2Tag_vftable[];   // RemoveObject2Tag vftable

namespace Scaleform {
namespace GFx {

class LoadProcess;
class DisplayObjContainer;
class TimelineSnapshot;

class ExecuteTag
{
public:
    virtual ~ExecuteTag();
    virtual void Execute(DisplayObjContainer* m);
    virtual void ExecuteWithPriority(DisplayObjContainer* m, int prio);
    virtual bool IsRemoveTag() const;
    virtual bool IsActionTag() const;
    virtual bool IsInitImportActionsTag() const;
    virtual void AddToTimelineSnapshot(TimelineSnapshot* psnapshot, unsigned int frame);
    virtual void Trace(const char* prefix);
};

class __declspec(novtable) RemoveObject2Tag : public ExecuteTag
{
public:
    RemoveObject2Tag() { *reinterpret_cast<const void* const**>(this) = Scaleform_GFx_RemoveObject2Tag_vftable; }

    virtual void Read(LoadProcess* p);

    unsigned short Depth;
};

class ASSupport
{
public:
    virtual ~ASSupport();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual RemoveObject2Tag* AllocRemoveObject2Tag(LoadProcess* p);
};

class LoadStates
{
public:
    virtual ~LoadStates();
    volatile int RefCount;
    void* pWeakResourceLib;
    void* pLogState;
    void* pParseControl;
    void* pProgressHandler;
    void* pTaskManager;
    void* pFileOpener;
    void* pZlibSupport;
    ASSupport* pAS2Support;
};

class DataAllocator
{
public:
    void* Alloc(unsigned __int64 bytes)
    {
        if (bytes <= BytesLeft)
        {
            void* p = pCurrent;
            pCurrent += bytes;
            BytesLeft -= bytes;
            return p;
        }
        return OverflowAlloc(bytes);
    }

private:
    void* OverflowAlloc(unsigned __int64 bytes);

    unsigned char* pCurrent;
    unsigned __int64 BytesLeft;
};

class LoadTaskData
{
public:
    virtual ~LoadTaskData();
    volatile int RefCount;
    DataAllocator TagMemAllocator;
};

class LoaderTask
{
public:
    virtual ~LoaderTask();
    volatile int RefCount;
    int TaskType;
    unsigned __int64 TaskId;
    LoadStates* pLoadStates;
};

template<class Derived>
class LogBase
{
public:
    virtual ~LogBase();
    void LogError(const char* pfmt, ...) const;
    void LogParse(const char* pfmt, ...) const;
};

struct TagInfo
{
    int TagType;
    int TagOffset;
    int TagLength;
    int TagDataOffset;
};

class LoadProcess : public LoaderTask, public LogBase<LoadProcess>
{
public:
    void AddExecuteTag(ExecuteTag* ptag);

    // MovieDataDef::LoadTaskData::FileAttributes, FileAttr_DoAbc = 8
    unsigned int GetFileAttributes() const
    {
        return *(reinterpret_cast<const char*>(pLoadData) + 0xd0);
    }

    template<class T>
    T* AllocTag()
    {
        void* pmem = pLoadData->TagMemAllocator.Alloc(sizeof(T));
        return new (pmem) T;
    }

    unsigned int ParseFlags;
    void* pBindProcess;
    LoadTaskData* pLoadData;
};

void GFx_RemoveObject2Loader(LoadProcess* p, const TagInfo& tagInfo)
{
    RemoveObject2Tag* ptag;
    if (!(p->GetFileAttributes() & 8))
    {
        ASSupport* pas = p->pLoadStates->pAS2Support;
        if (!pas)
        {
            p->LogError("GFx_PlaceObject3Loader - AS2 support is not installed. Tag is skipped.");
            return;
        }
        ptag = pas->AllocRemoveObject2Tag(p);
    }
    else
    {
        ptag = p->AllocTag<RemoveObject2Tag>();
    }
    if (ptag)
    {
        ptag->Read(p);
        p->LogParse("  RemoveObject2(%d)\n", ptag->Depth);
        p->AddExecuteTag(ptag);
    }
}

} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_GFx_RemoveObject2Loader

// @f4 0x142131480  Scaleform/gfx/GFx_TagLoaders.cpp:1056
namespace ns_Scaleform_GFx_GFx_ExportLoader {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_TagLoaders.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142131480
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
    typedef LONG T;
    typedef T* InterlockTPtr;
    inline static T     ExchangeAdd_NoSync(T* p, T val)         { return _InterlockedExchangeAdd((InterlockTPtr)p, val); }
};
template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
template<>
struct AtomicOpsRaw<4> : public AtomicOpsRaw_DefImpl<AtomicOpsRaw_4ByteImpl>
{
};
template<class C>
class AtomicOps
{
    typedef AtomicOpsRaw<sizeof(C)>       Ops;
    typedef typename Ops::T               T;
    typedef typename Ops::T*     PT;
    union C2T_union { C c; T t; };
public:
    inline static C     ExchangeAdd_NoSync(C* p, C val)        { C2T_union u; u.c = val; u.t = Ops::ExchangeAdd_NoSync((PT)p, u.t); return u.c; }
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
    virtual void*   Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void    Free(void* ptr) = 0;
};
}
namespace Scaleform {
class Memory
{
public:
    static MemoryHeap *Scaleform_Memory_pGlobalHeap;
    static MemoryHeap*  __stdcall GetGlobalHeap()                 ;
    static void         __stdcall Free(void *p)                    { return Scaleform_Memory_pGlobalHeap->Free(p); }
};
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
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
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
    inline C* operator -> ()  const        { return pObject; }
};
}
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
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class Array : public ArrayBase<ArrayData<T, AllocatorGH<T, SID>, SizePolicy> >
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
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
        void    Release()
        {
            if ((AtomicOps<SInt32>::ExchangeAdd_NoSync(&RefCount, -1) - 1) == 0)
                Scaleform::Memory::Free((this));
        }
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
    ~String()
    {
        GetData()->Release();
    }
    const char* ToCStr() const          { return GetData()->Data; }
};
class StringDH : public String
{
    MemoryHeap* pHeap;
public:
    StringDH(MemoryHeap* pheap = Memory::GetGlobalHeap());
};
}
namespace Scaleform {
class   File;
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
typedef Point<float> PointF;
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
typedef Matrix2x4<float> Matrix2F;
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
namespace Scaleform {
class Log : public RefCountBase<Log, Stat_Default_Mem>
{
};
}
namespace Scaleform { namespace Render {
class Image;
class ImageBase : public RefCountBaseV<Image, Stat_Image_Mem>
{
};
}}
namespace Scaleform { namespace GFx {
class ResourceId
{
    UInt32    Id;
public:
    enum IdTypeConstants
    {
        IdType_Bit_IndexMask    = 0x0000FFFFu,
        IdType_Bit_TypeMask     = 0x0FFF0000u,
        IdType_Bit_SWF          = 0x00000,
        IdType_Bit_Static       = 0x10000,
        IdType_Bit_Export       = 0x20000,
        IdType_Bit_GenMask      = 0x30000,
        IdType_Bit_TypeShift    = 18,
        InvalidId               = (1 << IdType_Bit_TypeShift) | IdType_Bit_SWF
    };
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
public:
    void        Release();
};
class ResourceReport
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
namespace GFx {
using Render::RectF;
}}
namespace Scaleform { namespace Render { namespace Text {
class WordWrapHelper
{
};
}}}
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
namespace Scaleform { namespace Render {
class Font : public RefCountBase<Font, StatRender_Font_Mem>
{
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
namespace Scaleform { namespace Render {
namespace JPEG {
struct ExtraData : public RefCountBase<ExtraData, Stat_Default_Mem>
{
};
struct TablesHeader : public ExtraData
{
};
}}}
namespace Scaleform { namespace GFx {
template<class Derived>
class LogBase
{
protected:
    virtual bool    IsVerboseActionErrors() const   ;
public:
    inline void LogError(const char* pfmt, ...) const ;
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
public:
    ResourceHandle()
    {
        HType       = RH_Pointer;
        pResource   = 0;
    }
    ~ResourceHandle()
    {
        if ((HType == RH_Pointer) && pResource)
            pResource->Release();
    }
};
}}
namespace Scaleform {
namespace GFx {
struct TagInfo
{
};
class Stream : public LogBase<Stream>
{
public:
    void            Align()  { UnusedBits = 0; }
    inline UInt16  ReadU16();
    bool            ReadString(String* pstr);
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
    int                 Version;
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
template<class T>
class ConstructorPagedPOD : public ConstructorPOD<T>
{
};
}
namespace Scaleform {
namespace GFx {
using Render::Font;
}}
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
        void                ExportResource(const String& symbol, ResourceId rid, const ResourceHandle &hres);
        bool                GetResourceHandle(ResourceHandle* phandle, ResourceId rid) const;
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
    void                ExportResource(const String& symbol, ResourceId rid, const ResourceHandle &hres)
    {
        pLoadData->ExportResource(symbol, rid, hres);
    }
    inline bool         GetResourceHandle(ResourceHandle* phandle, ResourceId rid) const
    {
        return pLoadData->GetResourceHandle(phandle, rid);
    }
};
}}
namespace Scaleform { namespace GFx {
void    __stdcall GFx_ExportLoader(LoadProcess* p, const TagInfo& tagInfo)
{
    (tagInfo);
    unsigned count = p->ReadU16();
    p->LogParse("  export: count = %d\n", count);
    for (unsigned i = 0; i < count; i++)
    {
        UInt16      id          = p->ReadU16();
        StringDH symbolName(p->GetLoadHeap());
        p->GetStream()->ReadString(&symbolName);
        p->LogParse("  export: id = %d, name = %s\n", id, symbolName.ToCStr());
        ResourceId     rid(id);
        ResourceHandle hres;
        if (p->GetResourceHandle(&hres, rid))
        {
            p->ExportResource(symbolName, rid, hres);
        }
        else
        {
            p->LogError("Don't know how to export Resource '%s'",
                        symbolName.ToCStr());
        }
    }
}
}}
}   // namespace ns_Scaleform_GFx_GFx_ExportLoader

// @f4 0x142131670  Scaleform/gfx/GFx_TagLoaders.cpp:1098
namespace ns_Scaleform_GFx_GFx_ImportLoader {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_TagLoaders.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142131670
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
inline void*   operator new        (Scaleform::UPInt n, void *ptr)   { return ptr; (n); }
inline void    operator delete     (void *ptr, void *ptr2)           ;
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
namespace Scaleform { namespace GFx {
class LoadProcess;
struct TagInfo;
}}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
    typedef LONG T;
    typedef T* InterlockTPtr;
    inline static T     ExchangeAdd_NoSync(T* p, T val)         { return _InterlockedExchangeAdd((InterlockTPtr)p, val); }
};
template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
template<>
struct AtomicOpsRaw<4> : public AtomicOpsRaw_DefImpl<AtomicOpsRaw_4ByteImpl>
{
};
template<class C>
class AtomicOps
{
    typedef AtomicOpsRaw<sizeof(C)>       Ops;
    typedef typename Ops::T               T;
    typedef typename Ops::T*     PT;
    union C2T_union { C c; T t; };
public:
    inline static C     ExchangeAdd_NoSync(C* p, C val)        { C2T_union u; u.c = val; u.t = Ops::ExchangeAdd_NoSync((PT)p, u.t); return u.c; }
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
    enum MemReportType
    {
        MemReportBrief,
        MemReportFull,
        MemReportFileSummary,
        MemReportHeapDetailed
    };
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
};
}
namespace Scaleform {
class Memory
{
public:
    static MemoryHeap *Scaleform_Memory_pGlobalHeap;
    static void         __stdcall Free(void *p)                    { return Scaleform_Memory_pGlobalHeap->Free(p); }
};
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
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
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
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline C* operator -> ()  const        { return pObject; }
};
}
namespace Scaleform {
template <class T>
inline T*  Construct(void *p)
{
    return ::new(p) T;
}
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
public:
    static void Construct(void* p, const T& source)
    {
        ::new(p) T(source);
    }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i=0; i<count; ++i, --p)
            p->~T();
    }
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH     : AllocatorBaseGH<SID>, ConstructorMov<T> {};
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
    UPInt GetCapacity()    const      { return Capacity; }
private:
    UPInt Capacity;
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    void Reserve(const void* pheapAddr, UPInt newCapacity);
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
    void PushBack(const ValueType& val)
    {
        BaseType::ResizeNoConstruct(this, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    void    PushBack(const ValueType& val)
    {
        Data.PushBack(val);
    }
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class Array : public ArrayBase<ArrayData<T, AllocatorGH<T, SID>, SizePolicy> >
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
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
        void    Release()
        {
            if ((AtomicOps<SInt32>::ExchangeAdd_NoSync(&RefCount, -1) - 1) == 0)
                Scaleform::Memory::Free((this));
        }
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
    String();
    ~String()
    {
        GetData()->Release();
    }
    const char* ToCStr() const          { return GetData()->Data; }
    void        operator =  (const String& src);
};
class StringLH : public String
{
public:
    void        operator =  (const String& src)       { String::operator = (src); }
};
class StringDH : public String
{
    MemoryHeap* pHeap;
};
}
namespace Scaleform {
class   File;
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
typedef Matrix2x4<float> Matrix2F;
}}
namespace Scaleform {
class Log : public RefCountBase<Log, Stat_Default_Mem>
{
};
}
namespace Scaleform { namespace GFx {
class ResourceId
{
    UInt32    Id;
public:
    enum IdTypeConstants
    {
        IdType_Bit_IndexMask    = 0x0000FFFFu,
        IdType_Bit_TypeMask     = 0x0FFF0000u,
        IdType_Bit_SWF          = 0x00000,
        IdType_Bit_Static       = 0x10000,
        IdType_Bit_Export       = 0x20000,
        IdType_Bit_GenMask      = 0x30000,
        IdType_Bit_TypeShift    = 18,
        InvalidId               = (1 << IdType_Bit_TypeShift) | IdType_Bit_SWF
    };
    inline explicit ResourceId()                              { Id = InvalidId; }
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
class Resource : public NewOverrideBase<Stat_Default_Mem>
{
public:
    void        Release();
};
class ResourceReport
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
namespace Scaleform { namespace GFx {
class   LogState;
}}
namespace Scaleform {
namespace GFx {
using Render::RectF;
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
struct ExporterInfo
{
    FileTypeConstants::FileFormatType Format;
    const char*     pPrefix;
    const char*     pSWFName;
    UInt16          Version;
};
}}
namespace Scaleform { namespace Render {
class ImageFileHandler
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
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
}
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
public:
    ~ResourceHandle()
    {
        if ((HType == RH_Pointer) && pResource)
            pResource->Release();
    }
    inline unsigned     GetBindIndex() const    { ((void)0); return BindIndex; }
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
    bool            ReadString(String* pstr);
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
    enum TaskState
    {
        State_Idle,
        State_Pending,
        State_Running,
        State_Abandoned,
        State_Finished,
    };
protected:
    TaskId               ThisTaskId;
    TaskState   CurrentState;
public:
    virtual ~Task() ;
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
    UInt32           NextActionBlock;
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
struct TempBindData;
class ImportData
{
public:
    struct Symbol
    {
    };
    ArrayLH<Symbol> Imports;
    StringLH        SourceUrl;
    unsigned        Frame;
    unsigned        ImportIndex;
    void    AddSymbol(const char* psymbolName, int characterId, unsigned bindIndex);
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
    void*   OverflowAlloc(UPInt bytes);
public:
    inline void*   Alloc(UPInt bytes)
    {
        bytes = (bytes + (sizeof(void*) - 1)) & ~(sizeof(void*) - 1);
        if (bytes <= BytesLeft)
        {
            void* pmem = pCurrent;
            pCurrent += bytes;
            BytesLeft -= bytes;
            return pmem;
        }
        return OverflowAlloc(bytes);
    }
};
class MovieDataDef : public GFx::TimelineDef, public ResourceReport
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
    class LoadTaskDataBase : public RefCountBase<LoadTaskDataBase, StatMD_Other_Mem>
    {
    protected:
        // Keep the vptr in the base. A vptr introduced by LoadTaskData
        // shifts the allocator from 0x10 to 0x18 with Clang.
        virtual ~LoadTaskDataBase();
        DataAllocator        TagMemAllocator;
        class PathAllocator* pPathAllocator;
    };
    class LoadTaskData : public LoadTaskDataBase
    {
        friend class LoadProcess;
        MemoryHeap*         pHeap;
        StringLH            FileURL;
        MovieHeaderData     Header;
        unsigned            FileAttributes;
        UByte*              pMetadata;
        unsigned            MetadataSize;
        MovieLoadState      LoadState;
        unsigned            LoadingFrame;
    public:
        inline void*        AllocTagMemory(UPInt bytes)     { return TagMemAllocator.Alloc(bytes);  }
        ResourceHandle      AddNewResourceHandle(ResourceId rid);
        virtual void        AddFrameName(const String& name, LogState *plog);
    };
};
class ExecuteTag
{
public:
    virtual void Trace(const char*) ;
};
class GFxInitImportActions : public ExecuteTag
{
    unsigned    ImportIndex;
public:
    GFxInitImportActions()
    {
        ImportIndex = 0;
    }
    void            SetImportIndex(unsigned importIndex)
    {
        ImportIndex = importIndex;
    }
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
    unsigned                GetLoadingFrame() const     { return pLoadData->LoadingFrame; }
    inline  Stream* GetStream()          { return !pAltStream ? &ProcessInfo.Stream : pAltStream; }
    inline UInt16   ReadU16()               { return GetStream()->ReadU16(); }
    inline void*        AllocTagMemory(UPInt bytes)     { return pLoadData->AllocTagMemory(bytes);  }
    template<class T>
    inline T*           AllocTag()                      { return Construct<T>(AllocTagMemory(sizeof(T))); }
    template<class T>
    inline T*           AllocMovieDefClass()            ;
    ResourceHandle      AddNewResourceHandle(ResourceId rid)
    {
        return pLoadData->AddNewResourceHandle(rid);
    }
    void                AddImportData(ImportData* pimportData);
    inline void     AddInitAction(ResourceId spriteId, ExecuteTag* ptag)
    {
        (spriteId);
        InitActionTags.PushBack(ptag);
    }
};
}}
namespace Scaleform { namespace GFx {
void    __stdcall GFx_ImportLoader(LoadProcess* p, const TagInfo& tagInfo)
{
    Stream * pin = p->GetStream();
    String sourceUrl;
    pin->ReadString(&sourceUrl);
    if (tagInfo.TagType == Tag_Import2)
    {
        unsigned val = p->ReadU16();
        (val);
    }
    int       count = pin->ReadU16();
    p->LogParse( ((tagInfo.TagType != Tag_Import2) ?
                    "  importAssets: SourceUrl = %s, count = %d\n" :
                    "  importAssets2: SourceUrl = %s, count = %d\n" ),
                    sourceUrl.ToCStr(), count);
    ImportData* pimportData = p->AllocMovieDefClass<ImportData>();
    pimportData->Frame     = p->GetLoadingFrame();
    pimportData->SourceUrl = sourceUrl;
    for (int i = 0; i < count; i++)
    {
        String   symbolName;
        UInt16      id = pin->ReadU16();
        pin->ReadString(&symbolName);
        p->LogParse("  import: id = %d, name = %s\n", id, symbolName.ToCStr());
        ResourceHandle rh = p->AddNewResourceHandle(ResourceId(id));
        pimportData->AddSymbol(symbolName.ToCStr(), id, rh.GetBindIndex());
    }
    p->AddImportData(pimportData);
    GFxInitImportActions*  ptag = p->AllocTag<GFxInitImportActions>();
    ptag->SetImportIndex(pimportData->ImportIndex);
    p->AddInitAction(ResourceId(), ptag);
}
}}
}   // namespace ns_Scaleform_GFx_GFx_ImportLoader

// @f4 0x142131e10  Scaleform/gfx/GFx_TagLoaders.cpp:1286
namespace ns_Scaleform_GFx_GFx_DefineExternalImageLoader {
namespace Scaleform {
class MemoryHeap {
public:
  virtual ~MemoryHeap();
  virtual void op1();
  virtual void op2();
  virtual void op3();
  virtual void op4();
  virtual void op5();
  virtual void op6();
  virtual void op7();
  virtual void op8();
  virtual void op9();
  virtual void *Alloc(size_t, const void *);
  virtual void Resize(void*, size_t);
  virtual void Free(void*);
};
 }
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern const char str_DefineExternalImage_tagInfo_TagType_d_id[];
namespace Scaleform {
class String {
    struct DataDesc { size_t Size; long RefCount; char Data[1]; };
    size_t HeapTypeBits;
    DataDesc* GetData() const { return reinterpret_cast<DataDesc*>(HeapTypeBits & ~size_t(3)); }
public:
    String();
    ~String() { DataDesc* d = GetData(); if (!_InterlockedDecrement(&d->RefCount)) Scaleform_Memory_pGlobalHeap->Free(d); }
    const char* ToCStr() const { return GetData()->Data; }
};
namespace GFx {
template<class T> class LogBase {
public:
    void LogParse(const char*, ...) const;
};
class Stream : public LogBase<Stream> {
public:
  char streamState[41];
  unsigned char UnusedBits;
  char fileState[34];
  unsigned Pos, DataSize;
  char positionState[12];
  unsigned char *pBuffer;

private:
  bool PopulateBuffer(int);

public:
  bool ReadStringWithLength(String*);
  __forceinline unsigned ReadU32() {
    UnusedBits = 0;
    if (int(DataSize - Pos) < 4) PopulateBuffer(4);
    unsigned v = pBuffer[Pos+3];
    v = (v << 8) | pBuffer[Pos+2];
    v = (v << 8) | pBuffer[Pos+1];
    v = (v << 8) | pBuffer[Pos];
    Pos += 4;
    return v;
  }
  unsigned short ReadU16() {
    UnusedBits = 0;
    if (int(DataSize - Pos) < 2)
      PopulateBuffer(2);
    unsigned short v =
        static_cast<unsigned short>((pBuffer[Pos + 1] << 8) | pBuffer[Pos]);
    Pos += 2;
    return v;
  }
};
class ResourceId {
public:
  unsigned Id;
  ResourceId(unsigned id) : Id(id) {}
  ResourceId(const ResourceId &r) : Id(r.Id) {}
};
class Resource {
public:
  void Release();
};
class ResourceHandle {
public:
  unsigned HType;
  Resource *pResource;
  ~ResourceHandle() {
    if (!HType && pResource)
      pResource->Release();
  }
};
class LoadProcess {
public:
  char loadState[80];
  Stream Str;
  char loadData[0x418 - 80 - sizeof(Stream)];
  Stream *pAltStream;
  Stream &stream() { return pAltStream ? *pAltStream : Str; }

};
struct TagInfo { unsigned TagType; };
extern ResourceHandle GFx_CreateImageFileResourceHandle(LoadProcess*, ResourceId, const char*, const char*, unsigned short, unsigned short, unsigned short);
// src: PC_PDB_2019 0x142131e10
void GFx_DefineExternalImageLoader(LoadProcess* p, const TagInfo& tagInfo) {
    Stream* stream;
    if (!p->pAltStream)
        stream = &p->Str;
    else
        stream = p->pAltStream;
    unsigned id = p->stream().ReadU32();
    unsigned short format = p->stream().ReadU16();
    unsigned short width = p->stream().ReadU16();
    unsigned short height = p->stream().ReadU16();
    String imageExportName, imageFileName;
    stream->ReadStringWithLength(&imageExportName);
    stream->ReadStringWithLength(&imageFileName);
    stream->LogParse(str_DefineExternalImage_tagInfo_TagType_d_id, tagInfo.TagType, id, format, imageFileName.ToCStr(), imageExportName.ToCStr(), width, height);
    GFx_CreateImageFileResourceHandle(p, ResourceId(id & 0x9ffff), imageFileName.ToCStr(), imageExportName.ToCStr(), format, width, height);
}
} }
}   // namespace ns_Scaleform_GFx_GFx_DefineExternalImageLoader

// @f4 0x142132ca0  Scaleform/gfx/GFx_TagLoaders.cpp:1659
namespace ns_Scaleform_GFx_GFx_DefineExternalGradientImageLoader {
extern const char str_DefineExternalGradientImage_tagInfo_TagT[];
extern const char str_empty[];

namespace Scaleform {

class MemoryHeap {
public:
    virtual void vfn00();
    virtual void vfn08();
    virtual void vfn10();
    virtual void vfn18();
    virtual void vfn20();
    virtual void vfn28();
    virtual void vfn30();
    virtual void vfn38();
    virtual void vfn40();
    virtual void vfn48();
    virtual void vfn50();
    virtual void vfn58();
    virtual void Free(void* ptr);
};

} // namespace Scaleform

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

class String {
public:
    struct DataDesc {
        size_t Size;
        volatile long RefCount;
        char Data[1];

        void Release() {
            if (_InterlockedDecrement(&RefCount) == 0) {
                Scaleform_Memory_pGlobalHeap->Free(this);
            }
        }
    };

    String();
    ~String() {
        GetData()->Release();
    }

    DataDesc* GetData() const {
        return reinterpret_cast<DataDesc*>(HeapTypeBits & ~static_cast<size_t>(3));
    }

    const char* ToCStr() const {
        return GetData()->Data;
    }

    size_t HeapTypeBits;
};

namespace GFx {

enum TagType {
    Tag_End = 0
};

struct TagInfo {
    TagType TagType;
    int TagOffset;
    int TagLength;
    int TagDataOffset;
};

class Resource {
public:
    void Release();
};

class ResourceId {
public:
    ResourceId(uint32_t id) : Id(id) {}
    uint32_t Id;
};

class ResourceHandle {
public:
    ~ResourceHandle() {
        if (HType == 0 && pResource) {
            pResource->Release();
        }
    }

    int HType;
    Resource* pResource;
};

template <class Derived>
class LogBase {
public:
    void LogParse(const char* pfmt, ...) const;
};

class Stream : public LogBase<Stream> {
public:
    uint8_t pad00[0x29];
    uint8_t UnusedBits;
    uint8_t pad2a[0x22];
    uint32_t Pos;
    uint32_t DataSize;
    uint8_t pad54[0x0c];
    uint8_t* pBuffer;

    void Align() {
        UnusedBits = 0;
    }

    uint16_t ReadU16() {
        Align();
        if (static_cast<int>(DataSize - Pos) < 2) {
            PopulateBuffer(2);
        }
        uint16_t val = static_cast<uint16_t>(pBuffer[Pos] | (static_cast<uint16_t>(pBuffer[Pos + 1]) << 8));
        Pos += 2;
        return val;
    }

    bool ReadStringWithLength(String* pstr);

private:
    bool PopulateBuffer(int size);
};

class LoadProcess {
public:
    uint8_t pad00[0x50];
    Stream ProcessStream;
    uint8_t padB8[0x418 - 0x50 - sizeof(Stream)];
    Stream* pAltStream;

    Stream* GetStream() {
        return pAltStream ? pAltStream : &ProcessStream;
    }
};

ResourceHandle GFx_CreateImageFileResourceHandle(
    LoadProcess* p,
    const ResourceId& rid,
    const char* pimageFileName,
    const char* pexportName,
    uint16_t bitmapFormat,
    uint16_t targetWidth,
    uint16_t targetHeight);

// src: PC_PDB_2019 0x142132ca0
void GFx_DefineExternalGradientImageLoader(LoadProcess* p, const TagInfo& tagInfo) {
    Stream* in = p->GetStream();
    uint32_t bitmapResourceId = static_cast<uint32_t>(in->ReadU16()) | 0x50000;
    uint16_t bitmapFormat = in->ReadU16();
    uint16_t gradientSize = in->ReadU16();

    String imageFileName;
    in->ReadStringWithLength(&imageFileName);

    in->LogParse(str_DefineExternalGradientImage_tagInfo_TagT, tagInfo.TagType, bitmapResourceId, bitmapFormat, imageFileName.ToCStr(), gradientSize);

    GFx_CreateImageFileResourceHandle(p, ResourceId(bitmapResourceId), imageFileName.ToCStr(), str_empty, bitmapFormat, 0, 0);
}

} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_GFx_DefineExternalGradientImageLoader

// @f4 0x142132e90  Scaleform/gfx/GFx_TagLoaders.cpp:1328
namespace ns_Scaleform_GFx_GFx_DefineSubImageLoader {
namespace Scaleform {
class MemoryHeap {
public:
  virtual ~MemoryHeap();
  virtual void op1();
  virtual void op2();
  virtual void op3();
  virtual void op4();
  virtual void op5();
  virtual void op6();
  virtual void op7();
  virtual void op8();
  virtual void op9();
  virtual void *Alloc(size_t, const void *);
};
class RefCountNTSImpl {
public:
  virtual ~RefCountNTSImpl();
  int RefCount;
  RefCountNTSImpl() : RefCount(1) {}
  void Release() const;
};
} // namespace Scaleform
extern Scaleform::MemoryHeap *Scaleform_Memory_pGlobalHeap;
extern const void *Scaleform_GFx_SubImageResourceInfo_vftable[];
namespace Scaleform {
namespace GFx {
class Stream {
public:
  char streamState[41];
  unsigned char UnusedBits;
  char fileState[34];
  unsigned Pos, DataSize;
  char positionState[12];
  unsigned char *pBuffer;

private:
  bool PopulateBuffer(int);

public:
  unsigned short ReadU16() {
    UnusedBits = 0;
    if (int(DataSize - Pos) < 2)
      PopulateBuffer(2);
    unsigned short v =
        static_cast<unsigned short>((pBuffer[Pos + 1] << 8) | pBuffer[Pos]);
    Pos += 2;
    return v;
  }
};
class ResourceId {
public:
  unsigned Id;
  ResourceId(unsigned id) : Id(id) {}
  ResourceId(const ResourceId &r) : Id(r.Id) {}
};
class Resource {
public:
  void Release();
};
class ResourceHandle {
public:
  unsigned HType;
  Resource *pResource;
  ~ResourceHandle() {
    if (!HType && pResource)
      pResource->Release();
  }
};
class ResourceData {
public:
  struct DataInterface {
    virtual ~DataInterface();
    virtual void AddRef(void *);
    virtual void Release(void *);
  };
  DataInterface *pInterface;
  void *Data;
  ~ResourceData() {
    if (pInterface)
      pInterface->Release(Data);
  }
};
struct SubImageResourceBase {
  const void **table;
  int RefCount;
  SubImageResourceBase() : RefCount(1) {}
};
struct SubImageResourceType : SubImageResourceBase {
  SubImageResourceType() { table = Scaleform_GFx_SubImageResourceInfo_vftable; }
};
struct SubImageResourceInfo : SubImageResourceType {
  ResourceId ImageId;
  void *Image;
  struct RectangleData {
    unsigned x1, y1, x2, y2;
  };
  struct Rectangle : RectangleData {
    Rectangle() {
      x1 = 0;
      y1 = 0;
      x2 = 0;
      y2 = 0;
    }
    Rectangle(unsigned a, unsigned b, unsigned c, unsigned d) {
      x1 = a;
      y1 = b;
      x2 = c;
      y2 = d;
    }
    Rectangle &operator=(const Rectangle &r) {
      x1 = r.x1;
      y1 = r.y1;
      x2 = r.x2;
      y2 = r.y2;
      return *this;
    }
  } Rect;
  SubImageResourceInfo() : ImageId(0x40000), Image(0) {}
};
class SubImageResourceCreator {
public:
  static ResourceData CreateSubImageResourceData(SubImageResourceInfo *);
};
class LoadProcess {
public:
  char loadState[80];
  Stream Str;
  char loadData[0x418 - 80 - sizeof(Stream)];
  Stream *pAltStream;
  Stream &stream() { return pAltStream ? *pAltStream : Str; }
  ResourceHandle AddDataResource(ResourceId, const ResourceData &);
};
struct SubImageOwner {
  SubImageResourceInfo *info;
  ~SubImageOwner() {
    if (info)
      reinterpret_cast<RefCountNTSImpl *>(info)->Release();
  }
};
struct TagInfo;
// src: PC_PDB_2019 0x142132e90
void GFx_DefineSubImageLoader(LoadProcess *p, const TagInfo &tagInfo) {
  unsigned id = p->stream().ReadU16();
  unsigned base = p->stream().ReadU16();
  unsigned short x1 = p->stream().ReadU16(), y1 = p->stream().ReadU16(),
                 x2 = p->stream().ReadU16(), y2 = p->stream().ReadU16();
  SubImageOwner owner = {new (Scaleform_Memory_pGlobalHeap->Alloc(sizeof(SubImageResourceInfo),
                                                   0)) SubImageResourceInfo};
  SubImageResourceInfo *sub = owner.info;
  sub->ImageId.Id = base | 0x90000;
  sub->Rect = SubImageResourceInfo::Rectangle(x1, y1, x2, y2);
  ResourceData rdata = SubImageResourceCreator::CreateSubImageResourceData(sub);
  p->AddDataResource(ResourceId(id), rdata);
}
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_GFx_DefineSubImageLoader

// @f4 0x142133190  Scaleform/gfx/GFx_TagLoaders.cpp:1818
namespace ns_Scaleform_GFx_GFx_DefineSceneAndFrameLabelData {
// src: PDB 1.10.155 Scaleform::Memory::pGlobalHeap
namespace Scaleform { class MemoryHeap; }
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

extern const char str_Scene_and_Frame_Label_Data_numscenes_d[];  // "  Scene and Frame Label Data, numscenes = %d\n"
extern const char str_Scene_d_d_s[];  // "   Scene[%d] = { %d, \"%s\" }\n"
extern const char str_frameLabelCount_d[];  // "  frameLabelCount = %d\n"
extern const char str_Label_d_d_s[];  // "   Label[%d] = { %d, \"%s\" }\n"

namespace Scaleform
{
class MemoryHeap;
struct String;
struct StringDH;

namespace GFx
{
struct Stream;
}
}

// Callees of this loader, by their addresses.
namespace Scaleform
{
namespace GFx
{
unsigned int Scaleform_GFx_Stream_ReadVU32(Stream* pStream);                  // Stream::ReadVU32
bool Scaleform_GFx_Stream_ReadString(Stream* pStream, Scaleform::String* pStr);  // Stream::ReadString
void Scaleform_GFx_LogBase_Scaleform_GFx_LoadProcess_LogParse(void* pLog, const char* pFormat, ...);      // LogBase<LoadProcess>::LogParse
void Scaleform_StringDH_ctor_MemoryHeap_SF_String(Scaleform::StringDH* pThis, Scaleform::MemoryHeap* pHeap);  // StringDH::StringDH
void Scaleform_StringDH_CopyConstructHelper(Scaleform::StringDH* pThis, const Scaleform::String* pSrc,
                   Scaleform::MemoryHeap* pHeap);              // StringDH::CopyConstructHelper
}
}

namespace Scaleform
{

// src: PDB 1.10.155 Scaleform::MemoryHeap; Free() is vtable slot 12 (offset 0x60)
class MemoryHeap
{
public:
    virtual void Destructor();
    virtual void CreateArena(unsigned __int64 arena, void* sysAlloc);
    virtual void DestroyArena(unsigned __int64 arena);
    virtual bool ArenaIsEmpty(unsigned __int64 arena);
    virtual MemoryHeap* CreateHeap(const char* name, const void* desc);
    virtual void SetLimitHandler(void* handler);
    virtual void SetLimit(unsigned __int64 limit);
    virtual void AddRef();
    virtual void Release();
    virtual void* Alloc(unsigned __int64 size, unsigned __int64 align, const void* info);
    virtual void* Alloc_2(unsigned __int64 size, const void* info);
    virtual void* Realloc(void* ptr, unsigned __int64 size);
    virtual void Free(void* ptr);
};

// src: PDB 1.10.155 Scaleform::String::DataDesc
struct StringData
{
    unsigned __int64 Size;  // 0x00
    long RefCount;          // 0x08
    char Text[1];           // 0x0C
};

// src: PDB 1.10.155 Scaleform::String
struct String
{
    unsigned __int64 HeapTypeBits;  // 0x00, StringData pointer with heap flags in the low two bits

    const char* ToCStr() const
    {
        return ((const StringData*)(HeapTypeBits & ~(unsigned __int64)3))->Text;
    }
};

// src: PDB 1.10.155 Scaleform::StringDH
struct StringDH : String
{
    MemoryHeap* pHeap;  // 0x08

    explicit StringDH(MemoryHeap* heap);
    StringDH(MemoryHeap* heap, const String& src);
    StringDH(const StringDH& src);
    ~StringDH();

    MemoryHeap* GetHeap() const { return pHeap; }
};

}  // namespace Scaleform

namespace Scaleform
{
namespace GFx
{

// src: PDB 1.10.155 Scaleform::GFx::LogBase<Scaleform::GFx::LoadProcess>
template <class T>
struct LogBase
{
    void* __vftable;  // 0x00
};

// src: PDB 1.10.155 Scaleform::GFx::Stream (used through the stream methods only)
struct Stream
{
};

// src: PDB 1.10.155 Scaleform::GFx::SWFProcessInfo
struct SWFProcessInfo
{
    Stream Stream;          // 0x00
    char pad_0001[0x30F];   // 0x01
};

// src: PDB 1.10.155 Scaleform::GFx::MovieHeaderData
struct MovieHeaderData
{
    unsigned int FileLength;  // 0x00
    int Version;              // 0x04
    char pad_0008[0x1C];      // 0x08
    unsigned int FrameCount;  // 0x24
};

// src: PDB 1.10.155 Scaleform::AutoPtr<Scaleform::ArrayLH<Scaleform::GFx::MovieDataDef::SceneInfo,2,...> >
struct SceneArrayPtr
{
    void* pObject;  // 0x00
    bool Owner;     // 0x08
};

struct MovieDataDef
{
    // src: PDB 1.10.155 Scaleform::GFx::MovieDataDef::FrameLabelInfo
    struct FrameLabelInfo
    {
        Scaleform::StringDH Name;  // 0x00
        unsigned int Number;       // 0x10

        FrameLabelInfo(Scaleform::MemoryHeap* heap, const Scaleform::String& name, unsigned int num)
            : Name(heap, name), Number(num) {}
    };

    // src: PDB 1.10.155 Scaleform::ArrayDataDH<Scaleform::GFx::MovieDataDef::FrameLabelInfo,2,...>
    struct LabelsArray
    {
        FrameLabelInfo* Data;           // 0x00
        unsigned __int64 Size;          // 0x08
        unsigned __int64 Capacity;      // 0x10
        Scaleform::MemoryHeap* pHeap;   // 0x18

        void PushBack(const FrameLabelInfo& val);
    };

    // src: PDB 1.10.155 Scaleform::GFx::MovieDataDef::SceneInfo
    struct SceneInfo
    {
        Scaleform::StringDH Name;      // 0x00
        unsigned int Offset;           // 0x10
        unsigned int NumFrames;        // 0x14
        LabelsArray Labels;            // 0x18

        void AddFrameLabel(const Scaleform::String& n, unsigned int num)
        {
            Labels.PushBack(FrameLabelInfo(Name.GetHeap(), n, num));
        }
    };
};

// src: PDB 1.10.155 Scaleform::GFx::MovieDataDef::LoadTaskData
struct LoadTaskData
{
    char pad_0000[0x38];              // 0x00
    Scaleform::MemoryHeap* pHeap;     // 0x38
    char pad_0040[0x10];              // 0x40
    MovieHeaderData Header;           // 0x50
    char pad_0078[0x188];             // 0x78
    SceneArrayPtr Scenes;             // 0x200

    Scaleform::MemoryHeap* GetLoadHeap() const { return pHeap; }
    bool HasScenes() const { return Scenes.pObject != nullptr; }
};

// src: PDB 1.10.155 Scaleform::GFx::LoadProcess
struct LoadProcess
{
    char pad_0000[0x20];             // 0x00, vftable and LoaderTask
    LogBase<LoadProcess> Log;        // 0x20
    unsigned int ParseFlags;         // 0x28
    char pad_002C[0x0C];             // 0x2C
    struct
    {
        LoadTaskData* pObject;       // 0x38
    } pLoadData;
    char pad_0040[0x10];             // 0x40
    SWFProcessInfo ProcessInfo;      // 0x50
    char pad_0360[0xB8];             // 0x360
    Stream* pAltStream;              // 0x418

    Scaleform::MemoryHeap* GetLoadHeap() const { return pLoadData.pObject->GetLoadHeap(); }
    bool HasScenes() const { return pLoadData.pObject->HasScenes(); }
    Stream* GetStream() { return pAltStream ? pAltStream : &ProcessInfo.Stream; }
    unsigned int GetTotalFrames() const { return pLoadData.pObject->Header.FrameCount; }
};

// src: PDB 1.10.155 Scaleform::GFx::TagInfo
struct TagInfo
{
    int TagType;        // 0x00
    int TagOffset;      // 0x04
    int TagLength;      // 0x08
    int TagDataOffset;  // 0x0C
};

}  // namespace GFx
}  // namespace Scaleform

namespace Scaleform
{
namespace GFx
{
void Scaleform_ArrayDataBase_ResizeNoConstruct_FrameLabelInfo(void* pArrayData, const void* pHeap, unsigned __int64 newSize);  // ResizeNoConstruct
void Scaleform_GFx_MovieDataDef_LoadTaskData_AddScene(LoadTaskData* pData, const Scaleform::String* pName,
                   unsigned int off);                                              // LoadTaskData::AddScene
MovieDataDef::SceneInfo* Scaleform_GFx_MovieDataDef_LoadTaskData_GetScene_GFx_MovieDef(LoadTaskData* pData, unsigned __int64 index);  // LoadTaskData::GetScene
}
}

inline Scaleform::StringDH::StringDH(Scaleform::MemoryHeap* heap)
{
    Scaleform::GFx::Scaleform_StringDH_ctor_MemoryHeap_SF_String(this, heap);
}

inline Scaleform::StringDH::StringDH(Scaleform::MemoryHeap* heap, const Scaleform::String& src)
{
    Scaleform::GFx::Scaleform_StringDH_CopyConstructHelper(this, &src, heap);
}

inline Scaleform::StringDH::StringDH(const Scaleform::StringDH& src)
{
    Scaleform::GFx::Scaleform_StringDH_CopyConstructHelper(this, &src, src.pHeap);
}

inline Scaleform::StringDH::~StringDH()
{
    Scaleform::StringData* pData = (Scaleform::StringData*)(HeapTypeBits & ~(unsigned __int64)3);
    if (_InterlockedDecrement(&pData->RefCount) == 0)
        Scaleform_Memory_pGlobalHeap->Free(pData);
}

inline void Scaleform::GFx::MovieDataDef::LabelsArray::PushBack(const FrameLabelInfo& val)
{
    Scaleform_ArrayDataBase_ResizeNoConstruct_FrameLabelInfo(this, pHeap, Size + 1);
    FrameLabelInfo* pNew = &Data[Size - 1];
    if (pNew != nullptr)
        new (pNew) FrameLabelInfo(val);
}

namespace Scaleform
{
namespace GFx
{

// Loads the scene table and the frame labels of a SWF tag, then converts the scene
// frame offsets into frame counts.
// src: PC_PDB_2019 0x142133190
void GFx_DefineSceneAndFrameLabelData(LoadProcess* p, const TagInfo& tagInfo)
{
    if (p->HasScenes())  // not first call, ignore
        return;

    Stream* in = p->GetStream();
    unsigned int sceneCount = Scaleform_GFx_Stream_ReadVU32(in);

    Scaleform_GFx_LogBase_Scaleform_GFx_LoadProcess_LogParse((void*)&p->Log, str_Scene_and_Frame_Label_Data_numscenes_d, sceneCount);

    for (unsigned int i = 0; i < sceneCount; ++i)
    {
        unsigned int off = Scaleform_GFx_Stream_ReadVU32(in);
        StringDH name(p->GetLoadHeap());
        Scaleform_GFx_Stream_ReadString(in, &name);

        Scaleform_GFx_LogBase_Scaleform_GFx_LoadProcess_LogParse((void*)&p->Log, str_Scene_d_d_s, i, off, name.ToCStr());
        Scaleform_GFx_MovieDataDef_LoadTaskData_AddScene(p->pLoadData.pObject, &name, off);
    }
    unsigned int frameLabelCount = Scaleform_GFx_Stream_ReadVU32(in);
    Scaleform_GFx_LogBase_Scaleform_GFx_LoadProcess_LogParse((void*)&p->Log, str_frameLabelCount_d, frameLabelCount);

    unsigned int sceneIdx = 0;
    MovieDataDef::SceneInfo* curScene = Scaleform_GFx_MovieDataDef_LoadTaskData_GetScene_GFx_MovieDef(p->pLoadData.pObject, sceneIdx);
    for (unsigned int i = 0; i < frameLabelCount; ++i)
    {
        unsigned int num = Scaleform_GFx_Stream_ReadVU32(in);
        StringDH label(p->GetLoadHeap());
        Scaleform_GFx_Stream_ReadString(in, &label);

        Scaleform_GFx_LogBase_Scaleform_GFx_LoadProcess_LogParse((void*)&p->Log, str_Label_d_d_s, i, num, label.ToCStr());

        // check if this frame within the current scene
        MovieDataDef::SceneInfo* nextScene;
        while ((nextScene = Scaleform_GFx_MovieDataDef_LoadTaskData_GetScene_GFx_MovieDef(p->pLoadData.pObject, sceneIdx + 1)) != nullptr && num >= nextScene->Offset)
        {
            curScene->NumFrames = nextScene->Offset;
            curScene = nextScene;
            ++sceneIdx;
        }
        curScene->AddFrameLabel(label, num);
    }
    curScene->NumFrames = p->GetTotalFrames() - curScene->Offset;
}

}  // namespace GFx
}  // namespace Scaleform
}   // namespace ns_Scaleform_GFx_GFx_DefineSceneAndFrameLabelData

// @f4 0x142133450  Scaleform/gfx/GFx_TagLoaders.cpp:1864
namespace ns_Scaleform_GFx_GFx_DefineBinaryData {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_TagLoaders.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142133450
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
public:
    typedef typename ArrayData::ValueType       ValueType;
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class Array : public ArrayBase<ArrayData<T, AllocatorGH<T, SID>, SizePolicy> >
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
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
class StringDH : public String
{
    MemoryHeap* pHeap;
};
}
namespace Scaleform {
class   File;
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
namespace Scaleform {
class Log : public RefCountBase<Log, Stat_Default_Mem>
{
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
namespace Scaleform { namespace GFx {
class ResourceId
{
    UInt32    Id;
public:
    enum IdTypeConstants
    {
        IdType_Bit_IndexMask    = 0x0000FFFFu,
        IdType_Bit_TypeMask     = 0x0FFF0000u,
        IdType_Bit_SWF          = 0x00000,
        IdType_Bit_Static       = 0x10000,
        IdType_Bit_Export       = 0x20000,
        IdType_Bit_GenMask      = 0x30000,
        IdType_Bit_TypeShift    = 18,
        InvalidId               = (1 << IdType_Bit_TypeShift) | IdType_Bit_SWF
    };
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
namespace GFx {
using Render::RectF;
}}
namespace Scaleform {
namespace GFx {
struct Scale9Grid : public NewOverrideBase<StatMD_CharDefs_Mem>
{
};
class CharacterDef : public Resource
{
    ResourceId        Id;
public:
    enum CharacterDefType
    {
        Unknown,
        Shape,
        MovieData,
        Sprite,
        TextField,
        StaticText,
        Button,
        Video,
        Bitmap,
        EmptySprite
    };
};
class TimelineDef : public CharacterDef
{
};
class TimelineIODef : public TimelineDef
{
};
}}
namespace Scaleform { namespace Render {
class ShapeDataInterface : public RefCountBase<ShapeDataInterface, StatRender_TreeCache_Mem>
{
};
}}
namespace Scaleform {
namespace GFx {
class State :  public RefCountBase<State, Stat_Default_Mem>
{
};
class FileOpenerBase : public State
{
};
class URLBuilder : public State
{
public:
    friend class LoadStates;
};
class ParseControl : public State
{
public:
    enum VerboseParseConstants
    {
        VerboseParseNone        = 0x00,
        VerboseParse            = 0x01,
        VerboseParseAction      = 0x02,
        VerboseParseShape       = 0x10,
        VerboseParseMorphShape  = 0x20,
        VerboseParseAllShapes   = VerboseParseShape | VerboseParseMorphShape,
        VerboseParseAll         = VerboseParse | VerboseParseAction | VerboseParseAllShapes
    };
};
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
namespace Scaleform { namespace Render {
namespace JPEG {
struct ExtraData : public RefCountBase<ExtraData, Stat_Default_Mem>
{
};
struct TablesHeader : public ExtraData
{
};
}}}
namespace Scaleform { namespace GFx {
template<class Derived>
class LogBase
{
protected:
    virtual bool    IsVerboseActionErrors() const   ;
public:
    inline void LogError(const char* pfmt, ...) const ;
    inline void LogParse(const char* pfmt, ...) const ;
};
}}
namespace Scaleform { namespace Render {
class MeshProvider
{
};
class MeshProvider_RCImpl : public RefCountBase<MeshProvider_RCImpl, Stat_Default_Mem>,
    public MeshProvider
{
};
}}
namespace Scaleform {
namespace GFx {
class DisplayObjectBase : public RefCountBaseWeakSupport<DisplayObjectBase, StatMV_MovieClip_Mem>,
                          public LogBase<DisplayObjectBase>
{
};
}}
namespace Scaleform { namespace GFx {
class ResourceHandle
{
};
class ResourceData
{
};
}}
namespace Scaleform {
namespace GFx {
struct TagInfo
{
};
class Stream : public LogBase<Stream>
{
public:
    void            Align()  { UnusedBits = 0; }
    inline UInt16  ReadU16();
    void    LogTagBytes() { }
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
namespace Scaleform { namespace GFx {
using namespace Render;
}}
namespace Scaleform {
namespace GFx {
class ShapeDataBase : public ShapeDataInterface
{
};
}}
namespace Scaleform { namespace GFx {
class ButtonRecord
{
};
class ButtonActionBase : public RefCountBase<ButtonActionBase, StatMD_CharDefs_Mem>
{
};
class ButtonDef : public CharacterDef
{
protected:
    ArrayLH<ButtonRecord,StatMD_CharDefs_Mem>           ButtonRecords;
    ArrayLH<Ptr<ButtonActionBase>,StatMD_CharDefs_Mem>  ButtonActions;
    Scale9Grid*                                         pScale9Grid;
    bool                                                Menu;
public:
    ButtonDef();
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
    inline UInt32   ReadU32()               ;
    inline bool     IsVerboseParse() const              { return (ParseFlags & ParseControl::VerboseParse) != 0; }
    MemoryHeap*     GetLoadHeap() const             { return pLoadData->GetHeap(); }
    inline void         AddResource(ResourceId rid, Resource* pres)
    {
        if (LoadState == LS_LoadingRoot)
            pLoadData->AddResource(rid, pres);
    }
};
}}
namespace Scaleform { namespace GFx {
void    __stdcall GFx_DefineBinaryData(LoadProcess* p, const TagInfo& tagInfo)
{
    (tagInfo);
    p->LogError("Tag 'DefineBinaryData' (87) is not supported, potentially 'TLF text' fields are used. Switch to 'Classic Text'.");
    int characterId = p->ReadU16();
    p->LogParse("  DefineBinaryData: CharId = %d\n", characterId);
    p->ReadU32();
    if (p->IsVerboseParse())
    {
        p->GetStream()->LogTagBytes();
    }
    Ptr<ButtonDef> ch =
        *new(p->GetLoadHeap(),StatMD_CharDefs_Mem) ButtonDef;
    p->AddResource(ResourceId(characterId), ch);
}
}}
}   // namespace ns_Scaleform_GFx_GFx_DefineBinaryData

// @f4 0x142133770  Scaleform/gfx/GFx_LoadProcess.h:299
namespace ns_Scaleform_GFx_LoadProcess_AllocTag_Scaleform_GFx_PlaceObjectTag {
namespace Scaleform
{
    namespace GFx
    {
        class PlaceObjectTag
        {
        public:
            PlaceObjectTag();

            uint8_t m_pad[0x10];
        };

        class DataAllocator
        {
        public:
            void* Alloc(size_t size)
            {
                size = (size + 7) & ~static_cast<size_t>(7);
                if (size <= BytesLeft)
                {
                    void* p = pCurrent;
                    pCurrent += size;
                    BytesLeft -= size;
                    return p;
                }
                return OverflowAlloc(size);
            }

        private:
            void* OverflowAlloc(size_t bytes);

            uint8_t* pCurrent;
            size_t BytesLeft;
        };

        class LoadTaskData
        {
        public:
            uint8_t m_pad[0x10];
            DataAllocator TagDataAllocator;
        };

        class LoadProcess
        {
        public:
            template <class TagType>
            TagType* AllocTag(unsigned __int64 len);

            uint8_t m_pad[0x38];
            LoadTaskData* pLoadData;
        };
    }
}

// src: PC_PDB_2019 0x142133770
template <>
Scaleform::GFx::PlaceObjectTag* Scaleform::GFx::LoadProcess::AllocTag<Scaleform::GFx::PlaceObjectTag>(unsigned __int64 len)
{
    void* mem = pLoadData->TagDataAllocator.Alloc(sizeof(PlaceObjectTag) + len - 1);
    if (mem)
    {
        return new (mem) PlaceObjectTag();
    }
    return 0;
}
}   // namespace ns_Scaleform_GFx_LoadProcess_AllocTag_Scaleform_GFx_PlaceObjectTag

// @f4 0x142133900  Scaleform/kernel/sf_allocator.h:67
namespace ns_Scaleform_Construct_Scaleform_GFx_ImportData {
// src: PC_PDB_2019 0x142133900 (function name, parameter name)
// src: PDB 1.10.155 (class, member and layout of the stand-in types)
namespace Scaleform
{
    class StringLH
    {
    public:
        StringLH();

        void* pData;
    };

    // src: PDB 1.10.155 (class templates, the volatile member Value; the pointer is atomic in the library)
    template <class T>
    class AtomicValueBase
    {
    public:
        AtomicValueBase() {}
        volatile T Value;
    };

    template <class T>
    class AtomicPtr : public AtomicValueBase<T*>
    {
    public:
        AtomicPtr() : AtomicValueBase<T*>() { this->Value = 0; }
    };

    template <class T>
    class ArrayLH
    {
    public:
        ArrayLH() : Data(0), Size(0), Policy(0) {}

        T* Data;
        size_t Size;
        size_t Policy;
    };

    namespace GFx
    {
        class ImportData
        {
        public:
            struct Symbol;

            ImportData() : Frame(0), ImportIndex(0) {}

            ArrayLH<Symbol> Imports;
            StringLH SourceUrl;
            unsigned int Frame;
            unsigned int ImportIndex;
            AtomicPtr<ImportData> pNext;
        };
    }

    template <class T>
    T* Construct(void* p);

    // The target is an explicit specialization of the placement-construct function template.
    template <>
    GFx::ImportData* Construct<GFx::ImportData>(void* p)
    {
        return p ? ::new(p) GFx::ImportData : 0;
    }
}
}   // namespace ns_Scaleform_Construct_Scaleform_GFx_ImportData

// @f4 0x142134260
namespace ns_Scaleform_Render_TextureGlyph_ctor {
// Scaleform::Render::TextureGlyph vftable
extern const void* const Scaleform_Render_TextureGlyph_vftable[];

namespace Scaleform
{
    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        RefCountImplCore(const RefCountImplCore&) : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    class RefCountImpl : public RefCountImplCore
    {
    };

    template <class Base, int StatType>
    class RefCountBaseStatImpl : public Base
    {
    };

    template <class C, int StatType>
    class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, StatType>
    {
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr(const Ptr& src) { if (src.pObject) src.pObject->AddRef(); pObject = src.pObject; }

        C* pObject;
    };

    namespace Render
    {
        class Image
        {
        public:
            virtual ~Image();
            virtual void AddRef();
            virtual void Release();
        };

        template <class T>
        class __declspec(align(16)) Rect
        {
        public:
            Rect(const Rect& r) { SetRect(r.x1, r.y1, r.x2, r.y2); }
            void SetRect(T l, T t, T r, T b) { x1 = l; y1 = t; x2 = r; y2 = b; }

            T x1, y1, x2, y2;
        };

        template <class T>
        class Point
        {
        public:
            Point(const Point& pt) { SetPoint(pt.x, pt.y); }
            void SetPoint(T x_, T y_) { x = x_; y = y_; }

            T x, y;
        };

        // The game's TextureGlyph vftable (Scaleform_Render_TextureGlyph_vftable) has no symbol-map name,
        // so the copy ctor stores it by hand.
        struct __declspec(novtable) TextureGlyph : public RefCountBase<TextureGlyph, 2>
        {
            TextureGlyph(const TextureGlyph& __that);

            Ptr<Image> pImage;
            Rect<float> UvBounds;
            Point<float> UvOrigin;
            unsigned int BindIndex;
        };

        // src: PC_PDB_2019 0x142134260
        TextureGlyph::TextureGlyph(const TextureGlyph& __that)
            : RefCountBase<TextureGlyph, 2>(__that), pImage((*reinterpret_cast<const void* const**>(this) = Scaleform_Render_TextureGlyph_vftable, __that.pImage)),
              UvBounds(__that.UvBounds), UvOrigin(__that.UvOrigin), BindIndex(__that.BindIndex)
        {
        }
    }
}
}   // namespace ns_Scaleform_Render_TextureGlyph_ctor

// @f4 0x142135640  Scaleform/gfx/GFx_MovieDef.h:503
namespace ns_Scaleform_GFx_MovieDataDef_SceneInfo_AddFrameLabel {
namespace Scaleform {

class MemoryHeap {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* ptr); // +0x60
};

}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

class String {
public:
    struct DataDesc {
        unsigned __int64 Size;
        volatile long RefCount;
        char Data[1];

        void Release() {
            if (_InterlockedDecrement(&RefCount) == 0)
                Scaleform_Memory_pGlobalHeap->Free(this);
        }
    };

    union {
        DataDesc* pData;
        unsigned __int64 HeapTypeBits;
    };

    ~String() {
        DataDesc* d = reinterpret_cast<DataDesc*>(HeapTypeBits & ~static_cast<unsigned __int64>(3));
        d->Release();
    }
};

class StringDH : public String {
private:
    void CopyConstructHelper(const String& src, MemoryHeap* pheap);

public:
    MemoryHeap* pHeap;

    StringDH(const String& src, MemoryHeap* pheap) {
        CopyConstructHelper(src, pheap);
    }

    StringDH(const StringDH& src) {
        CopyConstructHelper(src, src.pHeap);
    }
};

template <class T, int SID>
struct AllocatorDH {};

struct ArrayDefaultPolicy {};

template <class T, class Allocator, class SizePolicy>
class ArrayDataBase {
public:
    T* Data;
    unsigned __int64 Size;
    unsigned __int64 Policy;
    const void* pHeap;

    void ResizeNoConstruct(const void* pheapAddr, unsigned __int64 newSize);

    void PushBack(const T& val) {
        ResizeNoConstruct(pHeap, Size + 1);
        new (Data + Size - 1) T(val);
    }
};

namespace GFx {

class MovieDataDef {
public:
    struct FrameLabelInfo {
        StringDH Name;
        unsigned int Frame;

        FrameLabelInfo(const String& name, MemoryHeap* pheap, unsigned int frame)
            : Name(name, pheap), Frame(frame) {}
    };

    char pad00[8];
    MemoryHeap* pHeap; // +8
    char pad10[8];
    ArrayDataBase<FrameLabelInfo, AllocatorDH<FrameLabelInfo, 2>, ArrayDefaultPolicy> Labels; // +0x18

    void AddFrameName(const String& name, unsigned int frame);
};

void MovieDataDef::AddFrameName(const String& n, unsigned int num) {
    FrameLabelInfo info(n, pHeap, num);
    Labels.PushBack(info);
}

}
}
}   // namespace ns_Scaleform_GFx_MovieDataDef_SceneInfo_AddFrameLabel

// @f4 0x142136d10  Scaleform/kernel/sf_array.h:234
namespace ns_Scaleform_ArrayData_Resize_TextureGlyph {
// Scaleform::Render::TextureGlyph vftable
extern const void* const Scaleform_Render_TextureGlyph_vftable[];

namespace Scaleform
{
    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        RefCountImplCore(const RefCountImplCore&) : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    class RefCountImpl : public RefCountImplCore
    {
    };

    template <class Base, int StatType>
    class RefCountBaseStatImpl : public Base
    {
    };

    template <class C, int StatType>
    class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, StatType>
    {
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        Ptr(C* p) : pObject(p) { if (p) p->AddRef(); }
        Ptr(const Ptr& src) { if (src.pObject) src.pObject->AddRef(); pObject = src.pObject; }

        C* pObject;
    };

    namespace Render
    {
        class Image
        {
        public:
            virtual ~Image();
            virtual void AddRef();
            virtual void Release();
        };

        template <class T>
        class __declspec(align(16)) Rect
        {
        public:
            Rect() : x1(0), y1(0), x2(0), y2(0) {}
            Rect(const Rect& r) { SetRect(r.x1, r.y1, r.x2, r.y2); }
            void SetRect(T l, T t, T r, T b) { x1 = l; y1 = t; x2 = r; y2 = b; }

            T x1, y1, x2, y2;
        };

        template <class T>
        class Point
        {
        public:
            Point() {}
            Point(const Point& pt) { SetPoint(pt.x, pt.y); }
            void SetPoint(T x_, T y_) { x = x_; y = y_; }

            T x, y;
        };

        // The game's TextureGlyph vftable (Scaleform_Render_TextureGlyph_vftable) has no symbol-map name,
        // so the copy ctor stores it by hand.
        struct __declspec(novtable) TextureGlyph : public RefCountBase<TextureGlyph, 2>
        {
            TextureGlyph() : pImage((*reinterpret_cast<const void* const**>(this) = Scaleform_Render_TextureGlyph_vftable, (Image*)0)), BindIndex(~0u) {}
            TextureGlyph(const TextureGlyph& __that);

            Ptr<Image> pImage;
            Rect<float> UvBounds;
            Point<float> UvOrigin;
            unsigned int BindIndex;
        };

    }

    typedef unsigned __int64 UPInt;

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;
    };

    template <class T, int SID>
    struct AllocatorLH
    {
        static void Construct(void* p) { ::new (p) T(); }
        static void ConstructArray(void* p, UPInt count)
        {
            unsigned char* pdata = (unsigned char*)p;
            for (UPInt i = 0; i < count; ++i, pdata += sizeof(T))
                Construct(pdata);
        }
    };

    template <class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

        T* Data;
        UPInt Size;
        SizePolicy Policy;
    };

    template <class T, class Allocator, class SizePolicy>
    struct ArrayData : public ArrayDataBase<T, Allocator, SizePolicy>
    {
        void Resize(UPInt newSize);
    };

    // src: PC_PDB_2019 0x142136d10
    template <>
    void ArrayData<Render::TextureGlyph, AllocatorLH<Render::TextureGlyph, 261>, ArrayDefaultPolicy>::Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        this->ResizeNoConstruct(this, newSize);
        if (newSize > oldSize)
            AllocatorLH<Render::TextureGlyph, 261>::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }
}
}   // namespace ns_Scaleform_ArrayData_Resize_TextureGlyph
