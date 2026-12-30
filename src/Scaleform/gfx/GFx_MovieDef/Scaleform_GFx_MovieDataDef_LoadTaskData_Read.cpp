// src: Scaleform GFx 4.3.28, Src/GFx/GFx_MovieDef.cpp, MovieDataDef::LoadTaskData::Read
// src: PC_PDB_2019 0x1421fc8d0
// Note: volatile is copied from the library's own declaration: LoadingCanceled (GFx/GFx_MovieDef.h:524).
#include "f4_common.h"
#include <intrin.h>

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);

namespace Scaleform { class MemoryHeap; }
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

typedef unsigned int UInt32;
typedef unsigned __int64 UPInt;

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
    virtual void* Alloc(size_t size, void* info);
    virtual void  Slot11() {}
    virtual void  Free(void* p);
};

class Lock
{
public:
    char cs[40];
    inline void DoLock()   { EnterCriticalSection(cs); }
    inline void Unlock()   { LeaveCriticalSection(cs); }

    class Locker
    {
    public:
        Lock* pLock;
        inline Locker(Lock* plock) { pLock = plock; pLock->DoLock(); }
        inline ~Locker()           { pLock->Unlock(); }
    };
};

class WaitCondition
{
public:
    void Scaleform_WaitCondition_NotifyAll();
    void NotifyAll() { Scaleform_WaitCondition_NotifyAll(); }
};

class String
{
public:
    struct DataDesc
    {
        size_t Size;
        long   RefCount;
        char   Data[1];
    };
    String(const String& src);
    ~String()
    {
        DataDesc* d = (DataDesc*)((uintptr_t)pData & ~(uintptr_t)3);
        if (_InterlockedDecrement(&d->RefCount) == 0)
            Scaleform_Memory_pGlobalHeap->Free(d);
    }
    void* pData;
};

struct ArrayDefaultPolicy {};
template<class T, int Id> struct AllocatorLH {};

template<class T, class Allocator, class SizePolicy>
class ArrayData
{
public:
    T*    Data;
    UPInt Size;
    UPInt Policy;
    void  Resize(UPInt newSize);
};

template<class T, int Id = 2>
class ArrayLH : public ArrayData<T, AllocatorLH<T, Id>, ArrayDefaultPolicy>
{
};

template<class T>
class Array
{
public:
    T*    Data;
    UPInt Size;
    UPInt Policy;
    UPInt GetSize() const { return Size; }
};

namespace GFx {

enum TagType
{
    Tag_EndFrame = 1,
    Tag_SWF_TagTableEnd = 92,
    Tag_GFX_TagTableBegin = 1000,
    Tag_GFX_TagTableEnd   = 1010
};

struct TagInfo
{
    TagType TagType;
    int     TagOffset;
    int     TagLength;
    int     TagDataOffset;
};

class Stream;

template<class Derived>
class LogBase
{
public:
    void LogParse(const char* pfmt, ...) const;
    void LogWarning(const char* pfmt, ...) const;
};

class Stream : public LogBase<Stream>
{
public:
    char   pad[0x4c];
    int    Pos;
    int    DataSize;
    int    FilePos;

    int     Tell() { return FilePos - DataSize + Pos; }
    TagType OpenTag(TagInfo* ptagInfo);
    void    CloseTag();
};

class ExecuteTag;
class ProgressHandler
{
public:
    struct TagInfo
    {
        String  FileUrl;
        int     TagType;
        int     TagOffset;
        int     TagLength;
        int     TagDataOffset;

        TagInfo(const String& fileUrl, int tagType, int tagOffset, int tagLength, int tagDataOffset)
            : FileUrl(fileUrl), TagType(tagType), TagOffset(tagOffset),
              TagLength(tagLength), TagDataOffset(tagDataOffset) {}
    };
    virtual void Slot0();
    virtual void Slot1();
    virtual void LoadTagUpdate(const TagInfo& info, bool calledFromDefSprite);
};

template<class C>
class Ptr
{
public:
    C* pObject;
    C* operator -> () const { return pObject; }
    operator C* () const { return pObject; }
};

class LoadStates
{
public:
    char pad[0x28];
    Ptr<ProgressHandler> pProgressHandler;
};

class LoadProcess;
typedef void (*LoaderFunction)(LoadProcess* p, const GFx::TagInfo& tagInfo);

extern LoaderFunction Scaleform_GFx_SWF_TagLoaderTable[];
extern LoaderFunction Scaleform_GFx_GFx_GFX_TagLoaderTable[];

class MovieDefImpl
{
public:
    enum BindStateType { BS_Canceled = 3 };
    class BindTaskData
    {
    public:
        void Scaleform_GFx_MovieDefImpl_BindTaskData_SetBindState(unsigned state);
        void SetBindState(unsigned state) { Scaleform_GFx_MovieDefImpl_BindTaskData_SetBindState(state); }
    };
};

class MovieBindProcess
{
public:
    char pad[0x38];
    MovieDefImpl::BindTaskData* pBindData;

    MovieDefImpl::BindStateType BindNextFrame();
    void SetBindState(unsigned state)
    {
        if (pBindData)
            pBindData->SetBindState(state);
    }
};

class TimelineDef
{
public:
    struct Frame { char pad[8]; };
};

class LoadUpdateSync
{
public:
    char pad[0x38];
    WaitCondition WaitCond;
    void UpdateNotify() { WaitCond.NotifyAll(); }
};

class MovieDataDef
{
public:
    enum MovieLoadState
    {
        LS_LoadingFrames = 1,
        LS_LoadFinished  = 2,
        LS_LoadCanceled  = 3
    };

    class LoadTaskData;
};

struct SWFProcessInfo
{
    Stream   Stream_;
    char     pad[0x2c4 - 0x50 - 0x58];
    UInt32   FileEndPos;
};

class LoadProcess
{
public:
    enum LoadStateType { LS_LoadingRoot = 0, LS_LoadingSprite = 1 };

    char            pad0[0x18];
    LoadStates*     pLoadStates;
    char            pad1[0x50 - 0x20];
    SWFProcessInfo  ProcessInfo;
    char            pad3[0x3b8 - 0x2c8];
    LoadStateType   LoadState;
    char            pad4[0x3c8 - 0x3bc];
    Array<ExecuteTag*> FrameTags[2];
    Array<ExecuteTag*> InitActionTags;
    char            pad5[0x418 - 0x410];
    Stream*         pAltStream;

    Stream*  GetStream() { return !pAltStream ? &ProcessInfo.Stream_ : pAltStream; }
    const SWFProcessInfo& GetProcessInfo() const { return ProcessInfo; }
    void     CleanupFrameTags();
    inline bool FrameTagsAvailable() const
    {
        return (FrameTags[LoadState].GetSize() > 0) ||
               ((LoadState == LS_LoadingRoot) && (InitActionTags.GetSize() > 0));
    }
    void ReportProgress(const String& fileURL, const GFx::TagInfo& tagInfo, bool calledFromDefSprite)
    {
        if (pLoadStates->pProgressHandler)
            pLoadStates->pProgressHandler->LoadTagUpdate(
                ProgressHandler::TagInfo(fileURL, tagInfo.TagType, tagInfo.TagOffset,
                                         tagInfo.TagLength, tagInfo.TagDataOffset),
                calledFromDefSprite);
    }
};

class MovieDataDef::LoadTaskData
{
public:
    char                pad0[0x48];
    String              FileURL;
    UInt32              FileLength;
    char                pad1[0x70 - 0x54];
    float               FPS;
    UInt32              FrameCount;
    char                pad2[0xe8 - 0x78];
    UInt32              LoadingFrame;
    volatile bool       LoadingCanceled;
    char                pad3[0xf0 - 0xed];
    UInt32              TagCount;
    char                pad4[0xf8 - 0xf4];
    LoadUpdateSync*     pFrameUpdate;
    char                pad5[0x190 - 0x100];
    Lock                PlaylistLock;

    ArrayLH<TimelineDef::Frame> Playlist;
    ArrayLH<TimelineDef::Frame> InitActionList;

    void Read(LoadProcess* plp, MovieBindProcess* pbp);
    bool FinishLoadingFrame(LoadProcess* plp, bool finished);
    void UpdateLoadState(unsigned loadingFrame, MovieDataDef::MovieLoadState state);

};

static inline bool GetTagLoader(unsigned tagType, LoaderFunction* plf)
{
    if (tagType < Tag_SWF_TagTableEnd)
        *plf = Scaleform_GFx_SWF_TagLoaderTable[tagType];
    else if ((tagType >= Tag_GFX_TagTableBegin) && (tagType < Tag_GFX_TagTableEnd))
        *plf = Scaleform_GFx_GFx_GFX_TagLoaderTable[tagType - Tag_GFX_TagTableBegin];
    else
        *plf = 0;
    return (*plf) ? 1 : 0;
}

void MovieDataDef::LoadTaskData::Read(LoadProcess* plp, MovieBindProcess* pbp)
{
    Stream& stream = *plp->GetStream();

    {
        Lock::Locker lock(&PlaylistLock);
        Playlist.Resize(FrameCount);
        InitActionList.Resize(FrameCount);
    }

    stream.LogParse("Note: SWF Frame Rate = %f, Frames = %d\n", FPS, FrameCount);

    TagCount = 0;

    int  tagLoadedBytes = 0;
    bool notifyNeeded   = false;
    int  loadUpdateIncrement = (FileLength / 30);
    if (loadUpdateIncrement < 1024*8)
        loadUpdateIncrement = 1024*8;

    const SWFProcessInfo& pi = plp->GetProcessInfo();

    while ((UInt32) stream.Tell() < pi.FileEndPos)
    {
        if (LoadingCanceled)
        {
            plp->CleanupFrameTags();
            if (pbp)
                pbp->SetBindState(MovieDefImpl::BS_Canceled);
            UpdateLoadState(LoadingFrame, LS_LoadCanceled);
            return;
        }

        GFx::TagInfo tagInfo;
        TagType tagType = stream.OpenTag(&tagInfo);

        tagLoadedBytes += tagInfo.TagLength;

        if (notifyNeeded &&
            ((LoadingFrame == 1) ||
             (tagLoadedBytes > loadUpdateIncrement) ||
             (tagInfo.TagLength > 1024*8)))
        {
            pFrameUpdate->UpdateNotify();
            notifyNeeded     = false;
            tagLoadedBytes   = 0;
        }

        plp->ReportProgress(FileURL, tagInfo, false);

        LoaderFunction lf = 0;

        if (tagType == Tag_EndFrame)
        {
        }
        else if (GetTagLoader(tagType, &lf))
        {
            (*lf)(plp, tagInfo);
        }
        else
        {
            stream.LogParse("*** no tag loader for type %d\n", tagType);
        }

        stream.CloseTag();
        TagCount++;

        if (tagType == Tag_EndFrame)
        {
            if (!FinishLoadingFrame(plp, false))
            {
                return;
            }

            notifyNeeded = true;

            stream.LogParse("  ShowFrame\n");

            if (pbp)
            {
                pbp->BindNextFrame();
            }
        }

        else if (tagType == 0)
        {
            if ((unsigned)stream.Tell() != pi.FileEndPos)
            {
                stream.LogWarning("Loader - Stream-end tag hit, but not at the "
                                  "end of the file yet; stopping for safety");
                break;
            }
        }
    }

    if (plp->FrameTagsAvailable())
    {
        FinishLoadingFrame(plp, true);

        if (pbp)
            pbp->BindNextFrame();
    }
    else
    {
        UpdateLoadState(LoadingFrame, LS_LoadFinished);
    }
}

}}
