#include "f4_common.h"
#include "Setting.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <intrin.h>

// Names from the 2019 symbol set for what this constructor calls and reads.
void BSsprintf_char_uint64(char* apBuffer, uint64_t auiBufferSize, const char* apFormat, ...); // BSsprintf
void BSFixedString_ctor_char(BSFixedString* apThis, const char* apString);                     // BSFixedString(const char*)
void BSFixedString_ctor_2(BSFixedString* apThis, const BSFixedString* apOther);             // BSFixedString(const BSFixedString&)
void BSFixedString_operator_shl(BSFixedString* apThis, const char* apString);                     // BSFixedString::operator=(const char*)
void atexit_atonexit(void (*apFunction)(void));                                        // atexit
void atexit_BSFixedString_QEmptyString_empty();                                                                // atexit destructor of the empty string

extern const char* sLanguage_uValue_str;      // the language the game runs in
extern const unsigned char str_empty[];  // the empty string
extern const char* pStringsFileDirPathC;      // directory the strings files live in
extern BSFixedString BSFixedString_QEmptyString_empty;    // the shared empty string
extern uint32_t BSFixedString_QEmptyString_local_static_guard;         // guard of the shared empty string

enum MEM_CONTEXT
{
    MC_UNKNOWN = 0
};

// Files the thread's allocations under one memory context while it lives.  src: PC_PDB_2019 0x1400078e0 (constructor)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(etMemContextS))
    {
        etMemContextS = eContext;
    }
    ~AutoMemContext() { etMemContextS = eOldContext; }

    MEM_CONTEXT eOldContext;
};

// The engine's resource stream, as much of it as the constructor touches.  src: PC_PDB_2019
namespace BSResource
{
    enum ErrorCode
    {
        kNone = 0,
        kError = 1
    };

    enum SeekMode
    {
        SM_SET = 0,
        SM_CUR = 1,
        SM_END = 2
    };

    class Location;

    class Stream
    {
    public:
        virtual ~Stream();                                                          // 0x00
        virtual ErrorCode DoOpen() = 0;                                             // 0x08
        virtual void DoClose() = 0;                                                 // 0x10
        virtual uint64_t DoGetKey() const;                                          // 0x18
        virtual ErrorCode DoGetInfo(void* apInfo);                                  // 0x20
        virtual void DoClone(void* apClone) const;                                  // 0x28
        virtual ErrorCode DoRead(void* apBuffer, uint64_t auiBytes, uint64_t& auiRead) = 0;                        // 0x30
        virtual ErrorCode DoReadAt(void* apBuffer, uint64_t auiBytes, uint64_t auiPos, uint64_t& auiRead);         // 0x38
        virtual ErrorCode DoWrite(const void* apBuffer, uint64_t auiBytes, uint64_t& auiWritten);                 // 0x40
        virtual ErrorCode DoSeek(int64_t aiOffset, SeekMode aeMode, uint64_t& auiPos) = 0;                        // 0x48

        uint32_t uiTotalSize;   // 0x08
        uint32_t uiFlags;       // 0x0C
    };
}

uint32_t BSResource_GetOrCreateStream(const char* apPath, BSResource::Stream** appStream, bool abWritable, BSResource::Location* apLocation);

// The game's global array new, kept out of line at 0x140042ee0 (bound to ??_U@YAPEAX_K@Z).  src: PC_PDB_2019 0x140042ee0
inline void* operator new[](size_t uiSize) { return MemoryManager::Instance().Allocate(uiSize, 0, false); }

namespace
{
    struct StringFileInfo
    {
        struct Entry
        {
            uint32_t uiID;      // 0x00
            uint32_t uiOffset;  // 0x04

            Entry() : uiID(0), uiOffset(0) {}
        };

        Entry* pEntryArray;              // 0x00
        uint32_t uiNumEntries;           // 0x08
        uint32_t uiUnused;               // 0x0C
        uint8_t* pStringBlock;           // 0x10
        uint32_t uiStringBlockSize;      // 0x18
        uint32_t uiStringBlockOffset;    // 0x1C
        BSResource::Stream* spStream;    // 0x20
        BSSpinLock StreamLock;           // 0x28
        BSFixedString FilePath;          // 0x30

        StringFileInfo(const char* apFilename, const char* apStringsFileExt, bool abStoreStringBlock);
    };

    // src: PC_PDB_2019 0x1401b5db0
    StringFileInfo::StringFileInfo(const char* apFilename, const char* apStringsFileExt, bool abStoreStringBlock)
    {
        this->pEntryArray = 0;
        this->uiNumEntries = 0;
        this->pStringBlock = 0;
        this->uiStringBlockSize = 0;
        this->uiStringBlockOffset = 0;
        this->spStream = 0;
        this->StreamLock.owningThread = 0;
        this->StreamLock.lockCount = 0;
        this->StreamLock;

        if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
        {
            BSFixedString_QEmptyString_local_static_guard |= 1;
            BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, (const char*)str_empty);
            atexit_atonexit(&atexit_BSFixedString_QEmptyString_empty);
        }
        BSFixedString_ctor_2(&this->FilePath, &BSFixedString_QEmptyString_empty);

        AutoMemContext kMemContext(static_cast<MEM_CONTEXT>(97), false, 0, 0);

        const char* pLanguage = sLanguage_uValue_str;
        const char* pFileName = apFilename;
        const char* pDot = strrchr(apFilename, '.');
        char acFileName[272];
        if (pDot != 0)
        {
            const ptrdiff_t iNameLength = pDot - apFilename;
            strncpy_s(acFileName, iNameLength + 1, apFilename, iNameLength);
            acFileName[iNameLength] = 0;
            pFileName = acFileName;
        }

        char stringsFilePath[272];
        BSsprintf_char_uint64(stringsFilePath, 0x104, "%s/%s_%s%s", pStringsFileDirPathC, pFileName, pLanguage, apStringsFileExt);
        BSFixedString_operator_shl(&this->FilePath, stringsFilePath);

        uint32_t uinumEntries = 0;
        uint32_t uistringBlockSize = 0;
        uint64_t ui64read = 0;

        const uint32_t uiStreamResult = BSResource_GetOrCreateStream(stringsFilePath, &this->spStream, false, 0);
        bool bReadOK;
        if (uiStreamResult != 0)
        {
            bReadOK = false;
        }
        else
        {
            BSResource::Stream* pStream = this->spStream;
            const uint32_t uiOpenFlags = abStoreStringBlock ? 14 : 10;
            uint32_t uiFlags;
            do
            {
                uiFlags = pStream->uiFlags;
            } while ((uint32_t)_InterlockedCompareExchange((long*)&pStream->uiFlags, (long)(uiFlags | uiOpenFlags), (long)uiFlags) != uiFlags);

            bReadOK = pStream->DoOpen() == BSResource::kNone
                   && (this->spStream->uiFlags & 1) == 0
                   && this->spStream->DoRead(&uinumEntries, 4, ui64read) == BSResource::kNone
                   && ui64read == 4
                   && (this->spStream->uiFlags & 1) == 0
                   && this->spStream->DoRead(&uistringBlockSize, 4, ui64read) == BSResource::kNone
                   && ui64read == 4;
        }

        this->uiNumEntries = uinumEntries;
        this->pEntryArray = new Entry[uinumEntries];
        this->uiStringBlockSize = uistringBlockSize;

        const uint64_t uiEntryBytes = uinumEntries * sizeof(Entry);
        const bool bEntriesReadOK = bReadOK
                                 && (this->spStream->uiFlags & 1) == 0
                                 && this->spStream->DoRead(this->pEntryArray, uiEntryBytes, ui64read) == BSResource::kNone
                                 && ui64read == uiEntryBytes;

        uint64_t ui64StringBlockPos = 0;
        this->spStream->DoSeek(0, BSResource::SM_CUR, ui64StringBlockPos);
        this->uiStringBlockOffset = (uint32_t)ui64StringBlockPos;

        if (abStoreStringBlock)
        {
            uint8_t* pBlock = new uint8_t[uistringBlockSize];
            const uint64_t uiBlockBytes = uistringBlockSize;
            if (bEntriesReadOK
                && (this->spStream->uiFlags & 1) == 0
                && this->spStream->DoRead(pBlock, uiBlockBytes, ui64read) == BSResource::kNone
                && ui64read == uiBlockBytes)
            {
                this->pStringBlock = pBlock;
            }

            BSResource::Stream* pCloseStream = this->spStream;
            uint32_t uiCloseFlags;
            do
            {
                uiCloseFlags = pCloseStream->uiFlags;
            } while ((uint32_t)_InterlockedCompareExchange((long*)&pCloseStream->uiFlags, (long)(uiCloseFlags & 0xFFFFFFF1), (long)uiCloseFlags) != uiCloseFlags);
            pCloseStream->DoClose();

            if (this->spStream != 0)
            {
                BSResource::Stream* pOldStream = this->spStream;
                this->spStream = 0;
                if (pOldStream != 0)
                {
                    uint32_t uiFlags = pOldStream->uiFlags;
                    uint32_t uiOldFlags;
                    uint32_t uiNewFlags;
                    do
                    {
                        uiOldFlags = uiFlags;
                        uiNewFlags = uiOldFlags - 0x1000;
                        uiFlags = (uint32_t)_InterlockedCompareExchange((long*)&pOldStream->uiFlags, (long)uiNewFlags, (long)uiOldFlags);
                    } while (uiFlags != uiOldFlags);
                    if ((uiNewFlags & 0xFFFFF000) == 0)
                        delete pOldStream;
                }
            }
        }

    }
}
