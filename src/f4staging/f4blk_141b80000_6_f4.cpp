// src/f4staging/f4blk_141b80000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <windows.h>
#include <string.h>

// @f4 0x141b860c0
namespace f4m_141b860c0 {
// src: PC_PDB_2019 0x141b860c0

// Stand-in declarations for the types this function needs; include/ does not define them yet.

class BSEventFlag;

namespace BSResource
{
namespace
{
class LooseFileSBTraits;
class LooseFileStream;
class LooseFileStreamBase;
}
}

// src: PC_PDB_2019 (BSSystemFile)
class BSSystemFile
{
public:
    enum ErrorCode
    {
        BSSF_NONE = 0,
        BSSF_NOT_EXIST = 1,
        BSSF_INVALID_PATH = 2,
        BSSF_FILE_ERROR = 3,
        BSSF_INVALID_TYPE = 4
    };

    unsigned int uiFlags;   // 0x00: the last error, with the top bit kept
    void* hFile;            // 0x08

private:
    friend class BSResource::LooseFileSBTraits;
    friend class BSResource::LooseFileStream;

    ErrorCode DoReadAt(void* apBuffer, unsigned __int64 auiBytes, unsigned __int64 auiPos, unsigned __int64& auiRead) const;
    ErrorCode DoWrite(const void* apBuffer, unsigned __int64 auiBytes, unsigned __int64& auiWritten) const;
    ErrorCode DoSetEndOfFile() const;
};

namespace BSSystemFileStreamer
{
// src: PC_PDB_2019 (BSSystemFileStreamer::ID)
struct ID
{
    ID() : uiID(0xffffffff) {}
    ~ID();
    bool operator!=(const ID& arOther) const { return uiID != arOther.uiID; }
    ID operator=(const ID& arOther) { uiID = arOther.uiID; return *this; }

    unsigned int uiID;
};

BSSystemFile::ErrorCode ReadAt(const BSSystemFile* apFile, const ID& arID, void* apBuffer, unsigned __int64 auiBytes,
                               unsigned __int64 auiPos, unsigned __int64& auiRead, unsigned int auiFlags, bool abWait,
                               BSEventFlag* apFlag);
}

namespace BSResource
{
enum ErrorCode
{
    RESOURCE_NONE = 0,
    RESOURCE_NOT_EXIST = 1,
    RESOURCE_INVALID_PATH = 2,
    RESOURCE_FILE_ERROR = 3,
    RESOURCE_INVALID_PARAM = 8
};

namespace
{
// The stream behaviour of loose files: read through the file streamer when the file has one.
class LooseFileSBTraits
{
public:
    ErrorCode ReadAt(BSSystemFile& arStream, void* apBuffer, unsigned __int64 auiBytes, unsigned __int64 auiPos,
                     unsigned __int64& auiRead);
    ErrorCode Write(BSSystemFile& arStream, const void* apBuffer, unsigned __int64 auiBytes, unsigned __int64& auiWritten);

    BSSystemFileStreamer::ID kStreamerID;   // 0x00
};

inline ErrorCode ConvertError(BSSystemFile::ErrorCode aeError)
{
    switch (aeError)
    {
    case BSSystemFile::BSSF_NONE:
        return RESOURCE_NONE;
    case BSSystemFile::BSSF_NOT_EXIST:
        return RESOURCE_FILE_ERROR;
    case BSSystemFile::BSSF_INVALID_PATH:
        return RESOURCE_NOT_EXIST;
    case BSSystemFile::BSSF_INVALID_TYPE:
        return RESOURCE_INVALID_PATH;
    default:
        return RESOURCE_FILE_ERROR;
    }
}

// src: PC_PDB_2019 (BSResource::Stream), the part this function uses
class Stream
{
public:
    virtual ~Stream();
    virtual ErrorCode DoOpen() = 0;

    unsigned int uiTotalSize;     // 0x08
    unsigned int uiFlags;         // 0x0c: bit 0 = writable
    void* pReserved;              // 0x10
};

// The open loose file shared by the loose-file streams.
class LooseFileStreamBase
{
public:
    BSSystemFile::ErrorCode OpenFile(bool abWrite, bool abUseStreamer);

    unsigned char pad00[0x10];
    BSSystemFile kFile;                      // 0x10
    unsigned char pad20[0x8];
    BSSystemFileStreamer::ID kStreamerID;    // 0x28
};

// A loose-file stream read asynchronously; opened once however many users open it.
class LooseFileAsyncStream : public Stream, public LooseFileStreamBase
{
public:
    virtual ErrorCode DoOpen();

    unsigned char pad48[0x58];
    BSSystemFileStreamer::ID kStreamerID;    // 0xa0
    unsigned char pada4[0x14];
    long iOpenCount;                         // 0xb8
};

// Opens the file for the first user and takes over its streamer id.
ErrorCode LooseFileAsyncStream::DoOpen()
{
    ErrorCode eResult = RESOURCE_NONE;
    if (_InterlockedIncrement(&iOpenCount) == 1)
    {
        unsigned int uiOpenFlags = uiFlags;
        eResult = ConvertError(OpenFile((uiOpenFlags & 1) != 0, true));
        kStreamerID = LooseFileStreamBase::kStreamerID;
    }
    return eResult;
}
}
}
}   // namespace f4m_141b860c0

// @f4 0x141b86c10
namespace f4m_141b86c10 {
class BSSystemFile {
public:
    enum ErrorCode { kNone = 0 };
    enum AccessMode { kAccessRead = 0 };    // enumerator name is a guess
    enum OpenMode { kOpenExisting = 0 };    // enumerator name is a guess

    // DoGetInfo passes these to GetFileTime: last access, last write, creation (field names are guesses)
    struct Info {
        _FILETIME AccessTime;
        _FILETIME WriteTime;
        _FILETIME CreationTime;
        unsigned __int64 uiFileSize;
    };

    BSSystemFile();
    BSSystemFile(const char* apPath, AccessMode aeAccess, OpenMode aeOpen, bool abUnknown, unsigned __int64 auiUnknown,
        bool abUnknown2);
    ~BSSystemFile();

    ErrorCode GetInfo(Info& arInfo)
    {
        ErrorCode eResult = DoGetInfo(arInfo);
        uiFlags = (uiFlags & 0x80000000) | eResult;
        return eResult;
    }

    unsigned int uiFlags;
    void* hFile;

private:
    ErrorCode DoGetInfo(Info& arInfo) const;
};

bool operator==(const BSSystemFile& arLeft, const BSSystemFile& arRight);

namespace BSResource {
    enum ErrorCode {
        // enumerator names are guesses
        kNone = 0,
        kNotExist = 1,
        kInvalidPath = 2,
        kFileError = 3
    };

    struct Info {
        _FILETIME ModifyTime;
        _FILETIME CreateTime;
        unsigned __int64 uiFileSize;
    };

    namespace {
        // the same system-to-resource error mapping is inlined in the other loose-file functions; name is a guess
        inline ErrorCode ConvertErrorCode(BSSystemFile::ErrorCode aeError)
        {
            ErrorCode eResult;
            switch (aeError) {
            case 0: eResult = kNone; break;
            case 1: eResult = kFileError; break;
            case 2: eResult = kNotExist; break;
            case 4: eResult = kInvalidPath; break;
            default: eResult = kFileError; break;
            }
            return eResult;
        }

        class LooseFileStreamBase {
        public:
            ErrorCode GetFileInfo(Info& arResult);

            BSFixedString Prefix;       // field names are guesses: the path is built as Prefix + Dir + Name
            BSFixedString Dir;
            BSFixedString Name;
            BSSystemFile File;
        };
    }
}

// src: PC_PDB_2019 0x141b86c10
BSResource::ErrorCode BSResource::LooseFileStreamBase::GetFileInfo(BSResource::Info& arResult)
{
    BSSystemFile::Info info;
    ErrorCode eResult;
    if (File == BSSystemFile()) {
        const char* pName = Name.QString();
        const char* pDir = Dir.QString();
        const char* pPrefix = Prefix.QString();
        char path[259];     // real fixed-size path buffer (259 bytes)
        path[0] = '\0';
        if (pPrefix)
            strcat_s(path, 259, pPrefix);
        if (pDir)
            strcat_s(path, 259, pDir);
        if (pName)
            strcat_s(path, 259, pName);
        eResult = ConvertErrorCode(BSSystemFile(path, BSSystemFile::kAccessRead, BSSystemFile::kOpenExisting, false, 0,
            false).GetInfo(info));
    } else {
        eResult = ConvertErrorCode(File.GetInfo(info));
    }
    if (eResult == kNone) {
        arResult.ModifyTime = info.WriteTime;
        arResult.CreateTime = info.CreationTime;
        arResult.uiFileSize = info.uiFileSize;
    }
    return eResult;
}
}   // namespace f4m_141b86c10
