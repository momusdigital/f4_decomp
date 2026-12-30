// Functions of bsresource/BSResourceArchive2 in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include <stdint.h>
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <string.h>
#include "shared/BSStaticStringT.h"

// @f4 0x141b6f6c0  bsresource/BSResourceArchive2.cpp:1113
namespace ns_BSResource_Archive2_Register {
// The thread's current memory context id (thread-local, +0x9c0 in the TLS block; no symbol in the map).
extern __declspec(thread) unsigned etMemContextS;

struct BSMemoryContextScope {
    explicit BSMemoryContextScope(unsigned auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~BSMemoryContextScope() { etMemContextS = uiPrevious; }
    unsigned uiPrevious;
};

// The kit's BSFixedString is data only, so its constructor, destructor and QString are called by address.
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* self, const char* apString);  // BSFixedString::BSFixedString(const char*)
extern void BSFixedString_dtor(BSFixedString* self);                                   // BSFixedString::~BSFixedString
extern const char* BSFixedString_QString(const BSFixedString* self);                      // BSFixedString::QString


namespace FilePathUtilities {
bool SplitPath(const char* apFilePath, BSStaticStringT<260>& arsDirName, BSStaticStringT<260>& arsFileName);
}

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr)
    {
        if (pPtr)
            pPtr->IncRef();
    }
    BSTSmartPointer(BSTSmartPointer&& arOther) : pPtr(arOther.pPtr) { arOther.pPtr = 0; }
    ~BSTSmartPointer()
    {
        if (pPtr)
            pPtr->DecRef();
    }
    void swap(BSTSmartPointer& arOther)
    {
        if (pPtr != arOther.pPtr) {
            T* pOld = pPtr;
            pPtr = arOther.pPtr;
            arOther.pPtr = pOld;
        }
    }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

namespace BSResource {

enum ErrorCode { EC_NONE = 0, EC_UNSUPPORTED = 8 };

struct ID {
    ID(const char* apName);  // 0x141b6f0e0

    unsigned uiFile;
    unsigned uiExt;
    unsigned uiDir;
};

class StreamBase {
public:
    virtual ~StreamBase();
    virtual ErrorCode DoOpen();
    virtual void DoClose();
    virtual unsigned __int64 DoGetKey() const;
    virtual ErrorCode DoGetInfo(void* arInfo);

    void Close();  // 0x14002e780
    void SetFlags(unsigned auiFlags)
    {
        unsigned uiOld;
        do {
            uiOld = uiFlags;
        } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&uiFlags), uiOld | auiFlags, uiOld) != uiOld);
    }
    // __forceinline: the game has Open inline at both call sites; plain inline leaves the second one a call
    __forceinline ErrorCode Open()
    {
        SetFlags(8);
        return DoOpen();
    }
    void IncRef()
    {
        unsigned uiValue = uiFlags;
        unsigned uiPrevious;
        do {
            uiPrevious = uiValue;
            uiValue = _InterlockedCompareExchange(reinterpret_cast<long*>(&uiFlags), uiPrevious + 0x1000, uiPrevious);
        } while (uiValue != uiPrevious);
    }
    void DecRef()
    {
        unsigned uiValue = uiFlags;
        unsigned uiPrevious;
        unsigned uiNext;
        do {
            uiPrevious = uiValue;
            uiNext = uiPrevious - 0x1000;
            uiValue = _InterlockedCompareExchange(reinterpret_cast<long*>(&uiFlags), uiNext, uiPrevious);
        } while (uiValue != uiPrevious);
        if (!(uiNext & 0xfffff000))
            delete this;
    }

    unsigned uiTotalSize;  // 0x08
    unsigned uiFlags;      // 0x0c
};

class Stream : public StreamBase {
public:
    virtual void DoClone(void* arspStream) const;
    virtual ErrorCode DoRead(void* apBuffer, unsigned __int64 aBytes, unsigned __int64& arRead) const;
    virtual ErrorCode DoReadAt(void* apBuffer, unsigned __int64 aBytes, unsigned __int64 aOffset, unsigned __int64& arRead) const;

    ErrorCode Read(void* apBuffer, unsigned __int64 aBytes, unsigned __int64& arRead) const
    {
        return (uiFlags & 1) ? EC_UNSUPPORTED : DoRead(apBuffer, aBytes, arRead);
    }
    ErrorCode ReadAt(void* apBuffer, unsigned __int64 aBytes, unsigned __int64 aOffset, unsigned __int64& arRead) const
    {
        return (uiFlags & 1) ? EC_UNSUPPORTED : DoReadAt(apBuffer, aBytes, aOffset, arRead);
    }
};

typedef BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount> StreamPtr;

class Location {
public:
    virtual ~Location();
    virtual ErrorCode DoMount();
    virtual void DoUnmount();
    virtual ErrorCode DoCreateStream(const char* apName, StreamPtr& arspStream, Location*& arpLocation, bool abWritable, void* apInfo);
};

class ArchiveFoundStreamCB {
public:
    virtual ~ArchiveFoundStreamCB();
    virtual void FoundStream(const char* apDir, const char* apFile, const ID& arID);
};

class MemoryFileLocation {
public:
    bool Install(const ID& arID, const BSFixedString& arName, const StreamPtr& arspSource);  // 0x141b8d010
    ErrorCode CreateStream(const ID& arID, StreamPtr& arspStream);                            // 0x141b8d290
};

struct ArchiveRegisteredEvent {
    ArchiveRegisteredEvent(const char* apName, const StreamPtr& arspStream);  // 0x141b7ce90
    ~ArchiveRegisteredEvent();                                                 // 0x141b7cee0

    const char* pName;
    StreamPtr spStream;
};

namespace Archive2 {

struct Header {
    unsigned uiMagic;                       // 0x00
    unsigned uiVersion;                     // 0x04
    unsigned uiType;                        // 0x08
    unsigned uiFileCount;                   // 0x0c
    unsigned __int64 uiStringTableOffset;   // 0x10
};

class DataReader {
public:
    struct DataLoader {
        DataLoader() : Buffer(0x100000, 8), InitialPosition(0), Position(0), IOBufferPos(0), IOBufferEnd(0) {}
        DataLoader(unsigned __int64 aOffset)
            : Buffer(0x100000, 8), InitialPosition(aOffset), Position(aOffset), IOBufferPos(0), IOBufferEnd(0)
        {
        }

        ErrorCode FillBuffer(const StreamPtr& arspStream)
        {
            unsigned __int64 uiRead = 0;
            ErrorCode eResult = arspStream->ReadAt(Buffer.pPtr, 0x100000, Position, uiRead);
            IOBufferPos = 0;
            IOBufferEnd = uiRead;
            Position += uiRead;
            return eResult;
        }
        // DataLoader::GetData (0x141b78970): the game has it inline where the size is a constant
        ErrorCode GetDataInline(const StreamPtr& arspStream, void* apData, unsigned __int64 aSize)
        {
            char* pDest = static_cast<char*>(apData);
            ErrorCode eResult = EC_NONE;
            unsigned __int64 uiLeft = aSize;
            while (uiLeft && !eResult) {
                if (IOBufferPos == IOBufferEnd) {
                    eResult = FillBuffer(arspStream);
                } else {
                    unsigned __int64 uiCopy = IOBufferEnd - IOBufferPos;
                    if (uiLeft < uiCopy)
                        uiCopy = uiLeft;
                    memcpy_s(pDest, uiLeft, static_cast<char*>(Buffer.pPtr) + IOBufferPos, uiCopy);
                    IOBufferPos += uiCopy;
                    uiLeft -= uiCopy;
                    pDest += uiCopy;
                }
            }
            return eResult;
        }

        MemoryManager::AutoScrapBuffer Buffer;   // 0x00
        StreamPtr spStream;                      // 0x08
        unsigned __int64 InitialPosition;        // 0x10
        unsigned __int64 Position;               // 0x18
        unsigned __int64 IOBufferPos;            // 0x20
        unsigned __int64 IOBufferEnd;            // 0x28
    };

    struct StringLoader : DataLoader {
        StringLoader(const StreamPtr& arspStream, unsigned __int64 aOffset, unsigned auiCount)
            : DataLoader(aOffset), TotalStrings(auiCount), NextStringIndex(0)
        {
            LoadNext(arspStream);
        }
        void Reset(const StreamPtr& arspStream)
        {
            Position = InitialPosition;
            IOBufferPos = IOBufferEnd;
            NextStringIndex = 0;
            CurrentStringLength = 0;
            LoadNext(arspStream);
        }
        void LoadNext(const StreamPtr& arspStream)
        {
            if (NextStringIndex < TotalStrings) {
                if (GetDataInline(arspStream, &CurrentStringLength, sizeof(CurrentStringLength)) ||
                    BSResource_Archive2_DataReader_DataLoader_GetData(this, arspStream, CurrentString, CurrentStringLength))
                    CurrentStringLength = 0;
                ++NextStringIndex;
            } else {
                CurrentStringLength = 0;
            }
            CurrentString[CurrentStringLength] = 0;
        }

        char CurrentString[260];              // 0x30
        unsigned TotalStrings;                // 0x134
        unsigned NextStringIndex;             // 0x138
        unsigned short CurrentStringLength;   // 0x13c
    };

    DataReader(const StreamPtr& arspStream, DataLoader* apDataLoader, StringLoader* apStringLoader, unsigned auiTotalFiles)
        : spStream(arspStream), pDataLoader(apDataLoader), pStringLoader(apStringLoader), uiTotalFiles(auiTotalFiles)
    {
    }
    DataReader(DataReader&& arOther)
        : spStream(static_cast<StreamPtr&&>(arOther.spStream)), pDataLoader(arOther.pDataLoader),
          pStringLoader(arOther.pStringLoader), uiTotalFiles(arOther.uiTotalFiles)
    {
    }

    StreamPtr spStream;            // 0x00
    DataLoader* pDataLoader;       // 0x08
    StringLoader* pStringLoader;   // 0x10
    unsigned uiTotalFiles;         // 0x18

    // DataLoader::GetData, out of line (callees.h spelling)
    friend ErrorCode BSResource_Archive2_DataReader_DataLoader_GetData(DataLoader* self, const StreamPtr& arspStream, void* apData, unsigned __int64 aSize);
};
ErrorCode BSResource_Archive2_DataReader_DataLoader_GetData(DataReader::DataLoader* self, const StreamPtr& arspStream, void* apData, unsigned __int64 aSize);

class RegisteredEvent : public DataReader {
public:
    RegisteredEvent(const char* apName, unsigned auiType, unsigned auiFileCount, DataReader&& arReader)
        : DataReader(static_cast<DataReader&&>(arReader)), NameID(apName), pName(apName), uiType(auiType),
          uiFileCount(auiFileCount)
    {
    }

    ID NameID;              // 0x20
    const char* pName;      // 0x30
    unsigned uiType;        // 0x38
    unsigned uiFileCount;   // 0x3c
};

class Manager {
public:
    ErrorCode RegisterBSA(const StreamPtr& arspStream, const ID& aNameID, ArchiveFoundStreamCB* apCB);  // 0x141b7a7b0

    char managerState[0x1c68];
    char RegisteredEventSource[0x58];          // 0x1c68  BSTEventSource<Archive2::RegisteredEvent>
    char ArchiveRegisteredEventSource[0x108];  // 0x1cc0  BSTEventSource<ArchiveRegisteredEvent>
    char MemoryFileNames[0x48];                // 0x1dc8  BSTSet<BSFixedString>
    MemoryFileLocation MemoryFiles;            // 0x1e10
};

extern Manager* BSTSingletonSDMBase_pinstanceS_Archive2;

// BSTSet<BSFixedString>::GetIsElement
extern bool BSTSetBase_GetIsElement_BSFixedString(void* self, const BSFixedString& arElem);
// BSTEventSource<Archive2::RegisteredEvent>::Notify
extern void BSTEventSource_BSResource_Archive2_RegisteredEvent_Notify(void* self, const RegisteredEvent& arEvent);
// BSTEventSource<ArchiveRegisteredEvent>::Notify
extern void BSTEventSource_BSResource_ArchiveRegisteredEvent_Notify(void* self, const ArchiveRegisteredEvent& arEvent);

// src: PC_PDB_2019 0x141b6f6c0
void Register(const char* apNameText, Location* apStart, ArchiveFoundStreamCB* apCB)
{
    if (apNameText && *apNameText) {
        BSMemoryContextScope memoryContext(9);
        StreamPtr spstream;
        Location* plocation = 0;
        if (apStart->DoCreateStream(apNameText, spstream, plocation, false, 0) == EC_NONE && spstream->Open() == EC_NONE) {
            BSFixedString Name;
            BSFixedString_ctor_char(&Name, apNameText);
            ID nameid(BSFixedString_QString(&Name));
            Manager* pmanager = BSTSingletonSDMBase_pinstanceS_Archive2;
            if (BSTSetBase_GetIsElement_BSFixedString(pmanager->MemoryFileNames, Name) && pmanager->MemoryFiles.Install(nameid, Name, spstream)) {
                StreamPtr spmemoryStream;
                if (pmanager->MemoryFiles.CreateStream(nameid, spmemoryStream) == EC_NONE &&
                    spmemoryStream->Open() == EC_NONE) {
                    spstream->Close();
                    spstream.swap(spmemoryStream);
                }
            }
            unsigned magic = 0;
            unsigned __int64 nread = 0;
            if (spstream->Read(&magic, sizeof(magic), nread) == EC_NONE) {
                if (magic == 0x58445442) {
                    DataReader::DataLoader dloader;
                    if (dloader.FillBuffer(spstream) == EC_NONE) {
                        Header hdr;
                        if (dloader.GetDataInline(spstream, &hdr, sizeof(hdr)) == EC_NONE && hdr.uiVersion <= 1) {
                            dloader.InitialPosition = dloader.Position;
                            if (hdr.uiStringTableOffset && hdr.uiStringTableOffset < spstream->uiTotalSize) {
                                DataReader::StringLoader sloader(spstream, hdr.uiStringTableOffset, hdr.uiFileCount);
                                RegisteredEvent ev(apNameText, hdr.uiType, hdr.uiFileCount,
                                    DataReader(spstream, &dloader, &sloader, hdr.uiFileCount));
                                BSTEventSource_BSResource_Archive2_RegisteredEvent_Notify(pmanager->RegisteredEventSource, ev);
                                if (apCB) {
                                    BSStaticStringT<260> dir;
                                    BSStaticStringT<260> file;
                                    sloader.Reset(spstream);
                                    for (unsigned i = 0; i < sloader.TotalStrings; ++i) {
                                        FilePathUtilities::SplitPath(sloader.CurrentString, dir, file);
                                        apCB->FoundStream(dir.c_str(), file.c_str(), ID(sloader.CurrentString));
                                        sloader.LoadNext(spstream);
                                    }
                                }
                            } else {
                                RegisteredEvent ev(apNameText, hdr.uiType, hdr.uiFileCount,
                                    DataReader(spstream, &dloader, 0, hdr.uiFileCount));
                                BSTEventSource_BSResource_Archive2_RegisteredEvent_Notify(pmanager->RegisteredEventSource, ev);
                            }
                        }
                    }
                } else if (magic == 0x415342) {
                    pmanager->RegisterBSA(spstream, nameid, apCB);
                    BSTEventSource_BSResource_ArchiveRegisteredEvent_Notify(pmanager->ArchiveRegisteredEventSource, ArchiveRegisteredEvent(apNameText, spstream));
                }
            }
            BSFixedString_dtor(&Name);
        }
    }
}

}  // namespace Archive2
}  // namespace BSResource
}   // namespace ns_BSResource_Archive2_Register

// @f4 0x141b709d0  bsresource/BSResourceArchive2.cpp:1879
namespace ns_BSResource_Archive2_ReaderStream_DoCreateAsync {
struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
    T* ptr;
    BSTSmartPointer() : ptr(0) {}
    BSTSmartPointer(const BSTSmartPointer& rhs) : ptr(rhs.ptr) {
        if (rhs.ptr) rhs.ptr->IncRef();
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& rhs) {
        if (ptr != rhs.ptr) {
            T* old = ptr;
            ptr = rhs.ptr;
            if (ptr) ptr->IncRef();
            if (old) old->DecRef();
        }
        return *this;
    }
    ~BSTSmartPointer() { if (ptr) ptr->DecRef(); }
    __forceinline void reset() {
        if (ptr) {
            BSTSmartPointer old;
            old.ptr = ptr;
            ptr = 0;
        }
    }
    const BSTSmartPointer& operator=(T*);
};
extern void BSFixedString_ctor_2(BSFixedString*, const BSFixedString&);
namespace BSResource {
enum ErrorCode { EC_UNSUPPORTED = 8 };
class AsyncStream;
typedef BSTSmartPointer<AsyncStream> AsyncPtr;
class StreamBase {
public:
    virtual ~StreamBase();
    virtual ErrorCode DoOpen();
    virtual void DoClose();
    virtual unsigned long long DoGetKey() const;
    virtual ErrorCode DoGetInfo(void*);
    unsigned uiTotalSize;
    long uiFlags;
    StreamBase(unsigned size) : uiTotalSize(size), uiFlags(0) {}
    void IncRef() {
        long value = uiFlags, old;
        do {
            old = value;
            value = _InterlockedCompareExchange(&uiFlags, old + 0x1000, old);
        } while (value != old);
    }
    void DecRef() {
        long value = uiFlags, old, next;
        do {
            old = value;
            next = old - 0x1000;
            value = _InterlockedCompareExchange(&uiFlags, next, old);
        } while (value != old);
        if (!(next & 0xfffff000)) delete this;
    }
};
class __declspec(novtable) AsyncStream : public StreamBase {
public:
    virtual void DoClone(AsyncPtr&) const;
    unsigned uiMinPacketSize;
    AsyncStream(unsigned size, unsigned minPacketSize) : StreamBase(size), uiMinPacketSize(minPacketSize) {}
};
namespace SDirectory2 {
struct ArchiveTable {
    char directory[0x830];
    AsyncPtr asyncDataFiles[256];
    char otherStreams[0x1c30 - 0x1030];
    unsigned dataFileCount;
    char directoryState[0x24];
    BSReadWriteLock lock;
};
struct Cursor {
    struct PagePtr { void* pager; void* page; };
    PagePtr Pages[16];
    unsigned Positions[16];
    unsigned uiDepth;
    char searchState[0x2c];
    ArchiveTable* pPager;
    void Clear() {
        unsigned depth = uiDepth;
        if (depth) {
            --depth;
            do {
                Pages[depth].page = 0;
                Positions[depth] = 0;
            } while (depth--);
            uiDepth = 0;
        }
    }
};
class ThreadCursor { public: Cursor* GetCursor(); };
}
extern SDirectory2::ThreadCursor* BSTSingletonSDMBase_pinstanceS_SDirectory2;
namespace Archive2 {
class AsyncReaderStream : public AsyncStream {
public:
    virtual ~AsyncReaderStream();
    AsyncPtr spSource;
    struct PacketAlignedBuffer;
    unsigned long long StartOffset;
    PacketAlignedBuffer* pCurrentBuffer;
    BSFixedString Name;
    static void* operator new(size_t bytes) throw() {
        return MemoryManager::Instance().Allocate(bytes, 0, false);
    }
    AsyncReaderStream(const AsyncPtr& root, unsigned long long offset, unsigned size, const BSFixedString& name)
        : AsyncStream(size, root.ptr->uiMinPacketSize), spSource(root), StartOffset(offset), pCurrentBuffer(0) {
        BSFixedString_ctor_2(&Name, name);
    }
};
class ReaderStream : public StreamBase {
    void* spSource;
    void* pStandardCtx;
    unsigned long long StartOffset;
    BSFixedString Name;
    unsigned CurrentRelativeOffset, CompressedSize, UncompressedSize, Flags;
    virtual ErrorCode DoCreateAsync(AsyncPtr& arspResult) const;
};
// src: PC_PDB_2019 0x141b709d0
ErrorCode ReaderStream::DoCreateAsync(AsyncPtr& arspResult) const
{
    if (!CompressedSize && UncompressedSize > 0) {
        AsyncPtr spasyncRoot;
        AsyncPtr source;
        SDirectory2::Cursor* cursor = BSTSingletonSDMBase_pinstanceS_SDirectory2->GetCursor();
        cursor->pPager->lock.LockForRead();
        unsigned index = static_cast<unsigned char>(Flags);
        if (index < cursor->pPager->dataFileCount)
            source = cursor->pPager->asyncDataFiles[index];
        cursor->Clear();
        cursor->pPager->lock.UnlockRead();
        source.ptr->DoClone(spasyncRoot);
        if (spasyncRoot.ptr)
            arspResult = new AsyncReaderStream(spasyncRoot, StartOffset, UncompressedSize, Name);
        else
            arspResult.reset();
    } else {
        arspResult.reset();
    }
    return EC_UNSUPPORTED;
}
}
}
}   // namespace ns_BSResource_Archive2_ReaderStream_DoCreateAsync
