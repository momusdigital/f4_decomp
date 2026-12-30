// Functions of bssystem/BSFile in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <windows.h>
#include <io.h>

// @f4 0x141b542f0  bssystem/BSFile.cpp:1939
namespace ns_BSFile_PageCache_ctor {
class BSIntrusiveRefCounted {public:BSIntrusiveRefCounted():refCount(0){}unsigned int refCount;};
class BSSystemFileAsyncFunctor {
public:
    BSSystemFileAsyncFunctor():uiState(0),Data(){}
    virtual ~BSSystemFileAsyncFunctor();
    volatile unsigned int uiState;
    unsigned int RequestingThread;
    OVERLAPPED Data;
};
class BSCriticalSection {public:BSCriticalSection(){InitializeCriticalSection(&section);}CRITICAL_SECTION section;};
class BSEventFlag {public:BSEventFlag():event(CreateEventA(0,FALSE,FALSE,0)){}HANDLE event;};
extern char MemoryManager_Instance_cbuffer[];extern unsigned int MemoryManager_Instance_uiinitFence;
class MemoryManager {
public:
    static MemoryManager& GetSingleton(){if(MemoryManager_Instance_uiinitFence!=2)UpdateInitState(MemoryManager_Instance_cbuffer,&MemoryManager_Instance_uiinitFence);return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);}
    void* Allocate(size_t,unsigned int,bool);
protected:static void UpdateInitState(char*,unsigned int*);
};
namespace BSBTreeFile {
struct PageInfo {uint64_t state[3];};
class PageInfoTable {
public:
    static unsigned int QRequiredTableSize(unsigned int);
    PageInfoTable(PageInfo**,unsigned int,PageInfo*,unsigned int);
    PageInfo *pAvail,*pLRU;
    PageInfo** ppTable;
    PageInfo* pInfoA;
    unsigned int uiTableSize,uiActiveCount,uiDirtyOnLRU;
};
template<int PageBits> class PageCache : public PageInfoTable {
public:
    __forceinline PageCache(PageInfo** table,unsigned int tableSize,PageInfo* info,unsigned int count,char* pages):PageInfoTable(table,tableSize,info,count),pMemory(pages),uiPageCount(count){}
    char* pMemory;
    unsigned int uiPageCount;
};
}
class BSFile {public:class PageCache;};
class BSFile::PageCache : public BSIntrusiveRefCounted {
public:
    struct PhysReadType : public BSSystemFileAsyncFunctor {PhysReadType():Transferred(0){}virtual ~PhysReadType();uint64_t Transferred;};
    struct ReadState {uint64_t TotalBytes,FilePage;volatile unsigned int Tag;unsigned int TagValue;};
    PageCache(unsigned int aPageCount);
    PhysReadType PhysRead;
    BSCriticalSection Prot;
    BSEventFlag ReadFinishedEvent;
    const unsigned int PageCount;
    void* pPageRoot;
    char* pMemoryRoot;
    BSBTreeFile::PageCache<16> Cache;
    ReadState* pReadStateA;
    static void* AllocatePages(unsigned int count){size_t bytes=size_t(count)<<16;void* pages=VirtualAlloc(0,bytes,MEM_RESERVE,PAGE_READWRITE);if(pages)VirtualAlloc(pages,bytes,MEM_COMMIT,PAGE_READWRITE);return pages;}
    static char* AllocateTable(unsigned int count){size_t bytes=(size_t(BSBTreeFile::PageInfoTable::QRequiredTableSize(count))+size_t(count)*3)*8;return static_cast<char*>(MemoryManager::GetSingleton().Allocate(bytes,0,false));}
};
// src: PC_PDB_2019 0x141b542f0
BSFile::PageCache::PageCache(unsigned int aPageCount):PageCount(aPageCount),pPageRoot(AllocatePages(aPageCount)),pMemoryRoot(AllocateTable(aPageCount)),Cache(reinterpret_cast<BSBTreeFile::PageInfo**>(pMemoryRoot),BSBTreeFile::PageInfoTable::QRequiredTableSize(aPageCount),reinterpret_cast<BSBTreeFile::PageInfo*>(pMemoryRoot+size_t(BSBTreeFile::PageInfoTable::QRequiredTableSize(aPageCount))*8),aPageCount,static_cast<char*>(pPageRoot)) {
    MemoryManager& memory=MemoryManager::GetSingleton();
    size_t bytes=size_t(aPageCount)*sizeof(ReadState);
    pReadStateA=static_cast<ReadState*>(memory.Allocate(bytes,0,false));
    memset(pReadStateA,0,bytes);
}
}   // namespace ns_BSFile_PageCache_ctor

// @f4 0x141b54c50  bssystem/BSFile.cpp:1657
namespace ns_BSFile_ctor_char {
class BSSystemFile;
extern BSSystemFile *BSSystemFile_ctor_BSSystemFile_Win32_2(BSSystemFile *self, BSSystemFile *source);
class BSSystemFile {
public:
  unsigned flags;
  void *file;
  BSSystemFile(BSSystemFile &&source) { BSSystemFile_ctor_BSSystemFile_Win32_2(this, &source); }
  ~BSSystemFile();
};

class NiFile {
public:
  enum OpenMode { ReadOnly, WriteOnly, ReadWrite, AppendOnly };
  virtual ~NiFile();
  size_t absoluteCurrentPos;
  size_t m_uiBufferAllocSize, m_uiBufferReadSize, m_uiPos, m_uiCurrentFilePos;
  char *m_pBuffer;
  BSSystemFile m_kFile;
  OpenMode m_eMode;
  bool m_bGood;
protected:
  NiFile();
};

struct PageCachePointer {
  void *ptr;
  PageCachePointer() : ptr(0) {}
};
class BSFile : public NiFile {
public:
  bool Exists() const {
    unsigned kind = m_kFile.flags & 0x3fffffff;
    if (kind == 0 || kind == 3) return true;
    return _access(pFileName, 0) != -1;
  }
  BSFile(const char *apName, OpenMode aeMode, size_t auiBufferSize, bool abTextMode);
  bool bUseAuxBuffer;
  char *m_pAuxBuffer;
  int iAuxTrueFilePos;
  unsigned iAuxBufferMinIndex, iAuxBufferMaxIndex;
  char pFileName[260];
  size_t uiResult, uiIOSize, uiTrueFilePos, uiFileSize;
  bool bVirtualAlloc;
  PageCachePointer spPageCache;
  unsigned PathID, uiStreamerPriority;
  unsigned char BasePageOffset;
  bool bReadThroughStreamer;
};
extern bool BSFile_Open(BSFile *self, bool, bool abTextMode);

// src: PC_PDB_2019 0x141b54c50
BSFile::BSFile(const char *apName, OpenMode aeMode, size_t auiBufferSize, bool abTextMode)
    : PathID(-1), bReadThroughStreamer(false) {
  m_eMode = aeMode;
  m_uiBufferAllocSize = auiBufferSize;
  m_uiBufferReadSize = 0;
  m_uiPos = 0;
  m_pBuffer = 0;
  { BSSystemFile oldFile(static_cast<BSSystemFile &&>(m_kFile)); }
  uiTrueFilePos = 0;
  uiIOSize = 0;
  uiResult = 0;
  uiFileSize = 0;
  bUseAuxBuffer = false;
  m_pAuxBuffer = 0;
  iAuxTrueFilePos = -1;
  iAuxBufferMinIndex = iAuxBufferMaxIndex = 0;
  if (strlen(apName) >= sizeof(pFileName)) {
    pFileName[0] = 0;
  } else {
    strcpy_s(pFileName, sizeof(pFileName), apName);
    if (aeMode == WriteOnly || aeMode == AppendOnly)
      BSFile_Open(this, false, abTextMode);
  }
  if (aeMode == ReadOnly) {
    m_bGood = Exists();
  }
}
}   // namespace ns_BSFile_ctor_char

// @f4 0x141b55000  bssystem/BSFile.cpp:955
namespace ns_BSFile_ChangeBufferSize {
typedef uint64_t vfunc_t(...);

class BSFile;
class NiFile;
class BSFile {
public:
    bool ChangeBufferSize(unsigned __int64 auiNewSize);
    bool Prefetch(unsigned __int64, unsigned __int64, unsigned int);
protected:
    void AllocateBuffer(unsigned __int64);
};
class NiFile {
    friend class BSFile;
public:
    virtual void Seek(__int64, int);
protected:
    bool Flush();
};

extern uint32_t uiTESStandardBufferSize;
extern int NiFile_ms_iSeekSet;
extern __declspec(thread) uint32_t etMemContextS;

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
// src: PC_PDB_2019 0x141b55000
bool BSFile::ChangeBufferSize(unsigned __int64 auiNewSize)
{
    uint8_t *self = (uint8_t *)this;
    uint32_t v2;
    uint64_t v3;

    v3 = (*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)self + 0x58)))(self);
    if (v3 < 0x2800) {
        v3 = 0x2800;
    }
    if (auiNewSize > v3) {
        auiNewSize = v3;
    }
    if (((self[0x1a9] != (uint8_t)0x0) || (v3 = auiNewSize, *(int64_t *)(self + 0x198) != 0)) && (v3 = (uint64_t)uiTESStandardBufferSize, auiNewSize > uiTESStandardBufferSize)) {
        v3 = auiNewSize;
    }
    if (v3 == *(uint64_t *)(self + 0x10)) {
        return true;
    }
    MemoryContextScope ctx0(0xb);
    if ((self[0x1a9] == (uint8_t)0x0) && (*(int64_t *)(self + 0x198) == 0)) {
        ((NiFile *)(self))->NiFile::Seek(0, NiFile_ms_iSeekSet);
    }
    else {
        *(uint64_t *)(self + 0x28) = 0;
        *(uint64_t *)(self + 8) = 0;
    }
    ((NiFile *)(self))->Flush();
    if (((self[0x1a9] != (uint8_t)0x0) || (*(int64_t *)(self + 0x198) != 0)) && (0x400000 < v3)) {
        ((BSFile *)(self))->Prefetch(0, v3, 1);
        v2 = uiTESStandardBufferSize;
        if ((uint32_t)v3 < uiTESStandardBufferSize) {
            v2 = (uint32_t)v3;
        }
        v3 = (uint64_t)v2;
        if ((*(int64_t *)(self + 0x30) == 0) || (*(uint64_t *)(self + 0x10) < v3)) {
            ((BSFile *)(self))->AllocateBuffer(v3);
        }
    }
    else {
        ((BSFile *)(self))->AllocateBuffer(v3);
    }
    *(uint64_t *)(self + 0x180) = 0;
    return true;
}
}   // namespace ns_BSFile_ChangeBufferSize

// @f4 0x141b55170  bssystem/BSFile.cpp:172
namespace ns_BSFile_Open {
// The engine heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    // src: PC_PDB_2019 0x1400048a0
    static MemoryManager& Instance();

    // src: PC_PDB_2019 0x140003ec0
    void Deallocate(void* memory) { Deallocate(memory, false); }

    // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* memory, bool aligned);

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* manager, uint32_t* state);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::Instance()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

// src: PC_PDB_2019 (class name)
class BSSystemFile {
public:
    // src: PC_PDB_2019 (enum name)
    enum AccessMode {
        kAccessRead = 0,       // src: reasoned name
        kAccessWrite = 1,      // src: reasoned name
        kAccessReadWrite = 2   // src: reasoned name
    };

    // src: PC_PDB_2019 (enum name)
    enum OpenMode {
        kOpenExisting = 0,     // src: reasoned name
        kOpenCreate = 1,       // src: reasoned name
        kOpenAlways = 2        // src: reasoned name
    };

    // src: PC_PDB_2019 0x141b46f50
    BSSystemFile(const char* path, AccessMode access, OpenMode open, bool async, uint64_t blockSize, bool unbuffered);
    // src: PC_PDB_2019 0x141b46fa0
    ~BSSystemFile();
    // src: PC_PDB_2019 0x141b47420
    BSSystemFile& operator=(BSSystemFile& other);

    uint32_t errorCode : 30;  // src: reasoned name
    uint32_t state : 2;       // src: reasoned name
    void* handle;             // src: modding community
};

// src: PC_PDB_2019 (class name)
class BSFile {
public:
    // src: Gamebryo NiFile (enum name)
    enum OpenMode {
        kReadOnly = 0,   // src: modding community
        kWriteOnly = 1,  // src: modding community
        kAppendOnly = 2  // src: modding community
    };

    // src: PC_PDB_2019 0x141b54da0
    virtual ~BSFile();
    // src: PC_PDB_2019 0x141b55170
    virtual bool Open(bool a1, bool a2);

protected:
    // src: PC_PDB_2019 0x141b55e00
    void CheckIsGood();

public:
    uint64_t m_uiAbsoluteCurrentPos;
    uint64_t m_uiBufferAllocSize;
    uint64_t bufferAllocSize;  // src: modding community
    uint64_t bufferReadSize;   // src: modding community
    uint64_t bufferOffset;     // src: modding community
    char* buffer;              // src: modding community
    BSSystemFile systemFile;   // src: modding community
    uint32_t mode;             // src: modding community
    bool good;                 // src: modding community
    uint8_t unk4D;
    uint16_t unk4E;
    uint64_t unk50;
    uint64_t m_pAuxBuffer;
    uint64_t unk60;
    uint32_t iAuxBufferMaxIndex;
    char fileName[260];        // src: modding community
};

// src: PC_PDB_2019 0x141b55170
bool BSFile::Open(bool self, bool abTextMode)
{
    if (systemFile.errorCode == 0 || systemFile.errorCode == 3) {
        return true;
    }
    bufferReadSize = 0;
    bufferAllocSize = 0;
    if (char* oldBuffer = buffer) {
        MemoryManager::Instance().Deallocate(oldBuffer);
        buffer = 0;
    }
    BSSystemFile::AccessMode access;
    BSSystemFile::OpenMode open;
    switch (mode) {
    case kReadOnly:
        access = BSSystemFile::kAccessRead;
        open = BSSystemFile::kOpenExisting;
        break;
    case kWriteOnly:
        access = BSSystemFile::kAccessReadWrite;
        open = BSSystemFile::kOpenAlways;
        break;
    case kAppendOnly:
        access = BSSystemFile::kAccessWrite;
        open = BSSystemFile::kOpenCreate;
        break;
    case 3:
        access = BSSystemFile::kAccessWrite;
        open = BSSystemFile::kOpenExisting;
        break;
    default:
        access = BSSystemFile::kAccessWrite;
        open = BSSystemFile::kOpenAlways;
        break;
    }
    BSSystemFile newfile(fileName, access, open, false, 0, false);
    systemFile = newfile;
    CheckIsGood();
    return good;
}
}   // namespace ns_BSFile_Open

// @f4 0x141b55e00  bssystem/BSFile.cpp:391
namespace ns_BSFile_CheckIsGood {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

// Sets the thread's memory context for its scope.
struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

class NiFile
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual void DoRead();
    virtual void DoWrite();
    virtual void v7();
    virtual unsigned __int64 GetDefaultBufferSize();
    unsigned __int64 DiskRead(void* apBuffer, unsigned __int64 auiBytes);

    char pad08[8];
    unsigned __int64 m_uiBufferAllocSize;   // 0x10
    unsigned __int64 m_uiBufferReadSize;    // 0x18
    unsigned __int64 m_uiBufferPos;         // 0x20
    char pad28[8];
    void* m_pBuffer;                        // 0x30
    uint32_t m_eMode;                       // 0x38
    char pad3c[0x4c - 0x3c];
    bool m_bGood;                           // 0x4c
};

class BSFile : public NiFile
{
public:
    void CheckIsGood();
protected:
    void AllocateBuffer(unsigned __int64 auiSize);
};

// src: PC_PDB_2019 0x141b55e00
void BSFile::CheckIsGood()
{
    uint32_t mode = m_eMode & 0x3fffffff;
    if (mode == 0 || mode == 3) {
        m_bGood = true;
        if (m_uiBufferAllocSize > 0 && !m_pBuffer) {
            ScopedMemoryContext memoryContext(0xb);
            bool bUseDefault = m_uiBufferAllocSize == 0xffffffff;
            if (bUseDefault)
                m_uiBufferAllocSize = GetDefaultBufferSize();
            AllocateBuffer(m_uiBufferAllocSize);
            if (bUseDefault) {
                m_uiBufferReadSize = m_uiBufferAllocSize;
                m_uiBufferPos = 0;
                if (DiskRead(m_pBuffer, m_uiBufferAllocSize) != m_uiBufferAllocSize)
                    m_bGood = false;
            }
        }
    } else {
        m_bGood = false;
    }
}
}   // namespace ns_BSFile_CheckIsGood
