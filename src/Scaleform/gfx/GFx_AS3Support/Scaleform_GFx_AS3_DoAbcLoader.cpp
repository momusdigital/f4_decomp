#include "f4_common.h"
#include <intrin.h>
#include <new>

namespace Scaleform
{
struct AllocInfo;

// src: reasoned layout of the heap allocation interface
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void CreateArena(size_t arena, void* allocator);
    virtual void DestroyArena(size_t arena);
    virtual bool ArenaIsEmpty(size_t arena);
    virtual MemoryHeap* CreateHeap(const char* name, const void* description);
    virtual void SetLimitHandler(void* handler);
    virtual void SetLimit(size_t limit);
    virtual void AddRef();
    virtual void Release();
    virtual void* Alloc(size_t size, const AllocInfo* info);
    virtual void* Alloc(size_t size, size_t alignment, const AllocInfo* info);
    virtual void* Realloc(void* block, size_t size);
    virtual void Free(void* block);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern const char str_d[];
extern const void* const Scaleform_RefCountImplCore_vftable[];
extern const void* const Scaleform_GFx_AS3_AbcDataBuffer_vftable[];

size_t SFsprintf(char* buffer, size_t size, const char* format, ...);

// src: reasoned layout of the tagged string descriptor
class String
{
public:
    String(const String& other);
    void operator=(const char* text);

    ~String()
    {
        DataDesc* data = GetData();
        if (_InterlockedDecrement(&data->RefCount) == 0)
            Scaleform_Memory_pGlobalHeap->Free(data);
    }

    bool IsEmpty() const
    {
        return (GetData()->Size & (SIZE_MAX >> 1)) == 0;
    }

    const char* ToCStr() const
    {
        return GetData()->Data;
    }

private:
    struct DataDesc
    {
        size_t Size;
        long RefCount;
        char Data[1];
    };

    DataDesc* GetData() const
    {
        return reinterpret_cast<DataDesc*>(Data & ~uintptr_t(3));
    }

    uintptr_t Data;
};

class StringDH : public String
{
public:
    StringDH(MemoryHeap* heap);
    using String::operator=;

private:
    MemoryHeap* pHeap;
};

class StringLH : public String
{
public:
    StringLH();
    using String::operator=;
};

class RefCountVImpl
{
public:
    void AddRef();
    void Release();

protected:
    const void* const* VTable;
    volatile int RefCount;
};

namespace GFx
{
class ExecuteTag;
class LoaderImpl;
class LoadStates;
class Log;
class File;
class ParseControl;
class Resource;
class TimelineDef;
class ImageCreator;
class MovieBindProcess;
class ImportData;
class ResourceDataNode;
class FontDataUseNode;
class TempBindData;
class TimelineIODef;

enum TagType { Tag_DoAbc = 82 };

// src: PC_PDB_2019 0x1422ee9b0
struct TagInfo
{
    TagType TagType;
    int TagOffset;
    int TagLength;
    int TagDataOffset;
};

template <class T>
class LogBase
{
public:
    void LogError(const char* format, ...) const;

protected:
    Log* pLog;
};

// src: reasoned layout of the SWF stream
class Stream : public LogBase<Stream>
{
public:
    __forceinline unsigned long ReadU32()
    {
        const int available = DataSize - Pos;
        UnusedBits = 0;
        if (available < 4)
            PopulateBuffer(4);

        unsigned int value = pBuffer[Pos + 3];
        value = (value << 8) | pBuffer[Pos + 2];
        value = (value << 8) | pBuffer[Pos + 1];
        value = (value << 8) | pBuffer[Pos];
        Pos += 4;
        return value;
    }

    unsigned int Tell() const
    {
        return FilePos - DataSize + Pos;
    }

    bool ReadString(String* text);
    int ReadToBuffer(unsigned char* buffer, unsigned int size);

private:
    bool PopulateBuffer(int size);

    File* pInput;
    ParseControl* pParseControl;
    MemoryHeap* pHeap;
    unsigned char* pTempBuffer;
    unsigned char CurrentByte;
    unsigned char UnusedBits;
    TagInfo TagStack[2];
    unsigned int Pos;
    unsigned int DataSize;
    unsigned int FilePos;
    unsigned int BufferSize;
    bool ResyncFile;
    unsigned char* pBuffer;
    char BuiltinBuffer[512];
};

// src: reasoned layout of the SWF header and exporter metadata
struct MovieHeaderData
{
    int Version;
    unsigned int FileLength;
    float FrameRect[4];
    float FrameRate;
    unsigned int FrameCount;
    unsigned int FileAttributes;
    unsigned int ExporterVersion;
    unsigned int ExporterFlags;
    unsigned int SWFFlags;
    StringLH ExporterName;
    StringLH Prefix;
    StringLH SourceFileName;
    StringLH FileURL;
    void* pExporterInfo;
    void* pTagData;
    void* pMetadata;
    size_t MetadataSize;
    void* pSceneInfo;
    void* pResourceInfo;
    void* pImportInfo;
    void* pFontInfo;
    void* pImageInfo;
    unsigned int TagCount;
    unsigned int FileStart;
    unsigned int FileEnd;
    unsigned int ExporterInfoSize;
};

struct SWFProcessInfo
{
    Stream Stream;
    MovieHeaderData Header;
};

class MovieDataDef
{
public:
    class LoadTaskData : public RefCountVImpl
    {
    public:
        void* pUpdateSync;
        void* pResources;
        void* pResourceLock;
        void* pFrameData;
        void* pBindData;
        MemoryHeap* pHeap;
        void* pHeader;
        StringLH FileURL;
    };

    void* pResourceVTable;
    void* pTimelineVTable;
    int RefCount;
    void* pLib;
    void* pKey;
    void* pResourceReport;
    void* pResourceBinding;
    void* pWeakLib;
    LoadTaskData* pData;
};

class ResourceId
{
public:
    ResourceId() {}
    ResourceId(const ResourceId& other) : Id(other.Id) {}

private:
    unsigned int Id;
};

class LoaderTask : public RefCountVImpl
{
protected:
    LoaderImpl* pLoaderImpl;
    LoadStates* pLoadStates;
};

namespace AS3
{
class DoAbc;
}

struct ExecuteTagArray
{
    ExecuteTag** Data;
    size_t Size;
    size_t Capacity;
};

// src: PC_PDB_2019 0x1422ee9b0
class LoadProcess : public LoaderTask, public LogBase<LoadProcess>
{
public:
    Stream* GetStream()
    {
        return pAltStream ? pAltStream : &ProcessInfo.Stream;
    }

    template <class T>
    T* AllocTag();

    void AddInitAction(ResourceId id, ExecuteTag* tag);

    unsigned int ParseFlags;
    MovieBindProcess* pBindProcess;
    MovieDataDef::LoadTaskData* pLoadData;
    MovieDataDef* pDataDef_Unsafe;
    __declspec(align(16)) SWFProcessInfo ProcessInfo;
    void* pJpegTables;
    unsigned int LoadFlags;
    unsigned int ImportIndex;
    TempBindData* pTempBindData;
    unsigned int ImportDataCount;
    unsigned int ResourceDataCount;
    unsigned int FontDataCount;
    ImportData* pImportDataLast;
    ImportData* pImportData;
    ResourceDataNode* pResourceData;
    ResourceDataNode* pResourceDataLast;
    FontDataUseNode* pFontData;
    FontDataUseNode* pFontDataLast;
    int LoadState;
    TimelineIODef* pTimelineDef;
    ExecuteTagArray FrameTags[2];
    ExecuteTagArray InitActionTags;
    unsigned int ASInitActionTagsNum;
    Stream* pAltStream;
};

class ExecuteTag
{
public:
    virtual ~ExecuteTag();
};

namespace AS3
{
// src: PC_PDB_2019 0x1422ed980
class AbcDataBuffer : public RefCountVImpl
{
public:
    static void* Alloc(unsigned int length)
    {
        return Scaleform_Memory_pGlobalHeap->Alloc(sizeof(AbcDataBuffer) + length - 1, 0);
    }

    AbcDataBuffer(const String& name, unsigned int length, unsigned int flags)
        : Name(InitType(name)), Length(length), Flags(static_cast<unsigned char>(flags))
    {
    }

    String Name;
    unsigned int Length;
    unsigned char Flags;
    StringLH FileName;
    unsigned char Data[1];

private:
    const String& InitType(const String& name)
    {
        VTable = Scaleform_RefCountImplCore_vftable;
        RefCount = 1;
        VTable = Scaleform_GFx_AS3_AbcDataBuffer_vftable;
        return name;
    }
};

class DoAbc : public ExecuteTag
{
public:
    void SetData(AbcDataBuffer& data)
    {
        data.AddRef();
        if (pAbcData)
            pAbcData->Release();
        pAbcData = &data;
    }

private:
    AbcDataBuffer* pAbcData;
};

// src: PC_PDB_2019 0x1422ee9b0
void DoAbcLoader(LoadProcess* p, const TagInfo& tagInfo)
{
    Stream* stream = p->GetStream();
    const unsigned int flags = stream->ReadU32();
    StringDH name(p->pLoadData->pHeap);
    stream->ReadString(&name);

    const unsigned int length = tagInfo.TagDataOffset + tagInfo.TagLength - stream->Tell();
    if (name.IsEmpty() && p->ASInitActionTagsNum != 0)
    {
        char buf[20];
        SFsprintf(buf, sizeof(buf), str_d, p->ASInitActionTagsNum);
        name = buf;
    }

    void* memory = AbcDataBuffer::Alloc(length);
    AbcDataBuffer* data = memory ? new (memory) AbcDataBuffer(name, length, flags) : 0;
    data->FileName = p->pDataDef_Unsafe->pData->FileURL.ToCStr();
    if (stream->ReadToBuffer(data->Data, data->Length) != static_cast<int>(data->Length))
    {
        stream->LogError("Can't read completely ABCData at offset %d", tagInfo.TagOffset);
    }
    else
    {
        DoAbc* tag = p->AllocTag<DoAbc>();
        tag->SetData(*data);
        p->AddInitAction(ResourceId(), tag);
        ++p->ASInitActionTagsNum;
    }
    data->Release();
}
}
}
}
