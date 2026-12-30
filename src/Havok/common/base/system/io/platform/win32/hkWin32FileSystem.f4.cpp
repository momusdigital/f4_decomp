// Functions of Havok/common/base/system/io/platform/win32/hkWin32FileSystem in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "types/_FILETIME.h"

// @f4 0x1416dd080  Havok/common/base/system/io/platform/win32/hkWin32FileSystem.cpp:133
namespace ns_hkWin32FileSystem_openWriter {
class hkMemoryAllocator
{
public:
    virtual void v0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* ptr, int numBytes);     // 0x20
};

extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;

static inline hkMemoryAllocator& hkContainerHeapAllocatorGet() { return hkContainerTempAllocator_s_alloc; }


class hkWin32StreamWriter : public hkStreamWriter
{
public:
    static hkWin32StreamWriter* open(const char* name, int mode);
};

template <class T>
struct hkRefNew
{
    T* m_pntr;
};

class hkStringBuf
{
public:
    hkStringBuf(const char* s);
    ~hkStringBuf()
    {
        int capacity = m_capacityAndFlags;
        m_size = 0;
        if (capacity >= 0)
            hkContainerHeapAllocatorGet().bufFree(m_data, capacity & 0x3fffffff);
    }

    char* m_data;               // 0x00
    int m_size;                 // 0x08
    int m_capacityAndFlags;     // 0x0c
    char m_storage[0x80];
};

void s_convertFileNameToNative(hkStringBuf* path);

class hkFileSystem
{
public:
    enum OpenFlags { OPEN_DEFAULT = 0, OPEN_BINARY = 1, OPEN_TEXT = 2 };

    virtual ~hkFileSystem();
    virtual void v1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void openReader();
    virtual hkRefNew<hkStreamWriter> openWriter(const char* name, OpenFlags flags);

protected:
    hkStreamWriter* _handleFlags(hkStreamWriter* writer, OpenFlags flags);
};

class hkWin32FileSystem : public hkFileSystem
{
public:
    virtual hkRefNew<hkStreamWriter> openWriter(const char* name, OpenFlags flags);
};

// src: PC_PDB_2019 0x1416dd080
hkRefNew<hkStreamWriter> hkWin32FileSystem::openWriter(const char* name, OpenFlags flags)
{
    hkStringBuf sb(name);
    s_convertFileNameToNative(&sb);
    hkStreamWriter* writer = hkWin32StreamWriter::open(sb.m_data, (flags & 2) ? 2 : 4);
    hkRefNew<hkStreamWriter> result;
    result.m_pntr = _handleFlags(writer, flags);
    return result;
}
}   // namespace ns_hkWin32FileSystem_openWriter

// @f4 0x1416dd2c0  Havok/common/base/system/io/platform/win32/hkWin32FileSystem.cpp:156
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkWin32FileSystem_stat {
// src: hkWin32FileSystem::stat, rebuilt from the listing and PDB layouts (PC_PDB_2019 0x1416dd2c0); statement shape per Havok 2014.1 SDK hkWin32FileSystem.h (class) -- the .cpp is not in the SDK folder
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif

class hkFileSystem : public hkReferencedObject
{
public:
    struct Entry;
    struct TimeStamp
    {
        unsigned __int64 m_time;   // 0x0
    };
    struct Entry
    {
        enum FlagValues { F_ISDIR = 2, F_ISFILE = 1 };
        void setAll(hkFileSystem* fs, const char* fullPath, hkFlags<FlagValues, unsigned int> flags, TimeStamp mt, __int64 sz);   // callee 0x1416de4f0
        hkFileSystem* m_fs;           // 0x0
        hkStringPtr m_path;           // 0x8
        TimeStamp m_mtime;            // 0x10
        __int64 m_size;               // 0x18
        hkFlags<FlagValues, unsigned int> m_flags;   // 0x20
    };
};

class hkWin32FileSystem : public hkFileSystem
{
public:
};

namespace hkUtf8
{
    class WideFromUtf8
    {
    public:
        WideFromUtf8(const char* s);   // callee 0x141896670
        const wchar_t* cString() const { return m_wide.begin(); }
        hkArray<wchar_t, hkContainerTempAllocator> m_wide;   // 0x0
    };
}

struct FindDataW
{
    unsigned long dwFileAttributes;
    unsigned long ftCreationLow, ftCreationHigh;
    unsigned long ftLastAccessLow, ftLastAccessHigh;
    unsigned long ftLastWriteLow, ftLastWriteHigh;
    unsigned long nFileSizeHigh;
    unsigned long nFileSizeLow;
    unsigned long dwReserved0;
    unsigned long dwReserved1;
    wchar_t cFileName[260];
    wchar_t cAlternateFileName[14];
};

extern "C" __declspec(dllimport) unsigned long __stdcall GetFileAttributesW(const wchar_t* name);
extern "C" __declspec(dllimport) void* __stdcall FindFirstFileW(const wchar_t* name, FindDataW* data);
extern "C" __declspec(dllimport) int __stdcall FindClose(void* h);
extern "C" __declspec(dllimport) int __cdecl isalpha(int c);

// Bound helpers (variadic only to keep them out of line, as in the game: their register use is known to the caller).
static void s_convertFileNameToNative(hkStringBuf& filename, ...)                                  // s_convertFileNameToNative (0x1416dd5d0)
{
    filename.replace('/', '\\');
}

static hkFileSystem::TimeStamp s_convertWindowsFiletimeToUnixTime(unsigned int hi, unsigned int lo, ...)    // s_convertWindowsFiletimeToUnixTime (0x1416dd610)
{
    hkFileSystem::TimeStamp ts;
    ts.m_time = (((unsigned __int64)hi << 32) + lo - 116444736000000000ULL) * 100;
    return ts;
}

static __int64 s_combineHiLoDwords(unsigned int hi, unsigned int lo, ...)                    // s_combineHiLoDwords (0x1416dd5f0)
{
    return ((__int64)hi << 32) + lo;
}
int hkWin32FileSystem_stat(hkWin32FileSystem* self, const char* path, hkFileSystem::Entry& entryOut)
{
    hkStringBuf sb = path; s_convertFileNameToNative(sb);
    FindDataW findData;
    while (sb.endsWith("\\"))
    {
        sb.chompEnd(1);
    }

    if (sb.getLength() == 2 && isalpha(sb[0]) && sb[1] == ':')
    {
        sb.append("\\");
        unsigned long attr = GetFileAttributesW(hkUtf8::WideFromUtf8(sb).cString());
        if (attr == 0xffffffff)
        {
            return 1;
        }
        hkFileSystem::TimeStamp zero; zero.m_time = 0;
        entryOut.setAll(self, sb, hkFileSystem::Entry::F_ISDIR, zero, 0);
        return 0;
    }

    void* h = FindFirstFileW(hkUtf8::WideFromUtf8(sb).cString(), &findData);
    if (h != (void*)-1)
    {
        entryOut.setAll(
            self,
            path,
            findData.dwFileAttributes & 0x10 ? hkFileSystem::Entry::F_ISDIR : hkFileSystem::Entry::F_ISFILE,
            s_convertWindowsFiletimeToUnixTime(findData.ftLastWriteHigh, findData.ftLastWriteLow),
            s_combineHiLoDwords(findData.nFileSizeHigh, findData.nFileSizeLow));
        FindClose(h);
        return 0;
    }
    return 1;
}


}   // namespace ns_hkWin32FileSystem_stat
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1416ddbf0  Havok/common/base/system/io/platform/win32/hkWin32FileSystem.cpp:212
#pragma push_macro("INVALID_HANDLE_VALUE")
namespace ns_Win32Impl_advance {
typedef unsigned long DWORD;
typedef void* HANDLE;
#define INVALID_HANDLE_VALUE ((HANDLE)(hkInt64)-1)


struct _WIN32_FIND_DATAW {
    DWORD dwFileAttributes;
    _FILETIME ftCreationTime;
    _FILETIME ftLastAccessTime;
    _FILETIME ftLastWriteTime;
    DWORD nFileSizeHigh;
    DWORD nFileSizeLow;
    DWORD dwReserved0;
    DWORD dwReserved1;
    wchar_t cFileName[260];
    wchar_t cAlternateFileName[14];
};

extern "C" {
    __declspec(dllimport) HANDLE __stdcall FindFirstFileW(const wchar_t* lpFileName, _WIN32_FIND_DATAW* lpFindFileData);
    __declspec(dllimport) int __stdcall FindNextFileW(HANDLE hFindFile, _WIN32_FIND_DATAW* lpFindFileData);
    __declspec(dllimport) int __stdcall FindClose(HANDLE hFindFile);
}

extern "C" void s_convertFileNameToNative(hkStringBuf* s);
extern "C" void s_entryFromFindData(void* entryOut, void* fs, const char* dir, const _WIN32_FIND_DATAW* fd);

namespace hkUtf8 {
    struct WideFromUtf8 {
        hkArray<wchar_t, hkContainerTempAllocator> m_buf;
        WideFromUtf8(const char* utf8);
        operator const wchar_t*() const { return m_buf.begin(); }
    };
    struct Utf8FromWide {
        hkArray<char, hkContainerTempAllocator> m_buf;
        Utf8FromWide(const wchar_t* wide);
        operator const char*() const { return m_buf.begin(); }
    };
}

class hkFileSystem {
public:
    struct Entry {};

    class Iterator : public hkReferencedObject {
    public:
        static bool nameAcceptable(const char* name, const char* wildcard);
    };
};

class hkWin32FileSystemIterator : public hkFileSystem::Iterator {
public:
    hkFileSystem* m_fs;     // +0x10
    hkStringPtr m_dir;      // +0x18
    hkStringPtr m_wildcard; // +0x20
    HANDLE m_handle;        // +0x28

    bool next(hkFileSystem::Entry& entryOut);
};

bool hkWin32FileSystemIterator::next(hkFileSystem::Entry& e) {
    _WIN32_FIND_DATAW findData;
    if (m_handle == 0) {
        hkStringBuf pattern(m_dir);
        pattern.pathAppend((m_wildcard.cString() ? hkStringPtr(m_wildcard) : hkStringPtr("*")).cString(), 0, 0);
        s_convertFileNameToNative(&pattern);
        m_handle = FindFirstFileW(hkUtf8::WideFromUtf8(pattern.cString()), &findData);
        if (m_handle == INVALID_HANDLE_VALUE) {
            return false;
        }
        if (hkFileSystem::Iterator::nameAcceptable(hkUtf8::Utf8FromWide(findData.cFileName), 0)) {
            s_entryFromFindData(&e, m_fs, m_dir.cString(), &findData);
            return true;
        }
    }

    if (m_handle == INVALID_HANDLE_VALUE) {
        return false;
    }

    while (FindNextFileW(m_handle, &findData)) {
        if (hkFileSystem::Iterator::nameAcceptable(hkUtf8::Utf8FromWide(findData.cFileName), 0)) {
            s_entryFromFindData(&e, m_fs, m_dir.cString(), &findData);
            return true;
        }
    }

    FindClose(m_handle);
    m_handle = INVALID_HANDLE_VALUE;
    return false;
}
}   // namespace ns_Win32Impl_advance
#pragma pop_macro("INVALID_HANDLE_VALUE")
