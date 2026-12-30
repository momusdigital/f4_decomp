// Functions of bsresource/BSResourceLooseFiles in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSFixedString.h"
#include "shared/BSEventFlag.h"

// @f4 0x141b87280  bsresource/BSResourceLooseFiles.cpp:260
namespace ns_BSResource_LooseFileStreamBase_OpenFile {
// src: PC_PDB_2019 0x141b87280

class BSSystemFile {
public:
    enum AccessMode {
        ACCESS_READ = 0,
        ACCESS_WRITE = 1
    };

    enum OpenMode {
        OPEN_EXISTING = 0,
        CREATE_ALWAYS = 1
    };

    enum ErrorCode {
        ERROR_NONE = 0
    };

    BSSystemFile(const char* apName, AccessMode aeAccess, OpenMode aeOpen, bool abAsync, unsigned __int64 auiSize, bool abStreamed) throw();
    ~BSSystemFile() throw();
    BSSystemFile& operator=(BSSystemFile&& arOther) throw();

    uint32_t error : 30;
    uint32_t flags : 2;
    uint32_t pad04;
    void* handle;
};

namespace BSSystemFileStreamer {
struct ID {
    ID() : id(-1) {}
    ~ID() throw();
    ID operator=(const ID& rhs) {
        id = rhs.id;
        return *this;
    }

    int32_t id;
};

bool QEnabled();
void GetIDForPath(ID& arID, const char* apPath);
} // namespace BSSystemFileStreamer

namespace BSResource {
namespace {

class LooseFileStreamBase {
public:
    BSSystemFile::ErrorCode OpenFile(bool abWriteable, bool abAsync);

    BSFixedString prefix;
    BSFixedString dirName;
    BSFixedString fileName;
    BSSystemFile file;
    BSSystemFileStreamer::ID streamerId;
};

BSSystemFile::ErrorCode LooseFileStreamBase::OpenFile(bool abWriteable, bool abAsync)
{
    const char* fileStr = fileName.QString();
    const char* dirStr = dirName.QString();
    const char* prefixStr = prefix.QString();

    char path[259];
    path[0] = '\0';
    if (prefixStr) {
        strcat_s(path, prefixStr);
    }
    if (dirStr) {
        strcat_s(path, dirStr);
    }
    if (fileStr) {
        strcat_s(path, fileStr);
    }

    if (abWriteable) {
        file = BSSystemFile(path, BSSystemFile::ACCESS_WRITE, BSSystemFile::CREATE_ALWAYS, abAsync, 0, false);
        streamerId = BSSystemFileStreamer::ID();
    } else {
        bool streamerEnabled = BSSystemFileStreamer::QEnabled();
        file = BSSystemFile(path, BSSystemFile::ACCESS_READ, BSSystemFile::OPEN_EXISTING, streamerEnabled | abAsync, 0, streamerEnabled);
        if (file.error == 0) {
            BSSystemFileStreamer::GetIDForPath(streamerId, path);
        }
    }

    return static_cast<BSSystemFile::ErrorCode>(file.error);
}

} // namespace
} // namespace BSResource
}   // namespace ns_BSResource_LooseFileStreamBase_OpenFile

// @f4 0x141b877f0  bsresource/BSResourceLooseFiles.cpp:211
namespace ns_BSResource_LooseFileSBTraits_ReadAt {
// src: PC_PDB_2019 0x141b877f0

// Stand-in declarations for the types this function needs; include/ does not define them yet.


namespace BSResource
{
namespace
{
class LooseFileSBTraits;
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

    ErrorCode DoReadAt(void* apBuffer, unsigned __int64 auiBytes, unsigned __int64 auiPos, unsigned __int64& auiRead) const;
};

namespace BSSystemFileStreamer
{
// src: PC_PDB_2019 (BSSystemFileStreamer::ID)
struct ID
{
    ID() : uiID(0xffffffff) {}
    ~ID();
    bool operator!=(const ID& arOther) const { return uiID != arOther.uiID; }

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
    RESOURCE_FILE_ERROR = 3
};

namespace
{
// The stream behaviour of loose files: read through the file streamer when the file has one.
class LooseFileSBTraits
{
public:
    ErrorCode ReadAt(BSSystemFile& arStream, void* apBuffer, unsigned __int64 auiBytes, unsigned __int64 auiPos,
                     unsigned __int64& auiRead);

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

// src: PC_PDB_2019 0x141b877f0
ErrorCode LooseFileSBTraits::ReadAt(BSSystemFile& arStream, void* apBuffer, unsigned __int64 auiBytes, unsigned __int64 auiPos,
                                    unsigned __int64& auiRead)
{
    BSSystemFile::ErrorCode eError =
        kStreamerID != BSSystemFileStreamer::ID()
            ? BSSystemFileStreamer::ReadAt(&arStream, kStreamerID, apBuffer, auiBytes, auiPos, auiRead, 0, true, 0)
            : BSSystemFile::BSSF_NOT_EXIST;
    if (eError != BSSystemFile::BSSF_NONE)
    {
        eError = arStream.DoReadAt(apBuffer, auiBytes, auiPos, auiRead);
        arStream.uiFlags &= 0x80000000;
        arStream.uiFlags |= eError;
    }
    return ConvertError(eError);
}
}
}
}   // namespace ns_BSResource_LooseFileSBTraits_ReadAt
