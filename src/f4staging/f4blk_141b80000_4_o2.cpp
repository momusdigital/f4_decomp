// src/f4staging/f4blk_141b80000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include "BSFixedString.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSSimpleList.h"
#include "Setting.h"
#include <stdint.h>
#include <windows.h>
#include <intrin.h>

// @f4 0x141b84010
namespace f4m_141b84010 {
namespace BSResource {

// The real type lives in an anonymous namespace of BSResourceLooseFiles.cpp: the translated path text, plus two
// pointers that TranslatePath sets (both start at the untranslated path).
struct TranslatedPath {
    // TranslatedPath::TranslatePath (anonymous namespace)
    static void FUN_141b87af0(const char* apPath, char* apBuffer, const char*& arpFirst, const char*& arpSecond);

    TranslatedPath(const char* apPath) : pFirst(apPath), pSecond(apPath)
    {
        FUN_141b87af0(apPath, Buffer, pFirst, pSecond);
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
}   // namespace f4m_141b84010

// @f4 0x141b840c0
namespace f4m_141b840c0 {
class BSSystemFile {
public:
    enum ErrorCode { SYSERR_NONE = 0 };
    static ErrorCode RenameFile(const char* apSource, const char* apDest, bool abOverwrite);
};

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
}   // namespace f4m_141b840c0

// @f4 0x141b84210
namespace f4m_141b84210 {
const char* FUN_141b41fe0(void* p);
char FUN_141b88090();
int FUN_141b474c0(const char* path);

struct PathOwner_141b84210 {
    char pad[0x10];
    char root[16];

    int FUN_141b84210(const char* relative);
};

int PathOwner_141b84210::FUN_141b84210(const char* relative)
{
    char path[0x103];
    strcpy_s(path, 0x103, FUN_141b41fe0(root));
    strcat_s(path, 0x103, relative);
    int c = path[0];
    const char* read = path;
    char* write = path;
    while (c != 0) {
        ++read;
        if (c == '/' || c == 0x5c)
            *write = FUN_141b88090();
        else
            *write = (char)c;
        c = *read;
        ++write;
    }
    switch (FUN_141b474c0(path)) {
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
}   // namespace f4m_141b84210

// @f4 0x141b84300
namespace f4m_141b84300 {
char FUN_141b88090();

void FUN_141b84300(char* dest, const char* source)
{
    int c = *source;
    const char* read = source;
    char* write = dest;
    while (c != 0) {
        ++read;
        if (c == '/' || c == 0x5c)
            *write = FUN_141b88090();
        else
            *write = (char)c;
        c = *read;
        ++write;
    }
}
}   // namespace f4m_141b84300

// @f4 0x141b84350
namespace f4m_141b84350 {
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

struct TranslatedPath_141b84350
{
    char acBuffer[0x108];
    const char* pFileName;
    const char* pEnd;
};

void FUN_141b87af0(const char* apPath, char* apBuffer, const char** appFileName, const char** appEnd); // `anonymous namespace'::TranslatedPath::TranslatePath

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

ErrorCode LooseFileLocation::DoCreateStream(const char* apPath, BSTSmartPointer<Stream>& arStream, Location*& arpLocation, bool abWritable, LocationTraverser* apTraverser)
{
    TranslatedPath_141b84350 kPath;
    kPath.pFileName = apPath;
    kPath.pEnd = apPath;
    FUN_141b87af0(apPath, kPath.acBuffer, &kPath.pFileName, &kPath.pEnd);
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
    ErrorCode eResult = CreateStreamFromNames(dirName, fileName, arStream, arpLocation, abWritable);
    if (eResult == kErrorNone && apTraverser)
        apTraverser->FoundStream(apPath, this);
    return eResult;
}

}
}   // namespace f4m_141b84350

// @f4 0x141b84470
namespace f4m_141b84470 {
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

extern "C" void FUN_141b87af0(const char* apPath, char* apBuffer, const char** appDirEnd, const char** appFileStart) throw();

namespace {
    struct TranslatedPath {
        TranslatedPath(const char* apPath) throw() : pDirEnd(apPath), pFileStart(apPath) {
            FUN_141b87af0(apPath, cBuffer, &pDirEnd, &pFileStart);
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
}   // namespace f4m_141b84470

// @f4 0x141b845a0
namespace f4m_141b845a0 {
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
void FUN_141b87af0(const char* apSrc, char* apDest, const char*& arpFileName, const char*& arpEnd);
// src: PC_PDB_2019 (BSResource::`anonymous namespace'::TraversePath)
void FUN_141b84d70(char* apPath, char* apRelative, char* apFileName, BSResource::LocationTraverser& arTraverser,
    BSResource::LooseFileLocation& arLocation);

BSResource::ErrorCode BSResource::LooseFileLocation::DoTraversePrefix(const char* apPrefix, LocationTraverser& arTraverser)
{
    TranslatedPath path;
    path.pFileName = apPrefix;
    path.pEnd = apPrefix;
    strcpy_s(path.acPath, Prefix.QString());
    FUN_141b87af0(apPrefix, path.acPath + Prefix.QLength(), path.pFileName, path.pEnd);
    char* pRelative = path.acPath + Prefix.QLength();
    unsigned int uiDirLength = (unsigned int)(path.pFileName - apPrefix);
    pRelative[uiDirLength] = 0;
    if (DirectoryExists(path.acPath)) {
        FUN_141b84d70(path.acPath, pRelative, pRelative + uiDirLength, arTraverser, *this);
        return kNone;
    }
    return kNotExist;
}
}   // namespace f4m_141b845a0

// @f4 0x141b847f0
namespace f4m_141b847f0 {
int FUN_141b84690(void* object, void* a, void* b, void* c);

// src: reasoned; stores the object in *result when FUN_141b84690 succeeds (returns 0). Name unknown.
void FUN_141b847f0(void* object, void* a, void* b, void** result)
{
    if (FUN_141b84690(object, a, b, 0) == 0) {
        *result = object;
    }
}
}   // namespace f4m_141b847f0

// @f4 0x141b84820
namespace f4m_141b84820 {
// src: reasoned name unknown; kept as the placeholder.
// Builds a path from the object's name plus an entry written by FUN_141b87af0, then maps the path's kind
// (FUN_141b474c0) to 0 (none), 1, 2 or 3 (anything else).

struct Name141b84820
{
    void* data;
};

const char* FUN_141b41fe0(const Name141b84820* name);
uint32_t FUN_141b42170(const Name141b84820* name);
struct PathBuffer141b84820
{
    char path[0x104];
    void* first;
    void* second;
};

void FUN_141b87af0(void* entry, char* buffer, void** first, void** second);
int FUN_141b474c0(const char* path);

struct Folder141b84820
{
    void* unk00;
    void* unk08;
    Name141b84820 name;

    int FUN_141b84820(void* entry);
};

int Folder141b84820::FUN_141b84820(void* entry)
{
    PathBuffer141b84820 buffer;
    buffer.first = entry;
    buffer.second = entry;
    strcpy_s(buffer.path, 0x104, FUN_141b41fe0(&name));
    FUN_141b87af0(entry, buffer.path + FUN_141b42170(&name), &buffer.first, &buffer.second);
    switch (FUN_141b474c0(buffer.path))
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
}   // namespace f4m_141b84820

// @f4 0x141b84900
namespace f4m_141b84900 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void* FUN_141b41fe0(void*);

void FUN_141b84900(Object* apArg1)
{
    FUN_141b41fe0(&apArg1->m10);
}
}   // namespace f4m_141b84900

// @f4 0x141b84910
namespace f4m_141b84910 {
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
int FUN_141b84910(const UnknownRecord* record)
{
    return record->unk18;
}
}   // namespace f4m_141b84910

// @f4 0x141b84920
namespace f4m_141b84920 {
// Does nothing (an empty override or callback).
void UnitTestBSResourceLooseFiles()
{
}
}   // namespace f4m_141b84920

// @f4 0x141b84930
namespace f4m_141b84930 {
struct Object;

struct Object
{
	unsigned char u0;
};

extern "C" __declspec(dllimport) int __cdecl strcat_s(char*, size_t, const char*);

void FUN_141b84930(Object* apThis, unsigned int auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4)
{
	apThis->u0 = 0;
	if (auiArg2)
	{
	strcat_s((char*)apThis, (unsigned int)auiArg1, (const char*)auiArg2);
	}
	if (auiArg3)
	{
	strcat_s((char*)apThis, (unsigned __int64)((unsigned int)auiArg1), (const char*)auiArg3);
	}
	if (auiArg4)
	{
	strcat_s((char*)apThis, (unsigned __int64)((unsigned int)auiArg1), (const char*)auiArg4);
	}
}
}   // namespace f4m_141b84930

// @f4 0x141b849a0
namespace f4m_141b849a0 {
uint64_t FUN_141b48150(uint64_t, uint64_t, uint64_t, uint64_t, uint32_t, uint64_t);
uint64_t FUN_141b48050();

extern __declspec(thread) uint8_t DAT_146a8c9d8;
extern __declspec(thread) uint32_t DAT_146a8c9dc;

void FUN_141b849a0(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5)
{
    const uint64_t callResult211 = FUN_141b48150(arg1, arg2, arg3, arg4, static_cast<uint32_t>(arg5), 0);
    if (!(static_cast<uint8_t>(callResult211) == 0)) {
        const uint8_t value541 = DAT_146a8c9d8;
        if (!(value541 == 0)) {
            FUN_141b48050();
        } else {
            DAT_146a8c9dc = (DAT_146a8c9dc + 1);
        }
    }
}
}   // namespace f4m_141b849a0

// @f4 0x141b84a00
namespace f4m_141b84a00 {
// src: PC_PDB_2019 0x141b84a00
// BSResource::`anonymous namespace'::LooseFileAsyncChild::LooseFileAsyncChild
extern "C" char DAT_142e0f590[];
extern "C" char DAT_142e13b00[];
extern "C" char DAT_142e134d8[];
extern "C" char DAT_142e13668[];
extern "C" char DAT_142e13b18[];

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
    *pv = DAT_142e0f590;
    *(unsigned int*)(q + 0x20) = 0;
    memset(q + 0x28, 0, 32);
    *(unsigned long long*)(q + 0x48) = 0;
    pv = (void**)(q + 0x18); *pv = DAT_142e13b00;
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
    *(void**)(q + 0x00) = DAT_142e134d8;
    *(unsigned int*)(q + 0x08) = apSource->f08;
    *(unsigned int*)(q + 0x0c) = apSource->f0c & 1;
    *(void**)(q + 0x00) = DAT_142e13668;
    *(unsigned int*)(q + 0x10) = apSource->f10;
    *(void**)(q + 0x00) = DAT_142e13b18;
    void** psrc = (void**)(q + 0x88); *psrc = apSource;
    LooseFileAsyncStream* s = apSource;
    long cur = s->f0c; long exp;
    do { exp = cur; cur = _InterlockedCompareExchange(&s->f0c, exp + 0x1000, exp); } while (cur != exp);
    return pthis;
}
}   // namespace f4m_141b84a00

// @f4 0x141b84ac0
namespace f4m_141b84ac0 {
extern "C" void FUN_141b48800(void* id);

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
int FUN_141b84ac0(LooseFileAsyncChild* self)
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
    FUN_141b48800(&temp);
    return status;
}
}   // namespace f4m_141b84ac0

// @f4 0x141b84b30
namespace f4m_141b84b30 {
struct AsyncTarget {
    virtual void slot00();
    virtual void slot08();
    virtual void slot10();

    uint32_t unk08;
    volatile long flags;
};

// FUN_141b84b30: LooseFileAsyncChild virtual function slot 2; clears three state bits of its target and notifies it.  src: RTTI (class and slot), placeholder name
void FUN_141b84b30(char* self)
{
    AsyncTarget* target = *(AsyncTarget**)(self + 0x88);
    long expected;
    do {
        expected = target->flags;
    } while (_InterlockedCompareExchange(&target->flags, expected & ~0xe, expected) != expected);
    target->slot10();
}
}   // namespace f4m_141b84b30

// @f4 0x141b84b60
namespace f4m_141b84b60 {
struct MemoryManager {
    void* Allocate(size_t size, uint32_t align, bool aligned) throw();
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern __declspec(thread) int DAT_146a8c9c0;
void* FUN_141b85140(void*, void*) throw();
void FUN_141af8f30(void*, void*) throw();
void FUN_141b0f450(void*, void*) throw();

struct ScopedTracker {
    int old;
    ScopedTracker(int val) {
        old = DAT_146a8c9c0;
        DAT_146a8c9c0 = val;
    }
    ~ScopedTracker() {
        DAT_146a8c9c0 = old;
    }
};

void FUN_141b84b60(void* apArg1, void* apArg2)
{
    ScopedTracker tracker(9);
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* p = DAT_1438cc980.Allocate(0x90, 0, false);
    if (p)
    {
        p = FUN_141b85140(p, apArg1);
    }
    FUN_141af8f30(apArg2, p);
}
}   // namespace f4m_141b84b60

// @f4 0x141b84c10
namespace f4m_141b84c10 {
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

    uint32_t FUN_141b84c10(void* buffer, uint64_t byteCount, uint64_t offset);
};

uint32_t FUN_141b879c0(AsyncChildState* child, void* buffer, uint64_t byteCount,
                       uint64_t offset, uint32_t* readFlags);

uint32_t LooseFileAsyncChild::FUN_141b84c10(void* buffer, uint64_t byteCount, uint64_t offset)
{
    return FUN_141b879c0(&child, buffer, byteCount, offset, &parent->readFlags);
}
}   // namespace f4m_141b84c10

// @f4 0x141b84c40
namespace f4m_141b84c40 {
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

struct RangeOwner
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    BlockRange range;
};

int32_t FUN_141b87930(BlockRange* range, Block* block, uint32_t size, uint64_t address, BlockRange* ownerRange,
                      uint32_t alignment);

struct RangeAllocator
{
    void* unk00;
    void* unk08;
    uint32_t alignment;
    uint32_t unk14;
    BlockRange range;
    RangeOwner* owner;

    int32_t FUN_141b84c40(Block* block, uint32_t size, uint64_t address);
};

// Passes the request on to the range, together with the owner's range and the alignment.
int32_t RangeAllocator::FUN_141b84c40(Block* block, uint32_t size, uint64_t address)
{
    return FUN_141b87930(&range, block, size, address, &owner->range, alignment);
}
}   // namespace f4m_141b84c40

// @f4 0x141b84c70
namespace f4m_141b84c70 {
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

    uint32_t FUN_141b47c40(const void* buffer, uint32_t size, uint64_t offset, void* request);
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
        uint32_t error = file.FUN_141b47c40(buffer, size, offset, this);
        file.SetError(error);
        return error;
    }
};

// Child stream issuing requests against its parent's file.  src: RTTI (LooseFileAsyncChild)
struct AsyncChild : ChildStream, AsyncRequestBase {
    AsyncStreamOwner* parent;    // 0x88

    uint32_t FUN_141b84c70(const void* buffer, uint32_t size, uint64_t offset);
};

// Starts an overlapped write and maps the file error to the stream's result code.
uint32_t AsyncChild::FUN_141b84c70(const void* buffer, uint32_t size, uint64_t offset)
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
}   // namespace f4m_141b84c70

// @f4 0x141b84ce0
namespace f4m_141b84ce0 {
struct StreamState
{
    uint32_t statusAndFlags;
};

struct StreamHandle
{
    uint8_t handleState[0x30];
    StreamState stream;
};

struct StreamReader
{
    uint8_t readerState[0x88];
    StreamHandle* handle;

    uint32_t FUN_141b84ce0(int64_t distance);
};

uint32_t FUN_141b47030(StreamState* stream, int64_t distance);

uint32_t StreamReader::FUN_141b84ce0(int64_t distance)
{
    StreamHandle* current = handle;
    uint32_t status = FUN_141b47030(&current->stream, distance);
    current->stream.statusAndFlags &= 0x80000000u;
    current->stream.statusAndFlags |= status;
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
}   // namespace f4m_141b84ce0

// @f4 0x141b84d40
namespace f4m_141b84d40 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

void FUN_141b87c70(void*);

void FUN_141b84d40(Object* apArg1)
{
    FUN_141b87c70(&apArg1->m18);
}
}   // namespace f4m_141b84d40

// @f4 0x141b84d50
namespace f4m_141b84d50 {
struct Base {
    virtual void a0();
    virtual void a1();
    virtual void a2();
    virtual void a3();
    virtual void target();
};
struct Obj {
    char m_pad[0x88];
    Base* m_obj;
};

void FUN_141b84d50(Obj* self) { self->m_obj->target(); }
}   // namespace f4m_141b84d50

// @f4 0x141b84d70
namespace f4m_141b84d70 {
extern unsigned char DAT_142c4bb84[];
extern unsigned char DAT_142c4bb85[];
extern unsigned char DAT_142d20040[];
extern unsigned char DAT_142d20041[];
extern unsigned char DAT_142d20042[];
extern unsigned char DAT_145c08c38[];
extern unsigned char DAT_145c08c39[];
extern unsigned char DAT_145c08c3c[];
void FUN_141b56a10(__int64, __int64);
void FUN_141b56a40(__int64);
int FUN_141b56b40(__int64, __int64);
void FUN_141b84d70(__int64, __int64, __int64, __int64, __int64);
extern "C" char FUN_141b88090();
extern "C" __declspec(dllimport) int __cdecl strcpy_s(char*, size_t, const char*);
extern "C" __declspec(dllimport) int __cdecl strcat_s(char*, size_t, const char*);

void FUN_141b84d70(__int64 a0, __int64 a1, __int64 a2, __int64 a3, __int64 a4)
{
    struct { __int64 q[78]; } lframe;
    __int64 v1005;
    __int64 v1006;
    __int64 v1007;
    __int64 v1008;
    __int64 v1009;
    unsigned int v1023;
    unsigned int v1024;
    unsigned char v1029;
    __int64 v1038;
    __int64 v1039;
    unsigned int v1044;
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
    v1005 = a0;
    v1006 = a0;
    v1007 = (__int64)&lframe + 16;
    v1008 = a3;
    v1009 = a2;
    *(unsigned char*)((char*)&lframe) = 0;
    FUN_141b56a10(v1007, v1006);
    v1023 = *(unsigned int*)DAT_145c08c3c;
    t3 = (unsigned char)(v1023 & 1u);
    if (t3 == 0) {
        v1024 = v1023 | 1u;
        *(unsigned int*)DAT_145c08c3c = v1024;
        v1029 = (unsigned char)FUN_141b88090();
        *(unsigned char*)DAT_145c08c39 = 0;
        *(unsigned char*)DAT_145c08c38 = v1029;
    }
    v1038 = (__int64)&lframe;
    v1039 = (__int64)&lframe + 16;
    v1044 = (unsigned int)FUN_141b56b40(v1039, v1038);
    if (*(unsigned char*)((char*)&lframe) == 0) {
        v1053 = a4;
        L141b84df1:;
        if (v1044 == 0) {
            v1054 = *(unsigned int*)((char*)&lframe + 288);
            v1055 = v1054;
            v1056 = (unsigned int)(v1055 >> 4);
            t9 = (unsigned char)(v1056 & 1u);
            if (t9 != 0) {
                v1057 = *(unsigned char*)((char*)&lframe + 332);
                v1058 = *(unsigned char*)((char*)&lframe + 333);
                if (v1057 == DAT_142c4bb84[0] && v1058 == DAT_142c4bb85[0]) goto L141b84ecc;
                if (v1057 == DAT_142d20040[0] && v1058 == DAT_142d20041[0]) {
                    if (memcmp((const char*)&lframe + 334, (const char*)DAT_142d20042, 1) == 0) goto L141b84ecc;
                }
                v1061 = strlen((const char*)((char*)&lframe + 332));
                ++v1061;
                v1062 = v1005;
                v1064 = v1009;
                v1065 = v1062 - v1009;
                v1067 = v1065 + 260;
                strcpy_s((char*)v1064, (size_t)v1067, (const char*)((char*)&lframe + 332));
                strcat_s((char*)v1009, (size_t)(v1061 + 1), (const char*)DAT_145c08c38);
                v1097 = a4;
                v1098 = a1;
                v1099 = (__int64)v1061 + v1009;
                v1100 = v1008;
                v1101 = v1005;
                FUN_141b84d70(v1101, v1098, v1099, v1100, v1097);
                v1053 = a4;
                goto L141b84f06;
            }
            L141b84ecc:;
            t28 = v1054 & 672u;
            if (t28 != 0) {
                v1115 = v1005;
                v1116 = (__int64)&lframe + 332;
                v1117 = v1009;
                v1118 = v1115 - v1009;
                v1119 = v1118 + 260;
                strcpy_s((char*)v1117, (size_t)v1119, (const char*)v1116);
                v1133 = *(unsigned __int64*)(v1008);
                v1135 = v1053;
                ((void (*)(__int64, __int64, __int64))(*(unsigned __int64*)((char*)v1133 + 8)))(v1008, a1, v1135);
            }
            L141b84f06:;
            v1150 = (__int64)&lframe;
            v1151 = (__int64)&lframe + 16;
            v1044 = (unsigned int)FUN_141b56b40(v1151, v1150);
            if (*(unsigned char*)((char*)&lframe) == 0) goto L141b84df1;
        }
    }
    v1165 = (__int64)&lframe + 16;
    FUN_141b56a40(v1165);
    return;
}
}   // namespace f4m_141b84d70

// @f4 0x141b84ff0
namespace f4m_141b84ff0 {
struct AsyncStream_141b84ff0;

struct IStreamSource_141b84ff0 {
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

extern uint8_t DAT_142e13668;

struct AsyncStream_141b84ff0 {
    void* vtable;
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t unk10;
};

AsyncStream_141b84ff0* FUN_141b84ff0(AsyncStream_141b84ff0* self, uint32_t id, bool flag, IStreamSource_141b84ff0* source)
{
    self->unk08 = id;
    self->unk0C = flag ? 1 : 0;
    self->vtable = &DAT_142e13668;
    self->unk10 = source->unk58();
    return self;
}
}   // namespace f4m_141b84ff0
