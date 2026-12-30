// Functions of bsresource/BSResourceMemoryFiles in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/BSAutoLockReadLockPolicy.h"

// @f4 0x141b8d010  bsresource/BSResourceMemoryFiles.cpp:329
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace ns_BSResource_MemoryFileLocation_Install {
#define BSFIXEDSTRING_SPECIAL_MEMBERS


// src: reasoned name (RAII write-lock guard for BSReadWriteLock)
class BSAutoWriteLock {
public:
    explicit BSAutoWriteLock(BSReadWriteLock& arLock) : pLock(&arLock) {
        pLock->LockForWrite();
    }
    ~BSAutoWriteLock() {
        if (pLock) {
            pLock->UnlockWrite();
        }
    }

    BSReadWriteLock* pLock;
};

// src: PC_PDB_2019 0x141b10740
namespace BSCRC32 {
    void GenerateCRC(unsigned int& arCRC, const void* __restrict apData, unsigned int auiSize, unsigned int auiInit);
}

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* apObj) {
        apObj->IncRef();
    }
    static void Release(T* apObj) {
        if (apObj->DecRef() == 0) {
            apObj->~T();
            MemoryManager::Instance().Deallocate(apObj, false);
        }
    }
};

template <class T, template <class> class TPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    explicit BSTSmartPointer(T* apObj = 0) : pPtr(apObj) {}

    T* operator->() const { return pPtr; }
    T* get() const { return pPtr; }

    T* pPtr;
};

template <class TKey, class TValue>
struct BSTScatterTableDefaultKVStorage {};

template <class TKey>
struct BSTScatterTableDefaultHashPolicy {
    unsigned int operator()(const TKey& arKey) const {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, &arKey, sizeof(TKey), 0);
        return uiHash;
    }
};

template <class TKey, class TValue, template <class, class> class TStorage>
struct BSTScatterTableEntry {};


template <
    class TKey,
    class TValue,
    template <class, class> class TStorage,
    class THashPolicy,
    class TAllocator,
    unsigned int TInitialSize>
struct BSTScatterTableTraits {
    typedef TKey KeyType;
    typedef TValue ValueType;
    typedef THashPolicy HashPolicy;
    typedef BSTScatterTableEntry<TKey, TValue, TStorage> EntryType;
};

template <class TTraits>
class BSTScatterTableKernel {
public:
    struct NoOpPreviousValueFunctor {};

    template <class TFunctor>
    bool SetAt(
        typename TTraits::EntryType* apEntries,
        unsigned int auiHash,
        const typename TTraits::KeyType& arKey,
        const typename TTraits::ValueType& arValue,
        TFunctor& arFunctor);
};

template <class TTraits>
class BSTScatterTableBase : public BSTScatterTableKernel<TTraits> {
public:
    typedef BSTScatterTableKernel<TTraits> Kernel;
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

    __forceinline bool SetAt(const KeyType& arKey, const ValueType& arValue) {
        unsigned int uiHash = typename TTraits::HashPolicy()(arKey);
        typename Kernel::NoOpPreviousValueFunctor kNoOp;
        bool bInserted;
        while (!(bInserted = Kernel::SetAt(pEntries, uiHash, arKey, arValue, kNoOp))) {
            Rehash();
        }
        return bInserted;
    }

    uint8_t cPad00[0x20];
    EntryType* pEntries; // 0x20

private:
    void Rehash();
};

namespace BSResource {

// src: PC_PDB_2019 0x141b8d010
struct ID {
    uint32_t uiFile;
    uint32_t uiExt;
    uint32_t uiDir;
};

// src: PC_PDB_2019 0x141b8d4e0
class MemoryFileBuffer {
public:
    void IncRef() {
        _InterlockedIncrement(&uiRefCount);
    }
    long DecRef() {
        return _InterlockedDecrement(&uiRefCount);
    }
    void* GetData() {
        return cData;
    }

    long uiRefCount;     // 0x00
    uint32_t uiPad04;    // 0x04
    uint64_t uiSize;     // 0x08
    BSFixedString kName; // 0x10
    uint8_t cData[1];    // 0x18
};

MemoryFileBuffer* MkBuffer(uint64_t auiSize, const BSFixedString& arName);

// src: PC_PDB_2019 0x141b8d010
class Stream {
public:
    virtual ~Stream();
    virtual uint32_t DoOpen() = 0;
    virtual void DoClose() = 0;
    virtual uint64_t DoGetKey(void*) const = 0;
    virtual uint32_t DoGetInfo(void*) = 0;
    virtual void DoClone(BSTSmartPointer<Stream>&) const = 0;
    virtual uint32_t DoRead(void* apBuffer, uint64_t auiToRead, uint64_t& arRead) const = 0;
    virtual uint32_t DoReadAt(void*, uint64_t, uint64_t, uint64_t&) const = 0;
    virtual uint32_t DoWrite(const void*, uint64_t, uint64_t&) const = 0;
    virtual uint32_t DoSeek(uint64_t auiOffset, uint32_t aeMode, uint64_t& arPos) const = 0;

    uint32_t uiTotalSize; // 0x08
    uint32_t uiFlags;     // 0x0c
};

typedef BSTScatterTableBase<
    BSTScatterTableTraits<
        ID,
        BSTSmartPointer<MemoryFileBuffer, BSTSmartPointerIntrusiveRefCount>,
        BSTScatterTableDefaultKVStorage,
        BSTScatterTableDefaultHashPolicy<ID>,
        BSTScatterTableHeapAllocator<
            BSTScatterTableEntry<
                ID,
                BSTSmartPointer<MemoryFileBuffer, BSTSmartPointerIntrusiveRefCount>,
                BSTScatterTableDefaultKVStorage> >,
        8> >
    MemoryFileTable;

// src: PC_PDB_2019 0x141b8d010
class MemoryFileLocation {
public:
    bool Install(
        const ID& arID,
        const BSFixedString& arName,
        const BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount>& arStream);

    uint8_t cPad00[0x18];
    MemoryFileTable kTable; // 0x18
    BSReadWriteLock kLock;  // 0x40
};

// src: PC_PDB_2019 0x141b8d010
bool MemoryFileLocation::Install(
    const ID& arID,
    const BSFixedString& arName,
    const BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount>& arspSource) {
    bool bRet = false;
    uint64_t uiTotalSize = arspSource->uiTotalSize;
    if (uiTotalSize) {
        MemoryFileBuffer* pBuffer = MkBuffer(uiTotalSize, arName);
        BSTSmartPointer<MemoryFileBuffer> spbuffer(pBuffer);
        if (pBuffer) {
            pBuffer->IncRef();
        }
        uint64_t uiread = 0;
        if (arspSource->DoSeek(0, 0, uiread) == 0 && (arspSource->uiFlags & 1) == 0 &&
            arspSource->DoRead(pBuffer->GetData(), uiTotalSize, uiread) == 0) {
            BSAutoWriteLock kLockGuard(kLock);
            bRet = kTable.SetAt(arID, spbuffer);
        }
        if (pBuffer && pBuffer->DecRef() == 0) {
            pBuffer->~MemoryFileBuffer();
            MemoryManager::Instance().Deallocate(pBuffer, false);
        }
    }
    return bRet;
}

} // namespace BSResource
}   // namespace ns_BSResource_MemoryFileLocation_Install
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")

// @f4 0x141b8d1c0  bsresource/BSResourceMemoryFiles.cpp:347
namespace ns_BSResource_MemoryFileLocation_Remove {
namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, const void* __restrict apData, unsigned int auiSize, unsigned int auiSeed);
}


template <class T>
struct BSAutoWriteLockPolicy
{
    static void Lock(T& arLock) { arLock.LockForWrite(); }
    static void Unlock(T& arLock) { arLock.UnlockWrite(); }
};


extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int32_t* apInitState);

inline void FreeMemory(void* apMemory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Instance_cbuffer.Deallocate(apMemory, false);
}

namespace BSResource
{
    struct FileID
    {
        uint32_t uiFile;
        uint32_t uiExt;
    };

    struct ID : public FileID
    {
        uint32_t uiDir;
    };

    // A file held in memory, shared by reference count.
    class MemoryFileBuffer
    {
    public:
        static void operator delete(void* apMemory) { FreeMemory(apMemory); }

        void DecRef()
        {
            if (_InterlockedDecrement(&iRefCount) == 0)
            {
                this->~MemoryFileBuffer();
                operator delete(this);
            }
        }

        volatile long iRefCount;
        uint32_t uiSize;
        void* pData;
        BSFixedString Name;
    };
}

struct BSTSmartPointerIntrusiveRefCount
{
    static void Release(BSResource::MemoryFileBuffer* apObject)
    {
        apObject->DecRef();
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer()
    {
        if (pObject)
            RefManager::Release(pObject);
    }

    T* pObject;
};

struct BufferMapEntry;

// The scatter table behind BSTHashMap<ID, BSTSmartPointer<MemoryFileBuffer>>.
class BufferMapKernel
{
public:
    // Moves the removed entry's value into the smart pointer it was given.
    struct AlwaysMatchExtractValueFunctor
    {
        BSTSmartPointer<BSResource::MemoryFileBuffer>* pValue;
    };

    bool BSTScatterTableKernel_ConditionalRemoveAt_MemoryFileBuffer(BufferMapEntry* apEntries, unsigned int auiHash, const BSResource::ID& arKey,
                       AlwaysMatchExtractValueFunctor& arFunctor);

    bool RemoveAt(const BSResource::ID& arKey, BSTSmartPointer<BSResource::MemoryFileBuffer>& arValue)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, &arKey, sizeof(BSResource::ID), 0);
        AlwaysMatchExtractValueFunctor kExtract = { &arValue };
        return BSTScatterTableKernel_ConditionalRemoveAt_MemoryFileBuffer(pEntries, uiHash, arKey, kExtract);
    }

    uint64_t uiPad00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiCapacity;
    uint32_t uiPad14;
    BufferMapEntry* pSentinel;
    BufferMapEntry* pEntries;
};

namespace BSResource
{
    class MemoryFileLocation
    {
    public:
        void Remove(const ID& arID);

        void* pVTable;
        uint64_t uiLocationData;
        uint64_t uiMapHeader;
        BufferMapKernel BufferMap;
        BSReadWriteLock MapProtect;
        BSFixedString Name;
    };

    // src: PC_PDB_2019 0x141b8d1c0
    void MemoryFileLocation::Remove(const ID& arID)
    {
        BSAutoLock<BSReadWriteLock, BSAutoWriteLockPolicy> kLock(MapProtect);
        BSTSmartPointer<MemoryFileBuffer> spbuffer;
        BufferMap.RemoveAt(arID, spbuffer);
    }
}
}   // namespace ns_BSResource_MemoryFileLocation_Remove

// @f4 0x141b8d290  bsresource/BSResourceMemoryFiles.cpp:245
namespace ns_BSResource_MemoryFileLocation_CreateStream {
extern "C" void MemoryManager_UpdateInitState(char* apBuffer, unsigned int* apuiInitFence);
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
}




struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(T* apPtr) : pPtr(apPtr)
    {
        if (pPtr)
        {
            pPtr->IncRef();
        }
    }
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr)
    {
        if (pPtr)
        {
            pPtr->IncRef();
        }
    }
    ~BSTSmartPointer()
    {
        if (pPtr)
        {
            if (pPtr->DecRef() == 0)
            {
                delete pPtr;
            }
        }
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        if (pPtr != arOther.pPtr)
        {
            if (pPtr)
            {
                if (pPtr->DecRef() == 0)
                {
                    delete pPtr;
                }
            }
            pPtr = arOther.pPtr;
            if (pPtr)
            {
                pPtr->IncRef();
            }
        }
        return *this;
    }
    const BSTSmartPointer& operator=(T* apPtr);

    T* pPtr;
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, const void* __restrict apData, unsigned int auiSize, unsigned int auiInitial);
}

inline void* operator new(size_t, void* apPlacement) { return apPlacement; }

namespace BSResource
{
    enum ErrorCode
    {
        E_NONE = 0,
        E_NOT_EXIST = 1
    };

    struct FileID
    {
        uint32_t uiFile;
        uint32_t uiExt;
    };

    struct ID : FileID
    {
        unsigned int uiDir;
    };

    class MemoryFileBuffer
    {
    public:
        void IncRef() { _InterlockedIncrement(&uiRefCount); }
        long DecRef() { return _InterlockedDecrement(&uiRefCount); }

        static void operator delete(void* apMem)
        {
            GetMemoryManager().Deallocate(apMem, false);
        }

        long uiRefCount;
        uint32_t uiPad04;
        uint64_t uiSize;
        BSFixedString kName;
    };

    class StreamBase
    {
    public:
        StreamBase(uint64_t auiTotalSize)
        {
            uiFlags = 0;
            uiTotalSize = static_cast<uint32_t>(auiTotalSize);
        }
        virtual ~StreamBase();

        uint32_t uiTotalSize;
        uint32_t uiFlags;
    };

    class Stream : public StreamBase
    {
    public:
        Stream(uint64_t auiTotalSize) : StreamBase(auiTotalSize) {}
    };

    class MemoryFileStream : public Stream
    {
    public:
        MemoryFileStream(MemoryFileBuffer* apBuffer)
            : Stream(apBuffer->uiSize)
            , spBuffer(apBuffer)
            , uiPosition(0)
        {
        }

        static void* operator new(size_t auiSize)
        {
            return GetMemoryManager().Allocate(auiSize, 0, false);
        }

        BSTSmartPointer<MemoryFileBuffer, BSTSmartPointerIntrusiveRefCount> spBuffer;
        uint64_t uiPosition;
    };

    class Location
    {
    public:
        void* pVtable;
        uint64_t uiPad08;
    };
}

template <class Key, class Value>
struct BSTScatterTableEntry
{
    Key kKey;
    uint32_t uiPad0C;
    Value kValue;
};

extern "C" const BSTScatterTableEntry<BSResource::ID, BSTSmartPointer<BSResource::MemoryFileBuffer, BSTSmartPointerIntrusiveRefCount> >*
BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSResource_ID_BSResourceMemoryFiles_2(const void* apTable, const void* apEntries, unsigned int auiHash, const BSResource::ID& arKey);

template <class Key, class Value>
struct BSTScatterTableKernel
{
    uint64_t uiReserved00;
    uint64_t uiSize;
    uint64_t uiFreeCount;
    uint64_t uiFreeOffset;
    const BSTScatterTableEntry<Key, Value>* pEntries;

    bool GetAt(const Key& arKey, Value& arValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, &arKey, sizeof(Key), 0);
        const BSTScatterTableEntry<Key, Value>* pEntry = BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSResource_ID_BSResourceMemoryFiles_2(this, pEntries, uiHash, arKey);
        bool bFound = (pEntry != 0);
        if (bFound)
        {
            arValue = pEntry->kValue;
        }
        return bFound;
    }
};

namespace BSResource
{
    class MemoryFileLocation : public Location
    {
    public:
        ErrorCode CreateStream(const ID& arID, BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount>& arspStream);

        uint64_t uiMapHeader;
        BSTScatterTableKernel<ID, BSTSmartPointer<MemoryFileBuffer, BSTSmartPointerIntrusiveRefCount> > BufferMap;
        BSReadWriteLock MapProtect;
        BSFixedString Name;
    };
}

// src: PC_PDB_2019 0x141b8d290
BSResource::ErrorCode BSResource::MemoryFileLocation::CreateStream(
    const BSResource::ID& arID,
    BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>& arspStream)
{
    BSTSmartPointer<MemoryFileBuffer, BSTSmartPointerIntrusiveRefCount> spBuffer;
    ErrorCode eResult = E_NOT_EXIST;
    bool bFound;
    {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> kLock(MapProtect);
        bFound = BufferMap.GetAt(arID, spBuffer);
    }
    if (bFound)
    {
        arspStream = new MemoryFileStream(spBuffer.pPtr);
        eResult = E_NONE;
    }
    return eResult;
}
}   // namespace ns_BSResource_MemoryFileLocation_CreateStream
