#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MemoryManager.h"
#include <string.h>
#include "BSScrapArray.h"
#include <memory>
#include "shared/FixedLengthMemoryManagementPol.h"

namespace BSStringPool { class Entry; }

class BSFixedStringCS;
extern const char str_empty[]; // empty string literal
extern const char str_s_s[]; // "%s%s"

class BSFixedStringCS {
public:
    BSFixedStringCS();
    BSFixedStringCS(const char* apString);
    ~BSFixedStringCS();
    BSFixedStringCS& operator=(const BSFixedStringCS& arRhs);
    BSFixedStringCS& operator<<(const char* apString);

    static const BSFixedStringCS& QEmptyString();
    BSStringPool::Entry* pData;
};


#include "BSFixedString.h"

#include "BSIntrusiveRefCounted.h"

namespace BSStorageDefs {
    enum ErrorCode { kSuccess };   // other values unknown
    enum SeekMode { kSeekSet, kSeekCurrent };   // src: reasoned
    class StreamBuffer;
}

class BSStorage : public BSIntrusiveRefCounted {
public:
    virtual ~BSStorage();
    virtual uint64_t GetSize() const;
    virtual uint64_t UnknownVirtual10() const;
    virtual BSStorageDefs::ErrorCode Seek(int64_t aiOffset, BSStorageDefs::SeekMode aeMode) const;
    virtual BSStorageDefs::ErrorCode Read(uint64_t auiNumBytes, uint8_t* apBuffer) const;
    virtual BSStorageDefs::ErrorCode Write(uint64_t auiNumBytes, const uint8_t* const apBuffer);

    template <class ValueType> BSStorageDefs::ErrorCode Read(ValueType& arValue) const
    {
        ValueType value;
        BSStorageDefs::ErrorCode eResult = Read(sizeof(ValueType), reinterpret_cast<uint8_t*>(&value));
        if (eResult == BSStorageDefs::kSuccess)
            arValue = value;
        return eResult;
    }

    BSStorageDefs::ErrorCode ReadString(BSFixedStringCS& arString, bool abShortLength) const
    {
        uint32_t uiLength = 0;
        BSStorageDefs::ErrorCode eResult;
        if (abShortLength) {
            uint16_t usLength = 0;
            eResult = Read(usLength);
            uiLength = usLength;
        } else {
            eResult = Read(uiLength);
        }
        if (eResult == BSStorageDefs::kSuccess) {
            if (uiLength) {
                MemoryManager::AutoScrapBuffer buffer(uiLength + 1, 8);
                char* pText = static_cast<char*>(buffer.pPtr);
                eResult = Read(uiLength, reinterpret_cast<uint8_t*>(pText));
                pText[uiLength] = '\0';
                arString << pText;
            } else {
                arString = BSFixedStringCS::QEmptyString();
            }
        }
        return eResult;
    }

    BSStorageDefs::ErrorCode ReadString(BSFixedString& arString, bool abShortLength) const
    {
        BSFixedStringCS text;
        BSStorageDefs::ErrorCode result = ReadString(text, abShortLength);
        arString = BSFixedString(text);
        return result;
    }

    BSStorageDefs::ErrorCode WriteString(const char* apString, bool abShortLength);

protected:
    std::unique_ptr<BSStorageDefs::StreamBuffer, std::default_delete<BSStorageDefs::StreamBuffer> > upStreamBuffer; // src: PC_PDB_2019 (member layout)
    bool UseStreamBuffer; // src: PC_PDB_2019 (member layout)
};


template <class ElementType> class BSScrapArray;


template <class CharType, int Capacity, class MemoryPolicy>
class BSStringT {
public:
    BSStringT() { pString = 0; sLen = 0; sMaxLen = 0; }
    ~BSStringT() { pString = 0; }
    operator const CharType*() const { return pString ? pString : str_empty; }
    bool Set(const CharType* apString, uint64_t auiLength);
    int SPrintF(const CharType* apFormat, ...);

    CharType cBuffer[Capacity];
    CharType* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

template <int Capacity>
class BSStaticStringT : public BSStringT<char, Capacity, FixedLengthMemoryManagementPol> {
public:
    explicit BSStaticStringT(const char* text) { this->Set(text, 0); }
};

class BSSystemFile {
public:
    enum AccessMode { kAccessRead, kAccessUnknown1, kAccessWrite }; // src: reasoned (values)
    enum OpenMode { kOpenDefault, kOpenUnknown1, kOpenCreate }; // src: reasoned (values)

    uint32_t uiFlags; // src: PC_PDB_2019 (member layout)
    void* hFile; // src: PC_PDB_2019 (member layout)
};

class BSSystemFileStorage : public BSStorage {
public:
    BSSystemFileStorage(const char* apPath, BSSystemFile::AccessMode aAccess, BSSystemFile::OpenMode aOpen);
    virtual ~BSSystemFileStorage();
    virtual BSStorageDefs::ErrorCode Write(uint64_t auiNumBytes, const uint8_t* const apBuffer);
    bool IsGood() const;

    BSSystemFile TheFile; // src: PC_PDB_2019 (member layout)
    const bool ReadSupported; // src: PC_PDB_2019 (member layout)
    const bool WriteSupported; // src: PC_PDB_2019 (member layout)
    bool FileIsGood; // src: PC_PDB_2019 (member layout)
};

class BSSystemDir {
public:
    static bool MakeEntireDirPath(const char* apPath);
};

static_assert(sizeof(BSStaticStringT<260>) == 0x118, "path size");
#include <stddef.h>
static_assert(offsetof(BSStaticStringT<260>, pString) == 0x108, "pString");
static_assert(offsetof(BSStaticStringT<260>, sLen) == 0x110, "sLen");
static_assert(offsetof(BSStaticStringT<260>, sMaxLen) == 0x112, "sMaxLen");
static_assert(offsetof(BSFixedStringCS, pData) == 0, "pData");
namespace FilePathUtilities {
    bool NormPath(const char* apPath, BSStaticStringT<260>& arOut, bool abFlag);
}

namespace BTar {
    enum Result {
        kSuccess = 0,
        kReadFailed = 3,
        kMakeDirFailed = 4,
        kOpenFailed = 5,
        kWriteFailed = 6
    };
}

namespace {

struct FileCopyBuffer
{
    FileCopyBuffer() : pBuffer(new uint8_t[0xA00000]) {}
    ~FileCopyBuffer() { MemoryManager::Instance().Deallocate(pBuffer, false); }
    uint8_t* pBuffer;
};

bool PassesBlacklist(const BSFixedString& arFilename, const BSScrapArray<BSFixedString>* apExtensionBlacklist);

// src: PC_PDB_2019 0x141b62250
BTar::Result ExtractFile(const BSStorage& aBTarFile, const BSFixedString& aFolder, const BSScrapArray<BSFixedString>* apExtensionBlacklist, BSStorage* apFileManifest)
{
    BSFixedString relativeFilename;
    BSStorageDefs::ErrorCode eRead = aBTarFile.ReadString(relativeFilename, true);

    BTar::Result result = eRead ? BTar::kReadFailed : BTar::kSuccess;
    if (result == BTar::kSuccess) {
        uint64_t uiFileSize;
        if (aBTarFile.Read(8, reinterpret_cast<uint8_t*>(&uiFileSize)) != BSStorageDefs::kSuccess) {
            result = BTar::kReadFailed;
        } else {
            uint64_t uiSize = uiFileSize;
            if (uiSize != 0) {
                if (PassesBlacklist(relativeFilename, apExtensionBlacklist)) {
                    BSStaticStringT<260> outputFilename(relativeFilename.QString());
                    FilePathUtilities::NormPath(outputFilename, outputFilename, false);
                    if (outputFilename.pString)
                        _strlwr_s(outputFilename.pString, outputFilename.sLen + 1);

                    if (apFileManifest)
                        apFileManifest->WriteString(outputFilename, true);

                    outputFilename.SPrintF(str_s_s, aFolder.QString(), static_cast<const char*>(outputFilename));
                    result = BSSystemDir::MakeEntireDirPath(outputFilename) ? BTar::kSuccess : BTar::kMakeDirFailed;
                    if (result == BTar::kSuccess) {
                        BSSystemFileStorage outputFile(outputFilename, BSSystemFile::kAccessWrite, BSSystemFile::kOpenCreate);
                        result = outputFile.IsGood() ? BTar::kSuccess : BTar::kOpenFailed;
                        if (result == BTar::kSuccess) {
                            FileCopyBuffer buffer;
                            uint8_t* pBuffer = buffer.pBuffer;
                            while (uiSize != 0 && result == BTar::kSuccess) {
                                uint64_t uiChunk = uiSize < 0xA00000 ? uiSize : 0xA00000;
                                result = aBTarFile.Read(uiChunk, pBuffer) ? BTar::kReadFailed : BTar::kSuccess;
                                if (result == BTar::kSuccess && outputFile.Write(uiChunk, pBuffer) != BSStorageDefs::kSuccess)
                                    result = BTar::kWriteFailed;
                                uiSize -= uiChunk;
                            }

                        }
                    }
                } else {
                    result = aBTarFile.Seek(uiSize, BSStorageDefs::kSeekCurrent) ? BTar::kReadFailed : BTar::kSuccess;
                }
            }
        }
    }
    return result;
}

}


