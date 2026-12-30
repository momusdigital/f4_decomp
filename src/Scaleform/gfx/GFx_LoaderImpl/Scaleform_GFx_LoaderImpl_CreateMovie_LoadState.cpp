#include "f4_common.h"
#include <intrin.h>

// src: PC_PDB_2019 0x14212ca30 (function name, parameter names pls, bytes, loadConstants, ploadStack and memoryArena, local names fileName, pbp, bh, fileDataKey and s)
// src: PDB 1.10.155 (class, struct, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
struct AllocInfo;
class SysAllocPaged;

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

// src: PDB 1.10.155 (GetGlobalHeap, Alloc, Free, AllocInHeap)
class Memory
{
public:
    static MemoryHeap* GetGlobalHeap() { return Scaleform_Memory_pGlobalHeap; }
    static void* Alloc(size_t amount) { return Scaleform_Memory_pGlobalHeap->Alloc(amount); }
    static void Free(void* block) { Scaleform_Memory_pGlobalHeap->Free(block); }
    static void* AllocInHeap(MemoryHeap* from, size_t amount) { return from->Alloc(amount); }
};

// src: PDB 1.10.155 (class template, the new operators in the global heap and in a given heap, the delete operators)
template <int Tag>
class NewOverrideBase
{
public:
    static void* operator new(size_t amount) { return Memory::Alloc(amount); }
    static void* operator new(size_t amount, MemoryHeap* from) { return Memory::AllocInHeap(from, amount); }
    static void operator delete(void* block) { Memory::Free(block); }
    static void operator delete(void* block, MemoryHeap*) { Memory::Free(block); }
};

// src: PDB 1.10.155 (class template, member pObject, the constructors, the destructor, the assignments, the accessors); the library declares every member forced inline, written here as the plain keyword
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
    __forceinline const Ptr& operator=(Elem* raw)
    {
        if (raw)
            raw->AddRef();
        if (pObject)
            pObject->Release();
        pObject = raw;
        return *this;
    }
    __forceinline const Ptr& operator=(Elem& target)
    {
        if (pObject)
            pObject->Release();
        pObject = &target;
        return *this;
    }
    __forceinline Elem* GetPtr() const { return pObject; }
    __forceinline Elem*& GetRawRef() { return pObject; }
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

// src: PDB 1.10.155 (class template, the global-heap array allocator; its members are left out)
template <int StatTag>
class AllocatorBaseGH
{
};

// src: PDB 1.10.155 (class template, the construction and destruction of plain elements; its members are left out)
template <class Elem>
class ConstructorPOD
{
};

// src: PDB 1.10.155 (struct template, bases)
template <class Elem, int StatTag>
struct AllocatorGH_POD : public AllocatorBaseGH<StatTag>, public ConstructorPOD<Elem>
{
};

// src: PDB 1.10.155 (struct template, members Data, Size and Policy); Item is our own name for the element type
template <class Elem, class AllocType, class PolicyType>
struct ArrayDataBase
{
    typedef Elem Item;
    Elem* Data;
    size_t Size;
    PolicyType Policy;
};

// src: PDB 1.10.155 (struct template, base)
template <class Elem, class AllocType, class PolicyType>
struct ArrayData : ArrayDataBase<Elem, AllocType, PolicyType>
{
};

// src: PDB 1.10.155 (class template, member Data, GetSize, GetDataPtr)
template <class DataType>
class ArrayBase
{
public:
    size_t GetSize() const { return Data.Size; }
    const typename DataType::Item* GetDataPtr() const { return Data.Data; }
    DataType Data;
};

// src: PDB 1.10.155 (class template, base)
template <class Elem, int StatTag, class Policy>
class ArrayPOD : public ArrayBase<ArrayData<Elem, AllocatorGH_POD<Elem, StatTag>, Policy> >
{
};

// src: PDB 1.10.155 (class, the thread-safe reference count with its virtual destructor; the constructor starts at one and is force-inlined because the library marks it so)
class RefCountImplCore
{
public:
    __forceinline RefCountImplCore() : RefCount(1) {}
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

// src: PDB 1.10.155 (class template, base, the constructor, the new and delete operators in the global heap)
template <class ParentT, int StatTag>
class RefCountBaseStatImpl : public ParentT
{
public:
    RefCountBaseStatImpl() {}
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

// src: PDB 1.10.155 (class, the data pointer with the heap-type bits, the data descriptor and its release; the constructors are out of line)
class String
{
public:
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
    String(const char*);
    String(const char*, const char*, const char*);
    ~String() { GetData()->Release(); }
    DataDesc* GetData() const { return reinterpret_cast<DataDesc*>(HeapTypeBits & ~static_cast<unsigned __int64>(3)); }
    const char* ToCStr() const { return GetData()->Data; }

private:
    union
    {
        DataDesc* pData;
        unsigned __int64 HeapTypeBits;
    };
};

size_t SFsprintf(char*, size_t, const char*, ...);

// src: PDB 1.10.155 (class, the profile clock)
class Timer
{
public:
    static unsigned __int64 GetProfileTicks();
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

// src: PDB 1.10.155 (class, base, members FilePath, FileData, FileSize, FileIndex and Valid, the constructor from a name, its parameter names)
class MemoryFile : public File
{
public:
    MemoryFile(const char* pfileName, const unsigned char* pBuffer, int buffSize)
        : FilePath(pfileName)
    {
        FileData = pBuffer;
        FileSize = buffSize;
        FileIndex = 0;
        Valid = (pfileName && pBuffer && buffSize > 0) ? true : false;
    }

private:
    String FilePath;
    const unsigned char* FileData;
    int FileSize;
    int FileIndex;
    bool Valid;
};

namespace GFx
{
class MovieDefImpl;
class MovieBindProcess;
class FileOpener;
class ImageCreator;
class ImagePackParamsBase;
class ImageResource;
class TempBindData;
class ResourceWeakLib;

// src: PDB 1.10.155 (class template, the virtual destructor and the error log)
template <class Owner>
class LogBase
{
public:
    virtual ~LogBase();
    void LogError(const char*, ...) const;
};

// src: PDB 1.10.155 (class, the empty base of the file type constants, the file formats)
class FileTypeConstants
{
public:
    enum FileFormatType
    {
        File_Unopened = 0,
        File_Unknown = 1,
        File_SWF = 2,
        File_GFX = 3,
        File_JPEG = 10,
        File_PNG = 11,
        File_GIF = 12,
        File_TGA = 13,
        File_DDS = 14,
        File_HDR = 15,
        File_BMP = 0x10,
        File_DIB = 0x11,
        File_PFM = 0x12,
        File_TIFF = 0x13,
        File_WAVE = 0x14,
        File_PVR = 0x15,
        File_ETC = 0x16,
        File_SIF = 0x17,
        File_GXT = 0x18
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

// src: PDB 1.10.155 (class, base, the members before the image packer as one gap, pImagePackParams)
class MovieDefBindStates : public RefCountBase<MovieDefBindStates, 2>
{
public:
    unsigned char unknown010[0x38];
    Ptr<ImagePackParamsBase> pImagePackParams;
};

// src: PDB 1.10.155 (class, base, the loader's constants)
class Loader : public StateBag
{
public:
    enum LoadConstants
    {
        LoadAll = 0,
        LoadWaitCompletion = 1,
        LoadWaitFrame1 = 2,
        LoadOrdered = 0x10,
        LoadOnThread = 0x40,
        LoadKeepBindData = 0x80,
        LoadImageFiles = 0x10000,
        LoadDisableSWF = 0x80000,
        LoadDisableImports = 0x100000,
        LoadQuietOpen = 0x200000,
        LoadDebugHeap = 0x10000000
    };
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

// src: PDB 1.10.155 (class, bases)
class MovieDef : public Resource, public StateBag
{
};

// src: PDB 1.10.155 (class, bases, members MovieType and pData, its load data, the constructor, Create, CreateMovieFileKey, GetFileURL)
class MovieDataDef : public TimelineDef, public ResourceReport
{
public:
    enum MovieDataType
    {
        MT_Empty = 0,
        MT_Flash = 1,
        MT_Image = 2
    };
    // src: PDB 1.10.155 (class, base; its members as one gap)
    class LoadTaskDataBase : public RefCountBase<LoadTaskDataBase, 264>
    {
    public:
        unsigned char unknown010[0x28];
    };
    // src: PDB 1.10.155 (class, base, member FileURL with a gap, GetFileURL)
    class LoadTaskData : public LoadTaskDataBase
    {
    public:
        const char* GetFileURL() const { return FileURL.ToCStr(); }
        unsigned char unknown038[0x10];
        String FileURL;
    };

    MovieDataDef(const ResourceKey&, MovieDataType, const char*, MemoryHeap*, bool, unsigned __int64);

    // a new data definition goes in the given heap, or in the global heap without one
    static MovieDataDef* Create(const ResourceKey& key, MovieDataType kind, const char* url, MemoryHeap* parentHeap = 0,
                                bool useDebugHeap = 0, size_t arena = 0)
    {
        MovieDataDef* created = new (parentHeap ? parentHeap : Memory::GetGlobalHeap())
            MovieDataDef(key, kind, url, parentHeap, useDebugHeap, arena);
        return created;
    }

    static ResourceKey CreateMovieFileKey(const char*, __int64, FileOpener*, ImageCreator*);
    const char* GetFileURL() const { return pData->GetFileURL(); }

    unsigned char unknown028[0x10];
    MovieDataType MovieType;
    Ptr<LoadTaskData> pData;
};

class LoaderImpl;
class StateBagImpl;

// src: PDB 1.10.155 (class, base, the constructor, CreateMovieKey; its members as one gap)
class MovieDefImpl : public MovieDef
{
public:
    MovieDefImpl(MovieDataDef*, MovieDefBindStates*, LoaderImpl*, unsigned int, StateBagImpl*, MemoryHeap*, bool, size_t);
    static ResourceKey CreateMovieKey(MovieDataDef*, MovieDefBindStates*);

    unsigned char unknown020[0x20];
};

// src: PDB 1.10.155 (class, base)
class ResourceLibBase : public RefCountBase<ResourceLibBase, 2>
{
};

// src: PDB 1.10.155 (class, base, the resolve states, the resource slot, the bind handle)
class ResourceLib : public RefCountBase<ResourceLib, 2>
{
public:
    enum ResolveState
    {
        RS_Unbound = 0,
        RS_Available = 1,
        RS_WaitingResolve = 2,
        RS_NeedsResolve = 3,
        RS_Error = 4
    };

    // src: PDB 1.10.155 (class, base, GetError, Resolve and CancelResolve)
    class ResourceSlot : public RefCountBase<ResourceSlot, 2>
    {
    public:
        const char* GetError() const;
        void Resolve(Resource*);
        void CancelResolve(const char*);
    };

    // src: PDB 1.10.155 (class, members State and pResource / pSlot, the constructor, the destructor, WaitForResolve, GetResolveError, ResolveResource, CancelResolve)
    class BindHandle
    {
    public:
        ResolveState State;
        union
        {
            Resource* pResource;
            ResourceSlot* pSlot;
        };

        BindHandle()
        {
            State = RS_Unbound;
            pResource = 0;
        }

        ~BindHandle()
        {
            if (State == RS_Available)
                pResource->Release();
            else if (State >= RS_WaitingResolve)
                pSlot->Release();
        }

        Resource* WaitForResolve();

        // the slot's error, or an empty text while nothing waits
        const char* GetResolveError() const
        {
            return (State >= RS_WaitingResolve) ? pSlot->GetError() : "";
        }

        // the slot of a handle that needs resolving gets the resource
        void ResolveResource(Resource* found)
        {
            pSlot->Resolve(found);
        }

        // the slot of a handle that needs resolving gets the error
        void CancelResolve(const char* message)
        {
            pSlot->CancelResolve(message);
        }
    };

    ResourceWeakLib* pWeakLib;
};

// src: PDB 1.10.155 (class, base, BindResourceKey)
class ResourceWeakLib : public ResourceLibBase
{
public:
    ResourceLib::ResolveState BindResourceKey(ResourceLib::BindHandle*, const ResourceKey&);
};

class LoaderTask;

// src: PDB 1.10.155 (class, base, members pBindStates, pLog, pWeakResourceLib and pLoaderImpl with gaps, GetLib, GetBindStates, SetRelativePathForDataDef, SubmitBackgroundTask)
class LoadStates : public RefCountBase<LoadStates, 2>
{
public:
    ResourceWeakLib* GetLib() const { return pWeakResourceLib.GetPtr(); }
    MovieDefBindStates* GetBindStates() const { return pBindStates.GetPtr(); }
    void SetRelativePathForDataDef(MovieDataDef*);
    bool SubmitBackgroundTask(LoaderTask*);

    Ptr<MovieDefBindStates> pBindStates;
    Ptr<LogState> pLog;
    unsigned char unknown020[0x38];
    Ptr<ResourceWeakLib> pWeakResourceLib;
    Ptr<LoaderImpl> pLoaderImpl;
    unsigned char unknown068[0x28];
};

// src: PDB 1.10.155 (class, bases, the load stack item, the loading entry points, member pStateBag)
class LoaderImpl : public RefCountBase<LoaderImpl, 2>, public StateBag, public LogBase<LoaderImpl>
{
public:
    struct LoadStackItem;

private:
    static MovieDefImpl* CreateMovieDefImpl(LoadStates*, MovieDataDef*, unsigned int, MovieBindProcess**, bool, LoadStackItem*, size_t);

public:
    static MovieDefImpl* CreateMovie_LoadState(LoadStates*, const ArrayPOD<unsigned char, 2, ArrayDefaultPolicy>&, unsigned int,
                                               LoadStackItem* = 0, size_t = 0);
    static MovieDefImpl* BindMovieAndWait(MovieDefImpl*, MovieBindProcess*, LoadStates*, unsigned int, LoadStackItem*);
    static FileTypeConstants::FileFormatType DetectFileFormat(File*);

    Ptr<StateBagImpl> pStateBag;
};

// src: PDB 1.10.155 (class, base, the virtual destructor and Execute; the task id and state as one gap)
class Task : public RefCountBase<Task, 2>
{
public:
    virtual ~Task();
    virtual void Execute() = 0;

protected:
    unsigned char unknown010[0x8];
};

// src: PDB 1.10.155 (class, base, member pLoadStates)
class LoaderTask : public Task
{
protected:
    Ptr<LoadStates> pLoadStates;
};

// src: PDB 1.10.155 (class, bases, members pBindProcess and pTempBindData with gaps, the constructor, BeginSWFLoading, SetBindProcess, Execute, SetTempBindData)
class LoadProcess : public LoaderTask, public LogBase<LoadProcess>
{
public:
    LoadProcess(MovieDataDef*, LoadStates*, unsigned int);
    bool BeginSWFLoading(File*);
    void SetBindProcess(MovieBindProcess*);
    virtual void Execute();
    void SetTempBindData(TempBindData* data) { pTempBindData = data; }

private:
    unsigned char unknown028[0x8];
    Ptr<MovieBindProcess> pBindProcess;
    unsigned char unknown038[0x338];
    TempBindData* pTempBindData;
    unsigned char unknown378[0xa8];
};

// src: PDB 1.10.155 (class, base, member pTempBindData with a gap, the constructor, Execute, GetTempBindData)
class MovieBindProcess : public LoaderTask
{
public:
    MovieBindProcess(LoadStates*, MovieDefImpl*, LoaderImpl::LoadStackItem*);
    virtual void Execute();
    TempBindData* GetTempBindData() const { return pTempBindData; }

private:
    unsigned char unknown020[0x38];
    TempBindData* pTempBindData;
};


// src: PDB 1.10.155 (class, base, members pDef, pDefImpl, pImageFile, ImageFormat and pImageRes, the constructor, Execute, LoadingSucceeded)
class MovieImageLoadTask : public LoaderTask
{
    Ptr<MovieDataDef> pDef;
    Ptr<MovieDefImpl> pDefImpl;
    Ptr<File> pImageFile;
    FileTypeConstants::FileFormatType ImageFormat;
    Ptr<ImageResource> pImageRes;

public:
    MovieImageLoadTask(MovieDataDef*, MovieDefImpl*, File*, FileTypeConstants::FileFormatType, LoadStates*);
    virtual void Execute();
    bool LoadingSucceeded() const { return pImageRes.GetPtr() != 0; }
};

MovieDefImpl* LoaderImpl::CreateMovie_LoadState(LoadStates* pls, const ArrayPOD<unsigned char, 2, ArrayDefaultPolicy>& bytes,
                                                unsigned int loadConstants, LoadStackItem* ploadStack, size_t memoryArena)
{
    // the data in memory gets a made-up name from the clock
    char fileName[128];
    unsigned __int64 stamp = Timer::GetProfileTicks();
    SFsprintf(fileName, sizeof(fileName), "*Bytes@%p*", static_cast<size_t>(stamp));

    // look the name up in the library and start the load

    ResourceLib::BindHandle bh;
    Ptr<MovieDataDef> dataDef;
    MovieDefImpl* defImpl = 0;
    LogState* logState = pls->pLog;
    MovieDataDef::MovieDataType dataType = MovieDataDef::MT_Empty;
    Ptr<MovieBindProcess> pbp;
    Ptr<LoadProcess> process;
    Ptr<File> input;
    FileTypeConstants::FileFormatType fileFormat = Loader::File_Unopened;

    ImagePackParamsBase* packParams = pls->GetBindStates()->pImagePackParams;
    if (packParams)
        loadConstants |= Loader::LoadOrdered | Loader::LoadWaitCompletion;

    ResourceKey fileDataKey = MovieDataDef::CreateMovieFileKey(fileName, stamp, 0, 0);

    pls->GetLib()->BindResourceKey(&bh, fileDataKey);

    input = *new MemoryFile(fileName, bytes.GetDataPtr(), int(bytes.GetSize()));

    // the format decides whether the data may be loaded and how: images go into the movie data their own way
    fileFormat = DetectFileFormat(input);

    switch (fileFormat)
    {
    case Loader::File_SWF:
        if (loadConstants & Loader::LoadDisableSWF)
        {
            String s("Failed loading SWF file \"", fileName, "\" - GFX file format expected");
            if (logState)
                logState->LogError("%s", s.ToCStr());
            bh.CancelResolve(s.ToCStr());
            return 0;
        }
        // an allowed SWF file is loaded as a Flash file
    case Loader::File_GFX:
        dataType = MovieDataDef::MT_Flash;
        break;

        // the image formats
    case Loader::File_JPEG:
    case Loader::File_PNG:
    case Loader::File_GIF:
    case Loader::File_TGA:
    case Loader::File_DDS:
    case Loader::File_HDR:
    case Loader::File_BMP:
    case Loader::File_DIB:
    case Loader::File_PFM:
    case Loader::File_TIFF:
    case Loader::File_PVR:
    case Loader::File_ETC:
    case Loader::File_SIF:
    case Loader::File_GXT:
        // only when image loading is switched on
        if (loadConstants & Loader::LoadImageFiles)
        {
            dataType = MovieDataDef::MT_Image;
            break;
        }

    case Loader::File_Unopened:
        // cannot happen: the file was opened above
    case Loader::File_Unknown:
    default:
        {
            String s("Unknown file format at URL \"", fileName, "\"");
            if (logState)
                logState->LogError("%s", s.ToCStr());
            bh.CancelResolve(s.ToCStr());
        }
        return 0;
    }

    // the movie data of the format's kind
    dataDef = *MovieDataDef::Create(fileDataKey, dataType, fileName, 0, (loadConstants & Loader::LoadDebugHeap) ? true : false,
                                    memoryArena);

    if (dataDef)
    {
        // the states keep the data's path
        pls->SetRelativePathForDataDef(dataDef);

        // a Flash file gets its load process and its header checked now; an image does that later
        if (dataType == MovieDataDef::MT_Flash)
        {
            process = *new LoadProcess(dataDef, pls, loadConstants);

            // reading the header also reads the export tags
            if (!process || !process->BeginSWFLoading(input))
            {
                // without the data the error below is reported
                process = 0;
                dataDef = 0;
            }
        }
    }

    if (dataDef)
    {
        // the bound movie is made before the resource is resolved, so no other thread starts binding first
        defImpl = CreateMovieDefImpl(pls, dataDef, loadConstants,
                                     (dataType == MovieDataDef::MT_Flash) ? &pbp.GetRawRef() : 0, true, ploadStack, memoryArena);

        bh.ResolveResource(dataDef.GetPtr());
    }
    else
    {
        String s("Failed to load SWF file \"", fileName, "\"\n");
        bh.CancelResolve(s.ToCStr());
        return 0;
    }

    if (!defImpl)
        return 0;

    // the loading itself
    if (dataType == MovieDataDef::MT_Flash)
    {
        // binding runs along with loading unless the load is ordered
        MovieBindProcess* bindForLoad = (loadConstants & Loader::LoadOrdered) ? 0 : pbp.GetPtr();
        if (bindForLoad)
            process->SetBindProcess(bindForLoad);

        // the bind process supplies the temporary data
        if (pbp)
            process->SetTempBindData(pbp->GetTempBindData());

        // a task manager takes the load; otherwise it runs here
        if (loadConstants & Loader::LoadWaitCompletion || !pls->SubmitBackgroundTask(process))
            process->Execute();

        if (bindForLoad)
        {
            // the load task did the binding
            pbp = 0;
        }

        process = 0;
        input = 0;
    }
    else
    {
        Ptr<MovieImageLoadTask> imageTask = *new MovieImageLoadTask(dataDef, defImpl, input, fileFormat, pls);

        if ((loadConstants & (Loader::LoadWaitCompletion | Loader::LoadOrdered)) || !pls->SubmitBackgroundTask(imageTask))
        {
            imageTask->Execute();

            if (!imageTask->LoadingSucceeded())
            {
                if (defImpl)
                    defImpl->Release();
                return 0;
            }
        }
    }

    // the bind task runs and is waited for as the flags say
    return BindMovieAndWait(defImpl, pbp, pls, loadConstants, ploadStack);
}
// @f4-second-body 0x14212c0f0
// written after the Scaleform GFx 4.3 source (the loader's source, after this function): the bound movie of a data
// definition, created and bound here when the library has none, else waited for
// src: PC_PDB_2019 0x14212c0f0 (function name, parameter names, local names movieImplKey, bh and s)
MovieDefImpl* LoaderImpl::CreateMovieDefImpl(LoadStates* pls, MovieDataDef* pmd, unsigned int loadConstants,
                                             MovieBindProcess** ppbindProcess, bool, LoadStackItem* ploadStack,
                                             size_t memoryArena)
{
    ResourceLib::BindHandle bh;
    MovieDefImpl* bound = 0;

    // the key of the bound movie, then the library's answer for it
    MovieDefBindStates* bindStates = pls->GetBindStates();
    ResourceKey movieImplKey = MovieDefImpl::CreateMovieKey(pmd, bindStates);
    ResourceLib::ResolveState answer;

    if ((answer = pls->GetLib()->BindResourceKey(&bh, movieImplKey)) == ResourceLib::RS_NeedsResolve)
    {
        // a new bound movie; the loader's state bag serves the states binding does not hold
        bound = new MovieDefImpl(pmd, bindStates, pls->pLoaderImpl, loadConstants, pls->pLoaderImpl->pStateBag,
                                 Scaleform_Memory_pGlobalHeap, 0, memoryArena);

        if (ppbindProcess)
        {
            // a bind process only for a Flash movie, not for an image
            *ppbindProcess = new MovieBindProcess(pls, bound, ploadStack);
            if (!*ppbindProcess && bound)
            {
                bound->Release();
                bound = 0;
            }
        }

        // the header is read first
        if (bound)
            bh.ResolveResource(bound);
        else
        {
            String s("Failed to bind SWF file \"", pmd->GetFileURL(), "\"\n");
            bh.CancelResolve(s.ToCStr());
            return 0;
        }
    }
    else
    {
        // another thread binds it, or it is bound: wait; the result comes with a reference for us
        if ((bound = static_cast<MovieDefImpl*>(bh.WaitForResolve())) == 0)
        {
            // the load failed
            if (pls->pLog)
                pls->pLog->LogError("%s", bh.GetResolveError());
            return 0;
        }
    }

    return bound;
}
}
}
