#include "f4_common.h"
#include <intrin.h>

// src: PC_PDB_2019 0x14212d770 (function name, parameter names pfilename, pinfo, getTagCount and loadConstants, local names fileName, loc, fileDataKey and pi)
// src: PDB 1.10.155 (class, struct, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
struct AllocInfo;
class SysAllocPaged;
class Log;

// src: PDB 1.10.155 (struct, the intrusive list node base of the heap; its two link unions are one gap)
template <class Owner>
struct ListNode
{
    unsigned char unknown000[0x10];
};

// src: PDB 1.10.155 (class, base and its slots up to Free)
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    struct HeapDesc;
    struct LimitHandler;
    virtual ~MemoryHeap();
    virtual void CreateArena(size_t, SysAllocPaged*) = 0;
    virtual void DestroyArena(size_t) = 0;
    virtual bool ArenaIsEmpty(size_t) = 0;
    virtual MemoryHeap* CreateHeap(const char*, const HeapDesc&) = 0;
    virtual void SetLimitHandler(LimitHandler*) = 0;
    virtual void SetLimit(size_t) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(size_t, const AllocInfo* = 0) = 0;
    virtual void* Alloc(size_t, size_t, const AllocInfo* = 0) = 0;
    virtual void* Realloc(void*, size_t) = 0;
    virtual void Free(void*) = 0;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap (src: PDB 1.10.155; no map name)

// src: PDB 1.10.155 (GetGlobalHeap, Alloc, Free)
class Memory
{
public:
    static MemoryHeap* GetGlobalHeap() { return Scaleform_Memory_pGlobalHeap; }
    static void* Alloc(size_t amount) { return Scaleform_Memory_pGlobalHeap->Alloc(amount); }
    static void Free(void* block) { Scaleform_Memory_pGlobalHeap->Free(block); }
};

// src: PDB 1.10.155 (class template, member pObject, the constructors, the destructor, the assignment from a reference, the accessors); the library declares every member forced inline, written here as the plain keyword
template <class Elem>
class Ptr
{
public:
    __forceinline Ptr() : pObject(0) {}
    __forceinline Ptr(Elem& target) : pObject(&target) {}
    __forceinline ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }
    __forceinline const Ptr& operator=(Elem& target)
    {
        if (pObject)
            pObject->Release();
        pObject = &target;
        return *this;
    }
    __forceinline Elem* GetPtr() const { return pObject; }
    __forceinline Elem* operator->() const { return pObject; }
    __forceinline operator Elem*() const { return pObject; }

private:
    Elem* pObject;
};

// src: PDB 1.10.155 (struct, member Capacity)
struct ArrayDefaultPolicy
{
    size_t Capacity;
};

// src: PDB 1.10.155 (class template, the global-heap array allocator and its Free)
template <int StatTag>
class AllocatorBaseGH
{
public:
    // an empty array has no storage to give back
    static void Free(void* block)
    {
        if (block)
            Memory::Free(block);
    }
};

// src: PDB 1.10.155 (class template, the destruction of movable elements, last to first)
template <class Elem>
class ConstructorMov
{
public:
    static void DestructArray(Elem* last, size_t number)
    {
        last += number - 1;
        for (size_t done = 0; done < number; ++done, --last)
            last->~Elem();
    }
};

// src: PDB 1.10.155 (struct template, bases)
template <class Elem, int StatTag>
struct AllocatorGH : AllocatorBaseGH<StatTag>, ConstructorMov<Elem>
{
};

// src: PDB 1.10.155 (struct template, members Data, Size and Policy, the destructor)
template <class Elem, class AllocType, class PolicyType>
struct ArrayDataBase
{
    ~ArrayDataBase()
    {
        AllocType::DestructArray(Data, Size);
        AllocType::Free(Data);
    }

    Elem* Data;
    size_t Size;
    PolicyType Policy;
};

// src: PDB 1.10.155 (struct template, base)
template <class Elem, class AllocType, class PolicyType>
struct ArrayData : ArrayDataBase<Elem, AllocType, PolicyType>
{
};

// src: PDB 1.10.155 (class template, member Data)
template <class DataType>
class ArrayBase
{
public:
    DataType Data;
};

// src: PDB 1.10.155 (class template, base)
template <class Elem, int StatTag, class Policy>
class Array : public ArrayBase<ArrayData<Elem, AllocatorGH<Elem, StatTag>, Policy> >
{
};

// src: PDB 1.10.155 (class, the thread-safe reference count with its virtual destructor)
class RefCountImplCore
{
public:
    virtual ~RefCountImplCore();

protected:
    volatile int RefCount;
};

// src: PDB 1.10.155 (class, base, AddRef and Release, both out of line)
class RefCountImpl : public RefCountImplCore
{
public:
    void AddRef();
    void Release();
};

// src: PDB 1.10.155 (class template, base, the new and delete operators in the global heap)
template <class ParentT, int StatTag>
class RefCountBaseStatImpl : public ParentT
{
public:
    static void* operator new(size_t amount) { return Memory::Alloc(amount); }
    static void operator delete(void* block) { Memory::Free(block); }
};

// src: PDB 1.10.155 (class template, bases)
template <class Owner, int StatTag>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, StatTag>
{
};

// src: PDB 1.10.155 (struct, the base of the raw atomic operations)
struct AtomicOpsRawBase
{
};

// src: PDB 1.10.155 (struct, base, the four-byte exchange-add)
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
    static long ExchangeAdd_NoSync(volatile long* target, long amount) { return _InterlockedExchangeAdd(target, amount); }
};

// src: PDB 1.10.155 (struct template, base)
template <class Ops4>
struct AtomicOpsRaw_DefImpl : public Ops4
{
};

// src: PDB 1.10.155 (struct template, the raw operations by size)
template <int Bytes>
struct AtomicOpsRaw;

// src: PDB 1.10.155 (struct, base)
template <>
struct AtomicOpsRaw<4> : public AtomicOpsRaw_DefImpl<AtomicOpsRaw_4ByteImpl>
{
};

// src: PDB 1.10.155 (class template, the exchange-add through the union of the value and the raw word)
template <class Elem>
class AtomicOps
{
    typedef AtomicOpsRaw<sizeof(Elem)> RawOps;
    union Overlay
    {
        Elem typed;
        long raw;
    };

public:
    static Elem ExchangeAdd_NoSync(volatile Elem* target, Elem amount)
    {
        Overlay cell;
        cell.typed = amount;
        cell.raw = RawOps::ExchangeAdd_NoSync(target, cell.raw);
        return cell.typed;
    }
};

// src: PDB 1.10.155 (class, the data pointer with the heap-type bits, the data union, the data descriptor and its release; the constructors are out of line)
class String
{
protected:
    struct DataDesc
    {
        size_t Size;
        volatile long RefCount;
        char Data[1];
        void Release()
        {
            if ((AtomicOps<long>::ExchangeAdd_NoSync(&RefCount, -1) - 1) == 0)
                Memory::Free(this);
        }
    };

    union
    {
        DataDesc* pData;
        unsigned __int64 HeapTypeBits;
    };

    // the data pointer without the heap-type bits, read and masked through the class's data union
    union DataDescUnion
    {
        DataDesc* pData;
        unsigned __int64 HeapTypeBits;
    };
    DataDesc* GetData() const
    {
        DataDescUnion bits;
        bits.pData = pData;
        bits.HeapTypeBits = bits.HeapTypeBits & ~static_cast<unsigned __int64>(3);
        return bits.pData;
    }

public:
    String();
    String(const char*);
    String(const String&);
    ~String() { GetData()->Release(); }
    const char* ToCStr() const { return GetData()->Data; }
};

// src: PDB 1.10.155 (class template, the atomic value)
template <class Elem>
class AtomicValueBase
{
public:
    volatile Elem Value;
};

// src: PDB 1.10.155 (class template, base)
template <class Elem>
class AtomicInt : public AtomicValueBase<Elem>
{
};

// src: PDB 1.10.155 (class, the empty base of the file constants)
class FileConstants
{
};

// src: PDB 1.10.155 (class, bases)
class File : public RefCountBase<File, 2>, public FileConstants
{
};

namespace Render
{
// src: PDB 1.10.155 (class template, members x1, y1, x2 and y2)
template <class Coord>
class RectData
{
public:
    Coord x1;
    Coord y1;
    Coord x2;
    Coord y2;
};

// src: PDB 1.10.155 (class, the float data, its first member aligned to 16 bytes)
template <>
class RectData<float>
{
public:
    __declspec(align(16)) float x1;
    float y1;
    float x2;
    float y2;
};

// src: PDB 1.10.155 (class template, base)
template <class Coord>
class Rect : public RectData<Coord>
{
};
}

namespace GFx
{
class ImageCreator;
class ParseControl;
class ZlibSupportBase;

// src: PDB 1.10.155 (class template, the virtual destructor)
template <class Owner>
class LogBase
{
public:
    virtual ~LogBase();
};

// src: PDB 1.10.155 (enumeration, the first tag)
enum TagType
{
    Tag_End = 0
};

// src: PDB 1.10.155 (class, the empty base of the file type constants, the first file format)
class FileTypeConstants
{
public:
    enum FileFormatType
    {
        File_Unopened = 0
    };
};

// src: PDB 1.10.155 (class, base, the first virtual slots)
class StateBag : public FileTypeConstants
{
public:
    virtual StateBag* GetStateBagImpl() const;
    virtual ~StateBag();
};

// src: PDB 1.10.155 (class, base, the member SType)
class State : public RefCountBase<State, 2>
{
public:
    enum StateType
    {
        State_None = 0
    };
    StateType SType;
};

// src: PDB 1.10.155 (class, bases, the log member as one gap)
class LogState : public State, public LogBase<LogState>
{
public:
    unsigned char unknown020[0x8];
};

// src: PDB 1.10.155 (class, base, OpenFile and GetFileModifyTime, its first virtual slots after the destructor)
class FileOpenerBase : public State
{
public:
    virtual File* OpenFile(const char*, int, int) = 0;
    virtual __int64 GetFileModifyTime(const char*) = 0;
};

// src: PDB 1.10.155 (class, base)
class FileOpener : public FileOpenerBase
{
};

// src: PDB 1.10.155 (class, base, member pFileOpener)
class MovieDefBindStates : public RefCountBase<MovieDefBindStates, 2>
{
public:
    Ptr<FileOpener> pFileOpener;
};

// src: PDB 1.10.155 (class, base, the loader's first constant)
class Loader : public StateBag
{
public:
    enum LoadConstants
    {
        LoadAll = 0
    };
};

// src: PDB 1.10.155 (class, base, the uses of a file, the location of a file, IsProtocol)
class URLBuilder : public State
{
public:
    enum FileUse
    {
        File_Regular = 0,
        File_Import = 1,
        File_ImageImport = 2,
        File_LoadMovie = 3,
        File_LoadVars = 4,
        File_LoadXML = 5,
        File_LoadCSS = 6,
        File_Sound = 7
    };

    struct LocationInfo
    {
        FileUse Use;
        String FileName;
        String ParentPath;

        LocationInfo(FileUse kind, const String& name = "", const String& parent = "")
            : Use(kind), FileName(name), ParentPath(parent)
        {
        }
    };

    static bool IsProtocol(const String&);
};

// src: PDB 1.10.155 (struct, the movie's header facts, Clear)
struct MovieInfo
{
    unsigned int Version;
    unsigned int Flags;
    int Width;
    int Height;
    float FPS;
    unsigned int FrameCount;
    unsigned int TagCount;
    unsigned short ExporterVersion;
    unsigned long ExporterFlags;

    void Clear()
    {
        Version = 0;
        Flags = 0;
        Width = Height = 0;
        FrameCount = TagCount = 0;
        FPS = 0.0f;
        ExporterVersion = 0;
        ExporterFlags = 0;
    }
};

// src: PDB 1.10.155 (class, the identifier of a resource)
class ResourceId
{
private:
    unsigned long Id;
};

// src: PDB 1.10.155 (class, the key of a resource, its key interface with the first three slots, members pKeyInterface and hKeyData, the destructor)
class ResourceKey
{
public:
    class KeyInterface
    {
    public:
        virtual ~KeyInterface() {}
        virtual void AddRef(void*) = 0;
        virtual void Release(void*) = 0;
    };

    ResourceKey(const ResourceKey&);
    ~ResourceKey()
    {
        if (pKeyInterface)
            pKeyInterface->Release(hKeyData);
    }

protected:
    KeyInterface* pKeyInterface;
    void* hKeyData;
};

class ResourceLibBase;

// src: PDB 1.10.155 (class template, the new and delete operators in the global heap)
template <int Tag>
class NewOverrideBase
{
public:
    static void* operator new(size_t amount) { return Memory::Alloc(amount); }
    static void operator delete(void* block) { Memory::Free(block); }
};

// src: PDB 1.10.155 (class, base, members RefCount and pLib, the virtual destructor, AddRef and Release)
class Resource : public NewOverrideBase<2>
{
public:
    virtual ~Resource();
    void AddRef();
    void Release();
    AtomicInt<long> RefCount;
    ResourceLibBase* pLib;
};

// src: PDB 1.10.155 (class, base, the identifier)
class CharacterDef : public Resource
{
public:
    ResourceId Id;
};

// src: PDB 1.10.155 (class, base)
class TimelineDef : public CharacterDef
{
};

// src: PDB 1.10.155 (class, vfptr)
class ResourceReport
{
public:
    virtual void unknown000();
};

// src: PDB 1.10.155 (struct, the exporter's facts)
struct ExporterInfo
{
    FileTypeConstants::FileFormatType Format;
    const char* pPrefix;
    const char* pSWFName;
    unsigned short Version;
    unsigned int ExportFlags;
};

// src: PDB 1.10.155 (class, members SI, Prefix, SWFName and CodeOffsets, the constructors and the assignment)
class ExporterInfoImpl
{
    ExporterInfo SI;
    String Prefix;
    String SWFName;

public:
    Array<unsigned long, 2, ArrayDefaultPolicy> CodeOffsets;

    ExporterInfoImpl();
    ExporterInfoImpl(const ExporterInfoImpl&);
    const ExporterInfoImpl& operator=(const ExporterInfoImpl&);
};

// src: PDB 1.10.155 (struct, the header of a movie file, the constructor)
struct MovieHeaderData
{
    unsigned long FileLength;
    int Version;
    Render::Rect<float> FrameRect;
    float FPS;
    unsigned int FrameCount;
    unsigned int SWFFlags;
    ExporterInfoImpl mExporterInfo;

    MovieHeaderData();
    // MovieHeaderData::GetMovieInfo (src: PDB 1.10.155): the shared map's only name at this address is a placeholder-kind
    // name, not the function's own.
    void GetMovieInfo(MovieInfo*) const;
};

// src: PDB 1.10.155 (class, bases, member pData, its load data with the header and the tag count, GetMovieInfo, GetTagCount, CreateMovieFileKey)
class MovieDataDef : public TimelineDef, public ResourceReport
{
public:
    // src: PDB 1.10.155 (class, base; its members as one gap)
    class LoadTaskDataBase : public RefCountBase<LoadTaskDataBase, 264>
    {
    protected:
        unsigned char unknown010[0x28];
    };
    // src: PDB 1.10.155 (class, base, members Header and TagCount with gaps, its friend MovieDataDef)
    class LoadTaskData : public LoadTaskDataBase
    {
        friend class MovieDataDef;

        unsigned char unknown038[0x18];
        MovieHeaderData Header;
        unsigned char unknown0d0[0x20];
        unsigned int TagCount;
    };

    unsigned int GetTagCount() const { return pData->TagCount; }
    void GetMovieInfo(MovieInfo* info) const { pData->Header.GetMovieInfo(info); }
    static ResourceKey CreateMovieFileKey(const char*, __int64, FileOpener*, ImageCreator*);

    unsigned char unknown028[0x18];
    Ptr<LoadTaskData> pData;
};

// src: PDB 1.10.155 (class, base)
class ResourceLibBase : public RefCountBase<ResourceLibBase, 2>
{
};

// src: PDB 1.10.155 (class, base, GetResource)
class ResourceWeakLib : public ResourceLibBase
{
public:
    Resource* GetResource(const ResourceKey&);
};

class LoaderImpl;

// src: PDB 1.10.155 (class, base, members pBindStates, pLog, pParseControl, pZlibSupport, pWeakResourceLib and pLoaderImpl with gaps, the constructor, the destructor, GetLib, GetLogState, GetZlibSupport, GetFileOpener, GetLoadTimeImageCreator, OpenFile, BuildURL)
class LoadStates : public RefCountBase<LoadStates, 2>
{
public:
    Ptr<MovieDefBindStates> pBindStates;
    Ptr<LogState> pLog;
    Ptr<ParseControl> pParseControl;
    unsigned char unknown028[0x18];
    Ptr<ZlibSupportBase> pZlibSupport;
    unsigned char unknown048[0x10];
    Ptr<ResourceWeakLib> pWeakResourceLib;
    Ptr<LoaderImpl> pLoaderImpl;
    unsigned char unknown068[0x28];

    ~LoadStates();
    LoadStates(LoaderImpl*, StateBag* = 0, MovieDefBindStates* = 0);

    ResourceWeakLib* GetLib() const { return pWeakResourceLib.GetPtr(); }
    LogState* GetLogState() const { return pLog; }
    ZlibSupportBase* GetZlibSupport() const { return pZlibSupport; }
    FileOpener* GetFileOpener() const { return pBindStates->pFileOpener; }
    ImageCreator* GetLoadTimeImageCreator(unsigned int) const;
    File* OpenFile(const char*, unsigned int = Loader::LoadAll);
    void BuildURL(String*, const URLBuilder::LocationInfo&) const;
};

// src: PDB 1.10.155 (class, base, members Pos, DataSize and FilePos with gaps, the constructor, the destructor, Tell, OpenTag, CloseTag)
class Stream : public LogBase<Stream>
{
public:
    Stream(File*, MemoryHeap*, Log*, ParseControl*);
    ~Stream();

    __forceinline int Tell();
    TagType OpenTag();
    void CloseTag();

private:
    unsigned char unknown008[0x44];
    unsigned int Pos;
    unsigned int DataSize;
    unsigned int FilePos;
    unsigned char unknown058[0x218];
};

// the stream's position in the file
int Stream::Tell()
{
    return FilePos - DataSize + Pos;
}

// src: PDB 1.10.155 (struct, members Stream, FileStartPos, FileEndPos, NextActionBlock, Header and FileAttributes, the constructor, Initialize)
struct SWFProcessInfo
{
    GFx::Stream Stream;
    unsigned long FileStartPos;
    unsigned long FileEndPos;
    unsigned long NextActionBlock;
    MovieHeaderData Header;
    unsigned short FileAttributes;

    SWFProcessInfo(MemoryHeap* heap) : Stream(0, heap, 0, 0), FileAttributes(0) {}

    bool Initialize(File*, LogState*, ZlibSupportBase*, ParseControl*, bool = 0);
};

// src: PDB 1.10.155 (class, bases, GetMovieInfo)
class LoaderImpl : public RefCountBase<LoaderImpl, 2>, public StateBag, public LogBase<LoaderImpl>
{
public:
    bool GetMovieInfo(const char*, MovieInfo*, bool, unsigned int);
};

bool LoaderImpl::GetMovieInfo(const char* pfilename, MovieInfo* pinfo, bool getTagCount, unsigned int loadConstants)
{
    if (!pinfo)
        return false;
    pinfo->Clear();

    // the loading states, taken from this loader
    Ptr<LoadStates> states = *new LoadStates(this);

    if (!states->GetLib())
        return false;

    // the full address of the file
    URLBuilder::LocationInfo loc(URLBuilder::File_Regular, pfilename);
    String fileName;
    states->BuildURL(&fileName, loc);

    // the movie data the library already holds for this file, if any
    Ptr<Resource> found;

    {
        // the file's key: its address, its modify time, the opener and the image creator
        ImageCreator* keyCreator = states->GetLoadTimeImageCreator(loadConstants);
        FileOpener* opener = states->GetFileOpener();
        __int64 fileTime = opener ? opener->GetFileModifyTime(fileName.ToCStr()) : 0;

        ResourceKey fileDataKey = MovieDataDef::CreateMovieFileKey(fileName.ToCStr(), fileTime, opener, keyCreator);
        found = *states->GetLib()->GetResource(fileDataKey);
    }

    if (found)
    {
        // the facts come from the loaded movie data
        MovieDataDef* dataDef = (MovieDataDef*)found.GetPtr();
        dataDef->GetMovieInfo(pinfo);

        if (getTagCount)
            pinfo->TagCount = dataDef->GetTagCount();
    }
    else
    {
        Ptr<File> file;
        if (URLBuilder::IsProtocol(fileName))
        {
            // a protocol address is not read in this build
        }
        else
        {
            file = *states->OpenFile(fileName.ToCStr());
        }

        if (!file)
            return false;

        // the file's header, read into a process info of its own
        SWFProcessInfo pi(Memory::GetGlobalHeap());
        if (!pi.Initialize(file, states->GetLogState(), states->GetZlibSupport(), states->pParseControl))
            return false;

        pi.Header.GetMovieInfo(pinfo);

        if (getTagCount)
        {
            // every tag up to the end of the file is counted
            while ((unsigned int)pi.Stream.Tell() < pi.FileEndPos)
            {
                pi.Stream.OpenTag();
                pi.Stream.CloseTag();
                pinfo->TagCount++;
            }
        }
    }

    return true;
}
}
}
