// Functions of shared/misc/BGSLocalizedString in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "Setting.h"
#include "MemoryManager.h"
#include <new>
#include <stdlib.h>
#include <string.h>
#include "BSFixedString.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "shared/NoOpPreviousValueFunctor.h"
#include "types/TESObjectCELL.h"
#include "types/BSFixedStringCS.h"

// @f4 0x1401b3400  shared/misc/BGSLocalizedString.cpp:2833
namespace ns_BGSLocalizedStringDL_GetText {
extern const char pTagPrefixC[];
extern "C" __declspec(thread) int etMemContextS;

class TESFile;

// src: PDB 1.10.155
namespace MemoryManager {
struct AutoScrapBuffer {
    char* pPtr;

    AutoScrapBuffer();
    ~AutoScrapBuffer();

    void Swap(AutoScrapBuffer& other)
    {
        char* incoming = other.pPtr;
        other.pPtr = pPtr;
        pPtr = incoming;
    }
};
}

// src: PDB 1.10.155
namespace BGSLocalizedStrings {
struct ScrapStringBuffer {
    MemoryManager::AutoScrapBuffer Buffer;
    size_t Offset;

    ScrapStringBuffer() : Offset(0) {}

    ScrapStringBuffer& operator=(ScrapStringBuffer&& other)
    {
        Buffer.Swap(other.Buffer);
        Offset = other.Offset;
        return *this;
    }

    const char* GetString() const { return Buffer.pPtr + Offset; }
};
}

using BGSLocalizedStrings::ScrapStringBuffer;

bool TESFile_QDelocalized(TESFile& file);

namespace {
ScrapStringBuffer LoadTextFromTESFile(TESFile& file);
}

class BGSLocalizedStringDL {
public:
    unsigned uiID;

    ScrapStringBuffer GetText(TESFile& arFile) const;

private:
    ScrapStringBuffer ResolveID(const TESFile& arFile) const;
};

struct AllocationTagScope {
    int saved;
    explicit AllocationTagScope(int value) : saved(etMemContextS) { etMemContextS = value; }
    ~AllocationTagScope() { etMemContextS = saved; }
};

inline bool HasTagPrefix(const char* text)
{
    bool tagged = false;
    if (text)
        tagged = strncmp(text, pTagPrefixC, 4) == 0;
    return tagged;
}

// src: PC_PDB_2019 0x1401b3400
ScrapStringBuffer BGSLocalizedStringDL::GetText(TESFile& arFile) const
{
    AllocationTagScope allocationTag(97);
    ScrapStringBuffer result;
    if (TESFile_QDelocalized(arFile)) {
        result = ResolveID(arFile);
    } else {
        result = LoadTextFromTESFile(arFile);
        const char* text = result.GetString();
        if (HasTagPrefix(text))
            result.Offset = 13;
    }
    return result;
}
}   // namespace ns_BGSLocalizedStringDL_GetText

// @f4 0x1401b3520  shared/misc/BGSLocalizedString.cpp:2802
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace ns_BGSLocalizedStringDL_ResolveID {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

struct MemoryContextScope {
    MemoryContextScope(uint32_t c) : uiPrevious(etMemContextS) { etMemContextS = c; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};

namespace BSCRC32 {
    void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 auiData, unsigned int auiInitial);
}

template<class T> __forceinline void Swap(T& a, T& b) { T t = a; a = b; b = t; }
namespace BGSLocalizedStrings {
    struct ScrapStringBuffer {
        ScrapStringBuffer() : Offset(0) {}
        ScrapStringBuffer(uint64_t auiSize) : Buffer(auiSize, 8), Offset(0) {}
        ScrapStringBuffer(uint64_t auiSize, const char* apText) : Buffer(auiSize, 8), Offset(0) { strcpy_s(static_cast<char*>(Buffer.pPtr), auiSize, apText); }
        ScrapStringBuffer& operator=(ScrapStringBuffer&& arRHS) {
            Swap(arRHS.Buffer.pPtr, Buffer.pPtr);
            Offset = arRHS.Offset;
            return *this;
        }
        char* GetString() { return static_cast<char*>(Buffer.pPtr) + Offset; }
        MemoryManager::AutoScrapBuffer Buffer;
        unsigned __int64 Offset;
    };
}

class TESFile {
public:
    int m_lastError;
    TESFile* pThreadSafeParent;
    char cPad10[0x60];
    char m_Filename[260];
};

namespace {
class StringFileInfo {
public:
    StringFileInfo(const char* apFilename, const char* apExt, bool abStoreStringBlock);
    BGSLocalizedStrings::ScrapStringBuffer ResolveID(unsigned int auiID);
    char cData[0x38];
};
}

struct StringFileEntry {
    BSFixedString kKey;
    StringFileInfo* pValue;
    StringFileEntry* pNext;
};

struct StringFileTable {
    bool BSTScatterTableKernel_SetAt_BSFixedString_StringFileInfo_NoOpPreviousValueFunctor(StringFileEntry* apEntries, unsigned int auiHash, const BSFixedString& arKey, StringFileInfo* const& arValue, NoOpPreviousValueFunctor& arFunctor);
    void BSTScatterTableBase_Rehash_StringFileInfo();

    static unsigned int Hash(const BSFixedString& arKey) {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(arKey.pData), 0);
        return uiHash;
    }

    bool GetAt(const BSFixedString& arKey, StringFileInfo*& arValue) const {
        unsigned int uiHash = Hash(arKey);
        StringFileEntry* pResult = 0;
        if (pEntries) {
            StringFileEntry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->kKey.pData == arKey.pData) { pResult = pEntry; break; }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        const bool bFound = pResult != 0;
        if (bFound) { arValue = pResult->pValue; return true; }
        return bFound;
    }

    void SetAt(const BSFixedString& arKey, StringFileInfo* apValue) {
        unsigned int uiHash = Hash(arKey);
        NoOpPreviousValueFunctor kFunctor;
        while (!BSTScatterTableKernel_SetAt_BSFixedString_StringFileInfo_NoOpPreviousValueFunctor(pEntries, uiHash, arKey, apValue, kFunctor))
            BSTScatterTableBase_Rehash_StringFileInfo();
    }

    unsigned int uiPad0;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiLastFree;
    StringFileEntry* pSentinel;
    void* pPad18;
    StringFileEntry* pEntries;
};

extern StringFileTable DLInfoMap_at_8;
extern const char* pDLStringsFileExtC;
extern bool bKeepDLStringBlocksLoaded_uValue_str;
extern const char str_empty[1];

template<class T> __forceinline T Id(T v) { return v; }
__forceinline StringFileInfo* CreateAt(void* pMemory, const BSFixedString& arName) {
    bool bFlag = bKeepDLStringBlocksLoaded_uValue_str;
    return ::new (pMemory) StringFileInfo(arName.QString(), pDLStringsFileExtC, bFlag);
}
class BGSLocalizedStringDL {
    BGSLocalizedStrings::ScrapStringBuffer ResolveID(const TESFile& arFile) const;
public:
    unsigned int uiID;
};

// src: PC_PDB_2019 0x1401b3520
BGSLocalizedStrings::ScrapStringBuffer BGSLocalizedStringDL::ResolveID(const TESFile& arFile) const
{
    MemoryContextScope kScope(0x61);
    BGSLocalizedStrings::ScrapStringBuffer kResult;
    if (!uiID) {
        BGSLocalizedStrings::ScrapStringBuffer kEmpty(1);
        strcpy_s(kEmpty.GetString(), 1, str_empty);
        kResult = static_cast<BGSLocalizedStrings::ScrapStringBuffer&&>(kEmpty);
    } else {
        BSFixedString filename(arFile.m_Filename);
        StringFileInfo* info;
        bool bFound = DLInfoMap_at_8.GetAt(filename, info);
        if (!bFound || !info) {
            void* pMemory = MemoryManager::Instance().Allocate(0x38, 0, false);
            StringFileInfo* pNew;
            DLInfoMap_at_8.SetAt(filename, pMemory ? (pNew = CreateAt(pMemory, filename)) + 0 : (pNew = 0) + 0);
            info = pNew;
        }
        if (uiID & 1) kResult = info->ResolveID(uiID); else kResult = info->ResolveID(uiID);
    }
    return kResult;
}
}   // namespace ns_BGSLocalizedStringDL_ResolveID
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")

// @f4 0x1401b37a0  shared/misc/BGSLocalizedString.cpp:2938
namespace ns_BGSLocalizedStringIL_LoadChunk {
// The thread's memory-context guard (the name is a guess): files the allocations made in its scope under one context.
class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};

class BSFile;
class TESBitArrayFile;

class BSFixedStringCS
{
public:
    BSFixedStringCS& operator<<(const char* apString);

    void* pData;
};

class MemoryManager
{
public:
    class AutoScrapBuffer
    {
    public:
        AutoScrapBuffer(size_t aSize, size_t aAlignment);
        ~AutoScrapBuffer();

        void* pBuffer;
    };
};

// Layout reduced to what this function reaches.
class TESFile
{
public:
    bool GetChunkData(void* apBuffer, uint32_t auiSize);
    bool GetChunkData(char* apBuffer);

    unsigned long long uiUnknown0;   // m_lastError, meaning unknown
    TESFile* pThreadSafeParent;
    unsigned long long uiUnknown10;   // ThreadSafeFileMap, meaning unknown
    unsigned long long uiUnknown18;   // ThreadSafeFileMap, meaning unknown
    unsigned long long uiUnknown20;   // ThreadSafeFileMap, meaning unknown
    unsigned long long uiUnknown28;   // ThreadSafeFileMap, meaning unknown
    unsigned long long uiUnknown30;   // ThreadSafeFileMap, meaning unknown
    unsigned long long uiUnknown38;   // ThreadSafeFileMap, meaning unknown
    unsigned long long uiUnknown40;   // spPageCache, meaning unknown
    BSFile* m_pLockedFile;
    BSFile* m_pFile;
    TESBitArrayFile* pFormUserDataBitArray;
    TESBitArrayFile* pFormVersionBitArray;
    TESBitArrayFile* pFormIDBitArray;
    char m_Filename[260];
    char m_Path[260];
    char* m_pBuffer;
    unsigned int m_uiBufferAllocSize;
    unsigned int m_firstCellOffset;
    unsigned int m_currCellOffset;
    TESObjectCELL* m_pCurrCell;
    unsigned int m_currRefOffset;
    unsigned int uiCurrentFormType;   // m_currentform
    unsigned int uiUnknown2A0;   // m_currentform, meaning unknown
    unsigned int uiCurrentFormFlags;   // m_currentform
    unsigned int uiUnknown2A8;   // m_currentform, meaning unknown
    unsigned int uiUnknown2AC;   // m_currentform, meaning unknown
    unsigned int uiUnknown2B0;   // m_currentform, meaning unknown
    unsigned int m_currentchunkID;
    unsigned int m_actualChunkSize;
};

class BGSLocalizedStringIL
{
public:
    void LoadChunk(TESFile& arFile);

private:
    void ResolveID(const TESFile& arFile, uint32_t auiID);

    BSFixedStringCS StringData;
};

bool TESFile_QDelocalized(TESFile* apFile);   // TESFile::QDelocalized

// src: PC_PDB_2019 0x1401b37a0
void BGSLocalizedStringIL::LoadChunk(TESFile& arFile)
{
    MemoryContextScope kContext(0x61);

    if (TESFile_QDelocalized(&arFile))
    {
        uint32_t uiid;
        arFile.GetChunkData(&uiid, 4);
        ResolveID(arFile, uiid);
    }
    else if (arFile.m_actualChunkSize)
    {
        MemoryManager::AutoScrapBuffer buf(arFile.m_actualChunkSize, 8);
        char* pString = static_cast<char*>(buf.pBuffer);
        arFile.GetChunkData(pString);
        StringData << pString;
    }
}
}   // namespace ns_BGSLocalizedStringIL_LoadChunk

// @f4 0x1401b3930  shared/misc/BGSLocalizedString.cpp:2965
namespace ns_BGSLocalizedStringIL_ResolveID {
namespace BSStringPool
{
    class Entry;
}

class BSFixedString
{
public:
    BSFixedString(const char* apString) throw();
    ~BSFixedString() throw();
    const char* QString() const throw();

    BSStringPool::Entry* pData;
};

class BSFixedStringCS
{
public:
    BSFixedStringCS(const char* apString) throw();
    ~BSFixedStringCS() throw();
    BSFixedStringCS& operator=(const BSFixedStringCS& arRhs) throw();

    BSStringPool::Entry* pData;
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiData, unsigned int auiSeed) throw();
}

class TESFile
{
public:
    unsigned char pad00[0x70];
    char cFilename[0x104];   // 70
};

class BGSLocalizedStringFileMgr;
// looks auiID up in the manager's string file and stores the text in arString
void StringFileInfo_ResolveID(BGSLocalizedStringFileMgr* apMgr, unsigned int auiID, BSFixedStringCS& arString) throw();
// constructs the string-file manager for a file in apMemory and returns it
BGSLocalizedStringFileMgr* StringFileInfo_ctor(void* apMemory, const char* apFilename, void* apLanguage, bool abFlag) throw();

extern __declspec(thread) int etMemContextS;   // the thread's current memory context

// restores the thread's memory context when it leaves scope
class MemoryContextScope
{
public:
    MemoryContextScope(int aiContext) : iprevious(etMemContextS) { etMemContextS = aiContext; }
    ~MemoryContextScope() { etMemContextS = iprevious; }

    int iprevious;
};

struct FileMgrEntry
{
    BSStringPool::Entry* pKey;          // 00
    BGSLocalizedStringFileMgr* pValue;  // 08
    FileMgrEntry* pNext;                // 10
};

// the BSTHashMap<BSFixedString, BGSLocalizedStringFileMgr*> of string files, keyed by file name
class FileMgrMap
{
public:
    // inserts at the hash; aruiSlot is the hash from the lookup; false when the table must grow first
    bool BSTScatterTableKernel_SetAt_BSFixedString_StringFileInfo_NoOpPreviousValueFunctor(FileMgrEntry* apEntries, unsigned int auiCRC, const BSFixedString& arKey, BGSLocalizedStringFileMgr*& arValue, unsigned int& aruiSlot) throw();
    void BSTScatterTableBase_Rehash_StringFileInfo() throw();   // grows the table

    static unsigned int Hash(const BSFixedString& arKey)
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, (unsigned __int64)arKey.pData, 0);
        return uiCRC;
    }

    // finds arKey and copies its value; uiCRC receives the key's hash
    bool GetAt(const BSFixedString& arKey, BGSLocalizedStringFileMgr*& arValue, unsigned int& uiCRC) const
    {
        BSCRC32::GenerateCRC(uiCRC, (unsigned __int64)arKey.pData, 0);
        const FileMgrEntry* pfound = 0;
        if (pEntries)
        {
            const FileMgrEntry* pentry = &pEntries[uiCRC & (uiCapacity - 1)];
            if (pentry && pentry->pNext)
            {
                do
                {
                    if (pentry->pKey == arKey.pData)
                    {
                        pfound = pentry;
                        break;
                    }
                    pentry = pentry->pNext;
                } while (pentry && pentry != pSentinel);
            }
        }
        bool bfound = pfound != 0;
        if (bfound)
            arValue = pfound->pValue;
        return bfound;
    }

    void SetAt(const BSFixedString& arKey, BGSLocalizedStringFileMgr*& arValue, unsigned int& uiSlot)
    {
        unsigned int uiCRC = Hash(arKey);
        while (!BSTScatterTableKernel_SetAt_BSFixedString_StringFileInfo_NoOpPreviousValueFunctor(pEntries, uiCRC, arKey, arValue, uiSlot))
            BSTScatterTableBase_Rehash_StringFileInfo();
    }

    unsigned int uiPad00;          // 00
    unsigned int uiCapacity;       // 04
    unsigned int uiFree;           // 08
    unsigned int uiLastFree;       // 0C
    FileMgrEntry* pSentinel;       // 10
    unsigned __int64 uiPad18;      // 18
    FileMgrEntry* pEntries;        // 20
};

extern FileMgrMap ILInfoMap_at_8;
extern unsigned int BSFixedStringCS_QEmptyString_local_static_guard;      // guard bits of the shared empty string below
extern BSFixedStringCS BSFixedStringCS_QEmptyString_empty;   // the shared empty string
extern const char str_empty[];      // ""
void __cdecl atexit_BSFixedStringCS_QEmptyString_empty();           // destroys BSFixedStringCS_QEmptyString_empty at exit
extern void* pILStringsFileExtC;
extern bool bKeepILStringBlocksLoaded_uValue_str;

class BGSLocalizedStringIL : public BSFixedStringCS
{
private:
    void ResolveID(const TESFile& arFile, unsigned int auiID);
};

// src: PC_PDB_2019 0x1401b3930
void BGSLocalizedStringIL::ResolveID(const TESFile& arFile, unsigned int auiID)
{
    MemoryContextScope kcontext(0x61);
    if (!auiID)
    {
        if (!(BSFixedStringCS_QEmptyString_local_static_guard & 1))
        {
            BSFixedStringCS_QEmptyString_local_static_guard |= 1;
            new (&BSFixedStringCS_QEmptyString_empty) BSFixedStringCS(str_empty);
            atexit(atexit_BSFixedStringCS_QEmptyString_empty);
        }
        BSFixedStringCS::operator=(BSFixedStringCS_QEmptyString_empty);
    }
    else
    {
        BSFixedString filename(arFile.cFilename);
        BGSLocalizedStringFileMgr* pmgr;
        unsigned int uiCRC;
        if (!ILInfoMap_at_8.GetAt(filename, pmgr, uiCRC) || !pmgr)
        {
            void* pmemory = MemoryManager::Instance().Allocate(0x38, 0, false);
            BGSLocalizedStringFileMgr* info;
            if (pmemory)
            {
                bool bflag = bKeepILStringBlocksLoaded_uValue_str;
                info = StringFileInfo_ctor(pmemory, filename.QString(), pILStringsFileExtC, bflag);
            }
            else
                info = 0;
            pmgr = info;
            ILInfoMap_at_8.SetAt(filename, info, uiCRC);
        }
        StringFileInfo_ResolveID(pmgr, auiID, *this);
    }
}
}   // namespace ns_BGSLocalizedStringIL_ResolveID

// @f4 0x1401b4330  shared/misc/BGSLocalizedString.cpp:1319
namespace ns_UpdateTaggedString {
// The thread's memory-context guard (the name is a guess): files the allocations made in its scope under one context.
class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};

class BSStringPool
{
public:
    class Entry;
};

class BSFixedStringCS
{
public:
    BSFixedStringCS& operator<<(const char* apString);
    const char* QString() const;
    static const BSFixedStringCS& QEmptyString();
    BSFixedStringCS& operator=(const BSFixedStringCS&);

private:
    BSStringPool::Entry* pData;
};

class MemoryManager
{
public:
    class AutoScrapBuffer
    {
    public:
        AutoScrapBuffer(size_t aSize, size_t aAlignment);
        ~AutoScrapBuffer();

        void* pBuffer;
    };
};

namespace
{
    const char* const pTagPrefixC = "<ID=";

    // src: PC_PDB_2019 0x1401b4330
    void UpdateTaggedString(BSFixedStringCS& arDest, const char* apNewText)
    {
        MemoryContextScope kContext(0x61);
        if (!apNewText)
            apNewText = "";

        const char* pOld = arDest.QString();
        const bool bTagged = pOld ? strncmp(pOld, pTagPrefixC, 4) == 0 : false;
        if (bTagged)
        {
            const unsigned int uiTagLength = 13;
            unsigned int uiSize = static_cast<unsigned int>(strlen(apNewText)) + uiTagLength + 1;
            MemoryManager::AutoScrapBuffer buf(uiSize, 8);
            char* pBuffer = static_cast<char*>(buf.pBuffer);
            const char* pTaggedText = arDest.QString();
            strncpy_s(pBuffer, uiTagLength + 1, pTaggedText, uiTagLength);
            strcpy_s(pBuffer + uiTagLength, uiSize - uiTagLength, apNewText);
            arDest << pBuffer;
        }
        else if (!*apNewText)
            arDest = BSFixedStringCS::QEmptyString();
        else
            arDest << apNewText;
    }
}
}   // namespace ns_UpdateTaggedString

// @f4 0x1401b4490  shared/misc/BGSLocalizedString.cpp:1365
namespace ns_TagifyString {
class BSFixedStringCS {
public:
    unsigned int QLength() const;
    const char* QString() const;

    void* pString;
};

namespace MemoryManager {
    class AutoScrapBuffer {
    public:
        AutoScrapBuffer(size_t size, size_t alignment);
        ~AutoScrapBuffer();

        void* pData;
    };
}

int FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);
void** AssignStringHandle(void** handle, const char* string);

int ExtractID(const char* text);

// Replaces the "<ID=XXXXXXXX>" prefix of the string with the given form ID (or adds one).
bool TagifyString(BSFixedStringCS* arString, uint32_t auiID)
{
    bool result = true;
    unsigned int size = arString->QLength() + 14;
    MemoryManager::AutoScrapBuffer buf(size, 8);
    char* text = (char*)buf.pData;

    const char* current = arString->QString();
    bool hasID = false;
    if (current) {
        hasID = strncmp(current, "<ID=", 4) == 0;
    }
    if (hasID) {
        if (ExtractID(arString->QString()) == -1) {
            char shortCopy[260] = { 0 };
            strncpy_s(shortCopy, arString->QString(), sizeof(shortCopy) - 1);
            result = false;
        } else {
            FormatTextBuffer(text, size, "%s%08X%c%s", "<ID=", auiID, '>', arString->QString() + 13);
            AssignStringHandle(&arString->pString, text);
        }
    } else {
        FormatTextBuffer(text, size, "%s%08X%c%s", "<ID=", auiID, '>', arString->QString());
        AssignStringHandle(&arString->pString, text);
    }
    return result;
}
}   // namespace ns_TagifyString

// @f4 0x1401b5780  shared/misc/BGSLocalizedString.cpp:1763
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace ns_PersistentStringInfo_ctor {
#define BSFIXEDSTRING_SPECIAL_MEMBERS
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <class T, template <class> class Policy> class BSTSmartPointer;

namespace BSResource {
enum class ErrorCode : unsigned { Success = 0 };
enum class SeekMode : unsigned;
struct Info;
class StreamBase {
  public:
    virtual ~StreamBase();
    virtual ErrorCode DoOpen() = 0;
    virtual void DoClose() = 0;
    virtual unsigned long long DoGetKey() const;
    virtual ErrorCode DoGetInfo(Info &) const;
    unsigned totalSize;
    long flags;
};
class Stream : public StreamBase {
  public:
    virtual void DoClone(BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount> &) const = 0;
    virtual ErrorCode DoRead(void *, size_t, size_t &) const = 0;
    virtual ErrorCode DoReadAt(void *, size_t, size_t, size_t &) const;
    virtual ErrorCode DoWrite(const void *, size_t, size_t &) const = 0;
    virtual ErrorCode DoSeek(long long, SeekMode, size_t &) const = 0;
    bool Open(bool eager) {
        long mode = eager ? 14 : 10;
        long before;
        do {
            before = flags;
        } while (_InterlockedCompareExchange(&flags, before | mode, before) != before);
        return DoOpen() == ErrorCode::Success;
    }
    bool Read(void *destination, size_t length, size_t &actual) {
        return !(flags & 1) && DoRead(destination, length, actual) == ErrorCode::Success && actual == length;
    }
    void Close() {
        long before;
        do {
            before = flags;
        } while (_InterlockedCompareExchange(&flags, before & ~14L, before) != before);
        DoClose();
    }
    void Release() {
        long observed = flags, previous, next;
        do {
            previous = observed;
            next = previous - 0x1000;
            observed = _InterlockedCompareExchange(&flags, next, previous);
        } while (observed != previous);
        if (!(next & 0xfffff000u))
            delete this;
    }
};
} // namespace BSResource
template <> class BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> {
  public:
    BSResource::Stream *stream;
    BSTSmartPointer() : stream(0) {}
    void reset() {
        BSResource::Stream *old = stream;
        if (old) {
            stream = 0;
            old->Release();
        }
    }
    ~BSTSmartPointer() {
        if (stream)
            stream->Release();
    }
};
namespace BSResource {
class Location;
ErrorCode GetOrCreateStream(const char *, BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount> &, bool,
                            Location *);
}

extern const char str_s_s_s_s[];
extern int BSsprintf(char *, size_t, const char *, ...);
extern const char *sLanguage_uValue_str, *pStringsFileDirPathC;
extern __declspec(thread) unsigned etMemContextS;
extern const char str_empty[];
inline const BSFixedString &BSShaderDataEmptyPath() {
    static BSFixedString empty(str_empty);
    return empty;
}
class BSFixedStringCS {
  public:
    BSFixedStringCS();
    BSFixedStringCS(const BSFixedStringCS &);
    ~BSFixedStringCS();
    BSFixedStringCS &operator=(const BSFixedStringCS &);
    BSFixedStringCS &operator<<(const char *);
    BSStringPool::Entry *pData;
};
extern bool TagifyString(BSFixedStringCS &, unsigned);
extern bool bReconstructIDTags_uValue_str;
namespace BSCRC32 {
void GenerateCRC(unsigned &, unsigned, unsigned);
}
struct StringEntry {
    unsigned key;
    BSFixedStringCS value;
    StringEntry *next;
    StringEntry(unsigned id, const BSFixedStringCS &text, StringEntry *successor)
        : key(id), value(text), next(successor) {}
};
extern StringEntry BSTScatterTableKernel_deadbeef_uint_BSFixedStringCS;
struct StringScatterTable {
    unsigned allocatorState, capacity, freeCount, freeIndex;
    StringEntry *sentinel;
    void *allocator;
    StringEntry *entries;
    void BSTScatterTableBase_ReserveImpl_BSFixedStringCS(unsigned);
    void BSTScatterTableBase_Rehash_uint_BSFixedStringCS();
    StringScatterTable() : capacity(0), freeCount(0), freeIndex(0), sentinel(&BSTScatterTableKernel_deadbeef_uint_BSFixedStringCS), entries(0) {}
    static __forceinline void construct(StringEntry &entry, unsigned key, const BSFixedStringCS &value,
                                        StringEntry *next) {
        new (&entry) StringEntry(key, value, next);
    }
    static __forceinline unsigned Hash(const unsigned &key) {
        unsigned crc;
        BSCRC32::GenerateCRC(crc, key, 0);
        return crc;
    }
    __forceinline unsigned HashToIndex(unsigned auiHashValue) const { return auiHashValue & (capacity - 1u); }
    __forceinline StringEntry *HashToEntry(StringEntry *apTable, unsigned auiHashValue) const {
        return &apTable[HashToIndex(auiHashValue)];
    }
    __forceinline bool SetAtImpl(const unsigned &aKey, const BSFixedStringCS &aValue) {
        const unsigned hashValue = Hash(aKey);
        while (!SetAt(entries, hashValue, aKey, aValue))
            BSTScatterTableBase_Rehash_uint_BSFixedStringCS();
        return true;
    }
    __forceinline bool SetAt(StringEntry *table, unsigned hashValue, const unsigned &key,
                             const BSFixedStringCS &value) {
        if (table) {
            const unsigned mask = capacity - 1;
            StringEntry *bucket = HashToEntry(table, hashValue);
            if (!bucket->next) {
                construct(*bucket, key, value, sentinel);
                --freeCount;
                return true;
            }
            StringEntry *entry = bucket;
            do {
                if (entry->key == key) {
                    entry->value = value;
                    return true;
                }
                entry = entry->next;
            } while (entry != sentinel);
            StringEntry *freeEntry = 0;
            const unsigned available = freeCount;
            if (!available)
                return false;
            while (!freeEntry) {
                freeIndex = (freeIndex - 1) & mask;
                if (!table[freeIndex].next)
                    freeEntry = &table[freeIndex];
            }
            freeCount = available - 1;
            StringEntry *previous = HashToEntry(table, Hash(bucket->key));
            if (bucket == previous) {
                construct(*freeEntry, key, value, bucket->next);
                bucket->next = freeEntry;
            } else {
                while (previous->next != bucket)
                    previous = previous->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                previous->next = freeEntry;
                construct(*bucket, key, value, sentinel);
            }
            return true;
        }
        return false;
    }
};
namespace {
struct PersistentStringInfo {
    void *owner;
    StringScatterTable strings;
    BSFixedString fileName;
    PersistentStringInfo(const char *apFilename, const char *apStringsFileExt);
};
}
struct ScopedMemoryContext {
    unsigned previous;
    ScopedMemoryContext() : previous(etMemContextS) { etMemContextS = 97; }
    ~ScopedMemoryContext() { etMemContextS = previous; }
};
struct StringDirectoryEntry {
    unsigned id, offset;
};

// src: PC_PDB_2019 0x1401b5780
PersistentStringInfo::PersistentStringInfo(const char *apFilename, const char *apStringsFileExt)
    : fileName(BSShaderDataEmptyPath()) {
    const char *language = sLanguage_uValue_str;
    ScopedMemoryContext context;
    char stem[260], stringsFilePath[260];
    const char *stemName = apFilename;
    const char *dot = strrchr(stemName, '.');
    if (dot) {
        size_t length = dot - apFilename;
        strncpy_s(stem, length + 1, apFilename, length);
        stem[length] = 0;
        stemName = stem;
    }
    BSsprintf(stringsFilePath, sizeof(stringsFilePath), str_s_s_s_s, pStringsFileDirPathC, stemName, language, apStringsFileExt);
    fileName << stringsFilePath;
    unsigned uinumEntries = 0, uistringBlockSize = 0;
    size_t ui64read = 0;
    BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> spstream;
    if (BSResource::GetOrCreateStream(stringsFilePath, spstream, false, 0) == BSResource::ErrorCode::Success &&
        spstream.stream->Open(true) && spstream.stream->Read(&uinumEntries, sizeof(uinumEntries), ui64read))
        spstream.stream->Read(&uistringBlockSize, sizeof(uistringBlockSize), ui64read);
    strings.BSTScatterTableBase_ReserveImpl_BSFixedStringCS(uinumEntries);
    unsigned directorySize = uinumEntries * unsigned(sizeof(StringDirectoryEntry));
    MemoryManager::AutoScrapBuffer entryBuf(directorySize, 8);
    StringDirectoryEntry *directory = static_cast<StringDirectoryEntry *>(entryBuf.pPtr);
    spstream.stream->Read(directory, directorySize, ui64read);
    MemoryManager::AutoScrapBuffer stringBlockBuf(uistringBlockSize, 8);
    const char *text = static_cast<const char *>(stringBlockBuf.pPtr);
    spstream.stream->Read(stringBlockBuf.pPtr, uistringBlockSize, ui64read);
    spstream.stream->Close();
    spstream.reset();
    for (unsigned i = 0; i < uinumEntries; ++i) {
        unsigned id = directory[i].id;
        unsigned offset = directory[i].offset;
        BSFixedStringCS value;
        value << (text + offset);
        if (bReconstructIDTags_uValue_str)
            TagifyString(value, id);
        strings.SetAtImpl(id, value);
    }
}
}   // namespace ns_PersistentStringInfo_ctor
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")

// @f4 0x1401b79d0  shared/misc/BGSLocalizedString.cpp:1555
namespace ns_StringFileInfo_ResolveID_BGSLocalizedString {
extern const char str_empty[];
extern const char pTagPrefixC[];
extern const char str_s_08X_c_s[];
extern const char* pEmptyString;
extern bool bReconstructIDTags_uValue_str;
extern "C" __declspec(thread) int etMemContextS;

extern BSFixedStringCS ErrorStringC;
int BSsprintf(char*, size_t, const char*, ...);

// src: PDB 1.10.155
namespace MemoryManager {
struct AutoScrapBuffer {
    char* pPtr;

    AutoScrapBuffer();
    AutoScrapBuffer(size_t size, size_t alignment);
    ~AutoScrapBuffer();

    void Swap(AutoScrapBuffer& other)
    {
        char* incoming = other.pPtr;
        other.pPtr = pPtr;
        pPtr = incoming;
    }
};
}

// src: PDB 1.10.155
namespace BGSLocalizedStrings {
struct ScrapStringBuffer {
    MemoryManager::AutoScrapBuffer Buffer;
    size_t Offset;

    ScrapStringBuffer() : Offset(0) {}
    explicit ScrapStringBuffer(size_t size) : Buffer(size, 8), Offset(0) {}
    ScrapStringBuffer(size_t size, const char* text) : Buffer(size, 8), Offset(0)
    {
        strcpy_s(Buffer.pPtr, size, text);
    }

    ScrapStringBuffer& operator=(ScrapStringBuffer&& other)
    {
        Buffer.Swap(other.Buffer);
        Offset = other.Offset;
        return *this;
    }
};
}

using BGSLocalizedStrings::ScrapStringBuffer;
ScrapStringBuffer ErrorScrapString();

// src: PDB 1.10.155
namespace BSResource {
enum ErrorCode { Success };
enum SeekMode { SM_SET };
struct Info;
struct Stream;
struct StreamPtr { Stream* pPtr; };

struct Stream {
    virtual ~Stream();
    virtual ErrorCode DoOpen();
    virtual void DoClose();
    virtual uint64_t DoGetKey();
    virtual ErrorCode DoGetInfo(Info*);
    virtual void DoClone(StreamPtr*);
    virtual ErrorCode DoRead(void*, uint64_t, uint64_t*);
    virtual ErrorCode DoReadAt(void*, uint64_t, uint64_t, uint64_t*);
    virtual ErrorCode DoWrite(const void*, uint64_t, uint64_t*);
    virtual ErrorCode DoSeek(int64_t, SeekMode, uint64_t*);

    unsigned uiTotalSize;
    unsigned uiFlags;
};
}

namespace {
// src: PDB 1.10.155
struct StringFileInfo {
    struct Entry {
        unsigned uiID;
        unsigned uiOffset;
    };
    struct StringRecord {
        unsigned size;
        char text[1];
    };

    Entry* pEntryArray;
    unsigned uiNumEntries;
    unsigned char* pStringBlock;
    unsigned uiStringBlockSize;
    unsigned uiStringBlockOffset;
    BSResource::StreamPtr spStream;
    BSSpinLock StreamLock;

    ScrapStringBuffer ResolveID(unsigned auiID);
};

struct StreamGuard {
    BSSpinLock* lock;
    explicit StreamGuard(BSSpinLock& target) : lock(&target) { lock->Lock(); }
    ~StreamGuard() { if (lock) lock->Unlock(); }
};

struct AllocationTagScope {
    int saved;
    explicit AllocationTagScope(int value) : saved(etMemContextS) { etMemContextS = value; }
    ~AllocationTagScope() { etMemContextS = saved; }
};

// src: PC_PDB_2019 0x1401b79d0
ScrapStringBuffer StringFileInfo::ResolveID(unsigned auiID)
{
    AllocationTagScope allocationTag(97);
    ScrapStringBuffer result;
    if (!auiID) {
        result = ScrapStringBuffer(1, str_empty);
    } else {
        unsigned end = uiNumEntries;
        int index = -1;
        if (end != 0) {
            const Entry* entries = pEntryArray;
            unsigned begin = 0;
            do {
                unsigned middle = (begin + end) / 2;
                unsigned id = entries[middle].uiID;
                if (auiID < id)
                    end = middle;
                else if (auiID > id)
                    begin = middle + 1;
                else
                    index = middle;
            } while (begin < end && index == -1);
        }

        if (index >= 0) {
            if (pStringBlock) {
                const StringRecord* record = reinterpret_cast<const StringRecord*>(pStringBlock + pEntryArray[index].uiOffset);
                const unsigned length = record->size;
                const char* text = length > 1 ? record->text : pEmptyString;
                const bool reconstructTags = bReconstructIDTags_uValue_str;
                unsigned size = length > 1 ? length : 1;
                if (reconstructTags)
                    size += 13;
                if (size > 1) {
                    if (reconstructTags) {
                        result = ScrapStringBuffer(size);
                        BSsprintf(result.Buffer.pPtr, size, str_s_08X_c_s, pTagPrefixC, auiID, '>', text);
                    } else {
                        result = ScrapStringBuffer(size, text);
                    }
                } else {
                    result = ScrapStringBuffer(1, str_empty);
                }
            } else {
                unsigned uistrSize = 0;
                uint64_t ui64read = 0;
                StreamGuard guard(StreamLock);
                bool success;
                BSResource::Stream* const seekStream = spStream.pPtr;
                const unsigned offset = uiStringBlockOffset + pEntryArray[index].uiOffset;
                if (seekStream->DoSeek(offset, BSResource::SM_SET, &ui64read) == BSResource::Success) {
                    BSResource::Stream* stream = spStream.pPtr;
                    success = !(stream->uiFlags & 1) &&
                              stream->DoRead(&uistrSize, sizeof(uistrSize), &ui64read) == BSResource::Success &&
                              ui64read == sizeof(uistrSize);
                } else {
                    success = false;
                }
                uistrSize = uistrSize > 1 ? uistrSize : 1;
                if (bReconstructIDTags_uValue_str)
                    uistrSize += 13;
                if (uistrSize > 1) {
                    result = ScrapStringBuffer(uistrSize);
                    char* text = result.Buffer.pPtr;
                    if (bReconstructIDTags_uValue_str) {
                        BSsprintf(text, uistrSize, str_s_08X_c_s, pTagPrefixC, auiID, '>', str_empty);
                        text += 13;
                        uistrSize -= 13;
                    }
                    uint64_t size = uistrSize;
                    if (success) {
                        BSResource::Stream* stream = spStream.pPtr;
                        success = !(stream->uiFlags & 1) &&
                                  stream->DoRead(text, size, &ui64read) == BSResource::Success &&
                                  ui64read == size;
                    }
                } else {
                    result = ScrapStringBuffer(1, str_empty);
                }
                if (!success)
                    result = ErrorScrapString();
            }
        } else {
            unsigned size = ErrorStringC.QLength() + 1;
            result = ScrapStringBuffer(size, ErrorStringC.QString());
        }
    }
    return result;
}
}
}   // namespace ns_StringFileInfo_ResolveID_BGSLocalizedString

// @f4 0x1401b7e70  shared/misc/BGSLocalizedString.cpp:1652
namespace ns_StringFileInfo_ResolveID_BSFixedStringCS {
class BSStringPool
{
public:
    struct Entry;
};

// src: PC_PDB_2019 (class BSFixedStringCS, 8 bytes: pData); the members this function calls, at their map addresses
class BSFixedStringCS
{
public:
    BSFixedStringCS(const char* apString);                       // 0x141b42740
    BSFixedStringCS& operator=(const BSFixedStringCS& arString); // 0x141b42850
    BSFixedStringCS& operator<<(const char* apString);           // 0x141b427f0
    static const BSFixedStringCS& QEmptyString();                // 0x1400b3a20

    BSStringPool::Entry* pData;
};

namespace BSResource
{
// src: PC_PDB_2019 (BSResource ErrorCode / SeekMode); only the values this function tests
enum ErrorCode
{
    kNone = 0
};

enum SeekMode
{
    kSeekBegin = 0
};

// src: PC_PDB_2019 (BSResource::Stream: DoRead and DoSeek with the parameter types of the map's overrides, e.g.
// LooseFileStream::DoRead 0x141b86360, DoSeek 0x141b865e0); the slots before them are placeholders
class Stream
{
public:
    virtual ~Stream();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual void unresolved_vfunc_5();
    virtual ErrorCode DoRead(void* apBuffer, unsigned __int64 auiBytes, unsigned __int64& arRead) const;   // slot 6
    virtual void unresolved_vfunc_7();
    virtual void unresolved_vfunc_8();
    virtual ErrorCode DoSeek(__int64 aiOffset, SeekMode aeMode, unsigned __int64& arResult) const;         // slot 9

    // src: reasoned names (the public inline forms of the two virtuals: a seek, and a whole read refused on a stream
    // whose flag bit 0 is set)
    ErrorCode Seek(__int64 aiOffset, SeekMode aeMode, unsigned __int64& arResult) const { return DoSeek(aiOffset, aeMode, arResult); }

    bool Read(void* apBuffer, unsigned __int64 auiBytes, unsigned __int64& arRead) const
    {
        return !(uiFlags & 1) && DoRead(apBuffer, auiBytes, arRead) == kNone && arRead == auiBytes;
    }

    unsigned int uiTotalSize;   // 0x8
    unsigned int uiFlags;       // 0xc
};
}

namespace
{
// src: reasoned layout (the string file's sorted ID table, its loaded string block or its stream, and the stream's lock)
struct StringEntry
{
    unsigned int uiID;
    unsigned int uiOffset;
};

struct StringRecord
{
    unsigned int uiLength;
    char acText[1];
};

class StringFileInfo
{
public:
    void ResolveID(unsigned int auiID, BSFixedStringCS& arString);

    StringEntry* pEntries;            // 0x0
    unsigned int uiCount;             // 0x8
    unsigned int uiPad0C;             // 0xc
    const unsigned char* pStrings;    // 0x10
    unsigned int uiPad18;             // 0x18
    unsigned int uiBaseOffset;        // 0x1c
    BSResource::Stream* pStream;      // 0x20
    BSSpinLock kLock;                 // 0x28
};
}

namespace
{
// src: PC_PDB_2019 (TagifyString, a file-static of this unit)
bool TagifyString(BSFixedStringCS& arString, unsigned int auiID);
}

// src: reasoned name (the engine's memory context of the current thread, as in the verified matches)
struct MemoryContextScope
{
    MemoryContextScope(unsigned int auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    unsigned int uiPrevious;
};

// The function-local static empty string of ID 0 (its guard and its atexit destructor) at the game's addresses (no map
// names), the missing-string text and the tagify switch (no map names).
extern BSFixedStringCS BSFixedStringCS_QEmptyString_empty;
extern unsigned int BSFixedStringCS_QEmptyString_local_static_guard;
extern const char str_empty[];
void atexit_BSFixedStringCS_QEmptyString_empty();
extern BSFixedStringCS ErrorStringC;
extern const char* pEmptyString;
extern bool bReconstructIDTags_uValue_str;

// src: PC_PDB_2019 0x1401b7e70
void StringFileInfo::ResolveID(unsigned int auiID, BSFixedStringCS& arString)
{
    MemoryContextScope kContext(0x61);

    if (auiID == 0)
    {
        if (!(BSFixedStringCS_QEmptyString_local_static_guard & 1))
        {
            BSFixedStringCS_QEmptyString_local_static_guard |= 1;
            new (&BSFixedStringCS_QEmptyString_empty) BSFixedStringCS(str_empty);
            atexit(atexit_BSFixedStringCS_QEmptyString_empty);
        }
        arString = BSFixedStringCS_QEmptyString_empty;
    }
    else
    {
        const unsigned int uiEntries = uiCount;
        int iFound = -1;
        if (uiEntries != 0)
        {
            const StringEntry* pEntry = pEntries;
            unsigned int uiHigh = uiEntries;   // Q14: declared before uiLow (operand order of the midpoint sum)
            unsigned int uiLow = 0;
            do
            {
                const unsigned int uiMid = (uiLow + uiHigh) >> 1;
                const unsigned int uiMidID = pEntry[uiMid].uiID;
                if (auiID < uiMidID)
                    uiHigh = uiMid;
                else if (auiID > uiMidID)
                    uiLow = uiMid + 1;
                else
                    iFound = static_cast<int>(uiMid);
            } while (uiLow < uiHigh && iFound == -1);
        }

        if (iFound < 0)
        {
            arString = ErrorStringC;
        }
        else if (pStrings)
        {
            const StringRecord* pRecord = reinterpret_cast<const StringRecord*>(pStrings + pEntries[iFound].uiOffset);
            const unsigned int uiLength = pRecord->uiLength;
            const char* pText = (uiLength > 1) ? pRecord->acText : pEmptyString;
            if (uiLength > 1)
                arString << pText;
            else
                arString = BSFixedStringCS::QEmptyString();
        }
        else
        {
            unsigned int uistrsize = 0;
            unsigned __int64 ui64read = 0;
            BSAutoLock<BSSpinLock> kAutoLock(kLock);
            BSResource::Stream* pFileStream = pStream;   // Q14: the stream read into a local before the seek's arguments
            bool bOK = pFileStream->Seek(uiBaseOffset + pEntries[iFound].uiOffset, BSResource::kSeekBegin, ui64read) == BSResource::kNone
                && pStream->Read(&uistrsize, 4, ui64read);
            if (uistrsize > 1)
            {
                MemoryManager::AutoScrapBuffer buf(uistrsize, 8);
                char* pBuffer = static_cast<char*>(buf.pPtr);
                const unsigned __int64 uiLength = uistrsize;   // Q14: the length widened into a local before the read
                bOK = bOK && pStream->Read(pBuffer, uiLength, ui64read);
                arString << pBuffer;
            }
            else
            {
                arString = BSFixedStringCS::QEmptyString();
            }
            if (!bOK)
                arString = ErrorStringC;
        }
    }

    if (bReconstructIDTags_uValue_str)
        TagifyString(arString, auiID);
}
}   // namespace ns_StringFileInfo_ResolveID_BSFixedStringCS
