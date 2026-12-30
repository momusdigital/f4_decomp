// Functions of bsresource/BSResourceLooseFiles in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include <string.h>
#include "BSSimpleList.h"
#include "Setting.h"
#include <windows.h>
#include <Windows.h>
#include "MemoryManager.h"
#include "BSFixedString.h"
#include "shared/BSSystemFile.h"
#include "shared/Member18_Object.h"
#include "shared/BSEventFlag.h"

// @f4 0x141b83b20  bsresource/BSResourceLooseFiles.cpp:37
namespace ns_BSResource_EnableSignalOnPrefetch {
// The per-thread "active" markers: a byte flag and a dword counter, at TLS
// offsets 0x9D8 and 0x9DC.  src: reasoned name
extern "C" __declspec(thread) uint8_t BSResource_bEnableSignalOnPrefetch;
extern "C" __declspec(thread) uint32_t BSResource_PrefetchedWhileDisabled;

// Clears the pending work tied to the marker.  src: reasoned name
extern "C" void BSSystemFileStreamer_Signal();

// Sets the thread's marker and clears the pending work when it changes.
// Returns the previous marker.  src: reasoned name
uint8_t BSResource_EnableSignalOnPrefetch(bool abEnable)
{
    uint8_t previous = BSResource_bEnableSignalOnPrefetch;

    if (previous != abEnable)
    {
        if (abEnable && BSResource_PrefetchedWhileDisabled != 0)
            BSSystemFileStreamer_Signal();

        BSResource_PrefetchedWhileDisabled = 0;
    }

    BSResource_bEnableSignalOnPrefetch = abEnable;

    return previous;
}
}   // namespace ns_BSResource_EnableSignalOnPrefetch

// @f4 0x141b84010  bsresource/BSResourceLooseFiles.cpp:1243
namespace ns_BSResource_LooseFileLocation_BuildCannonicalNames {
namespace BSResource {

// The real type lives in an anonymous namespace of BSResourceLooseFiles.cpp: the translated path text, plus two
// pointers that TranslatePath sets (both start at the untranslated path).
struct TranslatedPath {
    // TranslatedPath::TranslatePath (anonymous namespace)
    static void BSResource_TranslatedPath_TranslatePath(const char* apPath, char* apBuffer, const char*& arpFirst, const char*& arpSecond);

    TranslatedPath(const char* apPath) : pFirst(apPath), pSecond(apPath)
    {
        BSResource_TranslatedPath_TranslatePath(apPath, Buffer, pFirst, pSecond);
    }

    char Buffer[260];
    const char* pFirst;
    const char* pSecond;
};

class Location {
public:
    virtual ~Location();

    void* pUnknown08;
};

class LooseFileLocation : public Location {
public:
    static void BuildCannonicalNames(const char* apPath, char* apDirName, char* apFileName);
};

// src: PC_PDB_2019 0x141b84010
void LooseFileLocation::BuildCannonicalNames(const char* apPath, char* apDirName, char* apFileName)
{
    TranslatedPath path(apPath);

    const unsigned int uiDirLength = static_cast<unsigned int>(path.pFirst - apPath);
    if (uiDirLength) {
        path.Buffer[uiDirLength] = '\0';
        strcpy_s(apDirName, 260, path.Buffer);
    } else {
        *apDirName = '\0';
    }

    if (path.pSecond != path.pFirst) {
        strcpy_s(apFileName, 260, path.pFirst);
    } else {
        *apFileName = '\0';
    }
}

} // namespace BSResource
}   // namespace ns_BSResource_LooseFileLocation_BuildCannonicalNames

// @f4 0x141b840c0  bsresource/BSResourceLooseFiles.cpp:1451

namespace BSResource {
    enum ErrorCode {
        // enumerator names after the community CommonLibF4 headers (guess, not from the pdb)
        kNone = 0,
        kNotExist = 1,
        kInvalidPath = 2,
        kFileError = 3
    };

    unsigned int QPathSeparator();

    class Location {
    public:
        virtual ~Location();
        virtual void Unused08();
        unsigned long long uiUnknown08;
    };

    class LooseFileLocation : public Location {
    public:
        BSFixedString Prefix;
        unsigned int uiMinimumAsyncPacketSize;
        bool bAsyncSupported;

        ErrorCode RenameFile(char const* apSourcePath, char const* apDestPath);
    };
}

// src: PC_PDB_2019 0x141b840c0
BSResource::ErrorCode BSResource::LooseFileLocation::RenameFile(char const* apSourcePath, char const* apDestPath)
{
    char sourcePath[259];
    char destPath[259];

    strcpy_s(sourcePath, 259, Prefix.QString());
    strcat_s(sourcePath, 259, apSourcePath);
    {
        const char* pSrc = sourcePath;
        char* pDst = sourcePath;
        int c;
        while ((c = *pSrc++) != 0) {
            if (c == '/' || c == '\\')
                *pDst++ = (char)BSResource::QPathSeparator();
            else
                *pDst++ = (char)c;
        }
    }

    strcpy_s(destPath, 259, Prefix.QString());
    strcat_s(destPath, 259, apDestPath);
    {
        const char* pSrc = destPath;
        char* pDst = destPath;
        int c;
        while ((c = *pSrc++) != 0) {
            if (c == '/' || c == '\\')
                *pDst++ = (char)BSResource::QPathSeparator();
            else
                *pDst++ = (char)c;
        }
    }

    switch (BSSystemFile::RenameFile(sourcePath, destPath, true)) {
    case 0: return kNone;
    case 1: return kFileError;
    case 2: return kNotExist;
    case 4: return kInvalidPath;
    default: return kFileError;
    }
}

// @f4 0x141b84210  bsresource/BSResourceLooseFiles.cpp:1467
namespace ns_BSResource_LooseFileLocation_DeleteFileA {
const char* BSFixedString_QString(void* p);
char BSResource_QPathSeparator();
int BSSystemFile_DeleteFileA(const char* path);

struct LooseFileLocation {
    char pad[0x10];
    char root[16];

    int BSResource_LooseFileLocation_DeleteFileA(const char* relative);
};

int LooseFileLocation::BSResource_LooseFileLocation_DeleteFileA(const char* apSourcePath)
{
    char path[0x103];
    strcpy_s(path, 0x103, BSFixedString_QString(root));
    strcat_s(path, 0x103, apSourcePath);
    int c = path[0];
    const char* read = path;
    char* write = path;
    while (c != 0) {
        ++read;
        if (c == '/' || c == 0x5c)
            *write = BSResource_QPathSeparator();
        else
            *write = (char)c;
        c = *read;
        ++write;
    }
    switch (BSSystemFile_DeleteFileA(path)) {
    case 0:
        return 0;
    case 1:
        return 3;
    case 2:
        return 1;
    case 4:
        return 2;
    default:
        return 3;
    }
}
}   // namespace ns_BSResource_LooseFileLocation_DeleteFileA

// @f4 0x141b84300  bsresource/BSResourceLooseFiles.cpp:1428
namespace ns_BSResource_LooseFileLocation_ConvertSeparators {
char BSResource_QPathSeparator();

void BSResource_LooseFileLocation_ConvertSeparators(char* apDest, const char* apSource)
{
    int c = *apSource;
    const char* read = apSource;
    char* write = apDest;
    while (c != 0) {
        ++read;
        if (c == '/' || c == 0x5c)
            *write = BSResource_QPathSeparator();
        else
            *write = (char)c;
        c = *read;
        ++write;
    }
}
}   // namespace ns_BSResource_LooseFileLocation_ConvertSeparators

// @f4 0x141b84350  bsresource/BSResourceLooseFiles.cpp:1379
namespace ns_BSResource_LooseFileLocation_DoCreateStream {
// src: PC_PDB_2019 0x141b84350
struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class R = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer { public: T* pPtr; };

namespace BSResource {

enum ErrorCode { kErrorNone = 0 };
class Stream;
class Location;

class LocationTraverser
{
public:
    virtual ~LocationTraverser();
    virtual void FoundStream(const char* apPath, Location* apLocation); // slot 1
};

struct LocalTranslatedPath
{
    char acBuffer[0x108];
    const char* pFileName;
    const char* pEnd;
};

void BSResource_TranslatedPath_TranslatePath(const char* apPath, char* apBuffer, const char** appFileName, const char** appEnd); // `anonymous namespace'::TranslatedPath::TranslatePath

class Location
{
public:
    virtual ~Location();
    char pad08[8];
};

class LooseFileLocation : public Location
{
public:
    virtual ErrorCode DoCreateStream(const char* apPath, BSTSmartPointer<Stream>& arStream, Location*& arpLocation, bool abWritable, LocationTraverser* apTraverser);
    ErrorCode CreateStreamFromNames(const char* apDirName, const char* apFileName, BSTSmartPointer<Stream>& arStream, Location*& arpLocation, bool abWritable);
    char pad10[0x10];
};

ErrorCode LooseFileLocation::DoCreateStream(const char* apPath, BSTSmartPointer<Stream>& arspResult, Location*& arpLocation, bool abWritable, LocationTraverser* apTraverser)
{
    LocalTranslatedPath kPath;
    kPath.pFileName = apPath;
    kPath.pEnd = apPath;
    BSResource_TranslatedPath_TranslatePath(apPath, kPath.acBuffer, &kPath.pFileName, &kPath.pEnd);
    char dirName[0x104];
    char fileName[0x104];
    unsigned int uiDirLength = (unsigned int)(kPath.pFileName - apPath);
    if (uiDirLength)
    {
        kPath.acBuffer[uiDirLength] = 0;
        strcpy_s(dirName, 0x104, kPath.acBuffer);
    }
    else
        dirName[0] = 0;
    if (kPath.pEnd != kPath.pFileName)
        strcpy_s(fileName, 0x104, kPath.pFileName);
    else
        fileName[0] = 0;
    ErrorCode eResult = CreateStreamFromNames(dirName, fileName, arspResult, arpLocation, abWritable);
    if (eResult == kErrorNone && apTraverser)
        apTraverser->FoundStream(apPath, this);
    return eResult;
}

}
}   // namespace ns_BSResource_LooseFileLocation_DoCreateStream

// @f4 0x141b84470  bsresource/BSResourceLooseFiles.cpp:1408
namespace ns_BSResource_LooseFileLocation_DoCreateAsyncStream {
struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pPtr;
};

namespace BSResource {
    enum ErrorCode {
        E_ERROR_NONE = 0,
        E_ERROR_UNSUPPORTED = 8
    };

    class AsyncStream {};

    class Location {
    public:
        virtual ~Location();
        bool bMounted;
    };

    class LocationTraverser {
    public:
        virtual ~LocationTraverser();
        virtual void ProcessName(const char* apPath, Location* apLocation) throw();
    };

    class LooseFileLocation : public Location {
    public:
        ErrorCode CreateAsyncStreamFromNames(
            const char* apDirName,
            const char* apFileName,
            BSTSmartPointer<AsyncStream, BSTSmartPointerIntrusiveRefCount>& arspResult,
            Location*& arpLocation,
            bool abWritable) throw();

        uint8_t padPrefix[8];
        unsigned int uiMinimumAsyncPacketSize;
        bool bAsyncSupported;

    private:
        virtual ErrorCode DoCreateAsyncStream(
            const char* apPath,
            BSTSmartPointer<AsyncStream, BSTSmartPointerIntrusiveRefCount>& arspResult,
            Location*& arpLocation,
            bool abWritable,
            LocationTraverser* apTraverser);
    };
}

extern "C" void BSResource_TranslatedPath_TranslatePath(const char* apPath, char* apBuffer, const char** appDirEnd, const char** appFileStart) throw();

namespace {
    struct TranslatedPath {
        TranslatedPath(const char* apPath) throw() : pDirEnd(apPath), pFileStart(apPath) {
            BSResource_TranslatedPath_TranslatePath(apPath, cBuffer, &pDirEnd, &pFileStart);
        }
        char cBuffer[260];
        const char* pDirEnd;
        const char* pFileStart;
    };
}

// src: PC_PDB_2019 0x141b84470
BSResource::ErrorCode BSResource::LooseFileLocation::DoCreateAsyncStream(
    const char* apPath,
    BSTSmartPointer<AsyncStream, BSTSmartPointerIntrusiveRefCount>& arspResult,
    Location*& arpLocation,
    bool abWritable,
    LocationTraverser* apTraverser)
{
    ErrorCode eResult = E_ERROR_UNSUPPORTED;
    if (bAsyncSupported) {
        TranslatedPath translated(apPath);

        char dirName[260];
        const uint32_t dirLen = static_cast<uint32_t>(translated.pDirEnd - apPath);
        if (dirLen != 0) {
            translated.cBuffer[dirLen] = '\0';
            strcpy_s(dirName, sizeof(dirName), translated.cBuffer);
        } else {
            dirName[0] = '\0';
        }

        char fileName[260];
        if (translated.pFileStart != translated.pDirEnd) {
            strcpy_s(fileName, sizeof(fileName), translated.pDirEnd);
        } else {
            fileName[0] = '\0';
        }

        eResult = CreateAsyncStreamFromNames(dirName, fileName, arspResult, arpLocation, abWritable);
        if (eResult == E_ERROR_NONE && apTraverser) {
            apTraverser->ProcessName(apPath, this);
        }
    }
    return eResult;
}
}   // namespace ns_BSResource_LooseFileLocation_DoCreateAsyncStream

// @f4 0x141b845a0  bsresource/BSResourceLooseFiles.cpp:1482
namespace ns_BSResource_LooseFileLocation_DoTraversePrefix {
// src: PC_PDB_2019 0x141b845a0 (BSResource::LooseFileLocation::DoTraversePrefix)

namespace BSResource
{
    // src: PC_PDB_2019 (BSResource::ErrorCode)
    enum ErrorCode
    {
        kNone = 0,
        kNotExist = 1
    };

    class LocationTraverser;

    // src: PC_PDB_2019 (BSResource::Location)
    class Location
    {
    public:
        virtual ~Location();

        bool bMounted;  // 08
    };

    // src: PC_PDB_2019 (BSResource::LooseFileLocation)
    class LooseFileLocation : public Location
    {
    public:
        virtual ErrorCode DoTraversePrefix(const char* apPrefix, LocationTraverser& arTraverser);

    protected:
        static bool DirectoryExists(const char* apPath);

    public:
        BSFixedString Prefix;                   // 10
        unsigned int uiMinimumAsyncPacketSize;  // 18
        bool bAsyncSupported;                   // 1c
    };
}

// src: PC_PDB_2019 (BSResource::`anonymous namespace'::TranslatedPath, the path buffer and the cursors into the prefix)
struct TranslatedPath
{
    char acPath[260];         // 000
    const char* pFileName;    // 108
    const char* pEnd;         // 110
};

// src: PC_PDB_2019 (BSResource::`anonymous namespace'::TranslatedPath::TranslatePath)
void BSResource_TranslatedPath_TranslatePath(const char* apSrc, char* apDest, const char*& arpFileName, const char*& arpEnd);
// src: PC_PDB_2019 (BSResource::`anonymous namespace'::TraversePath)
void BSResource_TraversePath(char* apPath, char* apRelative, char* apFileName, BSResource::LocationTraverser& arTraverser,
    BSResource::LooseFileLocation& arLocation);

BSResource::ErrorCode BSResource::LooseFileLocation::DoTraversePrefix(const char* apPrefix, LocationTraverser& arTraverser)
{
    TranslatedPath path;
    path.pFileName = apPrefix;
    path.pEnd = apPrefix;
    strcpy_s(path.acPath, Prefix.QString());
    BSResource_TranslatedPath_TranslatePath(apPrefix, path.acPath + Prefix.QLength(), path.pFileName, path.pEnd);
    char* pRelative = path.acPath + Prefix.QLength();
    unsigned int uiDirLength = (unsigned int)(path.pFileName - apPrefix);
    pRelative[uiDirLength] = 0;
    if (DirectoryExists(path.acPath)) {
        BSResource_TraversePath(path.acPath, pRelative, pRelative + uiDirLength, arTraverser, *this);
        return kNone;
    }
    return kNotExist;
}
}   // namespace ns_BSResource_LooseFileLocation_DoTraversePrefix

// @f4 0x141b847f0  bsresource/BSResourceLooseFiles.cpp:1543
int BSResource_LooseFileLocation_DoGetInfo_LocationTraverser(void* object, void* a, void* b, void* c);

// src: reasoned; stores the object in *result when BSResource_LooseFileLocation_DoGetInfo_LocationTraverser succeeds (returns 0). Name unknown.
void BSResource_LooseFileLocation_DoGetInfo_Location(void* object, void* a, void* b, void** result)
{
    if (BSResource_LooseFileLocation_DoGetInfo_LocationTraverser(object, a, b, 0) == 0) {
        *result = object;
    }
}

// @f4 0x141b84820  bsresource/BSResourceLooseFiles.cpp:1555
namespace ns_BSResource_LooseFileLocation_DoDelete {
// src: reasoned name unknown; kept as the placeholder.
// Builds a path from the object's name plus an entry written by BSResource_TranslatedPath_TranslatePath, then maps the path's kind
// (BSSystemFile_DeleteFileA) to 0 (none), 1, 2 or 3 (anything else).

struct Name
{
    void* data;
};

const char* BSFixedString_QString(const Name* name);
uint32_t BSFixedString_QLength(const Name* name);
struct PathBuffer
{
    char path[0x104];
    void* first;
    void* second;
};

void BSResource_TranslatedPath_TranslatePath(void* entry, char* buffer, void** first, void** second);
int BSSystemFile_DeleteFileA(const char* path);

struct Folder
{
    void* unk00;
    void* unk08;
    Name name;

    int BSResource_LooseFileLocation_DoDelete(void* entry);
};

int Folder::BSResource_LooseFileLocation_DoDelete(void* apPath)
{
    PathBuffer buffer;
    buffer.first = apPath;
    buffer.second = apPath;
    strcpy_s(buffer.path, 0x104, BSFixedString_QString(&name));
    BSResource_TranslatedPath_TranslatePath(apPath, buffer.path + BSFixedString_QLength(&name), &buffer.first, &buffer.second);
    switch (BSSystemFile_DeleteFileA(buffer.path))
    {
    case 0:
        return 0;
    case 1:
        return 3;
    case 2:
        return 1;
    case 4:
        return 2;
    default:
        return 3;
    }
}
}   // namespace ns_BSResource_LooseFileLocation_DoDelete

// @f4 0x141b84900  bsresource/BSResourceLooseFiles.cpp:1561
namespace ns_BSResource_LooseFileLocation_DoGetName {
struct LooseFileLocation;

struct LooseFileLocation
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void* BSFixedString_QString(void*);

void BSResource_LooseFileLocation_DoGetName(LooseFileLocation* apArg1)
{
    BSFixedString_QString(&apArg1->m10);
}
}   // namespace ns_BSResource_LooseFileLocation_DoGetName

// @f4 0x141b84910  bsresource/BSResourceLooseFiles.cpp:1565
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
};
int BSResource_LooseFileLocation_DoGetMinimumAsyncPacketSize(const UnknownRecord* record)
{
    return record->unk18;
}

// @f4 0x141b84920  bsresource/BSResourceLooseFiles.cpp:1575
// Does nothing (an empty override or callback).
void UnitTestBSResourceLooseFiles()
{
}

// @f4 0x141b84930  bsresource/BSResourceLooseFiles.cpp:157
namespace ns_BSResource_BuildLooseFilePath {
struct Object;

struct Object
{
	unsigned char u0;
};

extern "C" __declspec(dllimport) int __cdecl strcat_s(char*, size_t, const char*);

void BSResource_BuildLooseFilePath(Object* apDest, unsigned int auiLen, unsigned __int64 apPrefix, unsigned __int64 apDirName, unsigned __int64 apFileName)
{
	apDest->u0 = 0;
	if (apPrefix)
	{
	strcat_s((char*)apDest, (unsigned int)auiLen, (const char*)apPrefix);
	}
	if (apDirName)
	{
	strcat_s((char*)apDest, (unsigned __int64)((unsigned int)auiLen), (const char*)apDirName);
	}
	if (apFileName)
	{
	strcat_s((char*)apDest, (unsigned __int64)((unsigned int)auiLen), (const char*)apFileName);
	}
}
}   // namespace ns_BSResource_BuildLooseFilePath

// @f4 0x141b849a0  bsresource/BSResourceLooseFiles.cpp:179
namespace ns_BSResource_PrefetchFromSystemFile {
uint64_t BSSystemFileStreamer_RequestAt(uint64_t, uint64_t, uint64_t, uint64_t, uint32_t, uint64_t);
uint64_t BSSystemFileStreamer_Signal();

extern __declspec(thread) uint8_t BSResource_bEnableSignalOnPrefetch;
extern __declspec(thread) uint32_t BSResource_PrefetchedWhileDisabled;

void BSResource_PrefetchFromSystemFile(uint64_t arFile, uint64_t arPathID, uint64_t auiBytes, uint64_t auiOffset, uint64_t auiPriority)
{
    const uint64_t callResult211 = BSSystemFileStreamer_RequestAt(arFile, arPathID, auiBytes, auiOffset, static_cast<uint32_t>(auiPriority), 0);
    if (!(static_cast<uint8_t>(callResult211) == 0)) {
        const uint8_t value541 = BSResource_bEnableSignalOnPrefetch;
        if (!(value541 == 0)) {
            BSSystemFileStreamer_Signal();
        } else {
            BSResource_PrefetchedWhileDisabled = (BSResource_PrefetchedWhileDisabled + 1);
        }
    }
}
}   // namespace ns_BSResource_PrefetchFromSystemFile

// @f4 0x141b84a00  bsresource/BSResourceLooseFiles.cpp:678
namespace ns_BSResource_LooseFileAsyncChild_ctor_LooseFileAsyncStream {
// src: PC_PDB_2019 0x141b84a00
// BSResource::`anonymous namespace'::LooseFileAsyncChild::LooseFileAsyncChild
extern "C" char BSSystemFileAsyncFunctor_vftable[];
extern "C" char BSResource_LooseFileAsyncBase_FunctorType_vftable[];
extern "C" char BSResource_StreamBase_vftable[];
extern "C" char BSResource_AsyncStream_vftable[];
extern "C" char BSResource_LooseFileAsyncChild_vftable[];

typedef struct {
    char pad0[8];
    unsigned int f08;
    volatile long f0c;
    unsigned int f10;
    char pad1[0x2c];
    unsigned int f40;
} LooseFileAsyncStream;

typedef struct {
    char pad00[0x18];
    void* vptrA;
    unsigned int f20;
    unsigned long long f28;
    unsigned long long f30;
    unsigned long long f38;
    unsigned long long f40;
    unsigned long long f48;
    unsigned long long f50;
    unsigned long long f58;
    unsigned int f60;
    unsigned long long f64;
    unsigned char f6c;
    unsigned int f70;
    unsigned long long f78;
    unsigned char f80;
    void* vptr0;
    unsigned int f08;
    unsigned int f0c;
    unsigned int f10;
    void* vptrChild;
    void* source;
} LooseFileAsyncChild;

LooseFileAsyncChild* BSResource_LooseFileAsyncChild_Ctor(LooseFileAsyncChild* pthis, LooseFileAsyncStream* apSource)
{
    char* q = (char*)pthis;
    void** pv = (void**)(q + 0x18);
    *pv = BSSystemFileAsyncFunctor_vftable;
    *(unsigned int*)(q + 0x20) = 0;
    memset(q + 0x28, 0, 32);
    *(unsigned long long*)(q + 0x48) = 0;
    pv = (void**)(q + 0x18); *pv = BSResource_LooseFileAsyncBase_FunctorType_vftable;
    *(unsigned long long*)(q + 0x50) = 0;
    *(unsigned long long*)(q + 0x58) = 0;
    *(unsigned int*)(q + 0x60) = 0;
    *(unsigned long long*)(q + 0x64) = 0;
    *(unsigned char*)(q + 0x6c) = 0;
    const unsigned int src40 = apSource->f40;
    unsigned int* const pF70 = (unsigned int*)(q + 0x70);
    *pF70 = src40;
    *(unsigned long long*)(q + 0x78) = 0;
    *(unsigned char*)(q + 0x80) = 0;
    *(void**)(q + 0x00) = BSResource_StreamBase_vftable;
    *(unsigned int*)(q + 0x08) = apSource->f08;
    *(unsigned int*)(q + 0x0c) = apSource->f0c & 1;
    *(void**)(q + 0x00) = BSResource_AsyncStream_vftable;
    *(unsigned int*)(q + 0x10) = apSource->f10;
    *(void**)(q + 0x00) = BSResource_LooseFileAsyncChild_vftable;
    void** psrc = (void**)(q + 0x88); *psrc = apSource;
    LooseFileAsyncStream* s = apSource;
    long cur = s->f0c; long exp;
    do { exp = cur; cur = _InterlockedCompareExchange(&s->f0c, exp + 0x1000, exp); } while (cur != exp);
    return pthis;
}
}   // namespace ns_BSResource_LooseFileAsyncChild_ctor_LooseFileAsyncStream

// @f4 0x141b84ac0  bsresource/BSResourceLooseFiles.cpp:690
namespace ns_BSResource_LooseFileAsyncChild_DoOpen {
extern "C" void BSSystemFileStreamer_ID_dtor(void* id);

// src: PDB 1.10.155
struct LooseFileAsyncStream
{
    virtual int slot0();
    virtual int DoOpen();

    unsigned char pad08[4];      // 0x08
    volatile long uiFlags;       // 0x0c
    unsigned char pad10[0x30];   // 0x10
    unsigned int pathID;         // 0x40
};

// src: PDB 1.10.155
struct LooseFileAsyncChild
{
    virtual int slot0();
    virtual int DoOpen();

    unsigned char pad08[0x68];         // 0x08
    unsigned int pathID;               // 0x70
    unsigned char pad74[0x14];         // 0x74
    LooseFileAsyncStream* spSource;    // 0x88
};

// src: PC_PDB_2019 0x141b84ac0
int BSResource_LooseFileAsyncChild_DoOpen(LooseFileAsyncChild* self)
{
    LooseFileAsyncStream* stream = self->spSource;

    for (;;)
    {
        long flags = stream->uiFlags;
        if (_InterlockedCompareExchange(&stream->uiFlags, flags | 8, flags) == flags)
            break;
    }

    int status = stream->DoOpen();
    unsigned int id = self->spSource->pathID;
    self->pathID = id;

    unsigned int temp = id;
    BSSystemFileStreamer_ID_dtor(&temp);
    return status;
}
}   // namespace ns_BSResource_LooseFileAsyncChild_DoOpen

// @f4 0x141b84b30  bsresource/BSResourceLooseFiles.cpp:746
struct AsyncTarget {
    virtual void slot00();
    virtual void slot08();
    virtual void slot10();

    uint32_t unk08;
    volatile long flags;
};

// BSResource_LooseFileAsyncChild_DoClose: LooseFileAsyncChild virtual function slot 2; clears three state bits of its target and notifies it.  src: RTTI (class and slot), placeholder name
void BSResource_LooseFileAsyncChild_DoClose(char* self)
{
    AsyncTarget* target = *(AsyncTarget**)(self + 0x88);
    long expected;
    do {
        expected = target->flags;
    } while (_InterlockedCompareExchange(&target->flags, expected & ~0xe, expected) != expected);
    target->slot10();
}

// @f4 0x141b84b60  bsresource/BSResourceLooseFiles.cpp:702
namespace ns_BSResource_LooseFileAsyncChild_DoClone {
struct MemoryManager {
    void* Allocate(size_t size, uint32_t align, bool aligned) throw();
};

extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern __declspec(thread) int etMemContextS;
void* BSResource_LooseFileAsyncChild_ctor_BSResourceLooseFiles(void*, void*) throw();
void BSTSmartPointer_operator_assign_BSXAudio2DataSrc(void*, void*) throw();
void MemoryManager_UpdateInitState(void*, void*) throw();

struct ScopedTracker {
    int old;
    ScopedTracker(int val) {
        old = etMemContextS;
        etMemContextS = val;
    }
    ~ScopedTracker() {
        etMemContextS = old;
    }
};

void BSResource_LooseFileAsyncChild_DoClone(void* apArg1, void* arspResult)
{
    ScopedTracker tracker(9);
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* p = MemoryManager_Instance_cbuffer.Allocate(0x90, 0, false);
    if (p)
    {
        p = BSResource_LooseFileAsyncChild_ctor_BSResourceLooseFiles(p, apArg1);
    }
    BSTSmartPointer_operator_assign_BSXAudio2DataSrc(arspResult, p);
}
}   // namespace ns_BSResource_LooseFileAsyncChild_DoClone

// @f4 0x141b84c10  bsresource/BSResourceLooseFiles.cpp:712
namespace ns_BSResource_LooseFileAsyncChild_DoStartRead {
struct AsyncChildState
{
    uint8_t readState[0x70];
};

struct SharedReadState;

struct ParentFile
{
    uint8_t fileState[0x30];
    uint32_t readFlags;
};

struct LooseFileAsyncChild
{
    uint8_t streamState[0x18];
    AsyncChildState child;
    ParentFile* parent;

    uint32_t DoStartRead(void* buffer, uint64_t byteCount, uint64_t offset);
};

uint32_t BSResource_LooseFileAsyncBase_StartRead(AsyncChildState* child, void* buffer, uint64_t byteCount,
                       uint64_t offset, uint32_t* readFlags);

uint32_t LooseFileAsyncChild::DoStartRead(void* apBuffer, uint64_t auiBytes, uint64_t auiOffset)
{
    return BSResource_LooseFileAsyncBase_StartRead(&child, apBuffer, auiBytes, auiOffset, &parent->readFlags);
}
}   // namespace ns_BSResource_LooseFileAsyncChild_DoStartRead

// @f4 0x141b84c40  bsresource/BSResourceLooseFiles.cpp:718
namespace ns_BSResource_LooseFileAsyncChild_DoStartPacketAlignedBufferedRead {
struct Block;

struct BlockRange
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
};

struct LooseFileAsyncStream
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    BlockRange range;
};

int32_t BSResource_LooseFileAsyncBase_StartPacketAlignedBufferedRead(BlockRange* range, Block* block, uint32_t size, uint64_t address, BlockRange* ownerRange,
                      uint32_t alignment);

struct LooseFileAsyncChild
{
    void* unk00;
    void* unk08;
    uint32_t alignment;
    uint32_t unk14;
    BlockRange range;
    LooseFileAsyncStream* owner;

    int32_t BSResource_LooseFileAsyncChild_DoStartPacketAlignedBufferedRead(Block* block, uint32_t size, uint64_t address);
};

// Passes the request on to the range, together with the owner's range and the alignment.
int32_t LooseFileAsyncChild::BSResource_LooseFileAsyncChild_DoStartPacketAlignedBufferedRead(Block* apBuffer, uint32_t auiBytes, uint64_t auiOffset)
{
    return BSResource_LooseFileAsyncBase_StartPacketAlignedBufferedRead(&range, apBuffer, auiBytes, auiOffset, &owner->range, alignment);
}
}   // namespace ns_BSResource_LooseFileAsyncChild_DoStartPacketAlignedBufferedRead

// @f4 0x141b84c70  bsresource/BSResourceLooseFiles.cpp:725
// Completion functor whose OVERLAPPED block the file write fills in.  src: RTTI (LooseFileAsyncBase::FunctorType)
struct AsyncFunctor {
    const void* const* vtable;   // 0x00
    uint32_t state;              // 0x08
    uint32_t threadID;           // 0x0C
    void* internal;              // 0x10  OVERLAPPED
    void* internalHigh;          // 0x18
    uint32_t offset;             // 0x20
    uint32_t offsetHigh;         // 0x24
    void* event;                 // 0x28
};

// Open file: last error in the low 31 bits, open flag in bit 31, then the handle.
struct AsyncFile {
    uint32_t state;   // 0x00
    void* handle;     // 0x08

    uint32_t BSSystemFile_DoWriteAsync(const void* buffer, uint32_t size, uint64_t offset, void* request);
    void SetError(uint32_t error)
    {
        state &= 0x80000000;
        state |= error;
    }
};

// The stream that owns the file.
struct AsyncStreamOwner {
    const void* const* vtable;   // 0x00
    uint32_t unk08;              // 0x08
    uint32_t unk0C;              // 0x0C
    void* unk10;                 // 0x10
    void* unk18;                 // 0x18
    void* unk20;                 // 0x20
    void* unk28;                 // 0x28
    AsyncFile file;              // 0x30
};

// Stream base of the child.
struct ChildStream {
    virtual ~ChildStream();
    uint32_t unk08;              // 0x08
    uint32_t unk0C;              // 0x0C
    void* unk10;                 // 0x10
};

// Request state shared by the loose-file async streams.  src: RTTI (LooseFileAsyncBase)
struct AsyncRequestBase {
    AsyncFunctor functor;        // 0x00
    void* unk30;                 // 0x30
    void* unk38;                 // 0x38
    void* unk40;                 // 0x40
    void* unk48;                 // 0x48
    void* unk50;                 // 0x50
    void* unk58;                 // 0x58
    void* unk60;                 // 0x60
    bool done;                   // 0x68

    uint32_t StartWrite(AsyncFile& file, const void* buffer, uint32_t size, uint64_t offset)
    {
        done = false;
        uint32_t error = file.BSSystemFile_DoWriteAsync(buffer, size, offset, this);
        file.SetError(error);
        return error;
    }
};

// Child stream issuing requests against its parent's file.  src: RTTI (LooseFileAsyncChild)
struct AsyncChild : ChildStream, AsyncRequestBase {
    AsyncStreamOwner* parent;    // 0x88

    uint32_t BSResource_LooseFileAsyncChild_DoStartWrite(const void* buffer, uint32_t size, uint64_t offset);
};

// Starts an overlapped write and maps the file error to the stream's result code.
uint32_t AsyncChild::BSResource_LooseFileAsyncChild_DoStartWrite(const void* buffer, uint32_t size, uint64_t offset)
{
    uint32_t error = StartWrite(parent->file, buffer, size, offset);
    switch (error) {
    case 0: return 0;
    case 1: return 3;
    case 2: return 1;
    case 4: return 2;
    }
    return 3;
}

// @f4 0x141b84ce0  bsresource/BSResourceLooseFiles.cpp:730
namespace ns_BSResource_LooseFileAsyncChild_DoTruncate {

struct LooseFileAsyncStream
{
    uint8_t handleState[0x30];
    BSSystemFile stream;
};

struct LooseFileAsyncChild
{
    uint8_t readerState[0x88];
    LooseFileAsyncStream* handle;

    uint32_t BSResource_LooseFileAsyncChild_DoTruncate(unsigned __int64 distance);
};

uint32_t BSSystemFile_DoTruncate(BSSystemFile* stream, int64_t distance);

uint32_t LooseFileAsyncChild::BSResource_LooseFileAsyncChild_DoTruncate(unsigned __int64 auiBytes)
{
    LooseFileAsyncStream* current = handle;
    uint32_t status = BSSystemFile_DoTruncate(&current->stream, auiBytes);
    current->stream.uiFlags &= 0x80000000u;
    current->stream.uiFlags |= status;
    uint32_t result;
    switch (status)
    {
    case 0: result = 0; break;
    case 1: result = 3; break;
    case 2: result = 1; break;
    case 4: result = 2; break;
    default: result = 3; break;
    }
    return result;
}
}   // namespace ns_BSResource_LooseFileAsyncChild_DoTruncate

// @f4 0x141b84d40  bsresource/BSResourceLooseFiles.cpp:737
namespace ns_BSResource_LooseFileAsyncChild_DoWait {
struct LooseFileAsyncChild;

struct LooseFileAsyncChild
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
    void DoWait();
};

void BSResource_LooseFileAsyncBase_WaitOperation(void*);

void LooseFileAsyncChild::DoWait()
{
    BSResource_LooseFileAsyncBase_WaitOperation(&m18);
}
}   // namespace ns_BSResource_LooseFileAsyncChild_DoWait

// @f4 0x141b84d50  bsresource/BSResourceLooseFiles.cpp:742
namespace ns_BSResource_LooseFileAsyncChild_DoGetInfo {
struct LooseFileAsyncStream {
    virtual void a0();
    virtual void a1();
    virtual void a2();
    virtual void a3();
    virtual void target();
};
struct LooseFileAsyncChild {
    char m_pad[0x88];
    LooseFileAsyncStream* m_obj;
    void DoGetInfo();
};

void LooseFileAsyncChild::DoGetInfo() { m_obj->target(); }
}   // namespace ns_BSResource_LooseFileAsyncChild_DoGetInfo

// @f4 0x141b84d70  bsresource/BSResourceLooseFiles.cpp:1210
namespace ns_BSResource_TraversePath {
extern unsigned char str_empty_2[];
extern unsigned char pcReplaceWith_part[];
extern unsigned char str_empty_31[];
extern unsigned char op_part[];
extern unsigned char op_part_2[];
extern unsigned char cSep[];
extern unsigned char cSep_1[];
extern unsigned char S1_BSResourceLooseFiles[];
void BSSystemDir_ctor(__int64, __int64);
void BSSystemDir_dtor(__int64);
int BSSystemDir_NextEntry(__int64, __int64);
void BSResource_TraversePath(__int64, __int64, __int64, __int64, __int64);
extern "C" char BSResource_QPathSeparator();
extern "C" __declspec(dllimport) int __cdecl strcpy_s(char*, size_t, const char*);
extern "C" __declspec(dllimport) int __cdecl strcat_s(char*, size_t, const char*);

void BSResource_TraversePath(__int64 apPathWithDevice, __int64 apBarePath, __int64 apEndPath, __int64 arTraverser, __int64 arLocation)
{
    struct { __int64 q[78]; } bcompleted;
    __int64 v1005;
    __int64 v1006;
    __int64 v1007;
    __int64 v1008;
    __int64 v1009;
    unsigned int v1023;
    unsigned int v1024;
    unsigned char pathSeparator;
    __int64 v1038;
    __int64 v1039;
    unsigned int nextEntry;
    __int64 v1053;
    unsigned int v1054;
    unsigned int v1055;
    unsigned int v1056;
    unsigned char v1057;
    unsigned char v1058;
    size_t v1061;
    __int64 v1062;
    __int64 v1064;
    __int64 v1065;
    __int64 v1067;
    __int64 v1097;
    __int64 v1098;
    __int64 v1099;
    __int64 v1100;
    __int64 v1101;
    __int64 v1115;
    __int64 v1116;
    __int64 v1117;
    __int64 v1118;
    __int64 v1119;
    __int64 v1133;
    __int64 v1135;
    __int64 v1150;
    __int64 v1151;
    __int64 v1165;
    unsigned int t3;
    unsigned int t9;
    unsigned int t28;
    v1005 = apPathWithDevice;
    v1006 = apPathWithDevice;
    v1007 = (__int64)&bcompleted + 16;
    v1008 = arTraverser;
    v1009 = apEndPath;
    *(unsigned char*)((char*)&bcompleted) = 0;
    BSSystemDir_ctor(v1007, v1006);
    v1023 = *(unsigned int*)S1_BSResourceLooseFiles;
    t3 = (unsigned char)(v1023 & 1u);
    if (t3 == 0) {
        v1024 = v1023 | 1u;
        *(unsigned int*)S1_BSResourceLooseFiles = v1024;
        pathSeparator = (unsigned char)BSResource_QPathSeparator();
        *(unsigned char*)cSep_1 = 0;
        *(unsigned char*)cSep = pathSeparator;
    }
    v1038 = (__int64)&bcompleted;
    v1039 = (__int64)&bcompleted + 16;
    nextEntry = (unsigned int)BSSystemDir_NextEntry(v1039, v1038);
    if (*(unsigned char*)((char*)&bcompleted) == 0) {
        v1053 = arLocation;
        LocalL:;
        if (nextEntry == 0) {
            v1054 = *(unsigned int*)((char*)&bcompleted + 288);
            v1055 = v1054;
            v1056 = (unsigned int)(v1055 >> 4);
            t9 = (unsigned char)(v1056 & 1u);
            if (t9 != 0) {
                v1057 = *(unsigned char*)((char*)&bcompleted + 332);
                v1058 = *(unsigned char*)((char*)&bcompleted + 333);
                if (v1057 == str_empty_2[0] && v1058 == pcReplaceWith_part[0]) goto LCopy;
                if (v1057 == str_empty_31[0] && v1058 == op_part[0]) {
                    if (memcmp((const char*)&bcompleted + 334, op_part_2, 1) == 0) goto LCopy;
                }
                v1061 = strlen((const char*)((char*)&bcompleted + 332));
                ++v1061;
                v1062 = v1005;
                v1064 = v1009;
                v1065 = v1062 - v1009;
                v1067 = v1065 + 260;
                strcpy_s((char*)v1064, (size_t)v1067, (const char*)((char*)&bcompleted + 332));
                strcat_s((char*)v1009, (size_t)(v1061 + 1), (const char*)cSep);
                v1097 = arLocation;
                v1098 = apBarePath;
                v1099 = (__int64)v1061 + v1009;
                v1100 = v1008;
                v1101 = v1005;
                BSResource_TraversePath(v1101, v1098, v1099, v1100, v1097);
                v1053 = arLocation;
                goto LType;
            }
            LCopy:;
            t28 = v1054 & 672u;
            if (t28 != 0) {
                v1115 = v1005;
                v1116 = (__int64)&bcompleted + 332;
                v1117 = v1009;
                v1118 = v1115 - v1009;
                v1119 = v1118 + 260;
                strcpy_s((char*)v1117, (size_t)v1119, (const char*)v1116);
                v1133 = *(unsigned __int64*)(v1008);
                v1135 = v1053;
                ((void (*)(__int64, __int64, __int64))(*(unsigned __int64*)(v1133 + 8)))(v1008, apBarePath, v1135);
            }
            LType:;
            v1150 = (__int64)&bcompleted;
            v1151 = (__int64)&bcompleted + 16;
            nextEntry = (unsigned int)BSSystemDir_NextEntry(v1151, v1150);
            if (*(unsigned char*)((char*)&bcompleted) == 0) goto LocalL;
        }
    }
    v1165 = (__int64)&bcompleted + 16;
    BSSystemDir_dtor(v1165);
    return;
}
}   // namespace ns_BSResource_TraversePath

// @f4 0x141b84ff0  bsresource/bsresourceasyncstream.h:140
namespace ns_BSResource_AsyncStream_ctor {
struct AsyncStream;

struct Location {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual uint32_t unk58();
};

extern uint8_t BSResource_AsyncStream_vftable;

struct AsyncStream {
    void* vtable;
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t unk10;
};

AsyncStream* BSResource_AsyncStream_ctor(AsyncStream* self, uint32_t auiTotalSize, bool abWritable, Location* apLocation)
{
    self->unk08 = auiTotalSize;
    self->unk0C = abWritable ? 1 : 0;
    self->vtable = &BSResource_AsyncStream_vftable;
    self->unk10 = apLocation->unk58();
    return self;
}
}   // namespace ns_BSResource_AsyncStream_ctor

// @f4 0x141b85140  bsresource/BSResourceLooseFiles.cpp:523
namespace ns_BSResource_LooseFileAsyncChild_ctor_BSResourceLooseFiles {
// src: PC_PDB_2019 0x141b85140 (LooseFileAsyncChild copy constructor in BSResource/BSResourceLooseFiles.cpp)

// Stand-in declarations for the types this function needs; include/ does not define them yet.

class BSEventFlag;

// src: PC_PDB_2019 (BSSystemFileAsyncFunctor)
class BSSystemFileAsyncFunctor
{
public:
    // The request the functor carries.
    struct Request
    {
        void* pBuffer;              // 0x00
        unsigned __int64 uiBytes;   // 0x08
        unsigned __int64 uiOffset;  // 0x10
        const void* pFile;          // 0x18
    };

    BSSystemFileAsyncFunctor() : uiState(0), kRequest() {}
    virtual ~BSSystemFileAsyncFunctor();
    virtual void Execute() = 0;

    volatile unsigned int uiState;     // 0x08
    unsigned int uiRequestingThread;   // 0x0c
    Request kRequest;                  // 0x10
};

namespace BSSystemFileStreamer
{
// src: PC_PDB_2019 (BSTAtomicValue<unsigned int>)
struct AtomicUInt
{
    ~AtomicUInt() {}
    AtomicUInt() : uiValue(0) {}

    volatile unsigned int uiValue;
};

// src: PC_PDB_2019 (BSSystemFileStreamer::AsyncParams)
struct AsyncParams
{
    AsyncParams() : pEventFlag(0), uiRead(0), uiPriority(0), uiSignalsToWait(0), bCache(false) {}

    BSEventFlag* pEventFlag;           // 0x00
    unsigned __int64 uiRead;           // 0x08
    AtomicUInt kSignal;                // 0x10
    unsigned int uiPriority;           // 0x14
    unsigned int uiSignalsToWait;      // 0x18
    bool bCache;                       // 0x1c
};

// src: PC_PDB_2019 (BSSystemFileStreamer::ID)
struct ID
{
    ID(const ID& arRhs) : uiID(arRhs.uiID) {}
    ~ID();

    unsigned int uiID;
};
}

namespace BSResource
{
// src: PC_PDB_2019 (BSResource::StreamBase): the top bits of the flags count references
class StreamBase
{
public:
    StreamBase(const StreamBase& arRhs) : uiTotalSize(arRhs.uiTotalSize), uiFlags(arRhs.uiFlags & 1) {}
    virtual ~StreamBase();

    void IncRef()
    {
        unsigned int uiOld = uiFlags;
        unsigned int uiExpected;
        do
        {
            uiExpected = uiOld;
            uiOld = _InterlockedCompareExchange(&uiFlags, uiExpected + 0x1000, uiExpected);
        } while (uiOld != uiExpected);
    }

    unsigned int uiTotalSize;   // 0x08
    unsigned int uiFlags;       // 0x0c
};

// src: PC_PDB_2019 (BSResource::AsyncStream)
class AsyncStream : public StreamBase
{
public:
    struct PacketAlignedBuffer;

    AsyncStream(const AsyncStream& arRhs) : StreamBase(arRhs), uiMinPacketSize(arRhs.uiMinPacketSize) {}
    virtual ~AsyncStream();

    unsigned int uiMinPacketSize;   // 0x10
};

namespace
{
// The asynchronous reads of a loose file.
class LooseFileAsyncBase
{
public:
    class FunctorType : public BSSystemFileAsyncFunctor
    {
    public:
        FunctorType() : uiTransferred(0) {}
        virtual void Execute();

        unsigned __int64 uiTransferred;   // 0x30
    };

    // A new reader of the same file: shares only the path id.
    explicit LooseFileAsyncBase(const LooseFileAsyncBase* apOther)
        : PathID(apOther->PathID), pCurrentBuffer(0), bUseStreamer(false)
    {
    }

    FunctorType Functor;                                  // 0x00
    BSSystemFileStreamer::AsyncParams Params;             // 0x38
    BSSystemFileStreamer::ID PathID;                      // 0x58
    AsyncStream::PacketAlignedBuffer* pCurrentBuffer;     // 0x60
    bool bUseStreamer;                                    // 0x68
};

// A second reader of an open asynchronous loose-file stream; keeps the stream it came from alive.
class LooseFileAsyncChild : public LooseFileAsyncBase, public AsyncStream
{
public:
    LooseFileAsyncChild(const LooseFileAsyncChild& arRhs);
    virtual ~LooseFileAsyncChild();

    AsyncStream* pParent;   // 0x88
};

LooseFileAsyncChild::LooseFileAsyncChild(const LooseFileAsyncChild& arRhs)
    : LooseFileAsyncBase(&arRhs), AsyncStream(arRhs), pParent(arRhs.pParent)
{
    if (arRhs.pParent)
        arRhs.pParent->IncRef();
}
}
}
}   // namespace ns_BSResource_LooseFileAsyncChild_ctor_BSResourceLooseFiles

// @f4 0x141b85220  bsresource/BSResourceLooseFiles.cpp:571
namespace ns_BSResource_LooseFileAsyncStream_ctor {
namespace BSStringPool
{
class Entry;
}

class BSFixedString
{
public:
    BSFixedString(const BSFixedString& source);

private:
    BSStringPool::Entry* pData;
};

// src: PC_PDB_2019, symbol map
class BSSystemFile
{
public:
    BSSystemFile();

private:
    HANDLE fileHandle;
    void* fileState;
};

// src: RTTI, base and loose-file completion dispatch tables
struct AsyncFunctorDispatch;
extern "C" const AsyncFunctorDispatch BSSystemFileAsyncFunctor_vftable;
extern "C" const AsyncFunctorDispatch BSResource_LooseFileAsyncBase_FunctorType_vftable;

// src: RTTI
class BSSystemFileAsyncFunctor
{
public:
    void InitializeCompletion()
    {
        completionDispatch = &BSSystemFileAsyncFunctor_vftable;
        result = 0;
        memset(&overlapped, 0, sizeof(overlapped));
        completionEvent = 0;
    }

protected:
    const AsyncFunctorDispatch* completionDispatch;

private:
    volatile unsigned int result; // src: reasoned from asynchronous completion and waiting
    OVERLAPPED overlapped;
    HANDLE completionEvent;
};

namespace BSResource
{
// src: PC_PDB_2019, class layout
class Location
{
public:
    virtual ~Location();
    virtual void Mount();
    virtual void Unmount();
    virtual void CreateStream();
    virtual void CreateAsyncStream();
    virtual void TraversePrefix();
    virtual void GetInfo();
    virtual void GetName();
    virtual void GetNameForFile();
    virtual void DeleteFile();
    virtual void RenameFile();
    virtual unsigned int DoGetMinimumAsyncPacketSize() const;

private:
    bool bMounted;
};

// src: RTTI, async stream and loose-file stream dispatch tables
struct StreamDispatch;
extern "C" const StreamDispatch BSResource_AsyncStream_vftable;
extern "C" const StreamDispatch BSResource_LooseFileAsyncStream_vftable;

// src: RTTI and stream size and access fields
class AsyncStream
{
protected:
    void Initialize(bool writable, Location* location)
    {
        flags = writable ? 1u : 0u;
        dispatch = &BSResource_AsyncStream_vftable;
        minimumAsyncPacketSize = location->DoGetMinimumAsyncPacketSize();
    }

    const StreamDispatch* dispatch;
    unsigned int totalSize;
    unsigned int flags;
    unsigned int minimumAsyncPacketSize;
};

namespace
{
// src: RTTI
struct LooseFileStreamBase
{
    LooseFileStreamBase(const BSFixedString& prefix, const BSFixedString& directory, const BSFixedString& filename)
        : prefix(prefix), directory(directory), filename(filename), file(), fileIndex(-1)
    {}

    BSFixedString prefix;
    BSFixedString directory;
    BSFixedString filename;
    BSSystemFile file;
    int fileIndex;
};

// src: RTTI
struct LooseFileAsyncBase
{
    class FunctorType : public BSSystemFileAsyncFunctor
    {
    public:
        void Initialize()
        {
            InitializeCompletion();
            completionDispatch = &BSResource_LooseFileAsyncBase_FunctorType_vftable;
        }
    };

#pragma pack(push, 4)
    struct TransferProgress
    {
        uint64_t transferredBytes;
    };
#pragma pack(pop)

    void InitializeRequests(const int& fileIndex)
    {
        pendingRequest = 0;
        requestBuffer = 0;
        requestSize = 0;
        progress.transferredBytes = 0;
        pending = false;
        requestFileIndex = fileIndex;
    }

    FunctorType completionFunctor;
    void* pendingRequest;
    void* requestBuffer;
    unsigned int requestSize;
    TransferProgress progress;
    bool pending;
    int requestFileIndex;
    struct RequestCancellation
    {
        void Reset()
        {
            context = 0;
            requested = false;
        }

        void* context;
        bool requested;
    };

    RequestCancellation cancellation;
};

class LooseFileAsyncStream : public AsyncStream, private LooseFileStreamBase, private LooseFileAsyncBase
{
public:
    LooseFileAsyncStream(const BSFixedString& aPrefix, const BSFixedString& aDirName,
        const BSFixedString& aFileName, unsigned int auiTotalSize, bool abWritable, Location* apLocation);

private:
    unsigned int streamOffset;
};

// src: PC_PDB_2019 0x141b85220
LooseFileAsyncStream::LooseFileAsyncStream(const BSFixedString& aPrefix, const BSFixedString& aDirName,
    const BSFixedString& aFileName, unsigned int auiTotalSize, bool abWritable, Location* apLocation)
    : LooseFileStreamBase(aPrefix, aDirName, aFileName)
{
    completionFunctor.Initialize();
    InitializeRequests(fileIndex);
    const unsigned int size = auiTotalSize;
    cancellation.Reset();
    totalSize = size;
    Initialize(abWritable, apLocation);
    streamOffset = 0;
    dispatch = &BSResource_LooseFileAsyncStream_vftable;
}
}
}
}   // namespace ns_BSResource_LooseFileAsyncStream_ctor

// @f4 0x141b85350  bsresource/BSResourceLooseFiles.cpp:827
namespace ns_BSResource_LooseFileStream_ctor_BSResourceLooseFiles {
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& arRhs) throw();
    ~BSFixedString();
    void* pData;
};

class BSSystemFile
{
public:
    BSSystemFile() throw();
    ~BSSystemFile();
    uint64_t hFile;
    uint32_t uiFlags;
};

namespace BSResource
{
    class Location;

    class StreamBase
    {
    public:
        virtual ~StreamBase();
        virtual int DoClone(StreamBase*& arOut) const = 0;
        StreamBase(const StreamBase& arRhs) : uiTotalSize(arRhs.uiTotalSize), uiFlags(arRhs.uiFlags & 1) {}
        uint32_t uiTotalSize;
        uint32_t uiFlags;
    };

    namespace
    {
        // The file's identity: its names and the open handle.
        struct LooseFileData
        {
            LooseFileData(const LooseFileData& arRhs) : Prefix(arRhs.Prefix), Name(arRhs.Name), Extension(arRhs.Extension), uiOffset(arRhs.uiOffset) {}
            BSFixedString Prefix;
            BSFixedString Name;
            BSFixedString Extension;
            BSSystemFile File;
            uint32_t uiOffset;
        };

        class LooseFileStream : public LooseFileData, public StreamBase
        {
        public:
            LooseFileStream(const LooseFileStream& arRhs);
            virtual ~LooseFileStream();
            virtual int DoClone(StreamBase*& arOut) const;

            uint64_t uiStart;
            uint64_t uiSize;
            void* pBuffer;
            uint64_t uiPos;
        };

// src: PC_PDB_2019 0x141b85350
        LooseFileStream::LooseFileStream(const LooseFileStream& arRhs) : LooseFileData(arRhs), StreamBase(arRhs), uiStart(arRhs.uiStart), uiSize(arRhs.uiSize), pBuffer(0), uiPos(0) {}
    }
}
}   // namespace ns_BSResource_LooseFileStream_ctor_BSResourceLooseFiles

// @f4 0x141b854c0  bsresource/BSResourceLooseFiles.cpp:246
namespace ns_BSResource_LooseFileStreamBase_ctor_BSResourceLooseFiles {
extern "C" void BSFixedString_ctor_2(void* dst, void* src);
extern "C" void BSSystemFile_ctor_BSSystemFile_Win32(void* dst);

struct LooseFileStreamBase {
    uint8_t unk00[0x28];
    uint32_t PathID;
};

extern "C" LooseFileStreamBase* BSResource_LooseFileStreamBase_ctor_BSResourceLooseFiles(LooseFileStreamBase* self, LooseFileStreamBase* arRhs)
{
    uint8_t* d = reinterpret_cast<uint8_t*>(self);
    uint8_t* s = reinterpret_cast<uint8_t*>(arRhs);
    BSFixedString_ctor_2(d, s);
    BSFixedString_ctor_2(d + 8, s + 8);
    BSFixedString_ctor_2(d + 0x10, s + 0x10);
    BSSystemFile_ctor_BSSystemFile_Win32(d + 0x18);
    self->PathID = arRhs->PathID;
    return self;
}
}   // namespace ns_BSResource_LooseFileStreamBase_ctor_BSResourceLooseFiles

// @f4 0x141b85510  bsresource/BSResourceLooseFiles.cpp:235
namespace ns_BSResource_LooseFileStreamBase_ctor_BSFixedString {
extern "C" void BSFixedString_ctor_2(void* self, void* src);
extern "C" void BSSystemFile_ctor_BSSystemFile_Win32(void* self);

struct LooseFileStreamBase {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
};

extern "C" LooseFileStreamBase* BSResource_LooseFileStreamBase_ctor_BSFixedString(LooseFileStreamBase* self, void* aPrefix, void* aDirName, void* aFileName)
{
    BSFixedString_ctor_2(self, aPrefix);
    BSFixedString_ctor_2(&self->unk08, aDirName);
    BSFixedString_ctor_2(&self->unk10, aFileName);
    BSSystemFile_ctor_BSSystemFile_Win32(&self->unk18);
    self->unk28 = 0xFFFFFFFFU;
    return self;
}
}   // namespace ns_BSResource_LooseFileStreamBase_ctor_BSFixedString

// @f4 0x141b85570  bsresource/BSResourceLooseFiles.cpp:132
namespace ns_BSResource_TranslatedPath_ctor_BSFixedString {
struct PathString;

struct TranslatedPath {
    char path[0x104];
    uint32_t field104;
    void* pFileName;
    void* pEnd;
};

const char* BSFixedString_QString(const PathString* source);
uint32_t BSFixedString_QLength(const PathString* source);
void BSResource_TranslatedPath_TranslatePath(void* target, char* tail, void** first, void** second);

TranslatedPath* BSResource_TranslatedPath_ctor_BSFixedString(TranslatedPath* self, const PathString* arPrefix, void* apPath)
{
    self->pFileName = apPath;
    self->pEnd = apPath;
    strcpy_s(self->path, sizeof(self->path), BSFixedString_QString(arPrefix));
    size_t length = BSFixedString_QLength(arPrefix);
    BSResource_TranslatedPath_TranslatePath(apPath, self->path + length, &self->pFileName, &self->pEnd);
    return self;
}
}   // namespace ns_BSResource_TranslatedPath_ctor_BSFixedString

// @f4 0x141b85600  bsresource/BSResourceLooseFiles.cpp:125
namespace ns_BSResource_TranslatedPath_ctor_BSResourceLooseFiles {
uint64_t BSResource_TranslatedPath_TranslatePath(uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t BSResource_TranslatedPath_ctor_BSResourceLooseFiles(uint64_t self, uint64_t apPath)
{
    *reinterpret_cast<uint64_t*>(self + 0x108) = apPath;
    *reinterpret_cast<uint64_t*>(self + 0x110) = apPath;
    BSResource_TranslatedPath_TranslatePath(apPath, self, self + 0x108, self + 0x110);
    return self;
}
}   // namespace ns_BSResource_TranslatedPath_ctor_BSResourceLooseFiles

// @f4 0x141b85680  bsresource/bsresourcestream.h:270
void BSSystemFileStreamer_ID_dtor(void*);
void BSResource_StreamBuffer_BSResource_LooseFileSBTraits_Flush(void*);

void BSResource_StreamBuffer_BSResource_LooseFileSBTraits_dtor(void* apArg1)
{
    BSResource_StreamBuffer_BSResource_LooseFileSBTraits_Flush(apArg1);
    BSSystemFileStreamer_ID_dtor(apArg1);
}

// @f4 0x141b856b0
namespace ns_BSResource_LooseFileAsyncBase_dtor {
struct AsyncParams
{
	char data[0x20];
};

struct ID
{
	char data[0x8];
};

struct LooseFileAsyncBase
{
	void** pVtable;
	char pad08[0x30];
	AsyncParams k38;
	ID k58;
};
void BSSystemFileStreamer_ID_dtor(void* apThis);
void BSSystemFileStreamer_AsyncParams_dtor(void* apThis);
extern void* BSResource_LooseFileAsyncBase_FunctorType_vftable[];
void BSSystemFileAsyncFunctor_dtor(LooseFileAsyncBase* apThis);

void BSResource_LooseFileAsyncBase_dtor(LooseFileAsyncBase* apThis)
{
	BSSystemFileStreamer_ID_dtor(&apThis->k58);
	BSSystemFileStreamer_AsyncParams_dtor(&apThis->k38);
	apThis->pVtable = BSResource_LooseFileAsyncBase_FunctorType_vftable;
	BSSystemFileAsyncFunctor_dtor(apThis);
}
}   // namespace ns_BSResource_LooseFileAsyncBase_dtor

// @f4 0x141b856f0  bsresource/BSResourceLooseFiles.cpp:517
namespace ns_BSResource_LooseFileAsyncChild_dtor {
// src: PC_PDB_2019
class BSSystemFileAsyncFunctor
{
public:
    virtual ~BSSystemFileAsyncFunctor() throw();

private:
    void* operation;
    void* completionEvent;
    void* buffer;
    uint64_t offset;
    uint64_t size;
    uint64_t bytesTransferred;
};

// src: PC_PDB_2019
namespace BSSystemFileStreamer
{
struct AsyncParams
{
    void Wait() const volatile throw();

    ~AsyncParams() throw()
    {
        Wait();
    }

    void* request;
    void* eventFlag;
    uint64_t offset;
    uint64_t size;
};

struct ID
{
    ~ID() throw();

    uint64_t fileKey;
    uint64_t directoryKey;
    const char* path;
};
}

// src: RTTI
namespace BSResource
{
class StreamBase
{
public:
    virtual ~StreamBase() throw() {}

    // src: reference count occupies the upper bits of the stream flags
    void DecRef() throw()
    {
        const long refCountStep = 0x1000;
        const unsigned long refCountMask = 0xfffff000;
        long previous = flags;
        long expected;
        long remaining;
        do {
            expected = previous;
            remaining = previous - refCountStep;
            previous = _InterlockedCompareExchange(&flags, remaining, expected);
        } while (previous != expected);

        if ((remaining & refCountMask) == 0)
            delete this;
    }

private:
    uint32_t totalSize;
    long flags;
};

class AsyncStream : public StreamBase
{
public:
    virtual ~AsyncStream() throw() {}

private:
    void* location;
};

namespace
{
// src: the leading dispatch slot in a polymorphic object
struct VirtualDispatch
{
    const void* const* vtable;
};

extern "C" const void* const BSResource_LooseFileAsyncChild_vftable; // src: RTTI, LooseFileAsyncChild
extern "C" const void* const BSResource_LooseFileAsyncBase_FunctorType_vftable; // src: RTTI, FunctorType

struct LooseFileAsyncBase
{
    ~LooseFileAsyncBase() throw() {}

    class FunctorType : public BSSystemFileAsyncFunctor
    {
    public:
        virtual ~FunctorType() throw()
        {
            reinterpret_cast<VirtualDispatch*>(this)->vtable = &BSResource_LooseFileAsyncBase_FunctorType_vftable;
        }
    };

    FunctorType functor;
    BSSystemFileStreamer::AsyncParams asyncParams;
    BSSystemFileStreamer::ID fileID;
};

class LooseFileAsyncChild : public LooseFileAsyncBase, public AsyncStream
{
public:
    virtual ~LooseFileAsyncChild() throw();

private:
    AsyncStream* parentStream;
};

// src: PC_PDB_2019 0x141b856f0
LooseFileAsyncChild::~LooseFileAsyncChild() throw()
{
    reinterpret_cast<VirtualDispatch*>(this)->vtable = &BSResource_LooseFileAsyncChild_vftable;
    if (parentStream)
        parentStream->DecRef();
}
}
}
}   // namespace ns_BSResource_LooseFileAsyncChild_dtor

// @f4 0x141b85780  bsresource/BSResourceLooseFiles.cpp:573
namespace ns_BSResource_LooseFileAsyncStream_dtor {
namespace BSStringPool
{
class Entry;
}

class BSFixedString
{
public:
    ~BSFixedString() throw();

    BSStringPool::Entry* pData;   // 0x0
};

class BSSystemFile
{
public:
    BSSystemFile() throw();
    ~BSSystemFile() throw();
    BSSystemFile& operator=(BSSystemFile&& arFile) throw();

    unsigned char pad00[0x10];
};

class BSSystemFileAsyncFunctor
{
public:
    virtual ~BSSystemFileAsyncFunctor() throw();

    unsigned char pad08[0x30];
};

class BSSystemFileStreamer
{
public:
    class ID
    {
    public:
        ~ID() throw();

        unsigned int uiID;
        unsigned int pad04;
    };

    class AsyncParams
    {
    public:
        ~AsyncParams() { Wait(); }
        void Wait() const volatile throw();

        unsigned char pad00[0x20];
    };
};

namespace BSResource
{
class StreamBase
{
public:
    virtual ~StreamBase() {}

    unsigned int uiTotalSize;
    unsigned int uiFlags;
};

class AsyncStream : public StreamBase
{
public:
    virtual ~AsyncStream() {}
};

namespace
{
class LooseFileAsyncBase
{
public:
    class FunctorType : public BSSystemFileAsyncFunctor
    {
    public:
        virtual ~FunctorType() throw() {}
    };

    ~LooseFileAsyncBase()
    {
        kFile = BSSystemFile();
    }

    void* pLocation;                          // 0x10
    BSFixedString kPrefix;                    // 0x18
    BSFixedString kBaseName;                  // 0x20
    BSFixedString kFullName;                  // 0x28
    BSSystemFile kFile;                       // 0x30
    BSSystemFileStreamer::ID kFileID;         // 0x40
};

// src: reasoned layout; the request members are destroyed after the stream base and before LooseFileAsyncBase,
// so they sit in a base declared between the two (name not in the facts)
class LooseFileAsyncRequest
{
public:
    LooseFileAsyncBase::FunctorType kFunctor;     // 0x48
    BSSystemFileStreamer::AsyncParams kParams;    // 0x80
    BSSystemFileStreamer::ID kRequestID;          // 0xa0
};

class LooseFileAsyncStream : public LooseFileAsyncBase, public LooseFileAsyncRequest, public AsyncStream
{
public:
    virtual ~LooseFileAsyncStream();
};

// src: PC_PDB_2019 0x141b85780
LooseFileAsyncStream::~LooseFileAsyncStream()
{
}
}
}
}   // namespace ns_BSResource_LooseFileAsyncStream_dtor

// @f4 0x141b85950  bsresource/BSResourceLooseFiles.cpp:351
// mov qword ptr [rcx + 0x30], r8. // src: reasoned name

void BSResource_LooseFileAsyncBase_FunctorType_operator_call(void* self, void* a2, void* a3, void* a4)
{
    *(void**)((char*)self + 0x30) = a3;
}

// @f4 0x141b85960  bsresource/bsresourcelocation.h:522
struct vc0 {
    virtual void s0();
    virtual void s1();
};


void BSResource_LocationTraverser_operator_call(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s1();
    return;
}

// @f4 0x141b85970
namespace ns_BSResource_StreamBuffer_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSSystemFileStreamer_ID_dtor(void*);
void BSResource_StreamBuffer_BSResource_LooseFileSBTraits_Flush(void*, int);

void* BSResource_StreamBuffer_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSResource_StreamBuffer_BSResource_LooseFileSBTraits_Flush(apArg1, apArg2);
    BSSystemFileStreamer_ID_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSResource_StreamBuffer_scalar_deleting_dtor

// @f4 0x141b859d0
namespace ns_BSResource_LooseFileAsyncBase_FunctorType_scalar_deleting_dtor {
extern const void* const BSResource_LooseFileAsyncBase_FunctorType_vftable[];
void BSSystemFileAsyncFunctor_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI BSResourceLooseFileAsyncBaseFunctorType; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSResourceLooseFileAsyncBaseFunctorType(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = BSResource_LooseFileAsyncBase_FunctorType_vftable;
    BSSystemFileAsyncFunctor_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSResource_LooseFileAsyncBase_FunctorType_scalar_deleting_dtor

// @f4 0x141b85a30
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSResource_LooseFileAsyncChild_dtor(void*, int);

void* BSResource_LooseFileAsyncChild_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSResource_LooseFileAsyncChild_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}

// @f4 0x141b85a90
namespace ns_BSResource_LooseFileAsyncStream_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSResource_LooseFileAsyncStream_dtor(void*, int);

void* BSResource_LooseFileAsyncStream_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSResource_LooseFileAsyncStream_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSResource_LooseFileAsyncStream_scalar_deleting_dtor

// @f4 0x141b85af0
namespace ns_BSResource_LooseFileStream_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSResource_LooseFileStream_dtor(void*, int);

void* BSResource_LooseFileStream_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSResource_LooseFileStream_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSResource_LooseFileStream_scalar_deleting_dtor

// @f4 0x141b85b80  bsresource/BSResourceLooseFiles.cpp:316
namespace ns_BSResource_LooseFileStreamBase_CloseFile {
struct Localm18;
struct LooseFileStreamBase;

struct Localm18
{
	char pad00[0x10];
};

struct LooseFileStreamBase
{
	char pad00[0x18];
	Member18_Object k18;
    void CloseFile();
};

unsigned __int64 BSSystemFile_ctor_BSSystemFile_Win32(void*);
void BSSystemFile_operator_assign_BSSystemFile_Win32_2(void*, unsigned __int64);
void BSSystemFile_dtor(void*);

void LooseFileStreamBase::CloseFile()
{
	Localm18 kLocalm18;
	unsigned __int64 win = BSSystemFile_ctor_BSSystemFile_Win32(&kLocalm18);
	BSSystemFile_operator_assign_BSSystemFile_Win32_2(&k18, win);
	BSSystemFile_dtor(&kLocalm18);
}
}   // namespace ns_BSResource_LooseFileStreamBase_CloseFile

// @f4 0x141b85cd0  bsresource/BSResourceLooseFiles.cpp:867
namespace ns_BSResource_LooseFileStream_DestroyBuffer {
extern "C" {
    extern unsigned char MemoryManager_Instance_cbuffer[];
    extern unsigned MemoryManager_Instance_uiinitFence;
    extern __declspec(thread) int etMemContextS;

    void BSResource_StreamBuffer_BSResource_LooseFileSBTraits_Flush(void* pBuffer);
    void BSSystemFileStreamer_ID_dtor(void* pBuffer);
    bool BSResource_ReadBuffer_Contains(void* pBuffer);
    void BSResource_ReadBuffer_Deallocate(void* pBuffer);
    void MemoryManager_UpdateInitState(void* cbuffer, unsigned* uiinitFence);
    void MemoryManager_Deallocate(void* cbuffer, void* pBuffer, bool bAligned);
}

struct LooseFileStream {
    char pad00[0x58];
    void* pBuffer;
};

struct AllocationTagScope {
    int saved;
    AllocationTagScope(int aTag) : saved(etMemContextS) { etMemContextS = aTag; }
};

// BSResource::LooseFileStream::DestroyBuffer  // src: PC_PDB_2019 0x141b85cd0
void BSResource_LooseFileStream_DestroyBuffer(LooseFileStream* arStream)
{
    if (arStream->pBuffer != nullptr)
    {
        AllocationTagScope scope(11);

        void* pBuffer = arStream->pBuffer;
        BSResource_StreamBuffer_BSResource_LooseFileSBTraits_Flush(pBuffer);
        BSSystemFileStreamer_ID_dtor(pBuffer);

        if (BSResource_ReadBuffer_Contains(arStream->pBuffer))
        {
            BSResource_ReadBuffer_Deallocate(arStream->pBuffer);
        }
        else
        {
            void* block = arStream->pBuffer;
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, block, false);
        }

        arStream->pBuffer = nullptr;
        etMemContextS = scope.saved;
    }
}
}   // namespace ns_BSResource_LooseFileStream_DestroyBuffer

// @f4 0x141b85da0  bsresource/BSResourceLooseFiles.cpp:614
namespace ns_BSResource_LooseFileAsyncStream_DoClone {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state) throw();

static inline void* HeapAllocate(size_t size) {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
}

extern __declspec(thread) uint32_t etMemContextS;

struct ContextSave {
    explicit ContextSave(uint32_t context) : old(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = old; }
    uint32_t old;
};

void* BSResource_LooseFileAsyncChild_ctor_LooseFileAsyncStream(void* memory, void* source);
void BSTSmartPointer_operator_assign_BSXAudio2DataSrc(void* target, void* object);

void BSResource_LooseFileAsyncStream_DoClone(void* source, void* arspResult)
{
    ContextSave context(9);
    void* object = HeapAllocate(0x90);
    if (object) {
        object = BSResource_LooseFileAsyncChild_ctor_LooseFileAsyncStream(object, source);
    }
    BSTSmartPointer_operator_assign_BSXAudio2DataSrc(arspResult, object);
    context.Restore();
}
}   // namespace ns_BSResource_LooseFileAsyncStream_DoClone

// @f4 0x141b85e50  bsresource/BSResourceLooseFiles.cpp:888
namespace ns_BSResource_LooseFileStream_DoClone {
// BSResource::`anonymous namespace'::LooseFileStream::DoClone
// src: PC_PDB_2019 0x141b85e50
extern __declspec(thread) unsigned int etMemContextS; // the calling thread's current memory context

struct MemoryContextScope
{
    MemoryContextScope(unsigned int context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = previous; }
    unsigned int previous;
};

class MemoryManager
{
public:
    static MemoryManager& GetSingleton();
    void* Allocate(unsigned __int64 auiSize, unsigned int auiAlignment, bool abAligned) throw();
protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence) throw();
};

extern char MemoryManager_Instance_cbuffer[];        // cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;  // uiinitFence

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return *(MemoryManager*)MemoryManager_Instance_cbuffer;
}

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class R = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer
{
public:
    const BSTSmartPointer& operator=(T* apPtr) throw();
    T* pPtr;
};

namespace BSResource {

class Stream
{
public:
    virtual ~Stream();
};

namespace {

class LooseFileStream : public Stream
{
public:
    LooseFileStream* BSResource_LooseFileStream_ctor_BSResourceLooseFiles(const LooseFileStream& arOther) throw(); // copy constructor
    virtual void DoClone(BSTSmartPointer<Stream>& arspStream) const;
    char pad08[0x58];
};

void LooseFileStream::DoClone(BSTSmartPointer<Stream>& arspResult) const
{
    MemoryContextScope scope(9);
    void* pMemory = MemoryManager::GetSingleton().Allocate(sizeof(LooseFileStream), 0, false);
    LooseFileStream* pClone = pMemory ? ((LooseFileStream*)pMemory)->BSResource_LooseFileStream_ctor_BSResourceLooseFiles(*this) : NULL;
    arspResult = pClone;
}

}
}
}   // namespace ns_BSResource_LooseFileStream_DoClone

// @f4 0x141b85f00  bsresource/BSResourceLooseFiles.cpp:664
namespace ns_BSResource_LooseFileAsyncStream_DoClose {

struct LooseFileAsyncStream
{
    void* dispatch;
    void* owner;
    void* manager;
    uint64_t Prefix;
    uint64_t DirName;
    void* FileName;
    BSSystemFile File;
    uint8_t resourceState[0x78];
    long uiOpenCount;

    void BSResource_LooseFileAsyncStream_DoClose();
};

BSSystemFile* BSSystemFile_ctor_BSSystemFile_Win32(BSSystemFile* handle);
BSSystemFile* BSSystemFile_operator_assign_BSSystemFile_Win32_2(BSSystemFile* destination, BSSystemFile* source);
void BSSystemFile_dtor(BSSystemFile* handle);

void LooseFileAsyncStream::BSResource_LooseFileAsyncStream_DoClose()
{
    if (!_InterlockedDecrement(&uiOpenCount))
    {
        BSSystemFile empty;
        BSSystemFile_operator_assign_BSSystemFile_Win32_2(&File, BSSystemFile_ctor_BSSystemFile_Win32(&empty));
        BSSystemFile_dtor(&empty);
    }
}
}   // namespace ns_BSResource_LooseFileAsyncStream_DoClose

// @f4 0x141b85f40  bsresource/BSResourceLooseFiles.cpp:1161
namespace ns_BSResource_LooseFileStream_DoClose {
extern "C" void BSResource_LooseFileStream_DestroyBuffer(void* self);
extern "C" void* BSSystemFile_ctor_BSSystemFile_Win32(void* self);
extern "C" void BSSystemFile_operator_assign_BSSystemFile_Win32_2(void* self, void* other);
extern "C" void BSSystemFile_dtor(void* self);

extern "C" void BSResource_LooseFileStream_DoClose(void* self)
{
    BSResource_LooseFileStream_DestroyBuffer(self);
    uint8_t tmp[0x10];
    void* result = BSSystemFile_ctor_BSSystemFile_Win32(tmp);
    BSSystemFile_operator_assign_BSSystemFile_Win32_2(reinterpret_cast<uint8_t*>(self) + 0x28, result);
    BSSystemFile_dtor(tmp);
}
}   // namespace ns_BSResource_LooseFileStream_DoClose

// @f4 0x141b85f80  bsresource/BSResourceLooseFiles.cpp:902
__int64 BSFixedString_QString(__int64);
__int64 BSResource_LooseFileLocation_CreateAsyncStreamFromNames(__int64, __int64, __int64, __int64, __int64, unsigned char);

__int64 BSResource_LooseFileStream_DoCreateAsync(__int64 obj, __int64 value)
{
    __int64 value6;
    unsigned int value2 = *(int*)(obj + 0xc);
    __int64 string = BSFixedString_QString(obj + 32);
    __int64 string2 = BSFixedString_QString(obj + 24);
    __int64 value5 = (__int64)&value6;
    unsigned char flag = (unsigned char)((unsigned char)value2 & 1);
    __int64 value7 = *(__int64*)(obj + 0x48);
    return BSResource_LooseFileLocation_CreateAsyncStreamFromNames(value7, string2, string, value, value5, flag);
}

// @f4 0x141b85ff0  bsresource/BSResourceLooseFiles.cpp:660
namespace ns_BSResource_LooseFileAsyncStream_DoGetInfo {
struct LooseFileAsyncStream;

struct LooseFileAsyncStream
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
    void DoGetInfo();
};

void BSResource_LooseFileStreamBase_GetFileInfo(void*);

void LooseFileAsyncStream::DoGetInfo()
{
    BSResource_LooseFileStreamBase_GetFileInfo(&m18);
}
}   // namespace ns_BSResource_LooseFileAsyncStream_DoGetInfo

// @f4 0x141b86000  bsresource/BSResourceLooseFiles.cpp:1183
namespace ns_BSResource_LooseFileStream_DoGetInfo {
struct LooseFileStream;

struct LooseFileStream
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    void DoGetInfo();
};

void BSResource_LooseFileStreamBase_GetFileInfo(void*);

void LooseFileStream::DoGetInfo()
{
    BSResource_LooseFileStreamBase_GetFileInfo(&m10);
}
}   // namespace ns_BSResource_LooseFileStream_DoGetInfo

// @f4 0x141b86010  bsresource/BSResourceLooseFiles.cpp:1187
namespace ns_BSResource_LooseFileStream_DoGetKey {
namespace BSResource {

// Loose-file backed resource stream.  // src: RTTI
class LooseFileStream {
public:
    virtual ~LooseFileStream();

    uint64_t DoGetKey();

    uint32_t unk08;
    uint32_t unk0C;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
    uint32_t unk2C;
    uint64_t unk30;
    uint32_t unk38;
};

// Virtual function slot 3: promotes the cached dword into the high half of a
// 64-bit result.
uint64_t LooseFileStream::DoGetKey()
{
    return (uint64_t)unk38 << 32;
}

}
}   // namespace ns_BSResource_LooseFileStream_DoGetKey

// @f4 0x141b86020  bsresource/BSResourceLooseFiles.cpp:1167
namespace ns_BSResource_LooseFileStream_DoGetName {
struct OwnerState;

struct BSFixedString {
    char* pData;
    BSFixedString& BSFixedString_operator_shl(const char* str);
};

struct LooseFileStream {
    uint8_t unk00[0x18];
    BSFixedString first;
    BSFixedString second;
    bool DoGetName(BSFixedString& result);
};
void* BSFixedString_QString(OwnerState*);
extern "C" int (*imp_strcpy_s)(char* dest, size_t size, const char* src);
extern "C" int (*imp_strcat_s)(char* dest, size_t size, const char* src);

bool LooseFileStream::DoGetName(BSFixedString& arResult)
{
    if ((BSFixedString_QString(reinterpret_cast<OwnerState*>(&first))) == 0 ||
        (BSFixedString_QString(reinterpret_cast<OwnerState*>(&second))) == 0)
        return false;

    char name[0x104];
    imp_strcpy_s(name, sizeof(name), reinterpret_cast<const char*>(BSFixedString_QString(reinterpret_cast<OwnerState*>(&first))));
    imp_strcat_s(name, sizeof(name), reinterpret_cast<const char*>(BSFixedString_QString(reinterpret_cast<OwnerState*>(&second))));
    arResult.BSFixedString_operator_shl(name);
    return true;
}
}   // namespace ns_BSResource_LooseFileStream_DoGetName

// @f4 0x141b86150  bsresource/BSResourceLooseFiles.cpp:914
namespace ns_BSResource_LooseFileStream_DoOpen {
struct LooseFileStreamBase {
    uint8_t unk00[0x18];
};


struct Info {
    uint8_t unk00[0x08];
    FILETIME modifiedTime;
    uint8_t unk10[0x08];
    uint32_t version;
};

struct StreamId {
    uint32_t version;
    uint8_t unk04[0x04];
};

struct LooseFileStream {
    uint8_t unk000[0x08];
    uint32_t infoVersion;
    uint32_t flags;
    LooseFileStreamBase target;
    BSSystemFile File;
    StreamId PathID;
    FILETIME modifiedTime;
    uint8_t unk048[0x08];
    void* handle;
    uint32_t DoOpen();
};

uint32_t BSResource_LooseFileStreamBase_OpenFile(LooseFileStreamBase* target, bool readOnly, uint32_t mode);
uint32_t BSSystemFile_DoGetInfo(BSSystemFile* file, Info* info);
void BSSystemFileStreamer_ID_dtor(StreamId* id);
void BSSystemFileStreamer_UpdateFileVersion(StreamId* id);
void BSResource_LooseFileStream_CreateBuffer(LooseFileStream* stream);

extern LONG (*imp_CompareFileTime)(const FILETIME*, const FILETIME*);

// src: PC_PDB_2019 0x141b86150
uint32_t LooseFileStream::DoOpen()
{
    uint32_t flagBits = flags;
    uint32_t error = BSResource_LooseFileStreamBase_OpenFile(&target, (flagBits & 1) != 0, 0);
    handle = 0;

    if (error == 0) {
        Info info;
        error = BSSystemFile_DoGetInfo(&File, &info);
        File.uiFlags = (File.uiFlags & 0x80000000) | error;
        if (error == 0) {
            infoVersion = info.version;
            uint32_t idVersion = PathID.version;

            StreamId tempId;
            tempId.version = 0xffffffff;
            BSSystemFileStreamer_ID_dtor(&tempId);

            if (idVersion != 0xffffffff) {
                if (imp_CompareFileTime(&modifiedTime, &info.modifiedTime) != 0) {
                    modifiedTime = info.modifiedTime;
                    BSSystemFileStreamer_UpdateFileVersion(&PathID);
                }
            } else if (flags & 2) {
                BSResource_LooseFileStream_CreateBuffer(this);
            }
        }
    }

    switch (error) {
    case 0: return 0;
    case 1: return 3;
    case 2: return 1;
    case 4: return 2;
    default: return 3;
    }
}
}   // namespace ns_BSResource_LooseFileStream_DoOpen

// @f4 0x141b86250  bsresource/BSResourceLooseFiles.cpp:636
namespace ns_BSResource_LooseFileAsyncStream_DoPrefetchAt {
// The base object with the byte flag at .tls+0x9d8.  src: reasoned name
struct LooseFileAsyncStream {
    char pad00[0x30];  // +0x000
    char sub30[0x70];  // +0x030
    char fieldA0[1];   // +0x0a0
};

// Runs the base read on the stream's sub-object.  src: reasoned name
extern "C" bool BSSystemFileStreamer_RequestAt(void* self, void* destination, void* argument1,
                              void* argument2, uint32_t argument3, void* argument4);

// Handles the failure path.  src: reasoned name
extern "C" void BSSystemFileStreamer_Signal();

// Per-thread state: a flag byte and a counter four bytes later.
// src: reasoned name
extern "C" __declspec(thread) uint8_t BSResource_bEnableSignalOnPrefetch;
extern "C" __declspec(thread) uint32_t BSResource_PrefetchedWhileDisabled;

// Reads into the caller's destination while updating the thread state.
// src: reasoned name (LooseFileAsyncStream, virtual slot 10)
int32_t ReadAsync(LooseFileAsyncStream* self, void* auiBytes, void* auiPos,
                  uint32_t auiPriority)
{
    if (!BSSystemFileStreamer_RequestAt((char*)self + 0x30, (char*)self + 0xa0, auiBytes,
                       auiPos, auiPriority, NULL))
        return 0;

    if (BSResource_bEnableSignalOnPrefetch != 0) {
        BSSystemFileStreamer_Signal();
        return 0;
    }

    ++BSResource_PrefetchedWhileDisabled;
    return 0;
}
}   // namespace ns_BSResource_LooseFileAsyncStream_DoPrefetchAt

// @f4 0x141b862c0  bsresource/BSResourceLooseFiles.cpp:1112
namespace ns_BSResource_LooseFileStream_DoPrefetchAt {
uint64_t BSSystemFileStreamer_RequestAt(uint64_t, uint64_t, uint64_t, uint64_t, uint32_t, uint64_t);
uint64_t BSSystemFileStreamer_Signal();

extern __declspec(thread) uint8_t BSResource_bEnableSignalOnPrefetch;
extern __declspec(thread) uint32_t BSResource_PrefetchedWhileDisabled;

uint32_t BSResource_LooseFileStream_DoPrefetchAt(uint64_t self, uint64_t auiBytes, uint64_t auiOffset, uint64_t auiPriority)
{
    const uint64_t callResult351 = BSSystemFileStreamer_RequestAt((self + 0x28), self + 0x38, auiBytes, auiOffset, static_cast<uint32_t>(auiPriority), 0);
    if (!(static_cast<uint8_t>(callResult351) == 0)) {
        const uint8_t value681 = BSResource_bEnableSignalOnPrefetch;
        if (!(value681 == 0)) {
            BSSystemFileStreamer_Signal();
        } else {
            BSResource_PrefetchedWhileDisabled = (BSResource_PrefetchedWhileDisabled + 1);
        }
    }
    return 0;
}
}   // namespace ns_BSResource_LooseFileStream_DoPrefetchAt

// @f4 0x141b86330  bsresource/BSResourceLooseFiles.cpp:1190
namespace ns_BSResource_LooseFileStream_DoQTaggedPrioritizedReadSupported {
void BSSystemFileStreamer_ID_dtor(int* value);

struct LooseFileStream {
    char unk00[0x38];
    int handle;  // 38
    bool DoQTaggedPrioritizedReadSupported() const;
};

// src: reasoned; true when the object has a handle (BSSystemFileStreamer_ID_dtor runs on a scratch -1 first). Name unknown.
bool LooseFileStream::DoQTaggedPrioritizedReadSupported() const
{
    int handle = this->handle;
    int scratch = -1;
    BSSystemFileStreamer_ID_dtor(&scratch);
    return handle != -1;
}
}   // namespace ns_BSResource_LooseFileStream_DoQTaggedPrioritizedReadSupported

// @f4 0x141b86360  bsresource/BSResourceLooseFiles.cpp:963
namespace ns_BSResource_LooseFileStream_DoRead {
namespace BSResource { namespace { class LooseFileStream; } }

class BSSystemFile {
public:
    enum ErrorCode : int { kSuccess = 0 };
    mutable unsigned int uiFlags;
    void* hFile;
private:
    friend class BSResource::LooseFileStream;
    ErrorCode DoRead(void* apBuffer, uint64_t auiBytes, uint64_t& auiRead) const;
};

namespace BSSystemFileStreamer {
    struct ID {
        unsigned int value;
        ID() : value(~0u) {}
        ~ID();
    };

    BSSystemFile::ErrorCode ReadAt(const BSSystemFile*, const ID&, void*, uint64_t,
        uint64_t, uint64_t&, unsigned int, bool, BSEventFlag*);
}

namespace BSResource {
    // Enumerator names are inferred from the file error mapping.
    enum ErrorCode { kSuccess, kNotExist, kInvalidPath, kFileError };

    namespace { struct LooseFileSBTraits; }
    template <class Traits> class StreamBuffer;
}

BSResource::ErrorCode BSResource_StreamBuffer_BSResource_LooseFileSBTraits_ReadAt(BSResource::StreamBuffer<BSResource::LooseFileSBTraits>*,
    void*, uint64_t, uint64_t, uint64_t&);

namespace BSResource {
namespace {
    // Name inferred from the shared loose-file error mapping.
    inline ErrorCode ConvertErrorCode(BSSystemFile::ErrorCode error)
    {
        switch (error) {
        case 0: return kSuccess;
        case 1: return kFileError;
        case 2: return kNotExist;
        case 4: return kInvalidPath;
        default: return kFileError;
        }
    }

    class LooseFileStream {
    public:
        virtual ErrorCode DoRead(void* apBuffer, uint64_t auiBytes, uint64_t& auiRead) const;

        // Field names inferred from the file operations.
        mutable unsigned int uiSize;
        unsigned int uiFlags;
        BSFixedString prefix;
        BSFixedString directory;
        BSFixedString name;
        BSSystemFile file;
        BSSystemFileStreamer::ID id;
        FILETIME modificationTime;
        void* uiUnknown48; // meaning unknown
        mutable uint64_t uiPosition;
        StreamBuffer<LooseFileSBTraits>* pBuffer;
    };
}
}

// src: PC_PDB_2019 0x141b86360
BSResource::ErrorCode BSResource::LooseFileStream::DoRead(void* apBuffer, uint64_t auiBytes,
    uint64_t& auiRead) const
{
    ErrorCode result;
    if (pBuffer) {
        result = BSResource_StreamBuffer_BSResource_LooseFileSBTraits_ReadAt(pBuffer, apBuffer, uiPosition, auiBytes, auiRead);
    } else {
        unsigned int streamID = id.value;
        unsigned int invalidID = BSSystemFileStreamer::ID().value;
        result = kSuccess;
        if (streamID != invalidID && BSSystemFileStreamer::ReadAt(&file, id, apBuffer, auiBytes, uiPosition,
                auiRead, 0, true, 0) == BSSystemFile::kSuccess) {
            auiRead = auiRead < auiBytes ? auiRead : auiBytes;
        } else {
            BSSystemFile::ErrorCode error = file.DoRead(apBuffer, auiBytes, auiRead);
            file.uiFlags = (file.uiFlags & 0x80000000u) | error;
            result = ConvertErrorCode(static_cast<BSSystemFile::ErrorCode>(file.uiFlags & 0x3fffffffu));
        }
    }
    uiPosition += auiRead;
    uint64_t position = uiPosition;
    if (position > uiSize)
        uiSize = static_cast<unsigned int>(position);
    return result;
}
}   // namespace ns_BSResource_LooseFileStream_DoRead

// @f4 0x141b864a0  bsresource/BSResourceLooseFiles.cpp:992
namespace ns_BSResource_LooseFileStream_DoReadAt {
class BSStringPool { public: class Entry; };
namespace BSResource { namespace { class LooseFileStream; } }

class BSSystemFile {
public:
    enum ErrorCode { kSuccess };
    mutable unsigned int uiFlags;
    void* hFile;
private:
    friend class BSResource::LooseFileStream;
    ErrorCode DoReadAt(void*, uint64_t, uint64_t, uint64_t&) const;
};

namespace BSSystemFileStreamer {
    struct ID {
        unsigned int uiID;
        ID() : uiID(~0u) {}
        ~ID();
    };

    BSSystemFile::ErrorCode ReadAt(const BSSystemFile*, const ID&, void*, uint64_t,
        uint64_t, uint64_t&, unsigned int, bool, BSEventFlag*);
}

namespace BSResource {
    // Reasoned names: values 1-3 are what system file errors 2, 4 and others map to.
    enum ErrorCode { kSuccess, kMissing, kBadPath, kFailed };
    namespace { struct LooseFileSBTraits; }
    template<class Traits> class StreamBuffer;
    class LooseFileLocation;
}

BSResource::ErrorCode BSResource_StreamBuffer_BSResource_LooseFileSBTraits_ReadAt(BSResource::StreamBuffer<BSResource::LooseFileSBTraits>*,
    void*, uint64_t, uint64_t, uint64_t&);

namespace BSResource {
    class StreamBase {
    public:
        virtual ~StreamBase();
        mutable uint32_t size;
        uint32_t flags;
    };

    class Stream : public StreamBase {
    public:
        virtual ErrorCode DoReadAt(void*, uint64_t, uint64_t, uint64_t&) const;
    };

namespace {
    // Field names inferred from loose file open, clone, seek and read operations.
    struct LooseFileStreamBase {
        BSFixedString prefix;
        BSFixedString directory;
        BSFixedString name;
        BSSystemFile file;
        BSSystemFileStreamer::ID id;
    };

    class LooseFileStream : public Stream, public LooseFileStreamBase {
    public:
        virtual ErrorCode DoReadAt(void* apBuffer, uint64_t auiBytes, uint64_t auiPos, uint64_t& auiRead) const;
        uint64_t uiUnknown40; // meaning unknown
        LooseFileLocation* location;
        uint64_t position;
        StreamBuffer<LooseFileSBTraits>* buffer;
    };
}
}

// src: PC_PDB_2019 0x141b864a0
BSResource::ErrorCode BSResource::LooseFileStream::DoReadAt(void* apBuffer, uint64_t auiBytes,
    uint64_t auiPos, uint64_t& auiRead) const
{
    ErrorCode result;
    if (buffer) {
        result = BSResource_StreamBuffer_BSResource_LooseFileSBTraits_ReadAt(buffer, apBuffer, auiPos, auiBytes, auiRead);
    } else {
        unsigned int streamID = id.uiID;
        unsigned int invalidID = BSSystemFileStreamer::ID().uiID;
        result = kSuccess;
        if (streamID == invalidID || BSSystemFileStreamer::ReadAt(&file, id, apBuffer,
                auiBytes, auiPos, auiRead, 0, true, 0) != BSSystemFile::kSuccess) {
            BSSystemFile::ErrorCode error = file.DoReadAt(apBuffer, auiBytes, auiPos, auiRead);
            file.uiFlags = (file.uiFlags & 0x80000000u) | error;
            error = static_cast<BSSystemFile::ErrorCode>(file.uiFlags & 0x3fffffffu);
            switch (error) {
            case 0: result = kSuccess; break;
            case 1: result = kFailed; break;
            case 2: result = kMissing; break;
            case 4: result = kBadPath; break;
            default: result = kFailed; break;
            }
        }
    }
    uint64_t end = auiPos + auiRead;
    if (end > size)
        size = static_cast<uint32_t>(end);
    return result;
}
}   // namespace ns_BSResource_LooseFileStream_DoReadAt

// @f4 0x141b865e0  bsresource/BSResourceLooseFiles.cpp:1026
namespace ns_BSResource_LooseFileStream_DoSeek {
namespace BSSystemFileStreamer {
    struct ID {
        unsigned int value;
        ID() : value(~0u) {}
        ~ID();
    };
}

namespace BSResource { namespace { class LooseFileStream; } }

class BSSystemFile {
public:
    // Enumerator names inferred from the seek and error mappings.
    enum SeekMode { kBegin, kCurrent, kEnd };
    enum ErrorCode { kSuccess };
    mutable unsigned int uiFlags;
    void* hFile;
private:
    friend class BSResource::LooseFileStream;
    ErrorCode DoSeek(int64_t, SeekMode, uint64_t&) const;
};

namespace BSResource {
    // Enumerator names inferred from the seek and error mappings.
    enum ErrorCode { kSuccess, kNotExist, kInvalidPath, kFileError };
    enum SeekMode { kBegin, kCurrent, kEnd };
    template<class Traits> class StreamBuffer;
    namespace {
        struct LooseFileSBTraits;

        class LooseFileStream {
        public:
            virtual ErrorCode DoSeek(int64_t aiOffset, SeekMode aeWhence, uint64_t& auiPos) const;

            // Field names inferred from the file operations.
            mutable unsigned int uiSize;
            unsigned int uiFlags;
            BSFixedString prefix;
            BSFixedString directory;
            BSFixedString name;
            BSSystemFile file;
            BSSystemFileStreamer::ID id;
            uint64_t uiUnknown40; // meaning unknown
            uint64_t uiUnknown48; // meaning unknown
            mutable uint64_t uiPosition;
            StreamBuffer<LooseFileSBTraits>* pBuffer;
        };
    }
}

// src: PC_PDB_2019 0x141b865e0
BSResource::ErrorCode BSResource::LooseFileStream::DoSeek(int64_t aiOffset, SeekMode aeWhence, uint64_t& auiPos) const
{
    ErrorCode result = kSuccess;
    bool useFile = false;
    if (!pBuffer) {
        unsigned int streamID = id.value;
        unsigned int invalidID = BSSystemFileStreamer::ID().value;
        if (streamID == invalidID)
            useFile = true;
    }
    if (useFile) {
        BSSystemFile::SeekMode mode = BSSystemFile::kCurrent;
        switch (aeWhence) {
        case kBegin: mode = BSSystemFile::kBegin; break;
        case kCurrent: mode = BSSystemFile::kCurrent; break;
        case kEnd: mode = BSSystemFile::kEnd; break;
        }
        BSSystemFile::ErrorCode error = file.DoSeek(aiOffset, mode, uiPosition);
        file.uiFlags = (file.uiFlags & 0x80000000u) | error;
        BSSystemFile::ErrorCode fileError = static_cast<BSSystemFile::ErrorCode>(file.uiFlags & 0x3fffffffu);
        ErrorCode converted;
        switch (fileError) {
        case 0: converted = kSuccess; break;
        case 1: converted = kFileError; break;
        case 2: converted = kNotExist; break;
        case 4: converted = kInvalidPath; break;
        default: converted = kFileError; break;
        }
        result = converted;
    } else {
        int64_t position = uiPosition;
        int64_t size = uiSize;
        switch (aeWhence) {
        case kBegin: position = aiOffset; break;
        case kCurrent: position += aiOffset; break;
        case kEnd: position = size + aiOffset; break;
        }
        if (position < 0)
            position = 0;
        else if (position >= size)
            position = size;
        uiPosition = position;
    }
    auiPos = uiPosition;
    uint64_t position = uiPosition;
    if (position > uiSize)
        uiSize = static_cast<unsigned int>(position);
    return result;
}
}   // namespace ns_BSResource_LooseFileStream_DoSeek

// @f4 0x141b86720  bsresource/BSResourceLooseFiles.cpp:1150
namespace ns_BSResource_LooseFileStream_DoSetEndOfStream {
// src: PC_PDB_2019 0x141b86720

// Stand-in declarations for the types this function needs; include/ does not define them yet.


namespace BSResource
{
namespace
{
class LooseFileSBTraits;
class LooseFileStream;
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
    virtual ErrorCode DoSetEndOfStream() = 0;

    unsigned int uiTotalSize;     // 0x08
};

// A stream over a loose file on disk.
class LooseFileStream : public Stream
{
public:
    virtual ErrorCode DoSetEndOfStream();

    unsigned char pad10[0x18];
    BSSystemFile kFile;           // 0x28
    unsigned char pad38[0x18];
    unsigned int uiPosition;      // 0x50
};

// Ends the file at the current position.
ErrorCode LooseFileStream::DoSetEndOfStream()
{
    BSSystemFile::ErrorCode eError = kFile.DoSetEndOfFile();
    kFile.uiFlags &= 0x80000000;
    kFile.uiFlags |= eError;
    ErrorCode eResult = ConvertError(eError);
    if (eResult == RESOURCE_NONE)
        uiTotalSize = uiPosition;
    return eResult;
}
}
}
}   // namespace ns_BSResource_LooseFileStream_DoSetEndOfStream

// @f4 0x141b867a0  bsresource/BSResourceLooseFiles.cpp:630
namespace ns_BSResource_LooseFileAsyncStream_DoStartPacketAlignedBufferedRead {
struct ReadRequest;
struct ReadCompletion
{
    void* callback;
    void* context;
    void* state;
};

struct FunctorType
{
    void* stream;
};

struct LooseFileAsyncStream
{
    const void* dispatchTable;
    void* source;
    uint32_t uiMinPacketSize;
    uint32_t flags;
    uint64_t Prefix;
    uint64_t DirName;
    void* FileName;
    ReadCompletion File;
    FunctorType Functor;
    uint32_t DoStartPacketAlignedBufferedRead(ReadRequest* request, uint32_t length, uint64_t offset);
};

uint32_t BSResource_LooseFileAsyncBase_StartPacketAlignedBufferedRead(FunctorType* reader, ReadRequest* request, uint32_t length,
                       uint64_t offset, ReadCompletion* completion, uint32_t alignment);

uint32_t LooseFileAsyncStream::DoStartPacketAlignedBufferedRead(ReadRequest* apBuffer, uint32_t auiBytes, uint64_t auiOffset)
{
    return BSResource_LooseFileAsyncBase_StartPacketAlignedBufferedRead(&Functor, apBuffer, auiBytes, auiOffset,
                         &File, uiMinPacketSize);
}
}   // namespace ns_BSResource_LooseFileAsyncStream_DoStartPacketAlignedBufferedRead

// @f4 0x141b867d0  bsresource/BSResourceLooseFiles.cpp:624
namespace ns_BSResource_LooseFileAsyncStream_DoStartRead {
struct BSSystemFile;

struct FunctorType
{
    uint32_t BSResource_LooseFileAsyncBase_StartRead(void* buffer, uint64_t bytes, uint64_t* read, BSSystemFile* request);
};

struct BSSystemFile
{
    uint8_t unk00[0x18];
};

struct LooseFileAsyncStream
{
    uint32_t BSResource_LooseFileAsyncStream_DoStartRead(void* buffer, uint64_t bytes, uint64_t* read);

    uint8_t           unk00[0x30];
    BSSystemFile request; // 0x30
    FunctorType  reader;  // 0x48
};

// Reads through the stream's reader, using the stream's own request block.
uint32_t LooseFileAsyncStream::BSResource_LooseFileAsyncStream_DoStartRead(void* apBuffer, uint64_t auiBytes, uint64_t* auiOffset)
{
    return reader.BSResource_LooseFileAsyncBase_StartRead(apBuffer, auiBytes, auiOffset, &request);
}
}   // namespace ns_BSResource_LooseFileAsyncStream_DoStartRead

// @f4 0x141b867f0  bsresource/BSResourceLooseFiles.cpp:1124
struct Part28_BSResource_LooseFileStream_DoStartTaggedPrioritizedRead { void* a; void* b; };
struct Part38_BSResource_LooseFileStream_DoStartTaggedPrioritizedRead { void* a; };

uint32_t BSSystemFileStreamer_ReadAtAsync(Part28_BSResource_LooseFileStream_DoStartTaggedPrioritizedRead* first, Part38_BSResource_LooseFileStream_DoStartTaggedPrioritizedRead* second, void* a, void* b, void* c,
                       uint32_t d, void* e, void* f, void* g, bool flag, void* zero);

class Holder_BSResource_LooseFileStream_DoStartTaggedPrioritizedRead {
public:
    uint32_t BSResource_LooseFileStream_DoStartTaggedPrioritizedRead(void* a, void* b, void* c, uint32_t d, void* e, void* f, void* g);

    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    Part28_BSResource_LooseFileStream_DoStartTaggedPrioritizedRead part28;
    Part38_BSResource_LooseFileStream_DoStartTaggedPrioritizedRead part38;
};

uint32_t Holder_BSResource_LooseFileStream_DoStartTaggedPrioritizedRead::BSResource_LooseFileStream_DoStartTaggedPrioritizedRead(void* a, void* b, void* c, uint32_t d, void* e, void* f, void* g)
{
    uint32_t result = 8;
    if (!BSSystemFileStreamer_ReadAtAsync(&part28, &part38, a, b, c, d, e, f, g, true, 0))
        result = 0;
    return result;
}

// @f4 0x141b86870  bsresource/BSResourceLooseFiles.cpp:643
namespace ns_BSResource_LooseFileAsyncStream_DoStartWrite {
struct Inner
{
    char unk00[0x68];
    bool flag;
};

struct LooseFileAsyncStream
{
    char unk00[0x30];
    uint32_t File_uiFlags;
    char unk34[0x14];
    Inner Functor;
    uint32_t DoStartWrite(void* apBuffer, void* auiBytes, void* auiOffset);
};

uint32_t BSSystemFile_DoWriteAsync(uint32_t* status, void* arg2, void* arg3, void* arg4, Inner* inner);

uint32_t LooseFileAsyncStream::DoStartWrite(void* apBuffer, void* auiBytes, void* auiOffset)
{
    Inner* inner = &Functor;
    uint32_t* status = &File_uiFlags;
    inner->flag = false;
    uint32_t result = BSSystemFile_DoWriteAsync(status, apBuffer, auiBytes, auiOffset, inner);
    *status &= 0x80000000;
    *status |= result;
    switch (result)
    {
    case 0:
        return 0;
    case 1:
        return 3;
    case 2:
        return 1;
    case 4:
        return 2;
    default:
        return 3;
    }
}
}   // namespace ns_BSResource_LooseFileAsyncStream_DoStartWrite

// @f4 0x141b868d0  bsresource/BSResourceLooseFiles.cpp:648
namespace ns_BSResource_LooseFileAsyncStream_DoTruncate {

// The object being re-evaluated.  src: reasoned name
struct LooseFileAsyncStream {
    char pad00[0x30];
    BSSystemFile File;  // +0x30
    uint32_t DoTruncate();
};

// Re-evaluates the state and returns its new flag word.  src: reasoned name
extern "C" uint32_t BSSystemFile_DoTruncate(BSSystemFile* state);

// Updates the state's flag word and maps the value to its result code.
// src: reasoned name
uint32_t LooseFileAsyncStream::DoTruncate()
{
    uint32_t value = BSSystemFile_DoTruncate(&File);
    File.uiFlags = (File.uiFlags & 0x80000000) | value;

    switch (value)
    {
    case 0:
        return 0;
    case 1:
        return 3;
    case 2:
        return 1;
    case 4:
        return 2;
    default:
        return 3;
    }
}
}   // namespace ns_BSResource_LooseFileAsyncStream_DoTruncate

// @f4 0x141b86920  bsresource/BSResourceLooseFiles.cpp:655
namespace ns_BSResource_LooseFileAsyncStream_DoWait {
struct LooseFileAsyncStream;

struct LooseFileAsyncStream
{
    uint8_t pad0[0x48];
    unsigned char m48; // +0x48
    void DoWait();
};

void BSResource_LooseFileAsyncBase_WaitOperation(void*);

void LooseFileAsyncStream::DoWait()
{
    BSResource_LooseFileAsyncBase_WaitOperation(&m48);
}
}   // namespace ns_BSResource_LooseFileAsyncStream_DoWait

// @f4 0x141b86930  bsresource/BSResourceLooseFiles.cpp:1137
extern "C" bool BSSystemFileStreamer_QEnabled(void* self);
extern "C" void BSSystemFileStreamer_WaitOnSignalCount(void* self, uint32_t a, bool b, void* c);

extern "C" uint32_t BSResource_LooseFileStream_DoWaitTags(void* self, void* a, uint32_t b, void* c)
{
    if (BSSystemFileStreamer_QEnabled(self)) {
        BSSystemFileStreamer_WaitOnSignalCount(a, b, true, c);
        return 0;
    }
    return 8;
}

// @f4 0x141b86990  bsresource/BSResourceLooseFiles.cpp:1091
namespace ns_BSResource_LooseFileStream_DoWrite {
struct LooseFileStream
{
    uint8_t pad0[0x8];
    uint32_t uiTotalSize;
    uint8_t padc[0x1c];
    uint32_t File_uiFlags;
    uint8_t pad2c[0x24];
    uint64_t uiFilePos;
    void* pBuffer;
    uint32_t DoWrite(const void* apBuffer, uint64_t auiBytes, unsigned __int64& auiWrite);
};

extern "C" uint32_t __cdecl BSSystemFile_DoWrite(uint32_t* status);
extern "C" uint32_t __cdecl BSResource_StreamBuffer_BSResource_LooseFileSBTraits_WriteAt(void* writer, const void* buffer, uint64_t bytes, uint64_t count, uint64_t* written);

uint32_t LooseFileStream::DoWrite(const void* apBuffer, uint64_t auiBytes, unsigned __int64& auiWrite)
{
    uint32_t result;
    if (pBuffer != 0)
    {
        result = BSResource_StreamBuffer_BSResource_LooseFileSBTraits_WriteAt(pBuffer, apBuffer, uiFilePos, auiBytes, &auiWrite);
    }
    else
    {
        uint32_t error = BSSystemFile_DoWrite(&File_uiFlags);
        (&File_uiFlags)[0] &= 0x80000000u;
        (&File_uiFlags)[0] |= error;
        int32_t iState = (int32_t)(File_uiFlags & 0x3FFFFFFFu);
        switch (iState)
        {
        case 0:
            result = 0;
            break;
        case 1:
            result = 3;
            break;
        case 2:
            result = 1;
            break;
        case 4:
            result = 2;
            break;
        default:
            result = 3;
            break;
        }
    }
    uiFilePos += auiWrite;
    uint64_t currentOffset = uiFilePos;
    uint32_t limit = uiTotalSize;
    if (currentOffset <= limit)
        return result;
    (&uiTotalSize)[0] = (uint32_t)currentOffset;
    return result;
}
}   // namespace ns_BSResource_LooseFileStream_DoWrite

// @f4 0x141b86a30  bsresource/bsresourcestream.h:430
namespace ns_BSResource_StreamBuffer_BSResource_LooseFileSBTraits_Fill {
class BSSystemFile
{
public:
    enum ErrorCode
    {
        BSSYSTEMFILE_ERROR_NONE = 0,
        BSSYSTEMFILE_ERROR_NOT_EXIST = 1,
        BSSYSTEMFILE_ERROR_INVALID_PATH = 2,
        BSSYSTEMFILE_ERROR_FILE_LOCKED = 4
    };

    // low 31 bits: the last error; the top bit is a separate flag
    unsigned int uiErrorAndFlag;

private:
    friend struct BSSystemFileReader;
    ErrorCode DoRead(void* apBuffer, unsigned __int64 auiBytes, unsigned __int64& auiRead) const;
};

namespace BSResource
{
    enum ErrorCode
    {
        RESOURCE_ERROR_NONE = 0,
        RESOURCE_ERROR_NOT_FOUND = 1,
        RESOURCE_ERROR_INVALID_PATH = 2,
        RESOURCE_ERROR_FILE_ERROR = 3
    };

    namespace
    {
        struct LooseFileSBTraits
        {
            unsigned int uiStreamerID;
        };
    }

    template <class Traits>
    class StreamBuffer : public Traits
    {
    public:
        ErrorCode Fill(void*& apBuffer, unsigned __int64& auiAvailBytes);

        BSSystemFile& rStream;
        unsigned __int64 uiStartPosInStream;
        unsigned __int64 uiEndPosInStream;
        unsigned __int64 uiPosInStream;
        unsigned int uiBufferSize;
        void* pBuffer;
        unsigned int uiFlags;
    };
}

// BSResource::`anonymous namespace'::LooseFileSBTraits::ReadAt
int BSResource_LooseFileSBTraits_ReadAt(BSResource::LooseFileSBTraits* apTraits, BSSystemFile& arStream, void* apBuffer, unsigned int auiBytes,
                  unsigned __int64 auiPos, unsigned __int64& auiRead);

struct BSSystemFileReader
{
    static BSSystemFile::ErrorCode Read(BSSystemFile& arFile, void* apBuffer, unsigned __int64 auiBytes, unsigned __int64& auiRead)
    {
        BSSystemFile::ErrorCode eResult = arFile.DoRead(apBuffer, auiBytes, auiRead);
        arFile.uiErrorAndFlag = (arFile.uiErrorAndFlag & 0x80000000) | eResult;
        return eResult;
    }
};

inline BSResource::ErrorCode ConvertSystemFileError(BSSystemFile::ErrorCode aeError)
{
    switch (aeError)
    {
    case BSSystemFile::BSSYSTEMFILE_ERROR_NONE:
        return BSResource::RESOURCE_ERROR_NONE;
    case BSSystemFile::BSSYSTEMFILE_ERROR_NOT_EXIST:
        return BSResource::RESOURCE_ERROR_FILE_ERROR;
    case BSSystemFile::BSSYSTEMFILE_ERROR_INVALID_PATH:
        return BSResource::RESOURCE_ERROR_NOT_FOUND;
    case BSSystemFile::BSSYSTEMFILE_ERROR_FILE_LOCKED:
        return BSResource::RESOURCE_ERROR_INVALID_PATH;
    default:
        return BSResource::RESOURCE_ERROR_FILE_ERROR;
    }
}

// src: PC_PDB_2019 0x141b86a30
template <>
BSResource::ErrorCode BSResource::StreamBuffer<BSResource::LooseFileSBTraits>::Fill(void*& apBuffer, unsigned __int64& auiAvailBytes)
{
    unsigned __int64 uimoved = 0;
    ErrorCode eResult = (ErrorCode)BSResource_LooseFileSBTraits_ReadAt(this, rStream, pBuffer, uiBufferSize, uiPosInStream, uimoved);
    if (eResult)
    {
        eResult = ConvertSystemFileError(BSSystemFileReader::Read(rStream, pBuffer, uiBufferSize, uimoved));
    }
    auiAvailBytes = (unsigned int)uimoved;
    apBuffer = pBuffer;
    if (uimoved)
    {
        uiStartPosInStream = uiPosInStream;
        uiPosInStream = uiPosInStream + uimoved;
        uiEndPosInStream = uiPosInStream;
    }
    return eResult;
}
}   // namespace ns_BSResource_StreamBuffer_BSResource_LooseFileSBTraits_Fill

// @f4 0x141b86b10  bsresource/bsresourcestream.h:206
namespace ns_BSResource_StreamBuffer_BSResource_LooseFileSBTraits_Flush {
// src: PC_PDB_2019 0x141b86b10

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
    ErrorCode DoWrite(const void* apBuffer, unsigned __int64 auiBytes, unsigned __int64& auiWritten) const;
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

inline ErrorCode LooseFileSBTraits::Write(BSSystemFile& arStream, const void* apBuffer, unsigned __int64 auiBytes,
                                         unsigned __int64& auiWritten)
{
    BSSystemFile::ErrorCode eError = arStream.DoWrite(apBuffer, auiBytes, auiWritten);
    arStream.uiFlags &= 0x80000000;
    arStream.uiFlags |= eError;
    return ConvertError(eError);
}

template <class Traits>
class StreamBuffer : public Traits
{
public:
    ErrorCode Flush();

    BSSystemFile& rStream;                 // 0x08
    unsigned __int64 uiStartPosInStream;   // 0x10
    unsigned __int64 uiEndPosInStream;     // 0x18
    unsigned __int64 uiPosInStream;        // 0x20
    unsigned int uiBufferSize;             // 0x28
    void* pBuffer;                         // 0x30
    unsigned int uiFlags;                  // 0x38: 2 = the buffer holds data to write
};

// Writes the buffered bytes back to the stream.
template <>
ErrorCode StreamBuffer<LooseFileSBTraits>::Flush()
{
    ErrorCode eResult = RESOURCE_INVALID_PARAM;
    if (uiFlags & 2)
    {
        if (uiStartPosInStream < uiPosInStream && uiPosInStream <= uiEndPosInStream)
        {
            unsigned __int64 uiwrite = 0;
            eResult = this->Write(rStream, pBuffer, uiPosInStream - uiStartPosInStream, uiwrite);
        }
        else
        {
            eResult = RESOURCE_NONE;
        }
    }
    return eResult;
}
}
}
}   // namespace ns_BSResource_StreamBuffer_BSResource_LooseFileSBTraits_Flush

// @f4 0x141b86de0  bsresource/bsresourcestream.h:287
namespace ns_BSResource_StreamBuffer_BSResource_LooseFileSBTraits_LockAtRead {
namespace BSResource {
    namespace { struct LooseFileSBTraits; }
    template<class Traits> struct StreamBuffer;
}

class BSSystemFile {
public:
    enum ErrorCode { kOK };  // values guessed
    unsigned int uiFlags;
private:
    template<class Traits> friend struct BSResource::StreamBuffer;
    ErrorCode DoRead(void*, uint64_t, uint64_t&) const;
};

namespace BSSystemFileStreamer {
    struct ID { unsigned int uiID; };
}

namespace BSResource {
    enum ErrorCode { kOK, kError1, kError2, kError3 };  // value names guessed
    namespace {
        struct LooseFileSBTraits { BSSystemFileStreamer::ID streamID; };  // field name guessed
    }

    template<class Traits>
    struct StreamBuffer : Traits {
        BSSystemFile& rStream;
        uint64_t uiStartPosInStream;
        uint64_t uiEndPosInStream;
        uint64_t uiPosInStream;
        unsigned int uiBufferSize;
        void* pBuffer;
        unsigned int uiFlags;

        ErrorCode LockAtRead(void*& apBuffer, uint64_t& auiAvailBytes, uint64_t auiPosition);
    };
}

BSResource::ErrorCode BSResource_LooseFileSBTraits_ReadAt(const BSSystemFileStreamer::ID&, BSSystemFile&, void*, uint64_t, uint64_t, uint64_t&);
BSResource::ErrorCode BSResource_LooseFileSBTraits_MovePosition(BSSystemFile&, int64_t, uint64_t&);

namespace BSResource {
// src: PC_PDB_2019 0x141b86de0
template<>
ErrorCode StreamBuffer<LooseFileSBTraits>::LockAtRead(void*& apBuffer, uint64_t& auiAvailBytes, uint64_t auiPosition)
{
    uiFlags |= 1;
    ErrorCode result = kOK;
    if (uiEndPosInStream == uiStartPosInStream || auiPosition < uiStartPosInStream || auiPosition >= uiEndPosInStream) {
        uint64_t aligned = auiPosition - auiPosition % uiBufferSize;
        if (aligned < uiStartPosInStream || aligned >= uiEndPosInStream) {
            uint64_t uimoved = 0;
            result = BSResource_LooseFileSBTraits_ReadAt(streamID, rStream, pBuffer, uiBufferSize, aligned, uimoved);
            if (result == kOK) {
                if (uimoved) {
                    uiStartPosInStream = aligned;
                    uiPosInStream = aligned + uimoved;
                    uiEndPosInStream = uiPosInStream;
                }
            } else {
                int64_t delta = aligned - uiPosInStream;
                if (delta) {
                    result = BSResource_LooseFileSBTraits_MovePosition(rStream, delta, uiPosInStream);
                    if (result != kOK)
                        return result;
                }
                BSSystemFile& file = rStream;
                BSSystemFile::ErrorCode error = file.DoRead(pBuffer, uiBufferSize, uimoved);
                file.uiFlags = (file.uiFlags & 0x80000000u) | error;
                switch (error) {
                case 0: result = kOK; break;
                case 1: result = kError3; break;
                case 2: result = kError1; break;
                case 4: result = kError2; break;
                default: result = kError3; break;
                }
                if (uimoved) {
                    uiStartPosInStream = uiPosInStream;
                    uiPosInStream += uimoved;
                    uiEndPosInStream = uiPosInStream;
                }
            }
        }
    }
    if (result == kOK) {
        if (uiStartPosInStream < uiEndPosInStream && uiStartPosInStream <= auiPosition && auiPosition < uiEndPosInStream) {
            apBuffer = static_cast<char*>(pBuffer) + (auiPosition - uiStartPosInStream);
            auiAvailBytes = uiEndPosInStream - auiPosition;
        } else {
            auiAvailBytes = 0;
        }
    }
    return result;
}
}
}   // namespace ns_BSResource_StreamBuffer_BSResource_LooseFileSBTraits_LockAtRead

// @f4 0x141b86f80  bsresource/bsresourcestream.h:355
namespace ns_BSResource_StreamBuffer_BSResource_LooseFileSBTraits_LockAtWrite {
typedef unsigned __int64 FilePosition;
struct BSSystemFile {
  unsigned state;
  void *file;
};
enum BufferResult { Success, FileNotFound, InvalidPath, FileError };
extern int BSSystemFile_DoWrite(BSSystemFile *, const void *, FilePosition,
                         FilePosition &);
extern int BSSystemFile_DoSeek(BSSystemFile *, __int64, unsigned, FilePosition &);
extern int BSSystemFile_DoRead(BSSystemFile *, void *, FilePosition, FilePosition &);
struct BufferedFile {
  void *methods;
  BSSystemFile *file;
  FilePosition start, end, position;
  unsigned capacity;
  char *buffer;
  unsigned flags;
};
extern BufferResult BSResource_LooseFileSBTraits_ReadAt(BufferedFile *, BSSystemFile *, char *,
                                  unsigned, FilePosition, FilePosition &);
inline BufferResult recordStatus(BSSystemFile *file, int code) {
  file->state = (file->state & 0x80000000u) | code;
  BufferResult result;
  switch (code) {
  case 0:
    result = Success;
    break;
  case 2:
    result = FileNotFound;
    break;
  case 4:
    result = InvalidPath;
    break;
  case 1:
    result = FileError;
    break;
  default:
    result = FileError;
    break;
  }
  return result;
}
BufferResult BSResource_StreamBuffer_BSResource_LooseFileSBTraits_LockAtWrite(BufferedFile *stream, char *&apBuffer,
                           FilePosition &auiAvailBytes, FilePosition requested) {
  BufferResult result = Success;
  stream->flags |= 1;
  if (requested < stream->start || stream->end <= requested) {
    if (stream->start < stream->position && stream->position <= stream->end) {
      FilePosition written = 0;
      BSSystemFile *file = stream->file;
      result = recordStatus(
          file, BSSystemFile_DoWrite(file, stream->buffer,
                              stream->position - stream->start, written));
    }
    if (result == Success) {
      if (requested != stream->end) {
        FilePosition within = requested % stream->capacity;
        FilePosition aligned = requested - within;
        __int64 distance = aligned - stream->position;
        if (distance) {
          BSSystemFile *file = stream->file;
          result = recordStatus(
              file, BSSystemFile_DoSeek(file, distance, 1, stream->position));
          if (result == Success && within) {
            FilePosition bytes = 0;
            result = BSResource_LooseFileSBTraits_ReadAt(stream, stream->file, stream->buffer,
                                   stream->capacity, stream->position, bytes);
            if (result != Success) {
              file = stream->file;
              result =
                  recordStatus(file, BSSystemFile_DoRead(file, stream->buffer,
                                                   stream->capacity, bytes));
              if (result == Success && bytes) {
                file = stream->file;
                result = recordStatus(
                    file, BSSystemFile_DoSeek(file, -static_cast<__int64>(bytes), ::BSSystemFile::SM_CUR,
                                        aligned));
              }
            }
          }
          stream->start = aligned;
          stream->end = aligned + stream->capacity;
          stream->position = requested;
        }
      } else {
        stream->start = stream->position;
        stream->end = stream->start + stream->capacity;
      }
    }
  }
  if (result == Success) {
    if (stream->start < stream->end && stream->start <= requested &&
        requested < stream->end) {
      apBuffer = stream->buffer + (requested - stream->start);
      auiAvailBytes = stream->end - requested;
    } else
      auiAvailBytes = 0;
  }
  return result;
}
}   // namespace ns_BSResource_StreamBuffer_BSResource_LooseFileSBTraits_LockAtWrite

// @f4 0x141b87220  bsresource/BSResourceLooseFiles.cpp:224
namespace ns_BSResource_LooseFileSBTraits_MovePosition {

uint32_t BSSystemFile_DoSeek(BSSystemFile* object, void* source, uint32_t flag, void* context);

uint32_t BSResource_LooseFileSBTraits_MovePosition(BSSystemFile& arStream, void* aiOffset, void* auiPos)
{
    uint32_t result = BSSystemFile_DoSeek(&arStream, aiOffset, BSSystemFile::SM_CUR, auiPos);
    arStream.uiFlags &= 0x80000000;
    arStream.uiFlags |= result;
    switch (result)
    {
    case 0:
        return 0;
    case 1:
        return 3;
    case 2:
        return 1;
    case 4:
        return 2;
    default:
        return 3;
    }
}
}   // namespace ns_BSResource_LooseFileSBTraits_MovePosition

// @f4 0x141b87410  bsresource/BSResourceLooseFiles.cpp:434
namespace ns_BSResource_LooseFileAsyncBase_PrefetchAt {
struct RequestQueue;
struct RequestContext;
struct RequestSource;
struct RequestTarget;
struct RequestOptions;

bool BSSystemFileStreamer_RequestAt(RequestContext* context, RequestQueue* queue, RequestSource* source,
                   RequestTarget* target, uint32_t flags, const RequestOptions* options);
void BSSystemFileStreamer_Signal();

extern __declspec(thread) bool BSResource_bEnableSignalOnPrefetch;
extern __declspec(thread) uint32_t BSResource_PrefetchedWhileDisabled;

struct LooseFileAsyncBase
{
    unsigned char ownerState[0x58];
    RequestQueue* queueStorage;

    uint32_t BSResource_LooseFileAsyncBase_PrefetchAt(RequestSource* source, RequestTarget* target, uint32_t flags,
                           RequestContext* context);
};

uint32_t LooseFileAsyncBase::BSResource_LooseFileAsyncBase_PrefetchAt(RequestSource* auiBytes, RequestTarget* auiOffset, uint32_t auiPriority,
                                    RequestContext* arFile)
{
    RequestQueue* queue = reinterpret_cast<RequestQueue*>(&queueStorage);
    if (BSSystemFileStreamer_RequestAt(arFile, queue, auiBytes, auiOffset, auiPriority, 0))
    {
        if (BSResource_bEnableSignalOnPrefetch)
        {
            BSSystemFileStreamer_Signal();
            return 0;
        }
        ++BSResource_PrefetchedWhileDisabled;
    }
    return 0;
}
}   // namespace ns_BSResource_LooseFileAsyncBase_PrefetchAt

// @f4 0x141b874f0  bsresource/BSResourceLooseFiles.cpp:755
namespace ns_BSResource_LooseFileStream_QUsingFileStreamer {
struct LooseFileStream
{
	char pad[0x38];
	int32_t PathID;     // 0x38
    bool QUsingFileStreamer();
};

void BSSystemFileStreamer_ID_dtor(int32_t* value);

bool LooseFileStream::QUsingFileStreamer()
{
	int32_t id = PathID;
	int32_t scratch = -1;
	BSSystemFileStreamer_ID_dtor(&scratch);
	return id != -1;
}
}   // namespace ns_BSResource_LooseFileStream_QUsingFileStreamer

// @f4 0x141b87530  bsresource/BSResourceLooseFiles.cpp:208
namespace ns_BSResource_LooseFileSBTraits_Read {

uint32_t BSSystemFile_DoRead();

uint32_t BSResource_LooseFileSBTraits_Read(BSSystemFile* arStream)
{
    uint32_t result = BSSystemFile_DoRead();
    arStream->uiFlags &= 0x80000000;
    arStream->uiFlags |= result;
    switch (result)
    {
    case 0:
        return 0;
    case 1:
        return 3;
    case 2:
        return 1;
    case 4:
        return 2;
    default:
        return 3;
    }
}
}   // namespace ns_BSResource_LooseFileSBTraits_Read

// @f4 0x141b87580  bsresource/bsresourcestream.h:462
namespace ns_BSResource_StreamBuffer_BSResource_LooseFileSBTraits_ReadAt {
namespace BSSystemFileStreamer {
struct ID {
    unsigned int uiID;
};
}

namespace BSResource {
namespace {
struct LooseFileSBTraits;
}
}

class BSSystemFile {
public:
    enum ErrorCode : int {};

private:
    friend struct BSResource::LooseFileSBTraits;

    ErrorCode DoRead(void* apBuffer, uint64_t auiBytes, uint64_t& auiRead) const;

    unsigned int uiFlags;
};

namespace BSResource {
enum ErrorCode : int {};

namespace {
struct LooseFileSBTraits {
    BSSystemFileStreamer::ID uiUnknown00;  // meaning unknown

    ErrorCode ReadAt(BSSystemFile& arStream, void* apBuffer, uint64_t auiBytes, uint64_t auiPos, uint64_t& auiRead);

    // @f4-second-body 0x141b87530
    static ErrorCode Read(BSSystemFile& arStream, void* apBuffer, uint64_t auiBytes, uint64_t& auiRead)
    {
        const BSSystemFile::ErrorCode fileResult = arStream.DoRead(apBuffer, auiBytes, auiRead);
        arStream.uiFlags = (arStream.uiFlags & 0x80000000u) | fileResult;
        ErrorCode result;
        switch (fileResult) {
        case 0: result = static_cast<ErrorCode>(0); break;
        case 1: result = static_cast<ErrorCode>(3); break;
        case 2: result = static_cast<ErrorCode>(1); break;
        case 4: result = static_cast<ErrorCode>(2); break;
        default: result = static_cast<ErrorCode>(3); break;
        }
        return result;
    }
};
}

template<class Traits>
struct StreamBuffer : Traits {
    BSSystemFile& rStream;
    uint64_t uiStartPosInStream;
    uint64_t uiEndPosInStream;
    uint64_t uiPosInStream;
    unsigned int uiBufferSize;
    void* pBuffer;
    unsigned int uiFlags;

    ErrorCode Fill(void*& apBuffer, uint64_t& auiBytes);
    ErrorCode LockAtRead(void*& apBuffer, uint64_t& auiAvailBytes, uint64_t auiPosition);
    ErrorCode ReadAt(void* apBuffer, uint64_t auiPosition, uint64_t auiBytes, uint64_t& auiRead);
};

// @f4-second-body 0x141b86a30
template<class Traits>
inline ErrorCode StreamBuffer<Traits>::Fill(void*& apBuffer, uint64_t& auiBytes)
{
    uint64_t bytesRead = 0;
    ErrorCode result = Traits::ReadAt(rStream, pBuffer, uiBufferSize, uiPosInStream, bytesRead);
    if (result)
        result = Traits::Read(rStream, pBuffer, uiBufferSize, bytesRead);
    auiBytes = static_cast<unsigned int>(bytesRead);
    apBuffer = pBuffer;
    if (bytesRead) {
        uiStartPosInStream = uiPosInStream;
        uiPosInStream += bytesRead;
        uiEndPosInStream = uiPosInStream;
    }
    return result;
}

// src: PC_PDB_2019 0x141b87580
template<>
ErrorCode StreamBuffer<LooseFileSBTraits>::ReadAt(void* apBuffer, uint64_t auiPosition, uint64_t auiBytes, uint64_t& auiRead)
{
    ErrorCode result = static_cast<ErrorCode>(0);
    if (!uiBufferSize) {
        auiRead = 0;
    } else {
        uint64_t bytesRead = 0;
        uint64_t uiread = 0;
        uint64_t uiavail;
        void* source;
        {
            uint64_t available = 0;
            source = 0;
            result = LockAtRead(source, available, auiPosition);
            uiavail = available;
        }
        uiread = uiavail < auiBytes ? uiavail : auiBytes;
        if (!result) {
            void* psrc = source;
            do {
                if (!uiread || !auiBytes)
                    break;

                if (uiavail) {
                    memcpy_s(apBuffer, static_cast<unsigned int>(auiBytes), psrc, uiread);
                    apBuffer = static_cast<char*>(apBuffer) + uiread;
                    bytesRead += uiread;
                    auiBytes -= uiread;
                    uiavail = 0;
                } else if (auiBytes >= uiBufferSize) {
                    const uint64_t directBytes = auiBytes - auiBytes % uiBufferSize;
                    result = LooseFileSBTraits::ReadAt(rStream, apBuffer, directBytes, uiPosInStream, uiread);
                    if (result)
                        result = LooseFileSBTraits::Read(rStream, apBuffer, directBytes, uiread);
                    uiPosInStream += uiread;
                    apBuffer = static_cast<char*>(apBuffer) + uiread;
                    bytesRead += uiread;
                    auiBytes -= uiread;
                } else {
                    result = Fill(psrc, uiavail);
                    uiread = uiavail < auiBytes ? uiavail : auiBytes;
                }
            } while (!result);
        }

        uiFlags &= ~1u;
        auiRead = bytesRead;
    }

    return result;
}
}
}   // namespace ns_BSResource_StreamBuffer_BSResource_LooseFileSBTraits_ReadAt

// @f4 0x141b87910  bssystem/BSSystemFile.h:135
extern "C" {

    int32_t BSSystemFile_DoSetEndOfFile();
}

void BSSystemFile_SetEndOfFile(int32_t* out_val) {
    int32_t result = BSSystemFile_DoSetEndOfFile();


    out_val[0] &= 0x80000000;


    out_val[0] |= result;
}

// @f4 0x141b87930  bsresource/BSResourceLooseFiles.cpp:401
namespace ns_BSResource_LooseFileAsyncBase_StartPacketAlignedBufferedRead {
// src: PC_PDB_2019 0x141b87930 (LooseFileAsyncBase::StartPacketAlignedBufferedRead in BSResource/BSResourceLooseFiles.cpp)

// Stand-in declarations for the types this function needs; include/ does not define them yet.

namespace BSResource
{
enum ErrorCode
{
    RESOURCE_NONE = 0,
    RESOURCE_NOT_EXIST = 1,
    RESOURCE_INVALID_PATH = 2,
    RESOURCE_FILE_ERROR = 3,
    RESOURCE_INVALID_TYPE = 4,
    RESOURCE_MEMORY_ERROR = 5
};

namespace AsyncStream
{
// src: PC_PDB_2019 (BSResource::AsyncStream::PacketAlignedBuffer)
struct PacketAlignedBuffer
{
    unsigned __int64 uiResultOffset;   // 0x00
    unsigned int uiBufferSize;         // 0x08
    void* pPacketBuffer;               // 0x10
    unsigned int uiDataRequestSize;    // 0x18
    unsigned int uiDataSize;           // 0x1c
    void* pDataStart;                  // 0x20
};
}

namespace
{
// The asynchronous reads of a loose file.
class LooseFileAsyncBase
{
public:
    ErrorCode StartRead(void* apBuffer, unsigned __int64 auiBytes, unsigned __int64 auiOffset, const BSSystemFile& arFile) const;
    ErrorCode StartPacketAlignedBufferedRead(AsyncStream::PacketAlignedBuffer* apBuffer, unsigned __int64 auiBytes,
                                             unsigned __int64 auiOffset, const BSSystemFile& arFile,
                                             unsigned int auiMinPacketSize) const;

    unsigned char pad00[0x60];
    mutable AsyncStream::PacketAlignedBuffer* pPendingBuffer;   // 0x60
};

// Starts a read of whole packets that covers the requested bytes, into the buffer's packet buffer.
ErrorCode LooseFileAsyncBase::StartPacketAlignedBufferedRead(AsyncStream::PacketAlignedBuffer* apBuffer, unsigned __int64 auiBytes,
                                                             unsigned __int64 auiOffset, const BSSystemFile& arFile,
                                                             unsigned int auiMinPacketSize) const
{
    unsigned __int64 uiPacketMask = auiMinPacketSize - 1ui64;
    apBuffer->uiDataRequestSize = (unsigned int)auiBytes;
    unsigned __int64 uiLead = auiOffset & uiPacketMask;
    unsigned __int64 uiReadOffset = auiOffset - uiLead;
    unsigned __int64 uiReadSize = (uiLead + uiPacketMask + auiBytes) & (0 - (unsigned __int64)auiMinPacketSize);
    apBuffer->uiResultOffset = uiReadOffset;
    apBuffer->uiDataSize = 0;
    ErrorCode eResult = RESOURCE_MEMORY_ERROR;
    if (apBuffer->uiBufferSize >= uiReadSize)
    {
        apBuffer->pDataStart = (char*)apBuffer->pPacketBuffer + uiLead;
        eResult = StartRead(apBuffer->pPacketBuffer, uiReadSize, uiReadOffset, arFile);
        pPendingBuffer = apBuffer;
    }
    else
    {
        pPendingBuffer = 0;
    }
    return eResult;
}
}
}
}   // namespace ns_BSResource_LooseFileAsyncBase_StartPacketAlignedBufferedRead

// @f4 0x141b879c0  bsresource/BSResourceLooseFiles.cpp:381
namespace ns_BSResource_LooseFileAsyncBase_StartRead {
// src: PC_PDB_2019 0x141b879c0 (BSResource/BSResourceLooseFiles.cpp)

// Called back when an asynchronous read of a BSSystemFile completes.  src: PC_PDB_2019 (mangled DoReadAsync)
class BSSystemFileAsyncFunctor
{
public:
    virtual ~BSSystemFileAsyncFunctor();
};

// src: PC_PDB_2019 (layout from the pack)
class BSSystemFile
{
public:
    enum ErrorCode
    {
        kErrorNone = 0,
        kErrorNotExist = 1,
        kErrorInvalidPath = 2,
        kErrorFileError = 3,
        kErrorInvalidType = 4
    };

    ErrorCode ReadAsync(void* apBuffer, unsigned __int64 auiBytes, unsigned __int64 auiOffset, BSSystemFileAsyncFunctor& arFunctor) const
    {
        ErrorCode eResult = DoReadAsync(apBuffer, auiBytes, auiOffset, arFunctor);
        uiFlags &= 0x80000000;
        uiFlags |= eResult;
        return eResult;
    }

private:
    ErrorCode DoReadAsync(void* apBuffer, unsigned __int64 auiBytes, unsigned __int64 auiOffset, BSSystemFileAsyncFunctor& arFunctor) const;

public:
    mutable unsigned int uiFlags;   // 00
    void* hFile;                    // 08
};

// src: PC_PDB_2019 (mangled names of ReadAtAsync / AsyncParams::Reset)
namespace BSSystemFileStreamer
{
    struct ID
    {
        unsigned int uiValue;
    };

    struct AsyncParams
    {
        AsyncParams& Reset(unsigned int auiPriority, bool abHighPriority);

        char unk00[0x20];
    };

    BSSystemFile::ErrorCode ReadAtAsync(const BSSystemFile* apFile, const ID& arID, void* apBuffer, unsigned __int64 auiBytes,
                                        unsigned __int64 auiOffset, AsyncParams& arParams);
}

namespace BSResource
{
    enum ErrorCode
    {
        RC_OK = 0,
        RC_INVALID_PATH = 1,
        RC_INVALID_TYPE = 2,
        RC_FILE_ERROR = 3
    };

    namespace
    {
        // src: PC_PDB_2019 (class name from the symbol)
        class LooseFileAsyncBase : public BSSystemFileAsyncFunctor
        {
        public:
            ErrorCode StartRead(void* apBuffer, unsigned __int64 auiBytes, unsigned __int64 auiOffset, const BSSystemFile& arFile) const;

            char unk08[0x38 - 0x08];
            mutable BSSystemFileStreamer::AsyncParams kParams;   // 38
            BSSystemFileStreamer::ID kStreamerID;                // 58
            char unk5c[0x68 - 0x5c];
            mutable bool bStreamed;                              // 68
        };

        // Maps a BSSystemFile error onto a BSResource one.
        inline ErrorCode ConvertError(BSSystemFile::ErrorCode aeError)
        {
            switch (aeError)
            {
            case BSSystemFile::kErrorNone:
                return RC_OK;
            case BSSystemFile::kErrorNotExist:
                return RC_FILE_ERROR;
            case BSSystemFile::kErrorInvalidPath:
                return RC_INVALID_PATH;
            case BSSystemFile::kErrorInvalidType:
                return RC_INVALID_TYPE;
            default:
                return RC_FILE_ERROR;
            }
        }

        // Starts the read through the file streamer; if the streamer refuses it, reads the file asynchronously itself.
        ErrorCode LooseFileAsyncBase::StartRead(void* apBuffer, unsigned __int64 auiBytes, unsigned __int64 auiOffset, const BSSystemFile& arFile) const
        {
            BSSystemFile::ErrorCode eError = BSSystemFileStreamer::ReadAtAsync(&arFile, kStreamerID, apBuffer, auiBytes, auiOffset, kParams.Reset(0, true));
            if (eError == BSSystemFile::kErrorNone)
            {
                bStreamed = true;
            }
            else
            {
                eError = arFile.ReadAsync(apBuffer, auiBytes, auiOffset, const_cast<LooseFileAsyncBase&>(*this));
                bStreamed = false;
            }
            return ConvertError(eError);
        }
    }
}
}   // namespace ns_BSResource_LooseFileAsyncBase_StartRead

// @f4 0x141b87a90  bsresource/BSResourceLooseFiles.cpp:445
namespace ns_BSResource_LooseFileAsyncBase_StartWrite {
uint32_t BSSystemFile_DoWriteAsync(uint32_t* state, void* a, void* b, void* c, void* owner);

// src: reasoned
struct LooseFileAsyncBase
{
    int32_t BSResource_LooseFileAsyncBase_StartWrite(void* a, void* b, void* c, uint32_t* state);

    uint8_t unk00[0x68];
    bool    done; // 0x68
};

// Runs the step, keeps its result in the low 31 bits of the state, and maps it to a status code.
int32_t LooseFileAsyncBase::BSResource_LooseFileAsyncBase_StartWrite(void* apBuffer, void* auiBytes, void* auiOffset, uint32_t* arFile)
{
    done = false;
    uint32_t result = BSSystemFile_DoWriteAsync(arFile, apBuffer, auiBytes, auiOffset, this);
    *arFile = (*arFile & 0x80000000) | result;
    switch (result)
    {
    case 0:
        return 0;
    case 1:
        return 3;
    case 2:
        return 1;
    case 4:
        return 2;
    default:
        return 3;
    }
}
}   // namespace ns_BSResource_LooseFileAsyncBase_StartWrite

// @f4 0x141b87af0  bsresource/BSResourceLooseFiles.cpp:93
extern "C" char BSResource_QPathSeparator();

void BSResource_TranslatedPath_TranslatePath(const char* src, char* dst, const char** outStart, const char** outEnd)
{
    const char* start = src;
    const char* cur = src;
    int c;
    while ((c = *cur) != 0) {
        if (c == 0x2f || c == 0x5c) {
            ++cur;
            start = cur;
            *dst++ = BSResource_QPathSeparator();
        } else {
            *dst++ = (char)c;
            ++cur;
        }
    }
    *dst = 0;
    *outStart = start;
    *outEnd = cur;
}

// @f4 0x141b87b70  bssystem/BSSystemFile.h:148
extern "C" {

    int32_t BSSystemFile_DoTruncate();
}

void BSSystemFile_Truncate(int32_t* out_val) {
    int32_t result = BSSystemFile_DoTruncate();


    out_val[0] &= 0x80000000;


    out_val[0] |= result;
}

// @f4 0x141b87b90  bsresource/BSResourceLooseFiles.cpp:451
namespace ns_BSResource_LooseFileAsyncBase_Truncate {
// BSResource_LooseFileAsyncBase_Truncate: 78 bytes.
// src: PC_PDB_2019 0x141b87b90
// BSResource::`anonymous namespace'::LooseFileAsyncBase::Truncate
// Declaration: BSResource::ErrorCode Truncate(unsigned __int64 auiBytes, BSSystemFile const& arFile) const

namespace BSResource {

enum ErrorCode {
    kError_None = 0,
    kError_FileNotFound = 1,
    kError_PathNotFound = 2,
    kError_Generic = 3,
    kError_Unknown = 4
};

namespace LooseFileDetail {
class LooseFileAsyncBase;
}

} // namespace BSResource

class BSSystemFile;

namespace BSResource {
namespace LooseFileDetail {

class LooseFileAsyncBase {
public:
    ErrorCode Truncate(unsigned __int64 auiBytes, const BSSystemFile& arFile) const;
};

} // namespace LooseFileDetail
} // namespace BSResource

// Minimal stand-in for the PDB type (uiFlags at +0, hFile at +8).
class BSSystemFile {
    enum ErrorCode {
        kTruncateOk = 0,
        kTruncateNotFound = 1,
        kTruncateDenied = 2,
        kTruncateBadPath = 4
    };

    ErrorCode DoTruncate(unsigned __int64) const;

    friend class BSResource::LooseFileDetail::LooseFileAsyncBase;

public:
    unsigned int uiFlags;
    void* hFile;
};

// src: PC_PDB_2019 0x141b87b90
BSResource::ErrorCode BSResource::LooseFileDetail::LooseFileAsyncBase::Truncate(unsigned __int64 auiBytes, const BSSystemFile& arFile) const
{
    BSSystemFile::ErrorCode eErr = arFile.DoTruncate(auiBytes);

    const_cast<BSSystemFile&>(arFile).uiFlags &= 0x80000000u;
    const_cast<BSSystemFile&>(arFile).uiFlags |= static_cast<unsigned int>(eErr);

    switch (eErr) {
    case BSSystemFile::kTruncateOk:
        return BSResource::kError_None;
    case BSSystemFile::kTruncateNotFound:
        return BSResource::kError_Generic;
    case BSSystemFile::kTruncateDenied:
        return BSResource::kError_FileNotFound;
    case BSSystemFile::kTruncateBadPath:
        return BSResource::kError_PathNotFound;
    default:
        return BSResource::kError_Generic;
    }
}
}   // namespace ns_BSResource_LooseFileAsyncBase_Truncate

// @f4 0x141b87c20  bsresource/BSResourceLooseFiles.cpp:343
uint64_t BSSystemFileAsyncFunctor_Wait(uint64_t, uint32_t);

uint64_t BSResource_LooseFileAsyncBase_FunctorType_Wait(uint64_t self, uint64_t auiTransferred, uint64_t abBlock)
{
    const uint64_t callResult1 = BSSystemFileAsyncFunctor_Wait(self, static_cast<uint32_t>(static_cast<uint8_t>(abBlock)));
    if (!(static_cast<uint8_t>(callResult1) == 0)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self + 0x30);
        *reinterpret_cast<uint64_t*>(auiTransferred) = value2;
        return callResult1;
    }
    *reinterpret_cast<uint64_t*>(auiTransferred) = 0;
    return callResult1;
}

// @f4 0x141b87c70  bsresource/BSResourceLooseFiles.cpp:459
namespace ns_BSResource_LooseFileAsyncBase_WaitOperation {
// src: PC_PDB_2019 0x141b87c70 (LooseFileAsyncBase::WaitOperation in BSResource/BSResourceLooseFiles.cpp)

// Stand-in declarations for the types this function needs; include/ does not define them yet.

class BSEventFlag;

// src: PC_PDB_2019 (BSSystemFileAsyncFunctor)
class BSSystemFileAsyncFunctor
{
public:
    virtual ~BSSystemFileAsyncFunctor();
    bool Wait(bool abBlock);

    volatile unsigned int uiState;     // 0x08
    unsigned int uiRequestingThread;   // 0x0c
    unsigned char Data[32];            // 0x10
};

namespace BSSystemFileStreamer
{
// src: PC_PDB_2019 (BSSystemFileStreamer::AsyncParams)
struct AsyncParams
{
    void Wait();   // the blocking wait (its symbol name is not known)
    bool IsDone() const { unsigned int uiWanted = uiSignalsToWait; return uiSignal == uiWanted; }

    BSEventFlag* pEventFlag;           // 0x00
    unsigned __int64 uiRead;           // 0x08
    volatile unsigned int uiSignal;    // 0x10
    unsigned int uiPriority;           // 0x14
    unsigned int uiSignalsToWait;      // 0x18
    bool bCache;                       // 0x1c
};

// src: PC_PDB_2019 (BSSystemFileStreamer::ID)
struct ID
{
    unsigned int uiID;
};
}

namespace BSResource
{
enum ErrorCode
{
    RESOURCE_NONE = 0,
    RESOURCE_BUSY = 6
};

namespace AsyncStream
{
// src: PC_PDB_2019 (BSResource::AsyncStream::PacketAlignedBuffer)
struct PacketAlignedBuffer
{
    unsigned __int64 uiResultOffset;   // 0x00
    unsigned int uiBufferSize;         // 0x08
    void* pPacketBuffer;               // 0x10
    unsigned int uiDataRequestSize;    // 0x18
    unsigned int uiDataSize;           // 0x1c
    void* pDataStart;                  // 0x20
};
}

namespace
{
// The asynchronous reads of a loose file, through the file streamer or a plain async functor.
class LooseFileAsyncBase
{
public:
    class FunctorType : public BSSystemFileAsyncFunctor
    {
    public:
        unsigned __int64 uiTransferred;   // 0x30
    };

    ErrorCode WaitOperation(unsigned __int64& auiTransferred, bool abBlock);

    FunctorType Functor;                                  // 0x00
    BSSystemFileStreamer::AsyncParams Params;             // 0x38
    BSSystemFileStreamer::ID PathID;                      // 0x58
    AsyncStream::PacketAlignedBuffer* pCurrentBuffer;     // 0x60
    bool bUseStreamer;                                    // 0x68
};

// Waits for (or polls) the pending read; a finished packet-aligned read gets its data size and offset.
ErrorCode LooseFileAsyncBase::WaitOperation(unsigned __int64& auiTransferred, bool abBlock)
{
    ErrorCode eResult = RESOURCE_BUSY;
    if (bUseStreamer)
    {
        if (abBlock)
        {
            Params.Wait();
            auiTransferred = Params.uiRead;
            eResult = RESOURCE_NONE;
        }
        else if (Params.IsDone())
        {
            auiTransferred = Params.uiRead;
            eResult = RESOURCE_NONE;
        }
        else
        {
            auiTransferred = 0;
        }
    }
    else
    {
        bool bDone = Functor.Wait(abBlock);
        auiTransferred = bDone ? Functor.uiTransferred : 0;
        eResult = bDone ? RESOURCE_NONE : eResult;
    }
    if (eResult == RESOURCE_NONE && pCurrentBuffer && auiTransferred)
    {
        unsigned __int64 uiLead = (char*)pCurrentBuffer->pDataStart - (char*)pCurrentBuffer->pPacketBuffer;
        if (auiTransferred > uiLead)
        {
            unsigned int uiSize = (unsigned int)auiTransferred - (unsigned int)uiLead;
            if (uiSize > pCurrentBuffer->uiDataRequestSize)
                uiSize = pCurrentBuffer->uiDataRequestSize;
            pCurrentBuffer->uiDataSize = uiSize;
            pCurrentBuffer->uiResultOffset += auiTransferred;
        }
        pCurrentBuffer = 0;
    }
    return eResult;
}
}
}
}   // namespace ns_BSResource_LooseFileAsyncBase_WaitOperation

// @f4 0x141b87d50  bsresource/BSResourceLooseFiles.cpp:221
namespace ns_BSResource_LooseFileSBTraits_Write {
uint32_t BSSystemFile_DoWrite(uint32_t* state);

// Runs the step on the state, keeps its result in the low 31 bits, and maps it to a status code.
int32_t BSResource_LooseFileSBTraits_Write(uint32_t* arStream)
{
    uint32_t result = BSSystemFile_DoWrite(arStream);
    *arStream = (*arStream & 0x80000000) | result;
    switch (result)
    {
    case 0:
        return 0;
    case 1:
        return 3;
    case 2:
        return 1;
    case 4:
        return 2;
    default:
        return 3;
    }
}
}   // namespace ns_BSResource_LooseFileSBTraits_Write
