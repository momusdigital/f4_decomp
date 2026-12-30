// Functions of game/script/BGSGameScriptStore in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include <intrin.h>
#include "Setting.h"
#include <new>
#include "types/BSStorage.h"

// @f4 0x141357d20  game/script/BGSGameScriptStore.cpp:153
namespace ns_GameScript_PreloadScriptArchive {
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy> class BSTSmartPointer {
public:
  T *ptr;
  BSTSmartPointer() : ptr(0) {}
  ~BSTSmartPointer() {
    T *current = ptr;
    if (current)
      current->release();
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
  unsigned totalSize;
  long flags;
  unsigned Open() {

    long previous;
    do {
      previous = flags;
    } while (_InterlockedCompareExchange(&flags, previous | 14, previous) != previous);
    return DoOpen();
  }
  unsigned Read(void *out, size_t size, size_t &actual) {
    return flags & 1 ? 8 : DoRead(out, size, actual);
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
} // namespace BSResource

struct BSFixedString;
void BSFixedString_ctor(BSFixedString *);

struct BSFixedString {
  const char *entry;
  BSFixedString() { BSFixedString_ctor(this); }
  ~BSFixedString();
};

namespace BSScript {
class ICachedErrorMessage;

} // namespace BSScript

void BSScript_ICachedErrorMessage_ctor(BSScript::ICachedErrorMessage *);
void BSScript_ICachedErrorMessage_dtor(BSScript::ICachedErrorMessage *);
namespace BSScript {
class __declspec(novtable) ICachedErrorMessage {
public:
  ICachedErrorMessage() { BSScript_ICachedErrorMessage_ctor(this); }
  virtual ~ICachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }
  virtual void GetErrorMsg(BSFixedString &) const = 0;
};

namespace Internal {
template <class T> class CachedErrorMessageImpl : public ICachedErrorMessage {
  T message;
  BSFixedString cache;

public:
  explicit CachedErrorMessageImpl(T text) : message(text) {}
  virtual void GetErrorMsg(BSFixedString &) const;
};
} // namespace Internal
} // namespace BSScript

extern int FormatTextBuffer(char *, size_t, const char *, ...);
extern int BSResource_GetOrCreateStream(const char *, void *, bool, void *);
extern void GameScript_ConvertObjPathToName(const char *, BSFixedString &);
extern const char *BSFixedString_QString(const BSFixedString *);
extern const char str_Failed_to_load_script_order_file_initial[];
class MemoryManager {
public:
  struct AutoScrapBuffer {
    char *pPtr;
    void MemoryManager_AutoScrapBuffer_ctor_uint64(size_t, size_t);
    void MemoryManager_AutoScrapBuffer_dtor();
    AutoScrapBuffer(size_t size, size_t align) { MemoryManager_AutoScrapBuffer_ctor_uint64(size, align); }
    ~AutoScrapBuffer() { MemoryManager_AutoScrapBuffer_dtor(); }
  };
};
namespace BSScript {
struct ObjectTypeInfo {
  virtual ~ObjectTypeInfo();
  long refCount;
  void release() {
    if (!_InterlockedDecrement(&refCount))
      delete this;
  }
};
class IVirtualMachine;
struct VMMethods {
  void *interfaceMethods[8];
  bool (*GetScriptObjectType)(IVirtualMachine *, const BSFixedString &,
                              BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> &);
  void *scriptOperations[52];
  void (*PostError)(IVirtualMachine *, const ICachedErrorMessage &, unsigned);
};
class IVirtualMachine {
public:
  VMMethods *methods;
};
} // namespace BSScript
namespace GameScript {
// src: PC_PDB_2019 0x141357d20
void PreloadScriptArchive(BSScript::IVirtualMachine &arkVM) {
  char sfilename[260];
  FormatTextBuffer(sfilename, sizeof(sfilename), "%s%s", "Scripts/", "ScriptArchiveOrder.txt");
  BSResource::StreamPtr porderStream;
  if (BSResource_GetOrCreateStream(sfilename, &porderStream, false, 0) == 0 && porderStream->Open() == 0) {
    unsigned remaining = porderStream->totalSize;
    MemoryManager::AutoScrapBuffer kbuffer(remaining, 8);
    char *cursor = kbuffer.pPtr;
    unsigned offset = 0;
    bool more = true;
    while (more && remaining) {
      size_t actual = 0;
      more = porderStream->Read(cursor + offset, remaining, actual) == 0 && actual != 0;
      remaining -= static_cast<unsigned>(actual);
      offset += static_cast<unsigned>(actual);
    }
    unsigned ulbytesRead = porderStream->totalSize - remaining;
    unsigned length = 0;
    sfilename[0] = 0;
    for (unsigned i = 0; i < ulbytesRead; ++i, ++cursor) {
      char ch = *cursor;
      if (ch != '\r' && ch != '\n' && length < sizeof(sfilename))
        sfilename[length++] = ch;
      else {
        sfilename[length > 259 ? 259 : length] = 0;
        if (sfilename[0]) {
          {
            BSFixedString name;
            GameScript_ConvertObjPathToName(sfilename, name);
            if (_stricmp(BSFixedString_QString(&name), "ScriptArchiveOrder") != 0) {
              BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> info;
              arkVM.methods->GetScriptObjectType(&arkVM, name, info);
            }
          }
          sfilename[0] = 0;
          length = 0;
        }
      }
    }
    sfilename[length > 259 ? 259 : length] = 0;
    if (sfilename[0]) {
      BSFixedString name;
      GameScript_ConvertObjPathToName(sfilename, name);
      if (_stricmp(BSFixedString_QString(&name), "ScriptArchiveOrder") != 0) {
        BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> info;
        arkVM.methods->GetScriptObjectType(&arkVM, name, info);
      }
    }
  } else {
    BSScript::Internal::CachedErrorMessageImpl<const char *> error(str_Failed_to_load_script_order_file_initial);
    arkVM.methods->PostError(&arkVM, error, 1);
  }
}
} // namespace GameScript
}   // namespace ns_GameScript_PreloadScriptArchive

// @f4 0x141358130  game/script/BGSGameScriptStore.cpp:236
namespace ns_GameScript_Store_Open {
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& rhs);
    const char* QString() const;
    static const BSFixedString& QEmptyString();

    const char* pString;
};

int FormatTextBuffer(char* apBuffer, size_t auiSize, const char* apFormat, ...);

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    void reset()
    {
        T* p = pObject;
        if (p)
        {
            pObject = 0;
            p->DecRef();
        }
    }

    T* operator->() const { return pObject; }

    T* pObject;
};

namespace BSResource
{
    enum ErrorCode
    {
        RC_OK = 0
    };

    class Location;

    class StreamBase
    {
    public:
        virtual ~StreamBase();
        virtual ErrorCode DoOpen() = 0;

        void SetFlags(uint32_t auiFlags)
        {
            long iOld;
            do
            {
                iOld = iFlags;
            } while (_InterlockedCompareExchange(&iFlags, iOld | (long)auiFlags, iOld) != iOld);
        }

        // Marks the stream open for reading before opening it.
        ErrorCode Open()
        {
            SetFlags(0xe);
            return DoOpen();
        }

        void DecRef()
        {
            uint32_t uiOld = iFlags;
            uint32_t uiNew;
            uint32_t uiSeen;
            do
            {
                uiSeen = uiOld;
                uiNew = uiSeen - 0x1000;
                uiOld = (uint32_t)_InterlockedCompareExchange(&iFlags, (long)uiNew, (long)uiSeen);
            } while (uiOld != uiSeen);
            if ((uiNew & 0xfffff000) == 0)
                delete this;
        }

        uint32_t uiTotalSize;  // +0x08
        volatile long iFlags;  // +0x0c, reference count in the upper 20 bits
    };

    class Stream : public StreamBase
    {
    public:
        virtual void DoClose();
        virtual uint64_t DoGetKey() const;
        virtual ErrorCode DoGetInfo(void* aInfo);
        virtual ErrorCode DoClone(void* aspOut) const;
        virtual ErrorCode DoRead(void* apBuffer, uint64_t aBytes, uint64_t& aRead) const;
        virtual ErrorCode DoWrite(const void* apBuffer, uint64_t aBytes, uint64_t& aWritten) const;
        virtual ErrorCode DoSeek(uint64_t aOffset, int aFrom, uint64_t& aNewPos) const;
        virtual ErrorCode DoSetEndOfStream();
        virtual bool DoPrefersSequentialAccess() const;
        virtual ErrorCode DoStartTaggedPrioritizedRead(void* apBuffer, uint64_t aBytes, uint64_t aOffset, uint32_t aPriority, volatile uint32_t* apCompletionTag, uint32_t& aCompletionTagWaitValue, void* aEventGroup) const;
        virtual ErrorCode DoWaitTags(volatile uint32_t* apCompletionTag, uint32_t aCompletionTagWaitValue, void* aEventGroup) const;
        virtual ErrorCode DoPrefetchAt(uint64_t aOffset, uint64_t aBytes, uint32_t aPriority) const;
        virtual ErrorCode DoStartPacketAlignedBufferedRead(void* apBuffer, uint64_t aBytes, uint64_t aOffset, uint32_t aPriority);
        virtual bool DoGetName(BSFixedString& aDst) const;
    };

    ErrorCode GetOrCreateStream(const char* apName, BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount>& aspStream, bool abWritable, Location* apOptionalStart);
}

namespace BSScript
{
    class IStore
    {
    public:
        virtual ~IStore();
        virtual uint64_t GetSize() const;
        virtual uint64_t GetPosition() const;
        virtual void Seek(uint64_t aPos);
        virtual bool Read(uint64_t aBytes, void* apBuffer);
        virtual bool HasOpenFile() const;
        virtual bool Open(const char* asName) = 0;

        void* unk08;
        void* unk10;
        void* unk18;
    };
}

// Files the thread's allocations under another memory context for the life of the scope.
struct ScopedMemoryContext
{
    uint32_t uiSaved;

    explicit ScopedMemoryContext(uint32_t auiContext)
    {
        uiSaved = etMemContextS;
        etMemContextS = auiContext;
    }
    ~ScopedMemoryContext() { etMemContextS = uiSaved; }
};

// GameScript::`anonymous namespace'::ConvertObjNameToPath
void GameScript_ConvertObjNameToPath(const char* asObjName, BSFixedString& arsObjPath);

namespace GameScript
{
    class Store : public BSScript::IStore
    {
    public:
        virtual bool Open(const char* asName);

        uint64_t ulCurPos;                                                            // +0x20
        BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> spStream;  // +0x28
        BSFixedString sResourceName;                                                  // +0x30
        bool bOpen;                                                                   // +0x38
        bool bGood;                                                                   // +0x39
    };

    // src: PC_PDB_2019 0x141358130
    bool Store::Open(const char* asName)
    {
        if (!bOpen)
        {
            ScopedMemoryContext context(0x12);

            BSFixedString sobjectName;
            GameScript_ConvertObjNameToPath(asName, sobjectName);

            char sfilename[260];
            FormatTextBuffer(sfilename, sizeof(sfilename), "%s%s%s", "Scripts/", sobjectName.QString(), ".pex");
            if (BSResource::GetOrCreateStream(sfilename, spStream, false, 0) == BSResource::RC_OK)
            {
                if (spStream->Open() == BSResource::RC_OK)
                {
                    if (!spStream->DoGetName(sResourceName))
                        sResourceName = BSFixedString::QEmptyString();
                    bOpen = true;
                    bGood = true;
                    ulCurPos = 0;
                }
            }

            if (!bOpen)
            {
                bGood = false;
                spStream.reset();
            }
        }
        return bGood;
    }
}
}   // namespace ns_GameScript_Store_Open

// @f4 0x1413582e0  game/script/BGSGameScriptStore.cpp:292
namespace ns_GameScript_Store_Close {
namespace BSStringPool
{
    class Entry;
}

// Interned string handle; its assignment and constructor are the game's.
class BSFixedString
{
public:
    BSFixedString(const char* a_cstr);
    BSFixedString& operator=(const BSFixedString& a_other);

    BSStringPool::Entry* pData;     // 0x00
};

namespace BSResource
{
    // Flags and reference count of a stream share one 32-bit word.
    class StreamBase
    {
    public:
        virtual ~StreamBase();
        virtual unsigned int DoOpen() = 0;
        virtual void DoClose() = 0;

        void Close()
        {
            long oldFlags;
            do
            {
                oldFlags = flags;
            } while (_InterlockedCompareExchange(&flags, oldFlags & ~14L, oldFlags) != oldFlags);
            DoClose();
        }

        unsigned long DecRef()
        {
            long observed = flags;
            long previous;
            long next;
            do
            {
                previous = observed;
                next = previous - 0x1000;
                observed = _InterlockedCompareExchange(&flags, next, previous);
            } while (observed != previous);
            return next & 0xfffff000;
        }

        unsigned int totalSize;     // 0x08
        volatile long flags;        // 0x0C
    };

    class Stream : public StreamBase
    {
    };
}

template <class T, template <class> class Policy>
class BSTSmartPointer;
template <class T>
struct BSTSmartPointerIntrusiveRefCount;

template <>
class BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>
{
public:
    BSResource::Stream* operator->() const
    {
        return pPtr;
    }

    void reset()
    {
        BSResource::Stream* previous = pPtr;
        if (previous)
        {
            pPtr = 0;
            if (!previous->DecRef())
                delete previous;
        }
    }

    BSResource::Stream* pPtr;       // 0x00
};



namespace BSScript
{
    class IStore : public BSStorage
    {
    };
}

namespace GameScript
{
    class Store : public BSScript::IStore
    {
    public:
        virtual void Close();

        unsigned __int64 ulCurPos;                                                                  // 0x20
        BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> spStream;             // 0x28
        BSFixedString sResourceName;                                                                // 0x30
        bool bOpen;                                                                                 // 0x38
        bool bGood;                                                                                 // 0x39
    };
}

// The thread's current memory context.
extern __declspec(thread) unsigned int etMemContextS;

// Sets the thread's memory context for a scope and restores the old one at the end of it.
class ScopedMemoryContext
{
public:
    ScopedMemoryContext(unsigned int a_context)
        : m_oldContext(etMemContextS)
    {
        etMemContextS = a_context;
    }

    ~ScopedMemoryContext()
    {
        etMemContextS = m_oldContext;
    }

private:
    unsigned int m_oldContext;
};

extern unsigned int BSFixedString_QEmptyString_local_static_guard;      // guard of the static
extern BSFixedString BSFixedString_QEmptyString_empty;     // the static
extern void atexit_BSFixedString_QEmptyString_empty();            // destructor of the static

namespace
{
    // The empty interned string. This accessor is inlined at its call.
    inline const BSFixedString& QEmptyString()
    {
        // Q14: initialisation of the function-local static, written out.
        unsigned int flags = BSFixedString_QEmptyString_local_static_guard;
        if ((flags & 1) == 0)
        {
            flags |= 1;
            BSFixedString_QEmptyString_local_static_guard = flags;
            new (&BSFixedString_QEmptyString_empty) BSFixedString("");
            atexit(atexit_BSFixedString_QEmptyString_empty);
        }
        return BSFixedString_QEmptyString_empty;
    }
}

// src: PC_PDB_2019 0x1413582e0
void GameScript::Store::Close()
{
    if (bOpen)
    {
        ScopedMemoryContext memoryContext(0x12);
        spStream->Close();
        spStream.reset();
        sResourceName = QEmptyString();
        bOpen = false;
    }
}
}   // namespace ns_GameScript_Store_Close
