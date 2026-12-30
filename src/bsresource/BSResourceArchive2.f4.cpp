// Functions of bsresource/BSResourceArchive2 in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include <stdint.h>
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <string.h>
#include "BSTEventSink.h"
#include "BSReadWriteLock.h"
#include <new>
#include <type_traits>
#include "BSTArray.h"
#include <cstdint>
#include <cstring>
#include "BSSpinLock.h"
#include "shared/BSTSmallIndexScatterTableUtil.h"
#include "BSTEventSource.h"
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "shared/BSTArrayIterator.h"
#include "shared/BSTSetKeyValuePolicy.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "types/ScrapHeap.h"
#include "types/BSTObjectArenaScrapAlloc.h"

// @f4 0x141b6f390  bsresource/BSResourceArchive2.cpp:2394
namespace ns_BSResource_RegisterArchiveRegisteredEventSink {
// src: PC_PDB_2019 0x141b6f390
extern __declspec(thread) int32_t etMemContextS;
struct MemoryContextScope {
    MemoryContextScope(int32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    int32_t saved;
};
namespace BSResource { struct ArchiveRegisteredEvent; }
template <class T> class BSTEventSource {
public:
    void RegisterSink(BSTEventSink<T>* apSink);
};
struct ArchiveManager {
    uint8_t pad[0x1cc0];
    BSTEventSource<BSResource::ArchiveRegisteredEvent> source;
};
extern ArchiveManager* BSTSingletonSDMBase_pinstanceS_Archive2;
namespace BSResource {
void RegisterArchiveRegisteredEventSink(BSTEventSink<ArchiveRegisteredEvent>* apSink)
{
    MemoryContextScope scope(9);
    BSTSingletonSDMBase_pinstanceS_Archive2->source.RegisterSink(apSink);
}
}
}   // namespace ns_BSResource_RegisterArchiveRegisteredEventSink

// @f4 0x141b703c0  bsresource/BSResourceArchive2.cpp:1440
namespace ns_BSResource_Archive2_ReaderStream_ctor_BSTSmartPointer {
namespace BSResource {
class StreamBase
{
public:
    unsigned int uiTotalSize, uiFlags;
    StreamBase(unsigned int totalSize) : uiTotalSize(totalSize), uiFlags(0) {}
    virtual ~StreamBase();
    void IncRefCount()
    {
        long old = static_cast<long>(uiFlags), before;
        do { before=old;old=_InterlockedCompareExchange(reinterpret_cast<long*>(&uiFlags),before+0x1000,before); } while(old!=before);
    }
};
class Stream : public StreamBase { public: Stream(unsigned int totalSize) : StreamBase(totalSize) {} virtual ~Stream(); };
}
struct BSTSmartPointerIntrusiveRefCount {};
template<class T,class Policy> class BSTSmartPointer
{
public:
    T* pPtr;
    BSTSmartPointer(const BSTSmartPointer& other) : pPtr(other.pPtr) {if(other.pPtr)other.pPtr->IncRefCount();}
};
namespace BSResource { namespace Archive2 {
class ReaderStream : public Stream
{
    struct StandardContext;
    struct PlatformContext;
    BSTSmartPointer<Stream,BSTSmartPointerIntrusiveRefCount> spSource;
    union {StandardContext* pStandardCtx;PlatformContext* pPlatformCtx;};
    const unsigned __int64 StartOffset;
    BSFixedString Name;
    unsigned int CurrentRelativeOffset, CompressedSize, UncompressedSize, Flags;
public:
    ReaderStream(const BSTSmartPointer<Stream,BSTSmartPointerIntrusiveRefCount>& arspSource,unsigned __int64 aStartOffset,unsigned int aCompressedSize,unsigned int aUncompressedSize,const BSFixedString& arName,bool abPlatformStream,bool abEmbeddedName,unsigned char aDataFileIndex);
    virtual ~ReaderStream();
};
// src: PC_PDB_2019 0x141b703c0
ReaderStream::ReaderStream(const BSTSmartPointer<Stream,BSTSmartPointerIntrusiveRefCount>& arspSource,unsigned __int64 aStartOffset,unsigned int aCompressedSize,unsigned int aUncompressedSize,const BSFixedString& arName,bool abPlatformStream,bool abEmbeddedName,unsigned char aDataFileIndex)
    : Stream(aUncompressedSize ? aUncompressedSize : aCompressedSize), spSource(arspSource), pStandardCtx(0), StartOffset(aStartOffset), Name(arName), CurrentRelativeOffset(0), CompressedSize(aCompressedSize), UncompressedSize(aUncompressedSize)
{
    Flags=(aCompressedSize ? (abPlatformStream ? 0x200 : 0x100) : 0) | (abEmbeddedName ? 0x2000 : 0) | aDataFileIndex;
}
}}
}   // namespace ns_BSResource_Archive2_ReaderStream_ctor_BSTSmartPointer

// @f4 0x141b71170  bsresource/BSResourceArchive2.cpp:1925
namespace ns_BSResource_Archive2_IterateArchivePathStrings {
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy> class BSTSmartPointer {
public:
  T *ptr;
  BSTSmartPointer() : ptr(0) {}
  ~BSTSmartPointer() {
    if (ptr)
      ptr->release();
  }
  T *operator->() const { return ptr; }
};
namespace BSResource {
class Stream {
public:
  virtual ~Stream();
  virtual unsigned DoOpen();
  virtual void DoClose();
  virtual void DoClone();
  virtual void DoGetKey();
  virtual void DoGetInfo();
  virtual unsigned DoRead(void *, size_t, size_t &);
  virtual unsigned DoReadAt(void *, size_t, size_t, size_t &);
  unsigned totalSize;
  long flags;
  unsigned ReadAt(void *out, size_t size, size_t offset, size_t &actual) {
    return (flags & 1) ? 8 : DoReadAt(out, size, offset, actual);
  }
  void release() {
    long value = flags, next, previous;
    do {
      previous = value;
      next = previous - 0x1000;
      value = _InterlockedCompareExchange(&flags, next, previous);
    } while (value != previous);
    if (!(next & 0xfffff000))
      delete this;
  }
};
typedef BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount> StreamPtr;
namespace Archive2 {
class IPathStringIterator {
public:
  virtual void operator()(const char *) const = 0;
};
struct ScrapBuffer {
  void *pPtr;
  ScrapBuffer() {}
  ScrapBuffer(size_t size, size_t alignment) { MemoryManager_AutoScrapBuffer_ctor_uint64(size, alignment); }
  void MemoryManager_AutoScrapBuffer_ctor_uint64(size_t, size_t);
  void MemoryManager_AutoScrapBuffer_dtor();
  ~ScrapBuffer() { MemoryManager_AutoScrapBuffer_dtor(); }
};
struct Header {
  unsigned magic, version, format, numFiles;
  size_t stringTableOffset;
};
struct FolderRecord {
  size_t hash;
  unsigned fileCount, offset;
};
struct ArchiveDirectory {
  unsigned signature, version, offset, flags, folderCount, fileCount,
      folderNameSize, fileNameSize;
  unsigned short archiveType, reserved;
  void *owner;
  ScrapBuffer folders, names;
  FolderRecord *folderList;
  const char *folderNames, *fileNames, *fileRecords;
  unsigned result;
  void BSResource_Archive2_BSALoader_ctor(const StreamPtr &, bool);
};
namespace DataReader {
struct StringLoader {
  ScrapBuffer Buffer;
  StreamPtr spStream;
  size_t InitialPosition, Position, IOBufferPos, IOBufferEnd;
  char CurrentString[260];
  unsigned TotalStrings, NextStringIndex;
  unsigned short CurrentStringLength;
  StringLoader(size_t offset, unsigned count)
      : Buffer(0x100000, 8), InitialPosition(offset), Position(offset),
        IOBufferPos(0), IOBufferEnd(0), TotalStrings(count),
        NextStringIndex(0) {}
  unsigned BSResource_Archive2_DataReader_DataLoader_GetData(const StreamPtr &, void *, size_t);
  unsigned NextString(const StreamPtr &);
};
} // namespace DataReader
// src: PC_PDB_2019 0x141b71170
void IterateArchivePathStrings(const StreamPtr &arspStream,
                               const IPathStringIterator &arFunctor) {
  unsigned magic = 0;
  size_t nread = 0;
  if (arspStream->ReadAt(&magic, sizeof(magic), 0, nread))
    return;
  if (magic == 0x58445442) {
    Header hdr;
    if (arspStream->ReadAt(&hdr, sizeof(hdr), 0, nread) || hdr.version > 1 ||
        !hdr.stringTableOffset ||
        hdr.stringTableOffset >= arspStream->totalSize)
      return;
    const size_t offset = hdr.stringTableOffset;
    const unsigned count = hdr.numFiles;
    DataReader::StringLoader sloader(offset, count);
    if (sloader.NextStringIndex < sloader.TotalStrings) {
      if (sloader.BSResource_Archive2_DataReader_DataLoader_GetData(arspStream, &sloader.CurrentStringLength,
                                sizeof(sloader.CurrentStringLength)) ||
          sloader.BSResource_Archive2_DataReader_DataLoader_GetData(arspStream, sloader.CurrentString,
                                sloader.CurrentStringLength))
        sloader.CurrentStringLength = 0;
      ++sloader.NextStringIndex;
    } else
      sloader.CurrentStringLength = 0;
    sloader.CurrentString[sloader.CurrentStringLength] = 0;
    for (unsigned i = 0; i < sloader.TotalStrings; ++i) {
      arFunctor(sloader.CurrentString);
      sloader.NextString(arspStream);
    }
  } else if (magic == 0x415342) {
    ArchiveDirectory bsa;
    bsa.BSResource_Archive2_BSALoader_ctor(arspStream, true);
    if (!bsa.result) {
      const char *folder = bsa.folderNames, *file = bsa.fileNames;
      for (unsigned i = 0; i < bsa.folderCount; ++i) {
        for (unsigned j = 0; j < bsa.folderList[i].fileCount; ++j) {
          char fullPath[259];
          strcpy_s(fullPath, sizeof(fullPath), folder);
          strcat_s(fullPath, sizeof(fullPath), "//");
          strcat_s(fullPath, sizeof(fullPath), file);
          arFunctor(fullPath);
          file += strlen(file) + 1;
        }
        folder += strlen(folder) + 1;
      }
    }
  }
}
} // namespace Archive2
} // namespace BSResource
}   // namespace ns_BSResource_Archive2_IterateArchivePathStrings

// @f4 0x141b717a0  bsresource/BSResourceArchive2.cpp:2109
namespace ns_BSResource_SDirectory2_Register_char {
// Source: disassembly of 0x141b717a0 (and its twin 0x141b718c0, the Entry constructor 0x141b74500) + PDB class layouts
// (Index, Entry, EntryHeader, Loose, CursorWithEntry, SDirectory2::Cursor, BPTree, NameTable) and PDB function facts
// (parameter / local names); callee names from the symbol map.

namespace BSStringPool {
    class Entry;
}


namespace BSResource {
class Location;
class Stream;
class AsyncStream;

// src: PC_PDB_2019 BSResource::ID (FileID base: uiFile, uiExt; uiDir)
struct FileID {
    uint32_t uiFile;   // 0x0
    uint32_t uiExt;    // 0x4
};

struct ID : public FileID {
    uint32_t uiDir;    // 0x8
};
}

template <class T>
struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 BSTSmartPointer (8 bytes: pPtr)
template <class T, template <class> class RefManager>
class BSTSmartPointer {
public:
    T* operator->() const { return pPtr; }
    T& operator*() const { return *pPtr; }

    T* pPtr;   // 0x0
};

namespace BSBTreeFile {
// src: PC_PDB_2019 BSBTreeFile::MemoryPager (4 bytes)
class MemoryPager {
public:
    uint32_t uiPageSize;   // 0x00
};

// src: PC_PDB_2019 BSBTreeFile::PageBasics / PGFSEDL (empty policy bases of the tree)
template <class Key, unsigned int PageSize>
struct PageBasics {
};

template <class Entry, class Key, unsigned int PageSize>
struct PGFSEDL : public PageBasics<Key, PageSize> {
    typedef Entry EntryType;   // src: reasoned (the tree's entry type)
};

template <class Pager, class Policy, unsigned int Depth>
class BPTree : public Policy {
public:
    // src: PC_PDB_2019 PagePtr (8 bytes: pIN / pLN / pV)
    class PagePtr {
    public:
        void* pV;
    };

    // src: PC_PDB_2019 Cursor
    struct Cursor {
        struct PageEntry {
            PagePtr pPage;          // 0x00
            uint64_t uiPageIndex;   // 0x08
        };

        PageEntry PageA[Depth];
        uint32_t uiPosA[Depth];
        uint32_t uiDepth;
    };

    bool CursorGoto(Cursor& arCursor, const BSResource::ID& arKey) const;
    bool CursorInsertAt(Cursor& arCursor, const typename Policy::EntryType& arEntry,
                        typename Policy::EntryType& arOld, bool abFound);

    Pager* pFPol;                // 0x00
    PagePtr pRoot;               // 0x08
    uint64_t uiRootPageIndex;    // 0x10
    uint32_t uiActive;           // 0x18
    uint32_t uiDepth;            // 0x1c
};
}


// src: PC_PDB_2019 type name of Index::NameTable
template <class Ptr, class Access>
struct BSTSmallIndexScatterTableTraits {
};

// src: PC_PDB_2019 BSTSmallIndexScatterTable<...> (32 bytes)
template <class Traits>
class BSTSmallIndexScatterTable;

template <class Ptr, class Access>
class BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<Ptr, Access> >
    : public BSTSmallIndexScatterTableUtil, public Access {
public:
    uint32_t* pTableA;     // 0x08
    uint32_t uiSize;       // 0x10
    uint32_t uiMask;       // 0x14
    uint32_t uiAvail;      // 0x18
    uint32_t uiLastFree;   // 0x1c
};

namespace BSResource {
namespace Archive2 {
struct RegisteredEvent;
struct ClearRegistryEvent;

class Index : public BSTEventSink<RegisteredEvent>, public BSTEventSink<ClearRegistryEvent> {
public:
    // src: PC_PDB_2019 BSResource::Archive2::Index::NameIDAccess (empty)
    struct NameIDAccess {
    };

    // src: PC_PDB_2019 BSResource::Archive2::Index::EntryHeader (16 bytes)
    struct EntryHeader {
        // src: reasoned (a new header: the name, no data file, no chunks, type 0)
        EntryHeader(const ID& arNameID) : NameID(arNameID), DataFileIndex(0), ChunkCount(0), ChunkOffsetOrType(0) {}

        ID NameID;                     // 0x00
        uint8_t DataFileIndex;         // 0x0c
        uint8_t ChunkCount;            // 0x0d
        uint16_t ChunkOffsetOrType;    // 0x0e
    };

    // src: PC_PDB_2019 BSResource::Archive2::Index::Loose (16 bytes)
    struct Loose {
        // src: reasoned (builds the loose-file payload from a name and its location)
        Loose(const BSFixedString& arNameText, Location* apLocation) : pLocation(apLocation), NameText(arNameText) {}
        // src: reasoned (move: takes the name, clears the source location)
        Loose(Loose&& arLoose) : pLocation(arLoose.pLocation), NameText(static_cast<BSFixedString&&>(arLoose.NameText))
        {
            arLoose.pLocation = 0;
        }

        Location* pLocation;      // 0x00
        BSFixedString NameText;   // 0x08
    };

    // src: PC_PDB_2019 BSResource::Archive2::Index::Entry (40 bytes); body from 0x141b74500
    class Entry : public EntryHeader {
    public:
        Entry(const ID& arNameID, Loose&& amLoose) : EntryHeader(arNameID)
        {
            new (Buffer) Loose(static_cast<Loose&&>(amLoose));
            StringName = reinterpret_cast<Loose*>(Buffer)->NameText;
        }
        // src: reasoned (type 0 = a loose file: the buffer holds a Loose)
        ~Entry()
        {
            if (ChunkOffsetOrType == 0)
                reinterpret_cast<Loose*>(Buffer)->~Loose();
        }
        const Entry& operator=(const Entry& arEntry);

        char Buffer[16];            // 0x10
        BSFixedString StringName;   // 0x20
    };

    // src: PC_PDB_2019 BSResource::Archive2::Index::Pager (base MemoryPager)
    class Pager : public BSBTreeFile::MemoryPager {
    };

    typedef BSBTreeFile::BPTree<Pager, BSBTreeFile::PGFSEDL<Entry, ID, 4096>, 16> Tree;   // src: reasoned (short name)

    // src: PC_PDB_2019 BSResource::Archive2::Index::CursorWithEntry (368 bytes)
    class CursorWithEntry : public Tree::Cursor {
    public:
        Entry E;   // 0x148
    };

    BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<ID*, NameIDAccess> > NameTable;   // 0x10
    BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount> DataFileA[256];              // 0x30
    BSTSmartPointer<AsyncStream, BSTSmartPointerIntrusiveRefCount> AsyncDataFileA[256];    // 0x830
    ID DataFileNameIDA[256];                                                               // 0x1030
    uint32_t DataFileCount;                                                                // 0x1c30
    Tree Tr;                                                                               // 0x1c38
    BSReadWriteLock Lock;                                                                  // 0x1c58
};
}

namespace SDirectory2 {
// src: PC_PDB_2019 BSResource::SDirectory2::HandlePolicy (empty)
struct HandlePolicy {
};

// src: PC_PDB_2019 BSResource::SDirectory2::WriterHandlePolicy<BSResource::SDirectory2::Cursor> (1 byte)
template <class T>
struct WriterHandlePolicy : public HandlePolicy {
};

// src: PC_PDB_2019 BSResource::SDirectory2::Cursor (376 bytes)
class Cursor : public Archive2::Index::CursorWithEntry {
public:
    Archive2::Index* pIndex;   // 0x170
};

// src: PC_PDB_2019 0x141b717a0 (params arWriter, arNameID, apNameText, apLocation; local e)
void Register(const BSTSmartPointer<Cursor, WriterHandlePolicy>& arWriter, const ID& arNameID, const char* apNameText,
              Location* apLocation)
{
    Archive2::Index::Entry e(arNameID, Archive2::Index::Loose(BSFixedString(apNameText), apLocation));   // Q14: the name as an explicit temporary
    Archive2::Index* pIndex = arWriter->pIndex;   // src: reasoned
    pIndex->Tr.CursorInsertAt(*arWriter, e, arWriter->E, pIndex->Tr.CursorGoto(*arWriter, e.NameID));
    arWriter->E = e;
}
}
}
}   // namespace ns_BSResource_SDirectory2_Register_char

// @f4 0x141b718c0  bsresource/BSResourceArchive2.cpp:2121
namespace ns_BSResource_SDirectory2_Register_BSFixedString {
namespace BSStringPool { class Entry; }

template<class T, class Policy> class BSTSmartPointer
{
public:
    T* pPtr;
};
struct BSTSmartPointerIntrusiveRefCount;

template<class Container, class Access> struct BSTSmallIndexScatterTableTraits;
template<class Traits> class BSTSmallIndexScatterTable
{
    uint64_t uiUnknown00; // meaning unknown
    uint32_t* table;
    uint32_t capacity, mask, freeCount, lastFree;
};

// Private field names without symbols are inferred from their use.
namespace BSBTreeFile
{
    template<class E, class K, int PageSize> struct PGFSEDL
    {
        typedef E Entry;
        typedef K Key;
    };
    template<class Pager, class Format, int Levels> class BPTree
    {
    public:
        Pager* pFPol;
        struct Cursor
        {
            struct PageEntry { void* node; uint64_t pageID; };
            PageEntry PageA[Levels];
            uint32_t uiPosA[Levels]; // Selected slot at each cursor level.
            uint32_t uiDepth;
        };
        bool CursorGoto(Cursor&, const typename Format::Key&) const;
        bool CursorInsertAt(Cursor&, const typename Format::Entry&, typename Format::Entry&, bool);
    };
}

namespace BSResource
{
    class Location;
    class Stream;
    class AsyncStream;
    struct FileID
    {
        FileID(const FileID& other) : uiFile(other.uiFile), uiExt(other.uiExt) {}
        uint32_t uiFile, uiExt;
    };
    struct ID : FileID { uint32_t uiDir; };
    namespace Archive2
    {
        class RegisteredEvent;
        struct ClearRegistryEvent;
        class Index : public BSTEventSink<RegisteredEvent>, public BSTEventSink<ClearRegistryEvent>
        {
        public:
            class Pager;
            struct NameIDAccess;
            struct Loose
            {
                Loose(Location* loc, const BSFixedString& text) : location(loc), name(text) {}
                Loose(Loose&& other) : location(other.location), name(static_cast<BSFixedString&&>(other.name))
                {
                    other.location = nullptr;
                }
                Location* location;
                BSFixedString name;
            };
            struct EntryHeader
            {
                EntryHeader(const ID& source) : id(source), dataFileIndex(0), uiUnknown0D(0), flags(0) {}
                ID id;
                uint8_t dataFileIndex;
                uint8_t uiUnknown0D; // meaning unknown
                uint16_t flags;
            };
            class Entry : public EntryHeader
            {
            public:
                Entry(const ID& id, Loose&& file) : EntryHeader(id)
                {
                    new (Buffer) Loose(static_cast<Loose&&>(file));
                    StringName = reinterpret_cast<Loose*>(Buffer)->name;
                }
                ~Entry()
                {
                    if (flags == 0)
                        reinterpret_cast<Loose*>(Buffer)->~Loose();
                }
                const Entry& operator=(const Entry&);
                char Buffer[16]; // Storage for the active entry payload.
                BSFixedString StringName;
            };
            typedef BSBTreeFile::BPTree<Pager, BSBTreeFile::PGFSEDL<Entry, ID, 4096>, 16> Tree;
            class CursorWithEntry : public Tree::Cursor
            {
            public:
                Entry entry;
            };
            BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<ID*, NameIDAccess> > nameTable;
            BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount> streams[256];
            BSTSmartPointer<AsyncStream, BSTSmartPointerIntrusiveRefCount> asyncStreams[256];
            ID dataFileIDs[256];
            uint32_t dataFileCount;
            Tree tree;
        };
    }
    namespace SDirectory2
    {
        class Cursor : public Archive2::Index::CursorWithEntry
        {
        public:
            Archive2::Index* pIndex;
        };
        struct WriterHandlePolicy;
        void Register(const BSTSmartPointer<Cursor, WriterHandlePolicy>& arWriter, const ID& arNameID,
                      const BSFixedString& arNameText, Location* apLocation);
    }
}

// src: PC_PDB_2019 0x141b718c0
void BSResource::SDirectory2::Register(const BSTSmartPointer<Cursor, WriterHandlePolicy>& arWriter,
    const ID& arNameID, const BSFixedString& arNameText, Location* apLocation)
{
    typedef Archive2::Index Index;
    Index::Entry e(arNameID, Index::Loose(apLocation, arNameText));
    Index& index = *arWriter.pPtr->pIndex;
    Cursor& cursor = *arWriter.pPtr;
    bool found = index.tree.CursorGoto(cursor, e.id);
    index.tree.CursorInsertAt(cursor, e, cursor.entry, found);
    arWriter.pPtr->entry = e;
}
}   // namespace ns_BSResource_SDirectory2_Register_BSFixedString

// @f4 0x141b719d0  bsresource/BSResourceArchive2.cpp:2131
namespace ns_BSResource_SDirectory2_ReplicateTo {

template <class T, class Policy>
class BSTSmartPointer {
public:
    T* get() const { return ptr; }

private:
    T* ptr;
};

namespace BSResource {
class Location;

struct ID {
    uint32_t file;
    uint32_t extension;
    uint32_t directory;

    uint64_t fileKey() const { return (static_cast<uint64_t>(extension) << 32) | file; }
};

namespace Archive2 {
namespace Index {
class Pager;

struct LooseFile {
    Location* location;
    BSFixedString name;
};

struct ArchivedFile {
    uint64_t offset;
    uint64_t packedSizes;
};

class Entry {
public:
    Entry(const Entry& other)
        : id(other.id), attributes(other.attributes), flags(other.flags), archiveIndex(other.archiveIndex),
          name(other.name)
    {
        if (other.archiveIndex != 0) {
            new (&source) ArchivedFile(other.archivedFile());
        } else {
            new (&source) LooseFile(other.looseFile());
        }
    }

    ~Entry()
    {
        if (archiveIndex == 0) {
            reinterpret_cast<LooseFile*>(&source)->~LooseFile();
        }
    }

    const Entry& operator=(const Entry& other);
    void SetID(const ID& replacement)
    {
        id.directory = replacement.directory;
        const uint64_t fileKey = replacement.fileKey();
        id.file = static_cast<uint32_t>(fileKey);
        id.extension = static_cast<uint32_t>(fileKey >> 32);
    }

    ID id;

private:
    const LooseFile& looseFile() const { return *reinterpret_cast<const LooseFile*>(&source); }
    const ArchivedFile& archivedFile() const { return *reinterpret_cast<const ArchivedFile*>(&source); }

    uint8_t attributes;
    uint8_t flags;
    uint16_t archiveIndex;
    std::aligned_storage<sizeof(LooseFile), __alignof(LooseFile)>::type source;
    BSFixedString name;
};
}
}
}

namespace BSBTreeFile {
template <class Entry, class Key, unsigned PageSize>
struct PGFSEDL {
    typedef Entry EntryType;
    typedef Key KeyType;
};

template <class Pager, class Layout, unsigned Order>
class BPTree {
public:
    struct Cursor {
        unsigned char traversalState[0x148];
    };

    bool CursorGoto(Cursor& cursor, const typename Layout::KeyType& key) const;
    bool CursorInsertAt(Cursor& cursor, const typename Layout::EntryType& entry,
                        typename Layout::EntryType& previousEntry, bool found);
};
}

namespace BSResource {
namespace SDirectory2 {
typedef BSBTreeFile::BPTree<Archive2::Index::Pager,
                           BSBTreeFile::PGFSEDL<Archive2::Index::Entry, ID, 4096>, 16> DirectoryTree;

struct DirectoryIndex {
    unsigned char pageState[0x1c38];
    DirectoryTree tree;
};

class Cursor : public DirectoryTree::Cursor {
public:
    Archive2::Index::Entry entry;
    DirectoryIndex* directory;
};

struct WriterHandlePolicy;

// src: PC_PDB_2019 0x141b719d0
void ReplicateTo(const BSTSmartPointer<Cursor, WriterHandlePolicy>& arWriter, const ID& arNameID)
{
    Archive2::Index::Entry e(arWriter.get()->entry);
    e.SetID(arNameID);
    Cursor* const cursor = arWriter.get();
    DirectoryIndex* const directory = cursor->directory;
    const bool found = directory->tree.CursorGoto(*cursor, e.id);
    directory->tree.CursorInsertAt(*cursor, e, cursor->entry, found);
    arWriter.get()->entry = e;
}
}
}
}   // namespace ns_BSResource_SDirectory2_ReplicateTo

// @f4 0x141b71b00  bsresource/BSResourceArchive2.cpp:2143
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace ns_BSResource_SDirectory2_Retrieve_Cursor_Stream {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x141b71b00 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, enumeration, member, method and layout names of the stand-in types; untouched ranges are gaps named by their offset)

class BSEventFlag;

// src: PDB 1.10.155 (enumeration, the enumerators used here)
enum MEM_CONTEXT
{
    MC_FILE_SYSTEM = 9
};

// src: PDB 1.10.155 (thread-local memory context at TLS offset 0x9c0, no shared-map name)
extern __declspec(thread) MEM_CONTEXT etMemContextS;

// src: PDB 1.10.155 (class AutoMemContext: constructor, destructor, Enter, Leave, iOldMemContext)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
        : iOldMemContext(etMemContextS)
    {
        etMemContextS = memContext;
    }
    ~AutoMemContext() { Leave(); }
    void Enter(MEM_CONTEXT memContext, bool, const char*, int)
    {
        iOldMemContext = etMemContextS;
        etMemContextS = memContext;
    }
    void Leave() { etMemContextS = iOldMemContext; }

    MEM_CONTEXT iOldMemContext;
};

namespace BSStringPool
{
    // src: PDB 1.10.155 (class Entry, only as declared here)
    class Entry;
}

// src: PDB 1.10.155 (class BSFixedString, from the shared header)

template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <class T0, template <class> class T1> class BSTSmartPointer;

namespace BSResource
{
    // src: PDB 1.10.155 (enumerations, the enumerators)
    enum ErrorCode
    {
        EC_NONE = 0,
        EC_NOT_EXIST = 1,
        EC_INVALID_PATH = 2,
        EC_FILE_ERROR = 3,
        EC_INVALID_TYPE = 4,
        EC_MEMORY_ERROR = 5,
        EC_BUSY = 6,
        EC_INVALID_PARAM = 7,
        EC_UNSUPPORTED = 8
    };

    enum SeekMode
    {
        SM_SET = 0,
        SM_CUR = 1,
        SM_END = 2
    };

    class AsyncStream;
    class ICacheDriveOp;
    class LocationTraverser;
    struct Info;
    class Stream;
    class StreamBase;

    // src: PDB 1.10.155 (struct FileID, base, members, the size, 0x8)
    struct FileID
    {
        unsigned int uiFile;
        unsigned int uiExt;
    };

    // src: PDB 1.10.155 (struct ID, base FileID, member, the size, 0xc)
    struct ID : public FileID
    {
        unsigned int uiDir;
    };
}

namespace BSResource
{
    // src: PDB 1.10.155 (class, members, the destructor, virtual slots 1 to 4, IncRef and DecRef, the size, 0x10)
    class StreamBase
    {
    public:
        StreamBase(const BSResource::StreamBase& arRhs);
        StreamBase(unsigned int auiTotalSize, bool abWritable) : uiTotalSize(auiTotalSize), uiFlags(abWritable ? 1 : 0) {}
        StreamBase();
        const BSResource::StreamBase& operator=(const BSResource::StreamBase&);

        virtual ~StreamBase();
        virtual BSResource::ErrorCode DoOpen() = 0;
        virtual void DoClose() = 0;
        virtual unsigned __int64 DoGetKey() const;
        virtual BSResource::ErrorCode DoGetInfo(BSResource::Info&);

        unsigned int IncRef()
        {
            unsigned int uiOldFlags = uiFlags;
            unsigned int uiNewFlags;
            unsigned int uiActualFlags;
            unsigned int uiExpectedFlags;
            do
            {
                uiExpectedFlags = uiOldFlags;
                uiNewFlags = uiExpectedFlags + 0x1000;
                uiActualFlags = _InterlockedCompareExchange(reinterpret_cast<long*>(&uiFlags), uiNewFlags, uiExpectedFlags);
                uiOldFlags = uiActualFlags;
            } while (uiActualFlags != uiExpectedFlags);
            return uiNewFlags & 0xfffff000;
        }

        unsigned int DecRef()
        {
            unsigned int uiOldFlags = uiFlags;
            unsigned int uiNewFlags;
            unsigned int uiActualFlags;
            unsigned int uiExpectedFlags;
            do
            {
                uiExpectedFlags = uiOldFlags;
                uiNewFlags = uiExpectedFlags - 0x1000;
                uiActualFlags = _InterlockedCompareExchange(reinterpret_cast<long*>(&uiFlags), uiNewFlags, uiExpectedFlags);
                uiOldFlags = uiActualFlags;
            } while (uiActualFlags != uiExpectedFlags);
            return uiNewFlags & 0xfffff000;
        }

        unsigned int uiTotalSize;
        unsigned int uiFlags;
    };
}

// src: PDB 1.10.155 (class template, Acquire and Release over the packed reference count of StreamBase)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr)
            apPtr->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && (apPtr->DecRef() & 0xfffff000) == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (class template, from its instance BSTSmartPointer<BSResource::Stream,
// BSTSmartPointerIntrusiveRefCount>, the constructors, the destructor, the assignment from a plain
// pointer, members at their offsets, the size, 0x8)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& aRhs) : pPtr(aRhs.pPtr) { RefCountPolicy<T>::Acquire(aRhs.pPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    const BSTSmartPointer& operator=(const BSTSmartPointer& aRhs)
    {
        if (aRhs.pPtr != pPtr)
        {
            T* pOldPtr = pPtr;
            pPtr = RefCountPolicy<T>::Acquire(aRhs.pPtr);
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    const BSTSmartPointer& operator=(T* apPtr);

    T* pPtr;
};

namespace BSResource
{
    // src: PDB 1.10.155 (class, base, the destructor, the constructors, virtual slots 5 to 19, the size, 0x10)
    class Stream : public BSResource::StreamBase
    {
    public:
        Stream(const BSResource::Stream& arRhs);
        Stream(unsigned int auiTotalSize, bool abWritable) : StreamBase(auiTotalSize, abWritable) {}
        Stream();
        const BSResource::Stream& operator=(const BSResource::Stream&);

        virtual ~Stream();
        virtual void DoClone(BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>&) const = 0;
        virtual BSResource::ErrorCode DoRead(void*, unsigned __int64, unsigned __int64&) const = 0;
        virtual BSResource::ErrorCode DoReadAt(void*, unsigned __int64, unsigned __int64, unsigned __int64&) const;
        virtual BSResource::ErrorCode DoWrite(const void*, unsigned __int64, unsigned __int64&) const = 0;
        virtual BSResource::ErrorCode DoSeek(__int64, BSResource::SeekMode, unsigned __int64&) const = 0;
        virtual BSResource::ErrorCode DoSetEndOfStream();
        virtual BSResource::ErrorCode DoPrefetchAt(unsigned __int64, unsigned __int64, unsigned int) const;
        virtual BSResource::ErrorCode DoStartTaggedPrioritizedRead(void*, unsigned __int64, unsigned __int64, unsigned int, volatile unsigned int*, unsigned int&, BSEventFlag*) const;
        virtual BSResource::ErrorCode DoWaitTags(volatile unsigned int*, unsigned int, BSEventFlag*) const;
        virtual BSResource::ErrorCode DoPrefetchAll(unsigned int) const;
        virtual bool DoGetName(BSFixedString& arResult) const;
        virtual BSResource::ErrorCode DoCreateAsync(BSTSmartPointer<BSResource::AsyncStream, BSTSmartPointerIntrusiveRefCount>&) const;
        virtual bool DoQTaggedPrioritizedReadSupported() const;
        virtual BSResource::ErrorCode DoCreateOp(BSTSmartPointer<BSResource::ICacheDriveOp, BSTSmartPointerIntrusiveRefCount>&, const char*) const;
        virtual bool DoGetIsFromArchive() const;
    };

    // src: PDB 1.10.155 (class, the destructor, virtual slots, CreateStream, member, the size, 0x10)
    class Location
    {
    public:
        Location(const BSResource::Location& arRhs);
        Location();
        const BSResource::Location& operator=(const BSResource::Location&);

        virtual ~Location();
        virtual BSResource::ErrorCode DoMount();
        virtual void DoUnmount();
        virtual BSResource::ErrorCode DoCreateStream(const char* apPath, BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>& arpResult, BSResource::Location*& arpLocation, bool abWritable, BSResource::LocationTraverser* apTraverser) = 0;
        virtual BSResource::ErrorCode DoCreateAsyncStream(const char* apPath, BSTSmartPointer<BSResource::AsyncStream, BSTSmartPointerIntrusiveRefCount>& arpResult, BSResource::Location*& arpLocation, bool abWritable, BSResource::LocationTraverser* apTraverser);
        virtual BSResource::ErrorCode DoTraversePrefix(const char* apPath, BSResource::LocationTraverser& arTraverser) = 0;
        virtual BSResource::ErrorCode DoGetInfo(const char* apPath, BSResource::Info& arInfo, BSResource::LocationTraverser* apTraverser);
        virtual BSResource::ErrorCode DoGetInfo(const char* apPath, BSResource::Info& arInfo, BSResource::Location*& arpLocation);
        virtual BSResource::ErrorCode DoDelete(const char* apPath);
        virtual const char* DoGetName() const;
        virtual unsigned int DoQBufferHint() const;
        virtual unsigned int DoGetMinimumAsyncPacketSize() const;

        // src: PDB 1.10.155 (CreateStream)
        BSResource::ErrorCode CreateStream(const char* apPath, BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>& arpResult, bool abWritable, BSResource::LocationTraverser* apTraverser)
        {
            BSResource::Location* pdummy = 0;
            if (apPath)
                return DoCreateStream(apPath, arpResult, pdummy, abWritable, apTraverser);
            return BSResource::EC_INVALID_PATH;
        }

        bool bMounted;
    };
}

namespace BSResource { namespace Archive2
{
    // src: PDB 1.10.155 (base, the destructor, the constructors, the overrides declared, members at their
    // offsets, static members, the size, 0x40)
    class ReaderStream : public BSResource::Stream
    {
    public:
        class PlatformContext;
        struct StandardContext;

        ReaderStream();
        ReaderStream(const BSResource::Archive2::ReaderStream& arRhs);
        inline ReaderStream(const BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>& arspSource, unsigned __int64 aStartOffset, unsigned int aCompressedSize, unsigned int aUncompressedSize, const BSFixedString& arName, bool abPlatformStream, bool abEmbeddedName, unsigned char aDataFileIndex)
            : Stream(aUncompressedSize ? aUncompressedSize : aCompressedSize, false),
              spSource(arspSource),
              pStandardCtx(0),
              StartOffset(aStartOffset),
              Name(arName),
              CurrentRelativeOffset(0),
              CompressedSize(aCompressedSize),
              UncompressedSize(aUncompressedSize),
              Flags(aDataFileIndex | (abEmbeddedName ? EmbeddedNameC : 0) | (aCompressedSize ? (abPlatformStream ? CompressedPlatformC : CompressedStandardC) : 0))
        {
        }
        const BSResource::Archive2::ReaderStream& operator=(const BSResource::Archive2::ReaderStream&);
        static void* operator new(size_t uiSize) { return MemoryManager::Instance().Allocate(uiSize, 0, false); }
        static void operator delete(void* apPtr) { MemoryManager::Instance().Deallocate(apPtr, false); }

        virtual ~ReaderStream();
        virtual BSResource::ErrorCode DoOpen();
        virtual void DoClose();
        virtual void DoClone(BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>& arspResult) const;
        virtual BSResource::ErrorCode DoRead(void* apBuffer, unsigned __int64 aBytes, unsigned __int64& arRead) const;
        virtual BSResource::ErrorCode DoWrite(const void*, unsigned __int64, unsigned __int64&) const;
        virtual BSResource::ErrorCode DoSeek(__int64 aOffset, BSResource::SeekMode aeWhence, unsigned __int64& arPos) const;
        virtual BSResource::ErrorCode DoPrefetchAll(unsigned int aPriority) const;
        virtual bool DoGetName(BSFixedString& arResult) const;
        virtual BSResource::ErrorCode DoCreateAsync(BSTSmartPointer<BSResource::AsyncStream, BSTSmartPointerIntrusiveRefCount>&) const;
        virtual unsigned __int64 DoGetKey() const;
        virtual bool DoGetIsFromArchive() const;

        static const unsigned int DataFileIndexMaskC;
        static const unsigned int CompressedStandardC = 1 << 8;
        static const unsigned int CompressedPlatformC = 1 << 9;
        static const unsigned int CompressedC;
        static const unsigned int CtxInFullReadC;
        static const unsigned int CtxInScrapHeapC;
        static const unsigned int CtxMultiplexedC;
        static const unsigned int EmbeddedNameC = 1 << 13;

        BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> spSource;
        union
        {
            BSResource::Archive2::ReaderStream::StandardContext* pStandardCtx;
            BSResource::Archive2::ReaderStream::PlatformContext* pPlatformCtx;
        };
        const unsigned __int64 StartOffset;
        BSFixedString Name;
        unsigned int CurrentRelativeOffset;
        unsigned int CompressedSize;
        unsigned int UncompressedSize;
        unsigned int Flags;
    };

    // src: PDB 1.10.155 (class, nested EntryHeader, Chunk and Loose with their members, the size, 0x1c60)
    class Index
    {
    public:
        // src: PDB 1.10.155 (struct, the size, 0x10)
        struct EntryHeader
        {
            BSResource::ID NameID;
            unsigned char DataFileIndex;
            unsigned char ChunkCount;
            unsigned short ChunkOffsetOrType;
        };

        // src: PDB 1.10.155 (struct, members, the size, 0x10)
        struct Chunk
        {
            unsigned __int64 DataFileOffset;
            unsigned int CompressedSize;
            unsigned int UncompressedSize;
        };

        // src: PDB 1.10.155 (struct, members, the size, 0x10)
        struct Loose
        {
            BSResource::Location* pLocation;
            BSFixedString NameText;
        };

        // src: PDB 1.10.155 (class, base EntryHeader, members, QIsChunk, QIsLoose, QChunk, QLoose, the size, 0x28)
        class Entry : public EntryHeader
        {
        public:
            bool QIsChunk() const { return ChunkOffsetOrType != 0; }
            bool QIsLoose() const { return ChunkOffsetOrType == 0; }
            Chunk* QChunk() { return reinterpret_cast<Chunk*>(Buffer); }
            const Chunk* QChunk() const { return reinterpret_cast<const Chunk*>(Buffer); }
            Loose* QLoose() { return reinterpret_cast<Loose*>(Buffer); }
            const Loose* QLoose() const { return reinterpret_cast<const Loose*>(Buffer); }

            char Buffer[16];
            BSFixedString StringName;
        };

        // src: PDB 1.10.155 (class, base, member, the size, 0x170)
        class CursorWithEntry
        {
        public:
            CursorWithEntry(const BSResource::Archive2::Index::CursorWithEntry& arRhs);
            CursorWithEntry();
            ~CursorWithEntry();

            unsigned char unknown000[0x148];
            Entry E;
        };

        // src: PDB 1.10.155 (GetDataFileAt)
        bool GetDataFileAt(BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>& arspStream, unsigned int aIndex)
        {
            bool bInRange = aIndex < DataFileCount;
            if (bInRange)
            {
                arspStream = DataFileA[aIndex];
            }
            return bInRange;
        }

        unsigned char unknown000[0x30];
        BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> DataFileA[256];
        unsigned char unknown830[0x800];
        unsigned char unknown1030[0xC00];
        unsigned int DataFileCount;
        unsigned char unknown1c34[0x2C];
    };
}}

namespace BSResource { namespace SDirectory2
{
    // src: PDB 1.10.155 (class, base CursorWithEntry, member, the size, 0x178)
    class Cursor : public Archive2::Index::CursorWithEntry
    {
    public:
        Archive2::Index* pIndex;
    };
}}

namespace BSResource { namespace SDirectory2
{
// src: PC_PDB_2019 0x141b71b00
bool Retrieve(BSResource::SDirectory2::Cursor& arCursor, BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>& arspStream)
{
    AutoMemContext memContext(MC_FILE_SYSTEM, false, __FILE__, __LINE__);

    bool bResult = false; // the function's result flag, carried through the branches to the return (the PDB lists no such local)

    if (arCursor.E.QIsLoose())
    {
        bResult = arCursor.E.QLoose()->pLocation->CreateStream(arCursor.E.QLoose()->NameText.QString(), arspStream, false, 0) == BSResource::EC_NONE;
    }
    else if (arCursor.E.DataFileIndex < arCursor.pIndex->DataFileCount)
    {
        BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> spDataFile; // the data-file stream handle fetched from the index, owned for the rest of the function (the PDB lists no such local)
        arCursor.pIndex->GetDataFileAt(spDataFile, arCursor.E.DataFileIndex);

        arspStream = new BSResource::Archive2::ReaderStream(spDataFile, arCursor.E.QChunk()->DataFileOffset, arCursor.E.QChunk()->CompressedSize, arCursor.E.QChunk()->UncompressedSize, arCursor.E.StringName, false, (arCursor.E.ChunkOffsetOrType >> 15) & 1, arCursor.E.DataFileIndex);
        bResult = true;
    }

    return bResult;
}
}}
}   // namespace ns_BSResource_SDirectory2_Retrieve_Cursor_Stream
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")

// @f4 0x141b721a0  bsresource/BSResourceArchive2.cpp:2341
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace ns_BSResource_SDirectory2_ReplicateDirTo {
#define BSFIXEDSTRING_SPECIAL_MEMBERS




// src: PDB 1.10.155 (the arena: its pages, iterator, members and the entry allocation)
template <typename TEntryType, typename TAllocatorType, unsigned int CountC>
class BSTObjectArena : protected TAllocatorType {
public:
  struct Page {
    char cBuffer[CountC * sizeof(TEntryType)];
    Page *pNext;
  };
  struct Iterator {
    TEntryType *pCurrPos;
    Page *pCurrPage;
    Iterator(TEntryType *apCurrPos, Page *apCurrPage)
        : pCurrPos(apCurrPos), pCurrPage(apCurrPage) {}
    bool operator!=(const Iterator &arOther) const {
      return pCurrPos != arOther.pCurrPos;
    }
    Iterator &operator++() {
      if (++pCurrPos >= PageEndT(pCurrPage)) {
        pCurrPage = pCurrPage->pNext;
        if (pCurrPage)
          pCurrPos = reinterpret_cast<TEntryType *>(pCurrPage);
      }
      return *this;
    }
  };
  BSTObjectArena()
      : pHead(0), ppTail(&pHead), pCurr(0), pAvail(0), pCurrAddPos(0),
        pCurrHeadPos(0), Size(0) {}
  ~BSTObjectArena();
  TEntryType *Allocate(const TEntryType &arEntry) {
    TEntryType *entry = static_cast<TEntryType *>(Reserve());
    new (entry) TEntryType(arEntry);
    return entry;
  }
  Iterator begin() const {
    return pCurrHeadPos == pCurrAddPos
               ? end()
               : Iterator(pHead ? reinterpret_cast<TEntryType *>(pCurrHeadPos)
                                : 0,
                          pHead);
  }
  Iterator end() const {
    TEntryType *entry = reinterpret_cast<TEntryType *>(pCurrAddPos);
    if (pCurr && entry >= PageEndT(pCurr) && pCurr->pNext)
      entry = reinterpret_cast<TEntryType *>(pCurr->pNext);
    return Iterator(entry, 0);
  }

private:
  static const char *PageEnd(const Page *apPage) {
    return apPage->cBuffer + sizeof(apPage->cBuffer);
  }
  static const TEntryType *PageEndT(const Page *apPage) {
    return reinterpret_cast<const TEntryType *>(PageEnd(apPage));
  }
  void *Reserve() {
    if (!pCurr || pCurrAddPos == PageEnd(pCurr)) {
      Page *page;
      if (pAvail) {
        page = pAvail;
        pAvail = page->pNext;
      } else {
        page = static_cast<Page *>(TAllocatorType::Allocate(sizeof(Page)));
      }
      if (page) {
        page->pNext = 0;
        *ppTail = page;
        ppTail = &page->pNext;
        pCurr = page;
      } else {
        page = 0;
        pCurr = 0;
      }
      pCurrAddPos = reinterpret_cast<char *>(page);
      if (!pCurrHeadPos)
        pCurrHeadPos = reinterpret_cast<char *>(page);
    }
    ++Size;
    void *result = pCurrAddPos;
    pCurrAddPos = reinterpret_cast<char *>(result) + sizeof(TEntryType);
    return result;
  }
  Page *pHead;
  Page **ppTail;
  Page *pCurr;
  Page *pAvail;
  char *pCurrAddPos;
  char *pCurrHeadPos;
  unsigned int Size;
};

namespace BSResource {

class Location;

// src: PDB 1.10.155 (the file identifier: file and extension words)
struct FileID {
  unsigned int uiFile;
  unsigned int uiExt;
  FileID(unsigned int auiFile, unsigned int auiExt);
  unsigned __int64 QFileAndExt() const {
    return ((unsigned __int64)uiExt << 32) | uiFile;
  }
  void SetFileAndExt(unsigned __int64 aulFileAndExt) {
    uiFile = (unsigned int)aulFileAndExt;
    uiExt = (unsigned int)(aulFileAndExt >> 32);
  }
  const FileID &operator=(const FileID &aRhs) {
    uiFile = aRhs.uiFile;
    uiExt = aRhs.uiExt;
    return *this;
  }
};

// src: PDB 1.10.155 (the resource identifier: the file identifier base and the directory word)
struct ID : FileID {
  unsigned int uiDir;
  ID(unsigned int auiDir, unsigned int auiFile, unsigned int auiExt)
      : FileID(auiFile, auiExt), uiDir(auiDir) {}
  const ID &operator=(const ID &aRhs) {
    uiDir = aRhs.uiDir;
    SetFileAndExt(aRhs.QFileAndExt());
    return *this;
  }
};

} // namespace BSResource

namespace BSBTreeFile {

// src: PDB 1.10.155 (the tree policy for the archive index: the entry and key types are carried as typedefs here)
template <typename TEntryType, typename TKeyType, unsigned int PageSizeC>
struct PGFSEDL {
  typedef TEntryType EntryType;
  typedef TKeyType KeyType;
};

// src: PDB 1.10.155 (the tree: its cursor, page pointer and members; the cursor release and the declared calls)
template <typename TPagerType, typename TPolicyType, unsigned int DepthC>
class BPTree {
public:
  struct PagePtr {
    void *pV;
  };
  struct Cursor {
    struct PageEntry {
      PagePtr pPage;
      unsigned __int64 uiPageIndex;
    };
    PageEntry PageA[DepthC];
    unsigned int uiPosA[DepthC];
    unsigned int uiDepth;
  };
  TPagerType *pFPol;
  PagePtr pRoot;
  unsigned __int64 uiRootPageIndex;
  unsigned int uiActive;
  unsigned int uiDepth;
  bool CursorGoto(Cursor &arCursor,
                  const typename TPolicyType::KeyType &arKey) const;
  bool CursorNext(Cursor &arCursor,
                  typename TPolicyType::EntryType &arEntry) const;
  bool CursorInsertAt(Cursor &arCursor,
                      const typename TPolicyType::EntryType &arEntry,
                      typename TPolicyType::EntryType &arPrevEntry,
                      bool abFound);
  void CursorRelease(Cursor &arCursor) const {
    if (arCursor.uiDepth) {
      unsigned int index = arCursor.uiDepth - 1;
      do {
        arCursor.PageA[index].uiPageIndex = 0;
        arCursor.uiPosA[index] = 0;
      } while (index--);
      arCursor.uiDepth = 0;
    }
  }
};

} // namespace BSBTreeFile

namespace BSResource {
namespace Archive2 {
// src: PDB 1.10.155 (the archive index: its pager, entry records, cursor with entry, tree and lock; the gap before the tree is ours)
class Index {
public:
  class Pager {
    unsigned int unknown000;
  };
  struct Chunk {
    unsigned __int64 DataFileOffset;
    unsigned int CompressedSize;
    unsigned int UncompressedSize;
  };
  struct Loose {
    BSResource::Location *pLocation;
    BSFixedString NameText;
  };
  struct EntryHeader {
    ID NameID;
    unsigned char DataFileIndex;
    unsigned char ChunkCount;
    unsigned short ChunkOffsetOrType;
    EntryHeader(const EntryHeader &arOther)
        : NameID(arOther.NameID), DataFileIndex(arOther.DataFileIndex),
          ChunkCount(arOther.ChunkCount),
          ChunkOffsetOrType(arOther.ChunkOffsetOrType) {}
  };
  class Entry : public EntryHeader {
  public:
    char Buffer[16];
    BSFixedString StringName;
    Entry(const Entry &arRhs)
        : EntryHeader(arRhs), StringName(arRhs.StringName) {
      if (arRhs.QIsChunk())
        new (Buffer) Chunk(*arRhs.QChunk());
      else
        new (Buffer) Loose(*arRhs.QLoose());
    }
    bool QIsChunk() const { return ChunkOffsetOrType != 0; }
    Chunk *QChunk() { return reinterpret_cast<Chunk *>(Buffer); }
    const Chunk *QChunk() const {
      return reinterpret_cast<const Chunk *>(Buffer);
    }
    Loose *QLoose() { return reinterpret_cast<Loose *>(Buffer); }
    const Loose *QLoose() const {
      return reinterpret_cast<const Loose *>(Buffer);
    }
  };
  class CursorWithEntry
      : public BSBTreeFile::BPTree<
            Pager, BSBTreeFile::PGFSEDL<Entry, ID, 4096>, 16>::Cursor {
  public:
    Entry E;
  };
  unsigned char unknown000[0x1c38];
  BSBTreeFile::BPTree<Index::Pager,
                      BSBTreeFile::PGFSEDL<Index::Entry, ID, 4096>, 16>
      Tr;
  BSReadWriteLock Lock;
};
} // namespace Archive2

namespace SDirectory2 {
class Cursor;
// src: PDB 1.10.155 (the thread cursor: only the cursor access is declared)
class ThreadCursor {
public:
  Cursor *GetCursor();
};
// src: PDB 1.10.155 (the directory cursor: the cursor with entry base and the index pointer)
class Cursor : public Archive2::Index::CursorWithEntry {
public:
  Archive2::Index *pIndex;
};

extern "C" ThreadCursor *BSTSingletonSDMBase_pinstanceS_SDirectory2;

// src: PC_PDB_2019 0x141b721a0
void ReplicateDirTo(const ID &arSourceDirID, const ID &arDestDirID,
                    bool abFilterExt, unsigned int aExtFilter) {
  BSTObjectArena<Archive2::Index::Entry, BSTObjectArenaScrapAlloc, 32> arena;
  Cursor *cursor = BSTSingletonSDMBase_pinstanceS_SDirectory2->GetCursor();
  cursor->pIndex->Lock.LockForRead();
  cursor->pIndex->Tr.CursorGoto(*cursor, arSourceDirID);
  while (cursor->pIndex->Tr.CursorNext(*cursor, cursor->E)) {
    if (cursor->E.NameID.uiDir != arSourceDirID.uiDir)
      break;
    if (!abFilterExt || cursor->E.NameID.uiExt == aExtFilter)
      arena.Allocate(cursor->E);
  }
  cursor->pIndex->Tr.CursorRelease(*cursor);
  cursor->pIndex->Lock.UnlockRead();

  cursor = BSTSingletonSDMBase_pinstanceS_SDirectory2->GetCursor();
  cursor->pIndex->Lock.LockForWrite();
  BSTObjectArena<Archive2::Index::Entry, BSTObjectArenaScrapAlloc,
                 32>::Iterator it = arena.begin();
  BSTObjectArena<Archive2::Index::Entry, BSTObjectArenaScrapAlloc,
                 32>::Iterator end = arena.end();
  for (; it != end; ++it) {
    Archive2::Index::Entry *entry = it.pCurrPos;
    entry->NameID = ID(arDestDirID.uiDir, entry->NameID.uiFile, entry->NameID.uiExt);
    Archive2::Index *index = cursor->pIndex; // Q14: kept for the bytes (the PDB lists no such local); 988 B with it (exact), 988 B without it with 88 bytes differing
    index->Tr.CursorInsertAt(*cursor, *entry, cursor->E,
                             index->Tr.CursorGoto(*cursor, entry->NameID));
  }
  cursor->pIndex->Tr.CursorRelease(*cursor);
  cursor->pIndex->Lock.UnlockWrite();
}
} // namespace SDirectory2
} // namespace BSResource
}   // namespace ns_BSResource_SDirectory2_ReplicateDirTo
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")

// @f4 0x141b72a50  bsresource/BSResourceArchive2.cpp:2381
namespace ns_BSResourceArchive2_lambda_427b6610_operator_call {

struct NameRegistry {
    void BSTScatterTableBase_SetAtImpl_BSFixedString_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(const BSFixedString& key, const BSFixedString& value);
};

struct RegistryOwner {
    uint8_t unk0000[0x1dd0];
    NameRegistry registry;
};

extern RegistryOwner* BSTSingletonSDMBase_pinstanceS_Archive2;

__forceinline void Register(NameRegistry& registry, const BSFixedString& string) {
    registry.BSTScatterTableBase_SetAtImpl_BSFixedString_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(string, string);
}

struct NameRegistrar {
    void BSResourceArchive2_lambda_427b6610_operator_call(const char* name);
};

// Registers the name with itself.
void NameRegistrar::BSResourceArchive2_lambda_427b6610_operator_call(const char* apPath) {
    RegistryOwner* owner = BSTSingletonSDMBase_pinstanceS_Archive2;
    Register(owner->registry, BSFixedString(apPath));
}
}   // namespace ns_BSResourceArchive2_lambda_427b6610_operator_call

// @f4 0x141b72b60  bscore/bstarrayalg.h:137
namespace ns_ClearArray_BSResource_SDirectory2_Cursor_BSTArrayHeapAllocator {
namespace BSStringPool { struct Entry; }

extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" unsigned MemoryManager_Instance_uiinitFence;

class MemoryManager {
protected:
    static void UpdateInitState(char* buffer, unsigned* fence);

public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
    void Deallocate(void* memory, bool aligned);
};

namespace BSBTreeFile {
template <class Pager, class Format, unsigned MaxDepth> class BPTree {
public:
    struct PageHandle {
        void* page;
        uintptr_t id;
    };
    struct Cursor {
        PageHandle path[MaxDepth];
        uint32_t indices[MaxDepth];
        uint32_t depth;
    };
};
template <class Entry, class Key, unsigned PageSize> struct PGFSEDL;
}

namespace BSResource {
struct ID {
    uint32_t file;
    uint32_t ext;
    uint32_t dir;
};

namespace Archive2 {
class Index {
public:
    class Pager;
    class Entry {
    public:
        ~Entry()
        {
            if (archiveType == 0)
                reinterpret_cast<Loose&>(data.loose).~Loose();
        }

    private:
        ID id;
        uint8_t dataFileIndex;
        uint8_t dataFlags;
        uint16_t archiveType;
        struct Loose {
            uint64_t location;
            BSFixedString name;
        };
        union Data {
            std::aligned_storage<sizeof(Loose), __alignof(Loose)>::type loose;
            struct Packed {
                uint64_t offset;
                uint32_t compressedSize;
                uint32_t uncompressedSize;
            } packed;
        } data;
        BSFixedString name;
    };

    typedef BSBTreeFile::PGFSEDL<Entry, ID, 4096> PageFormat;
    typedef BSBTreeFile::BPTree<Pager, PageFormat, 16> Tree;
};
static_assert(sizeof(Index::Entry) == 0x28, "archive index leaf entry stride");
}

namespace SDirectory2 {
class Cursor {
public:
    static void operator delete(void* memory) { MemoryManager::GetSingleton().Deallocate(memory, false); }

private:
    Archive2::Index::Tree::Cursor cursor;
    Archive2::Index::Entry entry;
    Archive2::Index* index;
};
}
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    class iterator {
    public:
        explicit iterator(T* item) : current(item) {}
        T& operator*() const { return *current; }
        bool operator!=(const iterator& other) const { return current != other.current; }
        iterator& operator++()
        {
            ++current;
            return *this;
        }

    private:
        T* current;
    };

    iterator begin()
    {
        return iterator(!size ? nullptr : static_cast<T*>(this->data));
    }

    iterator end()
    {
        return iterator(!size ? nullptr : static_cast<T*>(this->data) + size);
    }
    void Clear(bool releaseStorage)
    {
        if (this->data) {
            if (releaseStorage)
                this->Deallocate();
            size = 0;
        }
    }
};

template <class T, class Allocator>
void ClearArray(BSTArray<T*, Allocator>& array, bool releaseStorage);

// src: PC_PDB_2019 0x141b72b60
template <>
void ClearArray(BSTArray<BSResource::SDirectory2::Cursor*, BSTArrayHeapAllocator>& arArray, bool abFreeMemory)
{
    auto it = arArray.begin();
    const auto end = arArray.end();
    for (; it != end; ++it)
        delete *it;
    arArray.Clear(abFreeMemory);
}
}   // namespace ns_ClearArray_BSResource_SDirectory2_Cursor_BSTArrayHeapAllocator

// @f4 0x141b73300  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_SDirectory2 {
namespace BSContainer {
    enum ForEachResult {
        Stop,
        Continue
    };
}


// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

extern char MemoryManager_Instance_cbuffer[];          // MemoryManager cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;    // MemoryManager uiinitFence

// src: PC_PDB_2019 (member names)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void Deallocate(void* pBlock, bool alignedBlock);

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

namespace BSContainer {
    // Deletes each element it visits.  src: PC_PDB_2019 (class name)
    template <class T>
    struct ArrayElementDeleter {
        ForEachResult operator()(T*& arpElement)
        {
            delete arpElement;
            return Continue;
        }
    };
}


namespace BSResource {
    class SDirectory2 {
    public:
        // A position in a directory listing.  src: PC_PDB_2019 (class name).  Reasoned layout: the entry name is
        // only live while the cursor holds an entry (state 0), the folder path always.
        struct Cursor {
            ~Cursor()
            {
                if (usState == 0) {
                    reinterpret_cast<BSFixedString*>(kNameStorage)->~BSFixedString();
                }
            }

            static void operator delete(void* pvMem) { MemoryManager::GetSingleton().Deallocate(pvMem, false); }

            uint8_t unk000[0x156];
            uint16_t usState;
            uint8_t unk158[0x160 - 0x158];
            void* kNameStorage[1];
            BSFixedString kPath;
        };
    };
}

// src: PC_PDB_2019 0x141b73300
template <class T, class Allocator>
template <class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(F& functor)
{
    auto current = begin();
    const auto last = end();
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (; current != last; ++current) {
        result = functor(*current);
        if (result != BSContainer::Continue) {
            break;
        }
    }
    return result;
}

template BSContainer::ForEachResult BSTArray<BSResource::SDirectory2::Cursor*, BSTArrayHeapAllocator>::ForEach(BSContainer::ArrayElementDeleter<BSResource::SDirectory2::Cursor>&);
}   // namespace ns_BSTArray_ForEach_SDirectory2

// @f4 0x141b736b0  bsresource/bsresourceutil.h:156
namespace ns_BSResource_TraverseNameTextList_lambda_31941621 {

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A BSTArray<BSFixedString> on the heap allocator.
struct Unknown_Array {
    void Add(const char* apName)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(BSFixedString));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (static_cast<BSFixedString*>(allocator.data) + index) BSFixedString(apName);
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The object that keeps the names.
struct Unknown_Owner {
    uint64_t unk0000;
    uint64_t unk0008;
    uint64_t unk0010;
    uint64_t unk0018;
    uint64_t unk0020;
    uint64_t unk0028;
    uint64_t unk0030;
    uint64_t unk0038;
    uint64_t unk0040;
    uint64_t unk0048;
    uint64_t unk0050;
    uint64_t unk0058;
    uint64_t unk0060;
    uint64_t unk0068;
    uint64_t unk0070;
    uint64_t unk0078;
    uint64_t unk0080;
    uint64_t unk0088;
    uint64_t unk0090;
    uint64_t unk0098;
    uint64_t unk00A0;
    uint64_t unk00A8;
    uint64_t unk00B0;
    uint64_t unk00B8;
    uint64_t unk00C0;
    uint64_t unk00C8;
    uint64_t unk00D0;
    uint64_t unk00D8;
    uint64_t unk00E0;
    uint64_t unk00E8;
    uint64_t unk00F0;
    uint64_t unk00F8;
    uint64_t unk0100;
    uint64_t unk0108;
    uint64_t unk0110;
    uint64_t unk0118;
    uint64_t unk0120;
    uint64_t unk0128;
    uint64_t unk0130;
    uint64_t unk0138;
    uint64_t unk0140;
    uint64_t unk0148;
    uint64_t unk0150;
    uint64_t unk0158;
    uint64_t unk0160;
    uint64_t unk0168;
    uint64_t unk0170;
    uint64_t unk0178;
    uint64_t unk0180;
    uint64_t unk0188;
    uint64_t unk0190;
    uint64_t unk0198;
    uint64_t unk01A0;
    uint64_t unk01A8;
    uint64_t unk01B0;
    uint64_t unk01B8;
    uint64_t unk01C0;
    uint64_t unk01C8;
    uint64_t unk01D0;
    uint64_t unk01D8;
    uint64_t unk01E0;
    uint64_t unk01E8;
    uint64_t unk01F0;
    uint64_t unk01F8;
    uint64_t unk0200;
    uint64_t unk0208;
    uint64_t unk0210;
    uint64_t unk0218;
    uint64_t unk0220;
    uint64_t unk0228;
    uint64_t unk0230;
    uint64_t unk0238;
    uint64_t unk0240;
    uint64_t unk0248;
    uint64_t unk0250;
    uint64_t unk0258;
    uint64_t unk0260;
    uint64_t unk0268;
    uint64_t unk0270;
    uint64_t unk0278;
    uint64_t unk0280;
    uint64_t unk0288;
    uint64_t unk0290;
    uint64_t unk0298;
    uint64_t unk02A0;
    uint64_t unk02A8;
    uint64_t unk02B0;
    uint64_t unk02B8;
    uint64_t unk02C0;
    uint64_t unk02C8;
    uint64_t unk02D0;
    uint64_t unk02D8;
    uint64_t unk02E0;
    uint64_t unk02E8;
    uint64_t unk02F0;
    uint64_t unk02F8;
    uint64_t unk0300;
    uint64_t unk0308;
    uint64_t unk0310;
    uint64_t unk0318;
    uint64_t unk0320;
    uint64_t unk0328;
    uint64_t unk0330;
    uint64_t unk0338;
    uint64_t unk0340;
    uint64_t unk0348;
    uint64_t unk0350;
    uint64_t unk0358;
    uint64_t unk0360;
    uint64_t unk0368;
    uint64_t unk0370;
    uint64_t unk0378;
    uint64_t unk0380;
    uint64_t unk0388;
    uint64_t unk0390;
    uint64_t unk0398;
    uint64_t unk03A0;
    uint64_t unk03A8;
    uint64_t unk03B0;
    uint64_t unk03B8;
    uint64_t unk03C0;
    uint64_t unk03C8;
    uint64_t unk03D0;
    uint64_t unk03D8;
    uint64_t unk03E0;
    uint64_t unk03E8;
    uint64_t unk03F0;
    uint64_t unk03F8;
    uint64_t unk0400;
    uint64_t unk0408;
    uint64_t unk0410;
    uint64_t unk0418;
    uint64_t unk0420;
    uint64_t unk0428;
    uint64_t unk0430;
    uint64_t unk0438;
    uint64_t unk0440;
    uint64_t unk0448;
    uint64_t unk0450;
    uint64_t unk0458;
    uint64_t unk0460;
    uint64_t unk0468;
    uint64_t unk0470;
    uint64_t unk0478;
    uint64_t unk0480;
    uint64_t unk0488;
    uint64_t unk0490;
    uint64_t unk0498;
    uint64_t unk04A0;
    uint64_t unk04A8;
    uint64_t unk04B0;
    uint64_t unk04B8;
    uint64_t unk04C0;
    uint64_t unk04C8;
    uint64_t unk04D0;
    uint64_t unk04D8;
    uint64_t unk04E0;
    uint64_t unk04E8;
    uint64_t unk04F0;
    uint64_t unk04F8;
    uint64_t unk0500;
    uint64_t unk0508;
    uint64_t unk0510;
    uint64_t unk0518;
    uint64_t unk0520;
    uint64_t unk0528;
    uint64_t unk0530;
    uint64_t unk0538;
    uint64_t unk0540;
    uint64_t unk0548;
    uint64_t unk0550;
    uint64_t unk0558;
    uint64_t unk0560;
    uint64_t unk0568;
    uint64_t unk0570;
    uint64_t unk0578;
    uint64_t unk0580;
    uint64_t unk0588;
    uint64_t unk0590;
    uint64_t unk0598;
    uint64_t unk05A0;
    uint64_t unk05A8;
    uint64_t unk05B0;
    uint64_t unk05B8;
    uint64_t unk05C0;
    uint64_t unk05C8;
    uint64_t unk05D0;
    uint64_t unk05D8;
    uint64_t unk05E0;
    uint64_t unk05E8;
    uint64_t unk05F0;
    uint64_t unk05F8;
    uint64_t unk0600;
    uint64_t unk0608;
    uint64_t unk0610;
    uint64_t unk0618;
    uint64_t unk0620;
    uint64_t unk0628;
    uint64_t unk0630;
    uint64_t unk0638;
    uint64_t unk0640;
    uint64_t unk0648;
    uint64_t unk0650;
    uint64_t unk0658;
    uint64_t unk0660;
    uint64_t unk0668;
    uint64_t unk0670;
    uint64_t unk0678;
    uint64_t unk0680;
    uint64_t unk0688;
    uint64_t unk0690;
    uint64_t unk0698;
    uint64_t unk06A0;
    uint64_t unk06A8;
    uint64_t unk06B0;
    uint64_t unk06B8;
    uint64_t unk06C0;
    uint64_t unk06C8;
    uint64_t unk06D0;
    uint64_t unk06D8;
    uint64_t unk06E0;
    uint64_t unk06E8;
    uint64_t unk06F0;
    uint64_t unk06F8;
    uint64_t unk0700;
    uint64_t unk0708;
    uint64_t unk0710;
    uint64_t unk0718;
    uint64_t unk0720;
    uint64_t unk0728;
    uint64_t unk0730;
    uint64_t unk0738;
    uint64_t unk0740;
    uint64_t unk0748;
    uint64_t unk0750;
    uint64_t unk0758;
    uint64_t unk0760;
    uint64_t unk0768;
    uint64_t unk0770;
    uint64_t unk0778;
    uint64_t unk0780;
    uint64_t unk0788;
    uint64_t unk0790;
    uint64_t unk0798;
    uint64_t unk07A0;
    uint64_t unk07A8;
    uint64_t unk07B0;
    uint64_t unk07B8;
    uint64_t unk07C0;
    uint64_t unk07C8;
    uint64_t unk07D0;
    uint64_t unk07D8;
    uint64_t unk07E0;
    uint64_t unk07E8;
    uint64_t unk07F0;
    uint64_t unk07F8;
    uint64_t unk0800;
    uint64_t unk0808;
    uint64_t unk0810;
    uint64_t unk0818;
    uint64_t unk0820;
    uint64_t unk0828;
    uint64_t unk0830;
    uint64_t unk0838;
    uint64_t unk0840;
    uint64_t unk0848;
    uint64_t unk0850;
    uint64_t unk0858;
    uint64_t unk0860;
    uint64_t unk0868;
    uint64_t unk0870;
    uint64_t unk0878;
    uint64_t unk0880;
    uint64_t unk0888;
    uint64_t unk0890;
    uint64_t unk0898;
    uint64_t unk08A0;
    uint64_t unk08A8;
    uint64_t unk08B0;
    uint64_t unk08B8;
    uint64_t unk08C0;
    uint64_t unk08C8;
    uint64_t unk08D0;
    uint64_t unk08D8;
    uint64_t unk08E0;
    uint64_t unk08E8;
    uint64_t unk08F0;
    uint64_t unk08F8;
    uint64_t unk0900;
    uint64_t unk0908;
    uint64_t unk0910;
    uint64_t unk0918;
    uint64_t unk0920;
    uint64_t unk0928;
    uint64_t unk0930;
    uint64_t unk0938;
    uint64_t unk0940;
    uint64_t unk0948;
    uint64_t unk0950;
    uint64_t unk0958;
    uint64_t unk0960;
    uint64_t unk0968;
    uint64_t unk0970;
    uint64_t unk0978;
    uint64_t unk0980;
    uint64_t unk0988;
    uint64_t unk0990;
    uint64_t unk0998;
    uint64_t unk09A0;
    uint64_t unk09A8;
    uint64_t unk09B0;
    uint64_t unk09B8;
    uint64_t unk09C0;
    uint64_t unk09C8;
    uint64_t unk09D0;
    uint64_t unk09D8;
    uint64_t unk09E0;
    uint64_t unk09E8;
    uint64_t unk09F0;
    uint64_t unk09F8;
    uint64_t unk0A00;
    uint64_t unk0A08;
    uint64_t unk0A10;
    uint64_t unk0A18;
    uint64_t unk0A20;
    uint64_t unk0A28;
    uint64_t unk0A30;
    uint64_t unk0A38;
    uint64_t unk0A40;
    uint64_t unk0A48;
    uint64_t unk0A50;
    uint64_t unk0A58;
    uint64_t unk0A60;
    uint64_t unk0A68;
    uint64_t unk0A70;
    uint64_t unk0A78;
    uint64_t unk0A80;
    uint64_t unk0A88;
    uint64_t unk0A90;
    uint64_t unk0A98;
    uint64_t unk0AA0;
    uint64_t unk0AA8;
    uint64_t unk0AB0;
    uint64_t unk0AB8;
    uint64_t unk0AC0;
    uint64_t unk0AC8;
    uint64_t unk0AD0;
    uint64_t unk0AD8;
    uint64_t unk0AE0;
    uint64_t unk0AE8;
    uint64_t unk0AF0;
    uint64_t unk0AF8;
    uint64_t unk0B00;
    uint64_t unk0B08;
    uint64_t unk0B10;
    uint64_t unk0B18;
    uint64_t unk0B20;
    uint64_t unk0B28;
    uint64_t unk0B30;
    uint64_t unk0B38;
    uint64_t unk0B40;
    uint64_t unk0B48;
    uint64_t unk0B50;
    uint64_t unk0B58;
    uint64_t unk0B60;
    uint64_t unk0B68;
    uint64_t unk0B70;
    uint64_t unk0B78;
    uint64_t unk0B80;
    uint64_t unk0B88;
    uint64_t unk0B90;
    uint64_t unk0B98;
    uint64_t unk0BA0;
    uint64_t unk0BA8;
    uint64_t unk0BB0;
    uint64_t unk0BB8;
    uint64_t unk0BC0;
    uint64_t unk0BC8;
    uint64_t unk0BD0;
    uint64_t unk0BD8;
    uint64_t unk0BE0;
    uint64_t unk0BE8;
    uint64_t unk0BF0;
    uint64_t unk0BF8;
    uint64_t unk0C00;
    uint64_t unk0C08;
    uint64_t unk0C10;
    uint64_t unk0C18;
    uint64_t unk0C20;
    uint64_t unk0C28;
    uint64_t unk0C30;
    uint64_t unk0C38;
    uint64_t unk0C40;
    uint64_t unk0C48;
    uint64_t unk0C50;
    uint64_t unk0C58;
    uint64_t unk0C60;
    uint64_t unk0C68;
    uint64_t unk0C70;
    uint64_t unk0C78;
    uint64_t unk0C80;
    uint64_t unk0C88;
    uint64_t unk0C90;
    uint64_t unk0C98;
    uint64_t unk0CA0;
    uint64_t unk0CA8;
    uint64_t unk0CB0;
    uint64_t unk0CB8;
    uint64_t unk0CC0;
    uint64_t unk0CC8;
    uint64_t unk0CD0;
    uint64_t unk0CD8;
    uint64_t unk0CE0;
    uint64_t unk0CE8;
    uint64_t unk0CF0;
    uint64_t unk0CF8;
    uint64_t unk0D00;
    uint64_t unk0D08;
    uint64_t unk0D10;
    uint64_t unk0D18;
    uint64_t unk0D20;
    uint64_t unk0D28;
    uint64_t unk0D30;
    uint64_t unk0D38;
    uint64_t unk0D40;
    uint64_t unk0D48;
    uint64_t unk0D50;
    uint64_t unk0D58;
    uint64_t unk0D60;
    uint64_t unk0D68;
    uint64_t unk0D70;
    uint64_t unk0D78;
    uint64_t unk0D80;
    uint64_t unk0D88;
    uint64_t unk0D90;
    uint64_t unk0D98;
    uint64_t unk0DA0;
    uint64_t unk0DA8;
    uint64_t unk0DB0;
    uint64_t unk0DB8;
    uint64_t unk0DC0;
    uint64_t unk0DC8;
    uint64_t unk0DD0;
    uint64_t unk0DD8;
    uint64_t unk0DE0;
    uint64_t unk0DE8;
    uint64_t unk0DF0;
    uint64_t unk0DF8;
    uint64_t unk0E00;
    uint64_t unk0E08;
    uint64_t unk0E10;
    uint64_t unk0E18;
    uint64_t unk0E20;
    uint64_t unk0E28;
    uint64_t unk0E30;
    uint64_t unk0E38;
    uint64_t unk0E40;
    uint64_t unk0E48;
    uint64_t unk0E50;
    uint64_t unk0E58;
    uint64_t unk0E60;
    uint64_t unk0E68;
    uint64_t unk0E70;
    uint64_t unk0E78;
    uint64_t unk0E80;
    uint64_t unk0E88;
    uint64_t unk0E90;
    uint64_t unk0E98;
    uint64_t unk0EA0;
    uint64_t unk0EA8;
    uint64_t unk0EB0;
    uint64_t unk0EB8;
    uint64_t unk0EC0;
    uint64_t unk0EC8;
    uint64_t unk0ED0;
    uint64_t unk0ED8;
    uint64_t unk0EE0;
    uint64_t unk0EE8;
    uint64_t unk0EF0;
    uint64_t unk0EF8;
    uint64_t unk0F00;
    uint64_t unk0F08;
    uint64_t unk0F10;
    uint64_t unk0F18;
    uint64_t unk0F20;
    uint64_t unk0F28;
    uint64_t unk0F30;
    uint64_t unk0F38;
    uint64_t unk0F40;
    uint64_t unk0F48;
    uint64_t unk0F50;
    uint64_t unk0F58;
    uint64_t unk0F60;
    uint64_t unk0F68;
    uint64_t unk0F70;
    uint64_t unk0F78;
    uint64_t unk0F80;
    uint64_t unk0F88;
    uint64_t unk0F90;
    uint64_t unk0F98;
    uint64_t unk0FA0;
    uint64_t unk0FA8;
    uint64_t unk0FB0;
    uint64_t unk0FB8;
    uint64_t unk0FC0;
    uint64_t unk0FC8;
    uint64_t unk0FD0;
    uint64_t unk0FD8;
    uint64_t unk0FE0;
    uint64_t unk0FE8;
    uint64_t unk0FF0;
    uint64_t unk0FF8;
    uint64_t unk1000;
    uint64_t unk1008;
    uint64_t unk1010;
    uint64_t unk1018;
    uint64_t unk1020;
    uint64_t unk1028;
    uint64_t unk1030;
    uint64_t unk1038;
    uint64_t unk1040;
    uint64_t unk1048;
    uint64_t unk1050;
    uint64_t unk1058;
    uint64_t unk1060;
    uint64_t unk1068;
    uint64_t unk1070;
    uint64_t unk1078;
    uint64_t unk1080;
    uint64_t unk1088;
    uint64_t unk1090;
    uint64_t unk1098;
    uint64_t unk10A0;
    uint64_t unk10A8;
    uint64_t unk10B0;
    uint64_t unk10B8;
    uint64_t unk10C0;
    uint64_t unk10C8;
    uint64_t unk10D0;
    uint64_t unk10D8;
    uint64_t unk10E0;
    uint64_t unk10E8;
    uint64_t unk10F0;
    uint64_t unk10F8;
    uint64_t unk1100;
    uint64_t unk1108;
    uint64_t unk1110;
    uint64_t unk1118;
    uint64_t unk1120;
    uint64_t unk1128;
    uint64_t unk1130;
    uint64_t unk1138;
    uint64_t unk1140;
    uint64_t unk1148;
    uint64_t unk1150;
    uint64_t unk1158;
    uint64_t unk1160;
    uint64_t unk1168;
    uint64_t unk1170;
    uint64_t unk1178;
    uint64_t unk1180;
    uint64_t unk1188;
    uint64_t unk1190;
    uint64_t unk1198;
    uint64_t unk11A0;
    uint64_t unk11A8;
    uint64_t unk11B0;
    uint64_t unk11B8;
    uint64_t unk11C0;
    uint64_t unk11C8;
    uint64_t unk11D0;
    uint64_t unk11D8;
    uint64_t unk11E0;
    uint64_t unk11E8;
    uint64_t unk11F0;
    uint64_t unk11F8;
    uint64_t unk1200;
    uint64_t unk1208;
    uint64_t unk1210;
    uint64_t unk1218;
    uint64_t unk1220;
    uint64_t unk1228;
    uint64_t unk1230;
    uint64_t unk1238;
    uint64_t unk1240;
    uint64_t unk1248;
    uint64_t unk1250;
    uint64_t unk1258;
    uint64_t unk1260;
    uint64_t unk1268;
    uint64_t unk1270;
    uint64_t unk1278;
    uint64_t unk1280;
    uint64_t unk1288;
    uint64_t unk1290;
    uint64_t unk1298;
    uint64_t unk12A0;
    uint64_t unk12A8;
    uint64_t unk12B0;
    uint64_t unk12B8;
    uint64_t unk12C0;
    uint64_t unk12C8;
    uint64_t unk12D0;
    uint64_t unk12D8;
    uint64_t unk12E0;
    uint64_t unk12E8;
    uint64_t unk12F0;
    uint64_t unk12F8;
    uint64_t unk1300;
    uint64_t unk1308;
    uint64_t unk1310;
    uint64_t unk1318;
    uint64_t unk1320;
    uint64_t unk1328;
    uint64_t unk1330;
    uint64_t unk1338;
    uint64_t unk1340;
    uint64_t unk1348;
    uint64_t unk1350;
    uint64_t unk1358;
    uint64_t unk1360;
    uint64_t unk1368;
    uint64_t unk1370;
    uint64_t unk1378;
    uint64_t unk1380;
    uint64_t unk1388;
    uint64_t unk1390;
    uint64_t unk1398;
    uint64_t unk13A0;
    uint64_t unk13A8;
    uint64_t unk13B0;
    uint64_t unk13B8;
    uint64_t unk13C0;
    uint64_t unk13C8;
    uint64_t unk13D0;
    uint64_t unk13D8;
    uint64_t unk13E0;
    uint64_t unk13E8;
    uint64_t unk13F0;
    uint64_t unk13F8;
    uint64_t unk1400;
    uint64_t unk1408;
    uint64_t unk1410;
    uint64_t unk1418;
    uint64_t unk1420;
    uint64_t unk1428;
    uint64_t unk1430;
    uint64_t unk1438;
    uint64_t unk1440;
    uint64_t unk1448;
    uint64_t unk1450;
    uint64_t unk1458;
    uint64_t unk1460;
    uint64_t unk1468;
    uint64_t unk1470;
    uint64_t unk1478;
    uint64_t unk1480;
    uint64_t unk1488;
    uint64_t unk1490;
    uint64_t unk1498;
    uint64_t unk14A0;
    uint64_t unk14A8;
    uint64_t unk14B0;
    uint64_t unk14B8;
    uint64_t unk14C0;
    uint64_t unk14C8;
    uint64_t unk14D0;
    uint64_t unk14D8;
    uint64_t unk14E0;
    uint64_t unk14E8;
    uint64_t unk14F0;
    uint64_t unk14F8;
    uint64_t unk1500;
    uint64_t unk1508;
    uint64_t unk1510;
    uint64_t unk1518;
    uint64_t unk1520;
    uint64_t unk1528;
    uint64_t unk1530;
    uint64_t unk1538;
    uint64_t unk1540;
    uint64_t unk1548;
    uint64_t unk1550;
    uint64_t unk1558;
    uint64_t unk1560;
    uint64_t unk1568;
    uint64_t unk1570;
    uint64_t unk1578;
    uint64_t unk1580;
    uint64_t unk1588;
    uint64_t unk1590;
    uint64_t unk1598;
    uint64_t unk15A0;
    uint64_t unk15A8;
    uint64_t unk15B0;
    uint64_t unk15B8;
    uint64_t unk15C0;
    uint64_t unk15C8;
    uint64_t unk15D0;
    uint64_t unk15D8;
    uint64_t unk15E0;
    uint64_t unk15E8;
    uint64_t unk15F0;
    uint64_t unk15F8;
    uint64_t unk1600;
    uint64_t unk1608;
    uint64_t unk1610;
    uint64_t unk1618;
    uint64_t unk1620;
    uint64_t unk1628;
    uint64_t unk1630;
    uint64_t unk1638;
    uint64_t unk1640;
    uint64_t unk1648;
    uint64_t unk1650;
    uint64_t unk1658;
    uint64_t unk1660;
    uint64_t unk1668;
    uint64_t unk1670;
    uint64_t unk1678;
    uint64_t unk1680;
    uint64_t unk1688;
    uint64_t unk1690;
    uint64_t unk1698;
    uint64_t unk16A0;
    uint64_t unk16A8;
    uint64_t unk16B0;
    uint64_t unk16B8;
    uint64_t unk16C0;
    uint64_t unk16C8;
    uint64_t unk16D0;
    uint64_t unk16D8;
    uint64_t unk16E0;
    uint64_t unk16E8;
    uint64_t unk16F0;
    uint64_t unk16F8;
    uint64_t unk1700;
    uint64_t unk1708;
    uint64_t unk1710;
    uint64_t unk1718;
    uint64_t unk1720;
    uint64_t unk1728;
    uint64_t unk1730;
    uint64_t unk1738;
    uint64_t unk1740;
    uint64_t unk1748;
    uint64_t unk1750;
    uint64_t unk1758;
    uint64_t unk1760;
    uint64_t unk1768;
    uint64_t unk1770;
    uint64_t unk1778;
    uint64_t unk1780;
    uint64_t unk1788;
    uint64_t unk1790;
    uint64_t unk1798;
    uint64_t unk17A0;
    uint64_t unk17A8;
    uint64_t unk17B0;
    uint64_t unk17B8;
    uint64_t unk17C0;
    uint64_t unk17C8;
    uint64_t unk17D0;
    uint64_t unk17D8;
    uint64_t unk17E0;
    uint64_t unk17E8;
    uint64_t unk17F0;
    uint64_t unk17F8;
    uint64_t unk1800;
    uint64_t unk1808;
    uint64_t unk1810;
    uint64_t unk1818;
    uint64_t unk1820;
    uint64_t unk1828;
    uint64_t unk1830;
    uint64_t unk1838;
    uint64_t unk1840;
    uint64_t unk1848;
    uint64_t unk1850;
    uint64_t unk1858;
    uint64_t unk1860;
    uint64_t unk1868;
    uint64_t unk1870;
    uint64_t unk1878;
    uint64_t unk1880;
    uint64_t unk1888;
    uint64_t unk1890;
    uint64_t unk1898;
    uint64_t unk18A0;
    uint64_t unk18A8;
    uint64_t unk18B0;
    uint64_t unk18B8;
    uint64_t unk18C0;
    uint64_t unk18C8;
    uint64_t unk18D0;
    uint64_t unk18D8;
    uint64_t unk18E0;
    uint64_t unk18E8;
    uint64_t unk18F0;
    uint64_t unk18F8;
    uint64_t unk1900;
    uint64_t unk1908;
    uint64_t unk1910;
    uint64_t unk1918;
    uint64_t unk1920;
    uint64_t unk1928;
    uint64_t unk1930;
    uint64_t unk1938;
    uint64_t unk1940;
    uint64_t unk1948;
    uint64_t unk1950;
    uint64_t unk1958;
    uint64_t unk1960;
    uint64_t unk1968;
    uint64_t unk1970;
    uint64_t unk1978;
    uint64_t unk1980;
    uint64_t unk1988;
    uint64_t unk1990;
    uint64_t unk1998;
    uint64_t unk19A0;
    uint64_t unk19A8;
    uint64_t unk19B0;
    uint64_t unk19B8;
    uint64_t unk19C0;
    uint64_t unk19C8;
    uint64_t unk19D0;
    uint64_t unk19D8;
    uint64_t unk19E0;
    uint64_t unk19E8;
    uint64_t unk19F0;
    uint64_t unk19F8;
    uint64_t unk1A00;
    uint64_t unk1A08;
    uint64_t unk1A10;
    uint64_t unk1A18;
    uint64_t unk1A20;
    uint64_t unk1A28;
    uint64_t unk1A30;
    uint64_t unk1A38;
    uint64_t unk1A40;
    uint64_t unk1A48;
    uint64_t unk1A50;
    uint64_t unk1A58;
    uint64_t unk1A60;
    uint64_t unk1A68;
    uint64_t unk1A70;
    uint64_t unk1A78;
    uint64_t unk1A80;
    uint64_t unk1A88;
    uint64_t unk1A90;
    uint64_t unk1A98;
    uint64_t unk1AA0;
    uint64_t unk1AA8;
    uint64_t unk1AB0;
    uint64_t unk1AB8;
    uint64_t unk1AC0;
    uint64_t unk1AC8;
    uint64_t unk1AD0;
    uint64_t unk1AD8;
    uint64_t unk1AE0;
    uint64_t unk1AE8;
    uint64_t unk1AF0;
    uint64_t unk1AF8;
    uint64_t unk1B00;
    uint64_t unk1B08;
    uint64_t unk1B10;
    uint64_t unk1B18;
    uint64_t unk1B20;
    uint64_t unk1B28;
    uint64_t unk1B30;
    uint64_t unk1B38;
    uint64_t unk1B40;
    uint64_t unk1B48;
    uint64_t unk1B50;
    uint64_t unk1B58;
    uint64_t unk1B60;
    uint64_t unk1B68;
    uint64_t unk1B70;
    uint64_t unk1B78;
    uint64_t unk1B80;
    uint64_t unk1B88;
    uint64_t unk1B90;
    uint64_t unk1B98;
    uint64_t unk1BA0;
    uint64_t unk1BA8;
    uint64_t unk1BB0;
    uint64_t unk1BB8;
    uint64_t unk1BC0;
    uint64_t unk1BC8;
    uint64_t unk1BD0;
    uint64_t unk1BD8;
    uint64_t unk1BE0;
    uint64_t unk1BE8;
    uint64_t unk1BF0;
    uint64_t unk1BF8;
    uint64_t unk1C00;
    uint64_t unk1C08;
    uint64_t unk1C10;
    uint64_t unk1C18;
    uint64_t unk1C20;
    uint64_t unk1C28;
    uint64_t unk1C30;
    uint64_t unk1C38;
    uint64_t unk1C40;
    uint64_t unk1C48;
    uint64_t unk1C50;
    uint64_t unk1C58;
    uint64_t unk1C60;
    uint64_t unk1C68;
    uint64_t unk1C70;
    uint64_t unk1C78;
    uint64_t unk1C80;
    uint64_t unk1C88;
    uint64_t unk1C90;
    uint64_t unk1C98;
    uint64_t unk1CA0;
    uint64_t unk1CA8;
    uint64_t unk1CB0;
    uint64_t unk1CB8;
    uint64_t unk1CC0;
    uint64_t unk1CC8;
    uint64_t unk1CD0;
    uint64_t unk1CD8;
    uint64_t unk1CE0;
    uint64_t unk1CE8;
    uint64_t unk1CF0;
    uint64_t unk1CF8;
    uint64_t unk1D00;
    uint64_t unk1D08;
    uint64_t unk1D10;
    uint64_t unk1D18;
    uint64_t unk1D20;
    uint64_t unk1D28;
    uint64_t unk1D30;
    uint64_t unk1D38;
    uint64_t unk1D40;
    uint64_t unk1D48;
    uint64_t unk1D50;
    uint64_t unk1D58;
    uint64_t unk1D60;
    uint64_t unk1D68;
    uint64_t unk1D70;
    uint64_t unk1D78;
    uint64_t unk1D80;
    uint64_t unk1D88;
    uint64_t unk1D90;
    uint64_t unk1D98;
    uint64_t unk1DA0;
    uint64_t unk1DA8;
    uint64_t unk1DB0;
    uint64_t unk1DB8;
    uint64_t unk1DC0;
    uint64_t unk1DC8;
    uint64_t unk1DD0;
    uint64_t unk1DD8;
    uint64_t unk1DE0;
    uint64_t unk1DE8;
    uint64_t unk1DF0;
    Unknown_Array names;
};

extern Unknown_Owner* BSTSingletonSDMBase_pinstanceS_Archive2;

// What is done with each name of the list: it is added to the owner's names.
struct Unknown_AddName {
    void operator()(const char* apName) const { BSTSingletonSDMBase_pinstanceS_Archive2->names.Add(apName); }
};

// Calls arFunctor with every name of a comma-separated list, leading tabs and spaces skipped.
// src: PC_PDB_2019 0x141b736b0
void BSResource_TraverseNameTextList_lambda_31941621(const char* apNameTextList, const Unknown_AddName& arFunctor)
{
    enum {
        kSkipSpace,
        kName,
        kDone
    };
    char name[260];
    char* out = nullptr;
    int c = 0;
    int state = kSkipSpace;
    while (state != kDone) {
        switch (state) {
        case kSkipSpace:
            c = *apNameTextList++;
            if (c == 0) {
                state = kDone;
            } else if (c != '\t' && c != ' ') {
                state = kName;
                out = name;
            }
            break;
        case kName:
            if (c == 0) {
                *out = 0;
                arFunctor(name);
                state = kDone;
            } else if (c != ',') {
                *out++ = static_cast<char>(c);
                c = *apNameTextList++;
            } else {
                *out = 0;
                arFunctor(name);
                state = kSkipSpace;
            }
            break;
        }
    }
}
}   // namespace ns_BSResource_TraverseNameTextList_lambda_31941621

// @f4 0x141b73810  bsresource/bsresourceutil.h:156
namespace ns_BSResource_TraverseNameTextList_lambda_427b6610 {


template <class K>
struct BSTScatterTableDefaultHashPolicy;



template <class K, class V, class P, class H, class A, int N>
struct BSTScatterTableTraits;

template <class T>
class BSTScatterTableBase
{
protected:
    bool SetAtImpl(const BSFixedString& arKey, const BSFixedString& arValue);
};

typedef BSTScatterTableTraits<
    BSFixedString,
    BSFixedString,
    BSTSetKeyValuePolicy,
    BSTScatterTableDefaultHashPolicy<BSFixedString>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, BSTSetKeyValuePolicy> >,
    8>
    NameTraits;

class NameSet : public BSTScatterTableBase<NameTraits>
{
public:
    void Insert(const BSFixedString& arName) { SetAtImpl(arName, arName); }
};

struct ArchiveManagerBase
{
    uint8_t data[0x1dd0];
};

struct ArchiveManager : ArchiveManagerBase
{
    void AddName(const char* apName) { names.Insert(BSFixedString(apName)); }

    NameSet names;
};

extern "C" ArchiveManager* BSTSingletonSDMBase_pinstanceS_Archive2;

struct NameCollectorFunctor
{
    void operator()(const char* apName) const { BSTSingletonSDMBase_pinstanceS_Archive2->AddName(apName); }
};

namespace BSResource
{

// src: PC_PDB_2019 0x141b73810
template <class F>
void TraverseNameTextList(const char* apNameTextList, const F& arFunctor)
{
    char name[260];
    const char* p = apNameTextList;
    char* pEnd = 0;
    int c = 0;
    int state = 0;
    do
    {
        switch (state)
        {
        case 0:
            c = *p++;
            if (c == 0)
            {
                state = 2;
            }
            else if (c != '\t' && c != ' ')
            {
                state = 1;
                pEnd = name;
            }
            break;
        case 1:
            if (c == 0)
            {
                *pEnd = 0;
                arFunctor(name);
                state = 2;
            }
            else if (c != ',')
            {
                *pEnd++ = static_cast<char>(c);
                c = *p++;
            }
            else
            {
                *pEnd = 0;
                arFunctor(name);
                state = 0;
            }
            break;
        }
    } while (state != 2);
}

template void TraverseNameTextList<NameCollectorFunctor>(const char*, const NameCollectorFunctor&);

}
}   // namespace ns_BSResource_TraverseNameTextList_lambda_427b6610

// @f4 0x141b73ff0  bsresource/BSResourceArchive2.cpp:1213
namespace ns_BSResource_Archive2_AsyncReaderStream_ctor_BSTSmartPointer {

namespace BSResource {
    class __declspec(novtable) Stream {
    public:
        __forceinline Stream(uint32_t totalSize, uint32_t flags) : flags(flags), position(0), totalSize(totalSize) {}
        virtual ~Stream();

        uint32_t flags;
        uint32_t position;
        uint32_t totalSize;
    };

    namespace Archive2 {
        struct ArchiveFile {
            __forceinline void IncRef() {
                long current = refs;
                for (;;) {
                    long expected = current;
                    current = _InterlockedCompareExchange(&refs, expected + 0x1000, expected);
                    if (current == expected) {
                        break;
                    }
                }
            }

            uint64_t unk00;
            uint32_t unk08;
            volatile long refs;
            uint32_t size;
        };

        template<class T> struct ArchivePointer {
            __forceinline ArchivePointer(const ArchivePointer& other) : object(other.object) {
                if (other.object) {
                    other.object->IncRef();
                }
            }

            T* object;
        };

        class AsyncReaderStream : public Stream {
        public:
            __forceinline AsyncReaderStream(const ArchivePointer<ArchiveFile>& file, void* reader, uint32_t flags, const BSFixedString& name)
                : Stream(file.object->size, flags), file(file), reader(reader), pending(0), name(name) {}
            virtual ~AsyncReaderStream();

            AsyncReaderStream* BSResource_Archive2_AsyncReaderStream_ctor_BSTSmartPointer(const ArchivePointer<ArchiveFile>& file, void* reader, uint32_t flags, const BSFixedString& name);

            ArchivePointer<ArchiveFile> file;
            void* reader;
            uint64_t pending;
            BSFixedString name;
        };

        // Constructs the stream in place.
        AsyncReaderStream* AsyncReaderStream::BSResource_Archive2_AsyncReaderStream_ctor_BSTSmartPointer(const ArchivePointer<ArchiveFile>& arspSource, void* aStartOffset, uint32_t aSizeInArchive, const BSFixedString& arNameText) {
            this->AsyncReaderStream::AsyncReaderStream(arspSource, aStartOffset, aSizeInArchive, arNameText);
            return this;
        }
    }
}
}   // namespace ns_BSResource_Archive2_AsyncReaderStream_ctor_BSTSmartPointer

// @f4 0x141b74500  bsresource/BSResourceArchive2.cpp:536
namespace ns_BSResource_Archive2_Index_Entry_ctor_Loose {
namespace BSResource {
struct FileID {unsigned uiFile,uiExt;};struct ID:FileID {unsigned uiDir;ID(const ID& other){uiFile=other.uiFile;uiExt=other.uiExt;uiDir=other.uiDir;}};class Location;
namespace Archive2 {class Index {public:
 struct EntryHeader {ID NameID;unsigned char DataFileIndex,ChunkCount;unsigned short ChunkOffsetOrType;EntryHeader(const ID& id):NameID(id),DataFileIndex(0),ChunkCount(0),ChunkOffsetOrType(0){}};
 struct Loose {Location* pLocation;BSFixedString NameText;Loose(Loose&& other):pLocation(other.pLocation),NameText(static_cast<BSFixedString&&>(other.NameText)){other.pLocation=0;}};
 class Entry:public EntryHeader {public:char Buffer[16];BSFixedString StringName;Entry(const ID&,Loose&&);};
};
// src: PC_PDB_2019 0x141b74500
Index::Entry::Entry(const ID& arNameID,Loose&& amLoose):EntryHeader(arNameID){new(Buffer)Loose(static_cast<Loose&&>(amLoose));StringName=reinterpret_cast<Loose*>(Buffer)->NameText;}
}}


}   // namespace ns_BSResource_Archive2_Index_Entry_ctor_Loose

// @f4 0x141b74db0  bsresource/BSResourceArchive2.cpp:2024
namespace ns_BSResource_SDirectory2_ThreadCursor_ctor {
extern "C" {
    void BSTArrayBase_ctor(BSTArrayBase* self);
    void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
    bool BSTArrayBase_InitialReserve(BSTArrayBase* self, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);
    void BSThreadEvent_RegisterSink(void* sink);

}

extern const void* const BSTEventSink_BSThreadEvent_ThreadEvent_vftable[];
extern void* BSTSingletonSDMBase_pinstanceS_SDirectory2;
extern const void* const BSResource_SDirectory2_ThreadCursor_vftable[];
extern uint32_t (*imp_TlsAlloc)();

namespace BSThreadEvent
{
    struct ThreadEvent;
}


namespace BSResource
{
    class SDirectory2
    {
    public:
        class Cursor;
        class ThreadCursor;
    };
}

namespace BSResource
{
    class SDirectory2::ThreadCursor : public BSTEventSink<BSThreadEvent::ThreadEvent>
    {
    public:
        ThreadCursor();
        virtual void ProcessEvent(const BSThreadEvent::ThreadEvent* event, void* source);

        uint8_t pad08[4];
        uint32_t Lock;
        BSTArrayHeapAllocator CursorAAlloc;
        BSTArrayBase CursorABase;
        uint8_t pad24[4];
        uint32_t TlsSlot;
    };

    // src: PC_PDB_2019 0x141b74db0
    SDirectory2::ThreadCursor::ThreadCursor()
    {
        reinterpret_cast<const void**>(this)[0] = BSTEventSink_BSThreadEvent_ThreadEvent_vftable;
        void* singleton = reinterpret_cast<uint8_t*>(this) + 8;
        if (singleton) {
            BSTSingletonSDMBase_pinstanceS_SDirectory2 = reinterpret_cast<uint8_t*>(singleton) - 8;
        } else {
            BSTSingletonSDMBase_pinstanceS_SDirectory2 = nullptr;
        }
        reinterpret_cast<const void**>(this)[0] = BSResource_SDirectory2_ThreadCursor_vftable;
        Lock = 0;
        BSTArrayHeapAllocator* alloc = reinterpret_cast<BSTArrayHeapAllocator*>(reinterpret_cast<uint8_t*>(this) + 0x10);
        BSTArrayHeapAllocator_ctor(alloc);
        BSTArrayBase* array = reinterpret_cast<BSTArrayBase*>(reinterpret_cast<uint8_t*>(alloc) + 0x10);
        BSTArrayBase_ctor(array);
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(alloc);
        BSTArrayBase_InitialReserve(array, functor, 0x40, 8);
        TlsSlot = imp_TlsAlloc();
        BSThreadEvent_RegisterSink(this);
    }
}
}   // namespace ns_BSResource_SDirectory2_ThreadCursor_ctor

// @f4 0x141b75ac0  bsresource/BSResourceArchive2.cpp:592
namespace ns_BSResource_Archive2_Index_Entry_operator_assign {

namespace BSResource {

struct FileID {
    uint32_t uiFile;
    uint32_t uiExt;
};

struct ID : public FileID {
    uint32_t uiDir;
};

namespace Archive2 {
class Index {
public:
    struct EntryHeader {
        ID kNameID;
        uint8_t ucFlags;
        uint8_t ucPad0D;
        uint16_t usChunkCount;

        EntryHeader& operator=(const EntryHeader& arRhs) {
            kNameID.uiDir = arRhs.kNameID.uiDir;
            uint64_t fileID = arRhs.kNameID.uiFile | (static_cast<uint64_t>(arRhs.kNameID.uiExt) << 32);
            kNameID.uiFile = static_cast<uint32_t>(fileID);
            kNameID.uiExt = static_cast<uint32_t>(fileID >> 32);
            ucFlags = arRhs.ucFlags;
            ucPad0D = arRhs.ucPad0D;
            usChunkCount = arRhs.usChunkCount;
            return *this;
        }
    };

    struct StringBuffer {
        uint64_t uiData;
        BSFixedString kName;
    };

    struct BinaryBuffer {
        uint64_t uiData0;
        uint64_t uiData1;
    };

    class Entry : public EntryHeader {
    public:
        const Entry& operator=(const Entry& arRhs);

        char Buffer[16];
        BSFixedString StringName;
    };
};

// src: PC_PDB_2019 0x141b75ac0
const Index::Entry& Index::Entry::operator=(const Index::Entry& arRhs) {
    if (usChunkCount == 0) {
        if (arRhs.usChunkCount == 0) {
            *reinterpret_cast<StringBuffer*>(Buffer) = *reinterpret_cast<const StringBuffer*>(arRhs.Buffer);
        } else {
            reinterpret_cast<StringBuffer*>(Buffer)->~StringBuffer();
            new (Buffer) BinaryBuffer(*reinterpret_cast<const BinaryBuffer*>(arRhs.Buffer));
        }
    } else {
        if (arRhs.usChunkCount != 0) {
            *reinterpret_cast<BinaryBuffer*>(Buffer) = *reinterpret_cast<const BinaryBuffer*>(arRhs.Buffer);
        } else {
            new (Buffer) StringBuffer(*reinterpret_cast<const StringBuffer*>(arRhs.Buffer));
        }
    }

    StringName = arRhs.StringName;
    EntryHeader::operator=(arRhs);
    return *this;
}

} // namespace Archive2
} // namespace BSResource
}   // namespace ns_BSResource_Archive2_Index_Entry_operator_assign

// @f4 0x141b768f0  bsresource/BSResourceArchive2.cpp:846
namespace ns_BSResource_Archive2_Index_AddDataFromReader {
class BSStringPool {public:class Entry;};
struct BSTSmartPointerIntrusiveRefCount;
template<class T,class Policy=BSTSmartPointerIntrusiveRefCount>class BSTSmartPointer
{
public:T* p;
};
namespace BSResource
{
 enum ErrorCode:unsigned int {kNone=0,kNotExist=1,kInvalidPath=2,kFileError=3,kInvalidType=4,kMemoryError=5,kBusy=6,kInvalidParam=7,kUnsupported=8};
 class Info;
 class Location;
 class StreamBase
 {
 public:
  virtual ~StreamBase();
  virtual ErrorCode DoOpen();
  virtual void DoClose();
  virtual unsigned __int64 DoGetKey()const;
  virtual ErrorCode DoGetInfo(Info&);
  unsigned int uiTotalSize,uiFlags;
 };
 class Stream:public StreamBase
 {
 public:
  virtual void DoClone(BSTSmartPointer<Stream>&)const;
  virtual ErrorCode DoRead(void*,unsigned __int64,unsigned __int64&)const;
  virtual ErrorCode DoReadAt(void*,unsigned __int64,unsigned __int64,unsigned __int64&)const;
  ErrorCode ReadAt(void* buffer,unsigned __int64 offset,unsigned __int64 bytes,unsigned __int64& read)const
  {return (uiFlags&1)?kUnsupported:DoReadAt(buffer,bytes,offset,read);}
 };
 class AsyncStream;
 struct FileID
 {
  FileID():uiFile(0),uiExt(0){}
  unsigned __int64 GetHash()const{return (static_cast<unsigned __int64>(uiExt)<<32)|uiFile;}
  bool operator==(const FileID& other)const{return GetHash()==other.GetHash();}
  bool operator<(const FileID& other)const{return GetHash()<other.GetHash();}
  unsigned int uiFile,uiExt;
 };
 struct ID:FileID
 {
  ID():uiDir(0){}
  bool operator==(const ID& other)const{return (uiDir==other.uiDir)&FileID::operator==(other);}
  bool operator<(const ID& other)const{return (uiDir<other.uiDir)|((uiDir==other.uiDir)&FileID::operator<(other));}
  unsigned int uiDir;
 };
 namespace Archive2
 {
  class DataReader
  {
  public:
   class DataLoader
   {
   public:
    ErrorCode FillIOBuffer(const BSTSmartPointer<Stream>& stream)
    {
     unsigned __int64 read=0;
     ErrorCode result=stream.p->ReadAt(Buffer.pPtr,Position,0x100000,read);
     IOBufferPos=0;Position+=read;IOBufferEnd=read;
     return result;
    }
    ErrorCode GetData(const BSTSmartPointer<Stream>& stream,void* output,unsigned __int64 size)
    {
     char* destination=static_cast<char*>(output); // Q14: declared before result
     ErrorCode result=kNone;
     unsigned __int64 remaining=size; // Q14: separate count, declared after result for register order
     while(remaining && result==kNone)
     {
      if(IOBufferPos==IOBufferEnd)result=FillIOBuffer(stream);
      else
      {
       unsigned __int64 count=IOBufferEnd-IOBufferPos;
       if(remaining<count)count=remaining;
       memcpy_s(destination,remaining,static_cast<char*>(Buffer.pPtr)+IOBufferPos,count);
       IOBufferPos+=count;remaining-=count;destination+=count;
      }
     }
     return result;
    }
    MemoryManager::AutoScrapBuffer Buffer;
    BSTSmartPointer<Stream> spStream;
    unsigned __int64 InitialPosition,Position,IOBufferPos,IOBufferEnd;
   };
   class StringLoader:public DataLoader
   {
   public:
    ErrorCode NextString(const BSTSmartPointer<Stream>&);
    char CurrentString[260];
    unsigned int TotalStrings,NextStringIndex;
    unsigned short CurrentStringLength;
   };
   const char* QCurrentString()const;
   BSTSmartPointer<Stream> spStream;
   DataLoader* pDataLoader;
   StringLoader* pStringLoader;
   unsigned int TotalFiles;
  };
  class Index;
 }
}
namespace BSBTreeFile
{
 template<class Key,unsigned PageSize>struct PageBasics
 {
  struct InteriorNode {Key KeyA[204];unsigned __int64 uiPageIndexA[205];};
  static unsigned int QCount(const void* page){return *reinterpret_cast<const unsigned int*>(static_cast<const char*>(page)+PageSize-4);}
  static unsigned int QPosForKey(const InteriorNode* node,const Key& key)
  {
   unsigned int lower=0,upper=QCount(node);
   while(lower<upper)
   {
    unsigned int middle=(upper+lower)>>1;
    if(key==node->KeyA[middle]){upper=middle;break;}
    if(key<node->KeyA[middle])upper=middle;else lower=middle+1;
   }
   return upper;
  }
 };
 template<class Entry,class Key,unsigned PageSize>struct PGFSEDL:PageBasics<Key,PageSize>
 {
  typedef Entry EntryType;
  struct LeafNode {Entry EntryA[102];};
  static bool Search(const LeafNode*,const Key&,unsigned int&);
 };
 template<class Pager,class Impl,unsigned MaxDepth>class BPTree:public Impl
 {
 public:
  class PagePtr
  {
  public:
   PagePtr():pV(0){}
   union {typename Impl::InteriorNode* pIN;typename Impl::LeafNode* pLN;void* pV;};
   typename Impl::InteriorNode* QInterior()const{typename Impl::InteriorNode* node=pIN;return (Impl::QCount(node)&0x80000000)?0:node;} // Q14: local copy gives the conditional move
  };
  struct Cursor
  {
   struct PageEntry {PagePtr pPage;unsigned __int64 uiPageIndex;PageEntry():uiPageIndex(0){}};
   __declspec(align(8)) struct Positions {unsigned int uiPos[MaxDepth];}; // Q14: 8-byte alignment lets the zero fill inline as qword stores
   Cursor():uiDepth(0){memset(&uiPosA,0,sizeof(uiPosA));}
   void Clear()
   {
    if(uiDepth)
    {
     unsigned int last=uiDepth-1;
     do {PageA[last].uiPageIndex=0;uiPosA.uiPos[last]=0;}while(last--);
     uiDepth=0;
    }
   }
   PageEntry PageA[MaxDepth];Positions uiPosA;unsigned int uiDepth;
  };
  bool CursorInsertAt(Cursor&,const typename Impl::EntryType&,typename Impl::EntryType&,bool);
  Pager* pFPol;PagePtr pRoot;unsigned __int64 uiRootPageIndex;unsigned int uiActive,uiDepth;
 };
}
template<class KeyPointer,class Access>struct BSTSmallIndexScatterTableTraits
{
 typedef Access Accessor;
};
template<class Traits>class BSTSmallIndexScatterTable:public BSTSmallIndexScatterTableUtil,public Traits::Accessor
{
public:
 unsigned int* pTableA;
 unsigned int uiSize,uiMask,uiAvail,uiLastFree;
};
namespace BSResource {namespace Archive2 {
 class RegisteredEvent;class ClearRegistryEvent;
 class Index:public BSTEventSink<RegisteredEvent>,public BSTEventSink<ClearRegistryEvent>
 {
 public:
  class Pager;
  struct NameIDAccess {};
  struct Loose {Location* pLocation;BSFixedString NameText;};
  struct EntryHeader
  {
   EntryHeader():DataFileIndex(0),ChunkCount(0),ChunkOffsetOrType(16){}
   ID NameID;unsigned char DataFileIndex,ChunkCount;unsigned short ChunkOffsetOrType;
  };
  class Entry:public EntryHeader
  {
  public:
   Entry():EntryHeader(),StringName(){}
   ~Entry(){if(ChunkOffsetOrType==0)reinterpret_cast<Loose*>(Buffer)->~Loose();}
   char Buffer[16];BSFixedString StringName;
  };
  typedef BSBTreeFile::BPTree<Pager,BSBTreeFile::PGFSEDL<Entry,ID,4096>,16> Tree;
  class CursorWithEntry:public Tree::Cursor {public:CursorWithEntry():Tree::Cursor(),E(){}~CursorWithEntry(){Clear();}Entry E;};
  BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<ID*,NameIDAccess> > NameTable;
  BSTSmartPointer<Stream> DataFileA[256];
  BSTSmartPointer<AsyncStream> AsyncDataFileA[256];
  ID DataFileNameIDA[256];unsigned int DataFileCount;
  Tree Tr;BSReadWriteLock Lock;
  ErrorCode AddDataFromReader(const DataReader&,unsigned int);
 };
}}
// src: PC_PDB_2019 0x141b768f0
BSResource::ErrorCode BSResource::Archive2::Index::AddDataFromReader(const DataReader& arReader,unsigned int aDataFileIndex)
{
 Entry e;CursorWithEntry cursor;ErrorCode s=kNone;unsigned int ignored=0;
 for(unsigned int i=0;i<arReader.TotalFiles && s==kNone;++i)
 {
  s=arReader.pDataLoader->GetData(arReader.spStream,&e,sizeof(EntryHeader));
  if(s==kNone)
  {
   s=arReader.pDataLoader->GetData(arReader.spStream,e.Buffer,sizeof(e.Buffer));
   if(s==kNone)
   {
    s=arReader.pDataLoader->GetData(arReader.spStream,&ignored,sizeof(ignored));
    e.DataFileIndex=static_cast<unsigned char>(aDataFileIndex);
    const char* name=arReader.QCurrentString();
    if(name)
    {
     e.StringName=name;
     s=arReader.pStringLoader?arReader.pStringLoader->NextString(arReader.spStream):kUnsupported;
    }
    Tree& tree=Tr;
    unsigned int depth=0;bool found=false;
    if(cursor.PageA[0].pPage.pV!=tree.pRoot.pV){cursor.PageA[0].pPage=tree.pRoot;cursor.PageA[0].uiPageIndex=tree.uiRootPageIndex;}
    do
    {
     unsigned int current=depth;
     Tree::PagePtr& page=cursor.PageA[current].pPage;
     Tree::InteriorNode* node=page.QInterior();
     if(node)
     {
      unsigned int pos=Tree::QPosForKey(node,e.NameID);
      cursor.uiPosA.uiPos[current]=pos;++depth;
      if(cursor.PageA[depth].uiPageIndex!=node->uiPageIndexA[pos])
      {
       cursor.PageA[depth].pPage.pV=reinterpret_cast<void*>(node->uiPageIndexA[pos]);
       cursor.PageA[depth].uiPageIndex=node->uiPageIndexA[pos];
      }
     }
     else {found=Tree::Search(page.pLN,e.NameID,cursor.uiPosA.uiPos[current]);++depth;}
    }while(depth<tree.uiDepth);
    cursor.uiDepth=depth;
    tree.CursorInsertAt(cursor,e,cursor.E,found);
   }
  }
 }
 return s;
}
static_assert(sizeof(BSResource::Archive2::DataReader)==32,"Reader size");
static_assert(sizeof(BSResource::Archive2::Index::Entry)==40,"Entry size");
static_assert(sizeof(BSResource::Archive2::Index::CursorWithEntry)==368,"Cursor with entry size");
static_assert(offsetof(BSResource::Archive2::Index,Tr)==7224,"Tree offset");
static_assert(sizeof(BSResource::Archive2::Index)==7264,"Index size");

static_assert(sizeof(BSFixedString)==8,"Fixed string size");
static_assert(sizeof(MemoryManager::AutoScrapBuffer)==8,"Scrap buffer size");
static_assert(sizeof(BSResource::FileID)==8,"File ID size");
static_assert(sizeof(BSResource::ID)==12,"Resource ID size");
static_assert(sizeof(BSResource::Stream)==16,"Stream size");
static_assert(sizeof(BSResource::Archive2::DataReader::DataLoader)==48,"Data loader size");
static_assert(sizeof(BSResource::Archive2::DataReader::StringLoader)==320,"String loader size");
static_assert(sizeof(BSResource::Archive2::Index::EntryHeader)==16,"Entry header size");
static_assert(sizeof(BSResource::Archive2::Index::Loose)==16,"Loose payload size");
static_assert(sizeof(BSResource::Archive2::Index::Tree::Cursor)==328,"Tree cursor size");
static_assert(sizeof(BSResource::Archive2::Index::Tree)==32,"Tree size");
static_assert(offsetof(BSResource::Archive2::Index,NameTable)==16,"Name table offset");
static_assert(offsetof(BSResource::Archive2::Index,DataFileCount)==7216,"Data file count offset");
}   // namespace ns_BSResource_Archive2_Index_AddDataFromReader

// @f4 0x141b76ed0  bssystem/BSTBTreeFile.h:1894
namespace ns_BSBTreeFile_PGFSEDL_BalancedInsert_Archive2 {
// src: PC_PDB_2019 0x141b76ed0
namespace BSResource {
struct FileID {
    unsigned int uiFile;
    unsigned int uiExt;

    FileID& operator=(const FileID& arOther) {
        unsigned __int64 uiPacked = (static_cast<unsigned __int64>(arOther.uiExt) << 32) | arOther.uiFile;
        uiFile = static_cast<unsigned int>(uiPacked);
        uiExt = static_cast<unsigned int>(uiPacked >> 32);
        return *this;
    }
};

struct ID : FileID {
    unsigned int uiDir;

    ID& operator=(const ID& arOther) {
        uiDir = arOther.uiDir;
        FileID::operator=(arOther);
        return *this;
    }
};

namespace Archive2 {
class Index {
public:
    struct EntryHeader {
        ID NameID;
        unsigned char DataFileIndex;
        unsigned char ChunkCount;
        unsigned short ChunkOffsetOrType;
    };

    class Entry : public EntryHeader {
    public:
        char Buffer[16];
        BSFixedString StringName;

        Entry(const Entry& arOther);
    };
};
}
}

namespace BSBTreeFile {
template<class Key, int PageSize>
struct PageBasics {
    struct InteriorNode {
        enum {
            eMaxKeys = (PageSize - sizeof(unsigned int) - sizeof(unsigned __int64)) /
                       (sizeof(Key) + sizeof(unsigned __int64))
        };
        Key KeyA[eMaxKeys];
        unsigned __int64 uiPageIndexA[eMaxKeys + 1];
    };

    static unsigned int* QFlagsAddr(void* apPage) {
        return static_cast<unsigned int*>(apPage) + PageSize / sizeof(unsigned int) - 1;
    }

    static const unsigned int* QFlagsAddr(const void* apPage) {
        return static_cast<const unsigned int*>(apPage) + PageSize / sizeof(unsigned int) - 1;
    }
};

template<class Entry, class Key, int PageSize>
struct PGFSEDL : public PageBasics<Key, PageSize> {
    enum {
        eMaxEntries = ((PageSize - sizeof(unsigned int)) / sizeof(Entry)) & ~1u
    };

    struct LeafNode {
        Entry EntryA[eMaxEntries];
    };

    static unsigned int QActiveCount(const LeafNode* apNode) {
        return *PageBasics<Key, PageSize>::QFlagsAddr(apNode) & 0x7fffffffu;
    }

    static void SetActiveCount(LeafNode* apNode, unsigned int auiCount) {
        *PageBasics<Key, PageSize>::QFlagsAddr(apNode) = auiCount | 0x80000000u;
    }

    static void MoveToNode(LeafNode* __restrict apDest, unsigned int auiDestPos,
                           LeafNode* __restrict apSrc, unsigned int auiSourcePos,
                           unsigned int auiCount) {
        if (auiCount) {
            unsigned int uiBytes = auiCount * static_cast<unsigned int>(sizeof(Entry));
            memcpy_s(&apDest->EntryA[auiDestPos], uiBytes, &apSrc->EntryA[auiSourcePos], uiBytes);
        }
    }

    static void MoveRight(LeafNode* apNode, unsigned int auiStart, unsigned int auiDest,
                          unsigned int auiCount) {
        const unsigned int uiDelta = auiDest - auiStart;
        if (uiDelta && auiCount) {
            unsigned int uiBytes = auiCount * static_cast<unsigned int>(sizeof(Entry));
            memmove_s(&apNode->EntryA[auiDest], uiBytes, &apNode->EntryA[auiStart], uiBytes);
        }
    }

    static void MoveLeft(LeafNode* apNode, unsigned int auiDest, unsigned int auiStart,
                         unsigned int auiCount) {
        const unsigned int uiDelta = auiStart - auiDest;
        if (uiDelta && auiCount) {
            unsigned int uiBytes = auiCount * static_cast<unsigned int>(sizeof(Entry));
            memmove_s(&apNode->EntryA[auiDest], uiBytes, &apNode->EntryA[auiStart], uiBytes);
        }
    }

    static void ShiftRight(LeafNode* apNode, unsigned int auiStart, unsigned int auiEnd) {
        const unsigned int uiCount = auiEnd - auiStart;
        if (uiCount) {
            unsigned int uiBytes = uiCount * static_cast<unsigned int>(sizeof(Entry));
            memmove_s(apNode->EntryA + auiStart + 1, uiBytes, apNode->EntryA + auiStart, uiBytes);
        }
    }

    static bool BalancedInsert(LeafNode* __restrict apLeft, LeafNode* __restrict apRight,
                               LeafNode* __restrict apNode, const Entry& arEntry,
                               unsigned int auiPos,
                               typename PageBasics<Key, PageSize>::InteriorNode* __restrict apParent,
                               unsigned int auiParentPos, unsigned int& aruiDirtyFlags);
};

// src: PC_PDB_2019 0x141b76ed0
template<>
bool PGFSEDL<BSResource::Archive2::Index::Entry, BSResource::ID, 4096>::BalancedInsert(
    LeafNode* __restrict apLeft, LeafNode* __restrict apRight, LeafNode* __restrict apNode,
    const BSResource::Archive2::Index::Entry& arEntry, unsigned int auiPos,
    PageBasics<BSResource::ID, 4096>::InteriorNode* __restrict apParent,
    unsigned int auiParentPos, unsigned int& aruiDirtyFlags) {
    unsigned int uiLeftCount = apLeft ? QActiveCount(apLeft) : eMaxEntries;
    unsigned int uiRightCount = apRight ? QActiveCount(apRight) : eMaxEntries;
    bool bResult = false;

    if (uiRightCount < eMaxEntries) {
        const unsigned int uiNewCount = (uiRightCount + eMaxEntries) / 2;
        const unsigned int uiMove = eMaxEntries - uiNewCount;
        MoveRight(apRight, 0, uiMove, uiRightCount);
        if (auiPos <= uiNewCount) {
            MoveToNode(apRight, 0, apNode, uiNewCount, uiMove);
            ShiftRight(apNode, auiPos, uiNewCount);
            new (&apNode->EntryA[auiPos]) BSResource::Archive2::Index::Entry(arEntry);
        } else {
            const unsigned int uiRightPos = auiPos - uiNewCount;
            MoveToNode(apRight, 0, apNode, uiNewCount + 1, uiRightPos - 1);
            new (&apRight->EntryA[uiRightPos - 1]) BSResource::Archive2::Index::Entry(arEntry);
            MoveToNode(apRight, uiRightPos, apNode, auiPos, eMaxEntries - auiPos);
        }
        SetActiveCount(apNode, uiNewCount + 1);
        SetActiveCount(apRight, uiRightCount + uiMove);
        apParent->KeyA[auiParentPos] = apNode->EntryA[uiNewCount].NameID;
        aruiDirtyFlags = 2;
        bResult = true;
    } else if (uiLeftCount < uiRightCount) {
        const unsigned int uiNewCount = (uiLeftCount + eMaxEntries) / 2;
        const unsigned int uiMove = eMaxEntries - uiNewCount;
        if (uiMove <= auiPos) {
            MoveToNode(apLeft, uiLeftCount, apNode, 0, uiMove);
            const unsigned int uiLeftKeep = auiPos - uiMove;
            MoveLeft(apNode, 0, uiMove, uiLeftKeep);
            new (apNode->EntryA + auiPos - uiMove) BSResource::Archive2::Index::Entry(arEntry);
            MoveLeft(apNode, uiLeftKeep + 1, auiPos, eMaxEntries - auiPos);
        } else {
            MoveToNode(apLeft, uiLeftCount, apNode, 0, auiPos);
            unsigned int uiInsertPos = uiLeftCount + auiPos;
            unsigned int uiRem = uiMove - auiPos;
            new (&apLeft->EntryA[uiInsertPos]) BSResource::Archive2::Index::Entry(arEntry);
            ++uiInsertPos;
            --uiRem;
            MoveToNode(apLeft, uiInsertPos, apNode, auiPos, uiRem);
            MoveLeft(apNode, 0, uiRem + auiPos, uiNewCount + 1);
        }
        SetActiveCount(apNode, uiNewCount + 1);
        SetActiveCount(apLeft, uiLeftCount + uiMove);
        apParent->KeyA[auiParentPos - 1] = apLeft->EntryA[uiLeftCount + uiMove - 1].NameID;
        aruiDirtyFlags = 1;
        bResult = true;
    } else {
        aruiDirtyFlags = 0;
    }
    return bResult;
}
}
}   // namespace ns_BSBTreeFile_PGFSEDL_BalancedInsert_Archive2

// @f4 0x141b78800  bsresource/BSResourceArchive2.cpp:2062
namespace ns_BSResource_SDirectory2_ThreadCursor_GetCursor {
extern "C" __declspec(dllimport) void *__stdcall TlsGetValue(unsigned long dwTlsIndex);
extern "C" __declspec(dllimport) int __stdcall TlsSetValue(unsigned long dwTlsIndex, void *lpTlsValue);
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);


struct SpinWait {
  unsigned count;
  SpinWait() : count(0) {}
  void wait() {
    if (count < 10000) {
      ++count;
      Sleep(0);
    } else {
      Sleep(1);
    }
  }
};

struct BSNonReentrantSpinLock {
  long value;
  void Lock() {
    SpinWait spin;
    while (_InterlockedCompareExchange(&value, 1, 0) != 0)
      spin.wait();
    _mm_mfence();
  }
  void Unlock() {
    _mm_mfence();
    _InterlockedExchange(&value, 0);
  }
};

template <class T> struct BSAutoLockNR {
  T *pLock;
  explicit BSAutoLockNR(T &lock) : pLock(&lock) { pLock->Lock(); }
  ~BSAutoLockNR() {
    if (pLock)
      pLock->Unlock();
  }
};

namespace BSResource {
struct ID {
  unsigned file, ext, dir;
};
namespace Archive2 {
namespace Index {
class Entry {
public:
  unsigned char data[40];
};
} // namespace Index
} // namespace Archive2
} // namespace BSResource

namespace BSBTreeFile {
class MemoryPager {};
} // namespace BSBTreeFile

namespace BSResource {
namespace Archive2 {
namespace Index {
class Pager : public BSBTreeFile::MemoryPager {};
} // namespace Index
} // namespace Archive2
} // namespace BSResource

namespace BSBTreeFile {
template <class T, class KEY, unsigned PAGE_SIZE> struct PGFSEDL {};

template <class PAGER, class IMPL, unsigned MAX_DEPTH> class BPTree {
public:
  struct PagePtr {
    void *pPage;
    unsigned __int64 uiIndex;
  };
  struct Cursor {
    Cursor();
    PagePtr Pages[MAX_DEPTH];
    unsigned Positions[MAX_DEPTH];
    unsigned uiDepth;
  };
};

typedef BPTree<BSResource::Archive2::Index::Pager,
               PGFSEDL<BSResource::Archive2::Index::Entry, BSResource::ID, 4096>, 16>
    IndexTree;
} // namespace BSBTreeFile

namespace BSResource {
namespace SDirectory2 {

struct Directory2Root {
  void *pVTable;
  char pager[1];
};
extern Directory2Root *BSTSingletonSDMBase_pinstanceS_Archive2;

struct Cursor : BSBTreeFile::IndexTree::Cursor {
  unsigned __int64 uiOffset;
  unsigned uiFlags;
  unsigned uiLimit;
  char data[0x10];
  BSFixedString name;
  void *pPager;

  __forceinline Cursor(Directory2Root *apRoot)
      : uiOffset(0), uiFlags(0), uiLimit(0x100000), pPager(&apRoot->pager) {}

  static void *operator new(size_t bytes) throw() {
    return MemoryManager::Instance().Allocate(bytes, 0, false);
  }
};

template <class T> struct PtrArray : BSTArrayHeapAllocator, BSTArrayBase {
  void Add(T value) {
    uint32_t uiCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    unsigned index = AddUninitialized(functor, uiCapacity, sizeof(T));
    if (index != unsigned(-1))
      new (static_cast<T *>(data) + index) T(value);
  }
};

class BSTEventSinkBase {
public:
  virtual void Slot0();
};

class ThreadCursor : public BSTEventSinkBase {
public:
  unsigned uiSingletonState;
  BSNonReentrantSpinLock Lock;
  PtrArray<Cursor *> CursorA;
  unsigned TlsSlot;

  Cursor *GetCursor();
};

// src: PC_PDB_2019 0x141b78800
Cursor *ThreadCursor::GetCursor() {
  Cursor *pCursor = static_cast<Cursor *>(TlsGetValue(TlsSlot));
  if (!pCursor) {
    pCursor = new Cursor(BSTSingletonSDMBase_pinstanceS_Archive2);
    TlsSetValue(TlsSlot, pCursor);
    BSAutoLockNR<BSNonReentrantSpinLock> lock(Lock);
    CursorA.Add(pCursor);
  }
  return pCursor;
}

} // namespace SDirectory2
} // namespace BSResource
}   // namespace ns_BSResource_SDirectory2_ThreadCursor_GetCursor

// @f4 0x141b78e80  bssystem/BSTBTreeFile.h:1857
namespace ns_BSBTreeFile_PGFSEDL_InsertSplit_Archive2 {
namespace BSResource {
struct FileID {
    uint32_t uiFile, uiExt;
    uint64_t GetFileID() const { return (uint64_t(uiExt) << 32) | uiFile; }
    void SetFileID(uint64_t value) { uiFile = uint32_t(value); uiExt = uint32_t(value >> 32); }
};
struct ID : FileID {
    uint32_t uiDir;
    void Set(const ID& id) { uiDir = id.uiDir; SetFileID(id.GetFileID()); }
};
}

namespace BSResource { namespace Archive2 { namespace Index {
struct EntryHeader { ID id; uint32_t flags; };
class Entry : public EntryHeader {
public:
    char Buffer[16];
    BSFixedString StringName;
    Entry(const Entry&);
};
} } }

namespace BSBTreeFile {
template<class Entry, class Key, unsigned PageBytes>
struct PGFSEDL {
    enum { Half = (PageBytes - sizeof(uint32_t)) / sizeof(Entry) / 2 };
    struct LeafNode {
        Entry EntryA[2 * Half];
        void SetCount(unsigned count) {
            reinterpret_cast<uint32_t*>(this)[PageBytes / sizeof(uint32_t) - 1] = 0x80000000u | count;
        }
    };
    static void CopyEntries(Entry* dest, const Entry* src, unsigned count) {
        if (count) {
            unsigned bytes = count * unsigned(sizeof(Entry));
            memcpy_s(dest, bytes, src, bytes);
        }
    }
    static void InsertSplit(LeafNode* __restrict dest, LeafNode* __restrict src, const Entry& entry, unsigned pos, Key& split);
};

typedef BSResource::Archive2::Index::Entry ArchiveEntry;
// src: PC_PDB_2019 0x141b78e80
template<>
void PGFSEDL<ArchiveEntry, BSResource::ID, 4096>::InsertSplit(LeafNode* __restrict apDest, LeafNode* __restrict apSrc, const ArchiveEntry& arEntry, unsigned auiPos, BSResource::ID& arKeySplit)
{
    if (auiPos < Half) {
        CopyEntries(apDest->EntryA, apSrc->EntryA + Half, Half);
        const unsigned count = Half - auiPos;
        if (count) {
            size_t bytes = count * unsigned(sizeof(ArchiveEntry));
            ArchiveEntry* first = apSrc->EntryA + auiPos;
            memmove_s(first + 1, bytes, first, bytes);
        }
        new (apSrc->EntryA + auiPos) ArchiveEntry(arEntry);
        apSrc->SetCount(Half + 1);
        apDest->SetCount(Half);
        arKeySplit.Set(apSrc->EntryA[Half].id);
    } else {
        auiPos -= Half;
        CopyEntries(apDest->EntryA, apSrc->EntryA + Half, auiPos);
        new (apDest->EntryA + auiPos) ArchiveEntry(arEntry);
        const unsigned count = Half - auiPos;
        if (count) {
            size_t bytes = count * unsigned(sizeof(ArchiveEntry));
            const ArchiveEntry* first = apSrc->EntryA + (auiPos + Half);
            memcpy_s(apDest->EntryA + (auiPos + 1), bytes, first, bytes);
        }
        apSrc->SetCount(Half);
        apDest->SetCount(Half + 1);
        arKeySplit.Set(apSrc->EntryA[Half - 1].id);
    }
}
}
}   // namespace ns_BSBTreeFile_PGFSEDL_InsertSplit_Archive2

// @f4 0x141b7a0c0  bsresource/BSResourceArchive2.cpp:912
extern "C" unsigned int BSTSmallIndexScatterTableUtil_uiInvalidTableA;


struct BSAutoWriteLock {
    BSReadWriteLock* m_lock;
    BSAutoWriteLock(BSReadWriteLock& lock) : m_lock(&lock) {
        m_lock->LockForWrite();
    }
    ~BSAutoWriteLock() {
        if (m_lock) {
            m_lock->UnlockWrite();
        }
    }
};


namespace BSResource {
    struct ID {
        uint32_t file;
        uint32_t ext;
        uint32_t dir;
    };

    class StreamBase {
    public:
        virtual ~StreamBase();
        uint32_t m_totalSize;
        long m_flags;

        void DecRef() {
            long oldVal;
            long newVal;
            long cur = m_flags;
            do {
                oldVal = cur;
                newVal = oldVal - 0x1000;
                cur = _InterlockedCompareExchange(&m_flags, newVal, oldVal);
            } while (cur != oldVal);
            if ((newVal & 0xfffff000) == 0) {
                delete this;
            }
        }
    };

    template <class T>
    class SmartPtr {
    public:
        T* m_ptr;
        void Reset() {
            if (m_ptr) {
                T* p = m_ptr;
                m_ptr = 0;
                p->DecRef();
            }
        }
    };

    namespace Archive2 {
        class Index;
    }
}

namespace BSBTreeFile {
    template <class TEntry, class TID, uint32_t Size>
    struct PGFSEDL {};

    template <class TPager, class TNode, uint32_t Depth>
    class BPTree {
    public:
        struct PageSlot {
            uint64_t a;
            void* page;
            PageSlot() : a(0), page(0) {}
        };

        struct Cursor {
            PageSlot slots[Depth];
            uint32_t indices[Depth];
            uint32_t depth;

            Cursor() {
                std::memset(indices, 0, 32);
                std::memset(indices + 8, 0, 32);
                depth = 0;
            }
            ~Cursor() {
                if (depth != 0) {
                    uint32_t i = depth - 1;
                    do {
                        slots[i].page = 0;
                        indices[i] = 0;
                    } while (i-- != 0);
                }
            }
        };

        struct NOOPFunctor {};

        template <class TFunctor>
        void CursorClearEach(Cursor& cursor, TFunctor& func);

        uint8_t m_data[0x20];
    };
}

namespace BSResource {
namespace Archive2 {

struct BSTSmallIndexScatterTable {
    unsigned int* m_table;
    unsigned int m_size;
    unsigned int m_pad0c;
    unsigned int m_freeCount;
    unsigned int m_freeIdx;

    void Clear() {
        if (m_table != &BSTSmallIndexScatterTableUtil_uiInvalidTableA) {
            BSTSmallIndexScatterTableUtil::InitializeToUnoccupied(m_table, m_size);
            m_freeCount = m_size;
            m_freeIdx = m_size - 1;
        }
    }
};

class Index {
public:
    class Pager {};
    class Entry {};

    uint8_t m_pad0[0x10];
    BSTSmallIndexScatterTable m_nameTable;
    SmartPtr<StreamBase> m_dataFiles[256];
    SmartPtr<StreamBase> m_asyncDataFiles[256];
    uint8_t m_pad1028[0xc00];
    uint32_t m_numDataFiles;
    uint32_t m_pad1c2c;
    BSBTreeFile::BPTree<Pager, BSBTreeFile::PGFSEDL<Entry, ID, 4096>, 16> m_tree;
    BSReadWriteLock m_lock;

    uint32_t Clear();
};

uint32_t Index::Clear() {
    BSAutoWriteLock lock(m_lock);
    {
        BSBTreeFile::BPTree<Pager, BSBTreeFile::PGFSEDL<Entry, ID, 4096>, 16>::Cursor cursor;
        BSBTreeFile::BPTree<Pager, BSBTreeFile::PGFSEDL<Entry, ID, 4096>, 16>::NOOPFunctor noop;
        m_tree.CursorClearEach(cursor, noop);
    }

    for (uint32_t i = 0; i < m_numDataFiles; ++i) {
        m_dataFiles[i].Reset();
        m_asyncDataFiles[i].Reset();
    }
    m_numDataFiles = 0;

    m_nameTable.Clear();

    return 0;
}

}
}

// @f4 0x141b7a2b0  bsresource/BSResourceArchive2.cpp:894
namespace ns_BSResource_Archive2_Index_ProcessEvent_RegisteredEvent {
// The thread's memory context.
extern __declspec(thread) uint32_t etMemContextS;

// Files the allocations of its scope under one memory context.
struct Unknown_ContextScope {
    explicit Unknown_ContextScope(uint32_t value) : saved(etMemContextS) { etMemContextS = value; }
    ~Unknown_ContextScope() { etMemContextS = saved; }

    uint32_t saved;
};


// Locks a BSReadWriteLock for writing through the engine's scoped guard.
template <class T>
struct Unknown_WritePolicy {
    static void Lock(T& lock) { lock.LockForWrite(); }
    static void Unlock(T& lock) { lock.UnlockWrite(); }
};

// What an event sink tells its source after an event.  src: PC_PDB_2019 (BSEventNotifyControl)
enum BSEventNotifyControl {
    BSEventNotify_Continue = 0,
    BSEventNotify_Stop = 1
};



struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 BSTSmartPointer<T,BSTSmartPointerIntrusiveRefCount> (layout)
template <class T, class RefManager>
class BSTSmartPointer {
public:
    T* pPtr;
};

namespace MemoryManager {
// src: PC_PDB_2019 MemoryManager::AutoScrapBuffer
class AutoScrapBuffer {
public:
    void* pPtr;
};
}

namespace BSResource {

class Stream;
class AsyncStream;

// The result of a resource operation; 0 is success.  src: PC_PDB_2019 (BSResource::ErrorCode)
enum ErrorCode {
    EC_NONE = 0
};

// src: PC_PDB_2019 BSResource::FileID
struct FileID {
    unsigned int uiFile;
    unsigned int uiExt;
};

// src: PC_PDB_2019 BSResource::ID
struct ID : public FileID {
    unsigned int uiDir;
};

namespace Archive2 {

// Reads the contents of an archive.  src: PC_PDB_2019 BSResource::Archive2::DataReader
class DataReader {
public:
    // src: PC_PDB_2019 BSResource::Archive2::DataReader::DataLoader
    class DataLoader {
    public:
        MemoryManager::AutoScrapBuffer Buffer;
        BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount> spStream;
        unsigned __int64 InitialPosition;
        unsigned __int64 Position;
        unsigned __int64 IOBufferPos;
        unsigned __int64 IOBufferEnd;
    };

    // src: PC_PDB_2019 BSResource::Archive2::DataReader::StringLoader
    class StringLoader : public DataLoader {
    public:
        // src: f4decomp_symbols.json (StringLoader::NextString)
        ErrorCode NextString(const BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount>& aspStream);

        char CurrentString[260];
        unsigned int TotalStrings;
        unsigned int NextStringIndex;
        unsigned short CurrentStringLength;
    };

    BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount> spStream;
    DataLoader* pDataLoader;
    StringLoader* pStringLoader;
    unsigned int TotalFiles;
};

// Sent when an archive is registered.  src: PC_PDB_2019 BSResource::Archive2::RegisteredEvent
class RegisteredEvent {
public:
    DataReader Reader;
    ID NameID;
    const char* pNameText;
    unsigned int ContentsFormat;
    unsigned int FileCount;
};

class ClearRegistryEvent;

// The index of every file in the registered archives.  src: PC_PDB_2019 BSResource::Archive2::Index
class Index : public BSTEventSink<RegisteredEvent>, public BSTEventSink<ClearRegistryEvent> {
public:
    class Pager;
    struct Entry;

    // src: PC_PDB_2019 BSResource::Archive2::Index::NameIDAccess
    struct NameIDAccess {
    };

    virtual BSEventNotifyControl ProcessEvent(const RegisteredEvent& arEvent, BSTEventSource<RegisteredEvent>*);

    // src: f4decomp_symbols.json
    unsigned int GetDataFileIndex(const ID& arID);
    ErrorCode AddDataFromReader(const DataReader& arReader, unsigned int auiDataFile);
    void AddDataFile(const BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount>& aspStream, const ID& arID, unsigned int auiDataFile);

    // src: PC_PDB_2019 BSTSmallIndexScatterTableUtil
    struct BSTSmallIndexScatterTableUtil {
    };

    // src: PC_PDB_2019 BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSResource::ID *,NameIDAccess> >
    struct NameTableType : public BSTSmallIndexScatterTableUtil, public NameIDAccess {
        unsigned int* pTableA;
        unsigned int uiSize;
        unsigned int uiMask;
        unsigned int uiAvail;
        unsigned int uiLastFree;
    };

    // src: PC_PDB_2019 BSBTreeFile::BPTree<Pager,BSBTreeFile::PGFSEDL<Entry,BSResource::ID,4096>,16>
    struct TreeType {
        Pager* pFPol;
        void* pRoot;
        unsigned __int64 uiRootPageIndex;
        unsigned int uiActive;
        unsigned int uiDepth;
    };

    NameTableType NameTable;
    BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount> DataFileA[256];
    BSTSmartPointer<AsyncStream, BSTSmartPointerIntrusiveRefCount> AsyncDataFileA[256];
    ID DataFileNameIDA[256];
    unsigned int DataFileCount;
    TreeType Tr;
    BSReadWriteLock Lock;
};

// Adds the files of a newly registered general archive to the index, then rewinds the archive's readers.
// src: PC_PDB_2019 0x141b7a2b0
BSEventNotifyControl Index::ProcessEvent(const RegisteredEvent& arEvent, BSTEventSource<RegisteredEvent>*)
{
    if (arEvent.ContentsFormat == 0x4c524e47) {  // "GNRL" as the bytes are stored
        Unknown_ContextScope scope(9);
        BSAutoLock<BSReadWriteLock, Unknown_WritePolicy> guard(Lock);
        const unsigned int uiDataFile = GetDataFileIndex(arEvent.NameID);
        if (AddDataFromReader(arEvent.Reader, uiDataFile) == EC_NONE) {
            AddDataFile(arEvent.Reader.spStream, arEvent.NameID, uiDataFile);
        }
        DataReader::DataLoader* pDataLoader = arEvent.Reader.pDataLoader;
        pDataLoader->IOBufferPos = pDataLoader->IOBufferEnd;
        pDataLoader->Position = pDataLoader->InitialPosition;
        DataReader::StringLoader* pStringLoader = arEvent.Reader.pStringLoader;
        if (pStringLoader) {
            pStringLoader->IOBufferPos = pStringLoader->IOBufferEnd;
            pStringLoader->Position = pStringLoader->InitialPosition;
            pStringLoader->NextStringIndex = 0;
            pStringLoader->CurrentStringLength = 0;
            pStringLoader->NextString(arEvent.Reader.spStream);
        }
    }
    return BSEventNotify_Continue;
}

}
}
}   // namespace ns_BSResource_Archive2_Index_ProcessEvent_RegisteredEvent

// @f4 0x141b7a7b0  bsresource/BSResourceArchive2.cpp:992
namespace ns_BSResource_Archive2_Manager_RegisterBSA {
class BSStringPool {public:class Entry;};
struct BSTSmartPointerIntrusiveRefCount;
template<class T,class Policy=BSTSmartPointerIntrusiveRefCount>class BSTSmartPointer
{
public:T* p;
};
namespace BSResource
{
 enum ErrorCode:unsigned int {kNone=0,kNotExist=1,kInvalidPath=2,kFileError=3,kInvalidType=4,kMemoryError=5,kBusy=6,kInvalidParam=7,kUnsupported=8};
 class Info;
 class Location;
 class StreamBase
 {
 public:
  virtual ~StreamBase();
  virtual ErrorCode DoOpen();
  virtual void DoClose();
  virtual unsigned __int64 DoGetKey()const;
  virtual ErrorCode DoGetInfo(Info&);
  unsigned int uiTotalSize,uiFlags;
 };
 class Stream:public StreamBase
 {
 public:
  virtual void DoClone(BSTSmartPointer<Stream>&)const;
  virtual ErrorCode DoRead(void*,unsigned __int64,unsigned __int64&)const;
  virtual ErrorCode DoReadAt(void*,unsigned __int64,unsigned __int64,unsigned __int64&)const;
  ErrorCode ReadAt(void* buffer,unsigned __int64 offset,unsigned __int64 bytes,unsigned __int64& read)const
  {return (uiFlags&1)?kUnsupported:DoReadAt(buffer,bytes,offset,read);}
 };
 class AsyncStream;
 struct FileID
 {
  FileID():uiFile(0),uiExt(0){}
  FileID& operator=(const FileID& other){const unsigned __int64 hash=other.GetHash();uiFile=static_cast<unsigned int>(hash);uiExt=static_cast<unsigned int>(hash>>32);return *this;} // Q14: copy through the 64-bit hash
  unsigned __int64 GetHash()const{return (static_cast<unsigned __int64>(uiExt)<<32)|uiFile;}
  bool operator==(const FileID& other)const{return GetHash()==other.GetHash();}
  bool operator<(const FileID& other)const{return GetHash()<other.GetHash();}
  unsigned int uiFile,uiExt;
 };
 struct ID:FileID
 {
  ID():uiDir(0){}
  ID(const char* __restrict apDirectory,const char* __restrict apFile);
  ID& operator=(const ID& other){uiDir=other.uiDir;FileID::operator=(other);return *this;} // Q14: directory copied first
  bool operator==(const ID& other)const{return (uiDir==other.uiDir)&FileID::operator==(other);}
  bool operator<(const ID& other)const{return (uiDir<other.uiDir)|((uiDir==other.uiDir)&FileID::operator<(other));}
  unsigned int uiDir;
 };
 namespace Archive2
 {
  class Index;
 }
}
namespace BSBTreeFile
{
 template<class Key,unsigned PageSize>struct PageBasics
 {
  struct InteriorNode {Key KeyA[204];unsigned __int64 uiPageIndexA[205];};
  static unsigned int QCount(const void* page){return *reinterpret_cast<const unsigned int*>(static_cast<const char*>(page)+PageSize-4);}
  static unsigned int QPosForKey(const InteriorNode* node,const Key& key)
  {
   unsigned int lower=0,upper=QCount(node);
   while(lower<upper)
   {
    unsigned int middle=(upper+lower)>>1;
    if(key==node->KeyA[middle]){upper=middle;break;}
    if(key<node->KeyA[middle])upper=middle;else lower=middle+1;
   }
   return upper;
  }
 };
 template<class Entry,class Key,unsigned PageSize>struct PGFSEDL:PageBasics<Key,PageSize>
 {
  typedef Entry EntryType;
  struct LeafNode {Entry EntryA[102];};
  static bool Search(const LeafNode*,const Key&,unsigned int&);
 };
 template<class Pager,class Impl,unsigned MaxDepth>class BPTree:public Impl
 {
 public:
  class PagePtr
  {
  public:
   PagePtr():pV(0){}
   union {typename Impl::InteriorNode* pIN;typename Impl::LeafNode* pLN;void* pV;};
   typename Impl::InteriorNode* QInterior()const{typename Impl::InteriorNode* node=pIN;return (Impl::QCount(node)&0x80000000)?0:node;} // Q14: local copy gives the conditional move
  };
  struct Cursor
  {
   struct PageEntry {PagePtr pPage;unsigned __int64 uiPageIndex;PageEntry():uiPageIndex(0){}};
   __declspec(align(8)) struct Positions {unsigned int uiPos[MaxDepth];}; // Q14: 8-byte alignment lets the zero fill inline as qword stores
   Cursor():uiDepth(0){memset(&uiPosA,0,sizeof(uiPosA));}
   void Clear()
   {
    if(uiDepth)
    {
     unsigned int last=uiDepth-1;
     do {PageA[last].uiPageIndex=0;uiPosA.uiPos[last]=0;}while(last--);
     uiDepth=0;
    }
   }
   PageEntry PageA[MaxDepth];Positions uiPosA;unsigned int uiDepth;
  };
  bool CursorInsertAt(Cursor&,const typename Impl::EntryType&,typename Impl::EntryType&,bool);
  Pager* pFPol;PagePtr pRoot;unsigned __int64 uiRootPageIndex;unsigned int uiActive,uiDepth;
 };
}
template<class KeyPointer,class Access>struct BSTSmallIndexScatterTableTraits
{
 typedef Access Accessor;
};
template<class Traits>class BSTSmallIndexScatterTable:public BSTSmallIndexScatterTableUtil,public Traits::Accessor
{
public:
 unsigned int* pTableA;
 unsigned int uiSize,uiMask,uiAvail,uiLastFree;
};
namespace BSResource {namespace Archive2 {
 class RegisteredEvent;class ClearRegistryEvent;
 class Index:public BSTEventSink<RegisteredEvent>,public BSTEventSink<ClearRegistryEvent>
 {
 public:
  class Pager;
  struct NameIDAccess {};
  struct Chunk {unsigned __int64 uiDataFileOffset;unsigned int uiCompressedSize,uiUncompressedSize;};
  struct Loose {Location* pLocation;BSFixedString NameText;};
  struct EntryHeader
  {
   EntryHeader():DataFileIndex(0),ChunkCount(0),ChunkOffsetOrType(16){}
   ID NameID;unsigned char DataFileIndex,ChunkCount;unsigned short ChunkOffsetOrType;
  };
  class Entry:public EntryHeader
  {
  public:
   Entry():EntryHeader(),StringName(){}
   ~Entry(){if(ChunkOffsetOrType==0)reinterpret_cast<Loose*>(Buffer)->~Loose();}
   char Buffer[16];BSFixedString StringName;
  };
  typedef BSBTreeFile::BPTree<Pager,BSBTreeFile::PGFSEDL<Entry,ID,4096>,16> Tree;
  class CursorWithEntry:public Tree::Cursor {public:CursorWithEntry():Tree::Cursor(),E(){}Entry E;}; // no destructor Clear(): the caller clears before unlocking
  BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<ID*,NameIDAccess> > NameTable;
  BSTSmartPointer<Stream> DataFileA[256];
  BSTSmartPointer<AsyncStream> AsyncDataFileA[256];
  ID DataFileNameIDA[256];unsigned int DataFileCount;
  Tree Tr;BSReadWriteLock Lock;
  unsigned int GetDataFileIndex(const ID&);
  void AddDataFile(const BSTSmartPointer<Stream>&,const ID&,unsigned int);
 };
}}
namespace BSResource
{
 class ArchiveFoundStreamCB
 {
 public:
  virtual ~ArchiveFoundStreamCB();
  virtual void ArchiveFoundStream(const char*,const char*,const ID&)=0;
 };
 namespace Archive2
 {
  class BSALoader
  {
  public:
   struct Header {unsigned int uiFileID,uiVersion,uiOffset,uiFlags,uiDirectoryCount,uiFileCount,uiDirectoryNameLength,uiFileNameLength,uiTypeFlags;};
   struct DirectoryEntry {unsigned __int64 uiHash;unsigned int uiCount,uiOffset;};
   struct FileEntry {unsigned __int64 uiHash;unsigned int uiSize,uiOffset;};
   BSALoader(const BSTSmartPointer<Stream>&,bool);
   bool QFlag(unsigned int aBit)const{return ((Data.uiFlags>>aBit)&1)!=0;}
   Header Data;
   const BSTSmartPointer<Stream>* pStream;
   MemoryManager::AutoScrapBuffer DirectoryBuffer;
   MemoryManager::AutoScrapBuffer NameBuffer;
   const DirectoryEntry* pDirectoryA;
   const char* pDirectoryNames;
   const char* pFileNames;
   const FileEntry* pFileA;
   ErrorCode eError;
  };
  class Manager
  {
  public:
   ErrorCode RegisterBSA(const BSTSmartPointer<Stream>&,const ID&,ArchiveFoundStreamCB*);
   char pad0[8];
   Index Registry;
  };
 }
}
// src: PC_PDB_2019 0x141b7a7b0
BSResource::ErrorCode BSResource::Archive2::Manager::RegisterBSA(const BSTSmartPointer<Stream>& arspStream,const ID& aNameID,ArchiveFoundStreamCB* apCB)
{
 BSALoader bsa(arspStream,false);
 ErrorCode e=bsa.eError;
 if(e==kNone)
 {
  Index::CursorWithEntry cursor;
  Index::Entry entry;
  const char* directoryName=bsa.pDirectoryNames;
  const char* fileName=bsa.pFileNames;
  Registry.Lock.LockForWrite();
  Index& registry=Registry; // Q14: reference bound after the lock call
  unsigned int dataFileIndex=registry.GetDataFileIndex(aNameID);
  entry.ChunkCount=1;
  for(unsigned int i=0,fileIndex=0;i<bsa.Data.uiDirectoryCount;++i)
  {
   for(unsigned int j=0;j<bsa.pDirectoryA[i].uiCount;++j,++fileIndex) // Q14: file counter advanced in the loop header
   {
    entry.NameID=ID(directoryName,fileName);
    entry.DataFileIndex=static_cast<unsigned char>(dataFileIndex);
    const BSALoader::FileEntry& file=bsa.pFileA[fileIndex];
    Index::Chunk& chunk=*reinterpret_cast<Index::Chunk*>(entry.Buffer);
    chunk.uiDataFileOffset=file.uiOffset&0x7fffffff;
    if(bsa.QFlag(2))
    {
     chunk.uiCompressedSize=file.uiSize&0x3fffffff;
     chunk.uiUncompressedSize=0;
    }
    else
    {
     chunk.uiCompressedSize=0;
     chunk.uiUncompressedSize=file.uiSize&0x3fffffff;
    }
    if(bsa.QFlag(8))
     entry.ChunkOffsetOrType|=0x8000;
    if(bsa.QFlag(4))
    {
     char fullPath[0x103];
     strcpy_s(fullPath,sizeof(fullPath),directoryName);
     strcat_s(fullPath,sizeof(fullPath),"\\");
     strcat_s(fullPath,sizeof(fullPath),fileName);
     entry.StringName=fullPath;
    }
    if(apCB)
     apCB->ArchiveFoundStream(directoryName,fileName,entry.NameID);
    Index::Tree& tree=registry.Tr;
    unsigned int depth=0;bool found=false;
    if(cursor.PageA[0].pPage.pV!=tree.pRoot.pV){cursor.PageA[0].pPage=tree.pRoot;cursor.PageA[0].uiPageIndex=tree.uiRootPageIndex;}
    do
    {
     unsigned int current=depth;
     Index::Tree::PagePtr& page=cursor.PageA[current].pPage;
     Index::Tree::InteriorNode* node=page.QInterior();
     if(node)
     {
      unsigned int pos=Index::Tree::QPosForKey(node,entry.NameID);
      cursor.uiPosA.uiPos[current]=pos;++depth;
      if(cursor.PageA[depth].uiPageIndex!=node->uiPageIndexA[pos])
      {
       cursor.PageA[depth].pPage.pV=reinterpret_cast<void*>(node->uiPageIndexA[pos]);
       cursor.PageA[depth].uiPageIndex=node->uiPageIndexA[pos];
      }
     }
     else {found=Index::Tree::Search(page.pLN,entry.NameID,cursor.uiPosA.uiPos[current]);++depth;}
    }while(depth<tree.uiDepth);
    cursor.uiDepth=depth;
    tree.CursorInsertAt(cursor,entry,cursor.E,found);
    fileName+=strlen(fileName)+1;
   }
   directoryName+=strlen(directoryName)+1;
  }
  registry.AddDataFile(arspStream,aNameID,static_cast<unsigned char>(dataFileIndex));
  cursor.Clear();
  Registry.Lock.UnlockWrite();
 }
 return e;
}
}   // namespace ns_BSResource_Archive2_Manager_RegisterBSA
