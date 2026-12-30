// src: Scaleform GFx 4.3.28, Src/GFx/GFx_LoaderImpl.cpp, SWFProcessInfo::Initialize
// src: PC_PDB_2019 0x14212dca0
// Note: Stream::ReadU16 uses __forceinline, which is what the library's SF_INLINE on it (GFx_Stream.h:93) expands to on MSVC (Kernel/SF_Types.h:388).

namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef unsigned char  UByte;
typedef unsigned short UInt16;
typedef unsigned int   UInt32;

class RefCountVImpl
{
public:
    virtual ~RefCountVImpl() {}
    void AddRef();
    void Release();
    int RefCount;
};

template<class C>
class Ptr
{
protected:
    C* pObject;
public:
    inline Ptr() : pObject(0) {}
    inline Ptr(C* pobj)
    {
        if (pobj) pobj->AddRef();
        pObject = pobj;
    }
    inline ~Ptr()
    {
        if (pObject) pObject->Release();
    }
    inline const Ptr<C>& operator = (C& src)
    {
        if (pObject) pObject->Release();
        pObject = &src;
        return *this;
    }
    inline C* GetPtr() const { return pObject; }
    inline C* operator -> () const { return pObject; }
    inline operator C* () const { return pObject; }
};

class File : public RefCountVImpl
{
public:
    virtual void V1() {}
    virtual void V2() {}
    virtual void V3() {}
    virtual int  Tell() = 0;
    virtual void V5() {}
    virtual void V6() {}
    virtual void V7() {}
    virtual void V8() {}
    virtual void V9() {}
    virtual int  Read(UByte* pbufer, int numBytes) = 0;

    UInt32  PRead32()           { UInt32 v = 0; Read((UByte*)&v, 4); return v; }
    inline UInt32  ReadUInt32()                { return (UInt32)PRead32();  }
};

class Log;

class LogMessageId
{
    int Id;
public:
    LogMessageId(int id = 0) : Id(id) { }
    LogMessageId(const LogMessageId& other) : Id(other.Id) { }
    operator int () const { return Id; }
};

enum { Log_Parse = 0x5000 };

namespace Render {
template<class T>
class Rect
{
public:
    __declspec(align(16)) T x1;
    T y1, x2, y2;
};
}
typedef Render::Rect<float> RectF;

Log* Scaleform_Log_GetGlobalLog();   // Log::GetGlobalLog

namespace GFx {

class State : public RefCountVImpl
{
public:
    int SType;
};

template<class Derived>
class LogBase
{
public:
    virtual ~LogBase() {}
    void LogError(const char* pfmt, ...) const;
};

class LogState : public State, public LogBase<LogState>
{
public:
    Ptr<Log> pLog;

    void    LogMessageByType(LogMessageId messageType, const char* pfmt, ...);
    Log*    GetLog() const          { return pLog ? pLog.GetPtr() : Scaleform_Log_GetGlobalLog(); }
};

class ZlibSupportBase : public State
{
public:
    virtual File*   CreateZlibFile(File* in) = 0;
};

class ParseControl : public State
{
public:
    enum { VerboseParse = 0x01 };
    unsigned ParseFlags;
    bool    IsVerboseParse() const { return (ParseFlags & VerboseParse) != 0; }
};

enum TagType
{
    Tag_FileAttributes = 69,
    Tag_ExporterInfo = 1000,
    Tag_GFX_TagTableBegin = 1000
};

struct TagInfo
{
    TagType TagType;
    int     TagOffset;
    int     TagLength;
    int     TagDataOffset;
};

class Stream
{
public:
    char     pad0[0x29];
    UByte    UnusedBits;
    char     pad1[0x4c - 0x2a];
    unsigned Pos;
    unsigned DataSize;
    unsigned FilePos;
    char     pad2[4];
    UByte*   pBuffer;
    char     pad3[0x270 - 0x68];

    void Initialize(File* pinput, Log* plog, ParseControl* pparseControl);
    void Align() { UnusedBits = 0; }
private:
    bool PopulateBuffer(int size);
public:
    bool EnsureBufferSize(int size)
    {
        Align();
        if (((int)DataSize - (int)Pos) < size)
            return PopulateBuffer(size);
        return true;
    }
    __forceinline UInt16 ReadU16();
    inline int Tell();
    void SetPosition(int pos);
    TagType OpenTag();
    TagType OpenTag(TagInfo* ptagInfo);
    void CloseTag();
    void ReadRect(RectF* pr);
};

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

class ExporterInfoImpl
{
public:
    void ReadExporterInfoTag(Stream* pin, TagType tagType);
    void*  SI[5];          // ExporterInfo
    void*  Prefix;         // String
    void*  SWFName;        // String
    void*  CodeOffsets[3]; // Array<UInt32>
};

class MovieInfo
{
public:
    enum { SWF_Compressed = 0x0001, SWF_Stripped = 0x0010 };
};

struct MovieHeaderData
{
    UInt32              FileLength;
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
    UInt32           FileEndPos;
    UInt32           NextActionBlock;
    MovieHeaderData  Header;
    UInt16           FileAttributes;

    bool    Initialize(File *pfile, LogState *plog, ZlibSupportBase* zlib,
                       ParseControl* pparseControl, bool parseMsg = 0);
};

bool    SWFProcessInfo::Initialize(File *pin, LogState *plog, ZlibSupportBase* zlib,
                                   ParseControl* pparseControl, bool parseMsg)
{
    UInt32  header;
    bool    compressed;

    FileStartPos        = pin->Tell();
    header              = pin->ReadUInt32();
    Header.FileLength   = pin->ReadUInt32();
    FileEndPos          = FileStartPos + Header.FileLength;
    NextActionBlock     = 0;
    Header.Version      = (header >> 24) & 255;
    Header.SWFFlags     = 0;
    compressed          = (header & 255) == 'C';
    FileAttributes      = 0;

    // Verify header
    if ( ((header & 0x0FFFFFF) != 0x00535746) && // FWS
        ((header & 0x0FFFFFF) != 0x00535743) && // CWS
        ((header & 0x0FFFFFF) != 0x00584647) && // GFX
        ((header & 0x0FFFFFF) != 0x00584643) )  // CFX
    {
        if (plog)
            plog->LogError("Loader read failed - file does not start with a SWF header");
        return 0;
    }
    if (((header >> 16) & 0xFF) == 'X')
        Header.SWFFlags |= MovieInfo::SWF_Stripped;
    if (compressed)
        Header.SWFFlags |= MovieInfo::SWF_Compressed;

    if (!plog || !pparseControl || !pparseControl->IsVerboseParse())
        parseMsg = false;

    if (parseMsg)
        plog->LogMessageByType(Log_Parse,
        "SWF File version = %d, File length = %d\n",
        Header.Version, Header.FileLength);

    // AddRef to file
    Ptr<File> pfileIn = pin;
    if (compressed)
    {
        if (!zlib)
        {
            if (plog)
                plog->LogError("Loader - unable to read compressed SWF data; GFxZlibState is not set.");
            return 0;
        }
        if (parseMsg)
            plog->LogMessageByType(Log_Parse, "SWF file is compressed.\n");

        pfileIn = *zlib->CreateZlibFile(pfileIn);

        FileEndPos = Header.FileLength - 8;
    }

    Stream.Initialize(pfileIn, plog->GetLog(), pparseControl);

    Stream.ReadRect(& Header.FrameRect);
    Header.FPS         = Stream.ReadU16() / 256.0f;
    Header.FrameCount  = Stream.ReadU16();

    if (Header.SWFFlags & MovieInfo::SWF_Stripped) // GFX file case
    {
        if ((UInt32) Stream.Tell() < FileEndPos)
        {
            if (Stream.OpenTag() == Tag_ExporterInfo)
            {
                Header.mExporterInfo.ReadExporterInfoTag(&Stream, Tag_ExporterInfo);
            }
            else
            {
                if (plog)
                    plog->LogError(
                    "Loader read failed - no mExporterInfo tag in GFX file header");
                return 0;
            }
            Stream.CloseTag();
        }

        if (Header.Version >= 9 && (UInt32) Stream.Tell() < FileEndPos)
        {
            int off = Stream.Tell();
            TagInfo tagInfo;
            while (Stream.OpenTag(&tagInfo) >= Tag_GFX_TagTableBegin)
            {
                Stream.CloseTag();
            }
            if (tagInfo.TagType == Tag_FileAttributes)
            {
                FileAttributes = Stream.ReadU16();
            }
            Stream.CloseTag();
            Stream.SetPosition(off);
        }
    }
    else // SWF file case
    {
        if (Header.Version >= 9 && (UInt32) Stream.Tell() < FileEndPos)
        {
            TagInfo tagInfo;
            if (Stream.OpenTag(&tagInfo) == Tag_FileAttributes)
            {
                FileAttributes = Stream.ReadU16();
            }
            Stream.CloseTag();
            Stream.SetPosition(tagInfo.TagOffset);
        }
    }
    return 1;
}

}} // Scaleform::GFx
