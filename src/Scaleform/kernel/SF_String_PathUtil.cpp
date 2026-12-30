// Functions of Scaleform/kernel/SF_String_PathUtil in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include <new>

// @f4 0x142125fc0  Scaleform/kernel/SF_String_PathUtil.cpp:168
namespace ns_Scaleform_String_GetExtension {
namespace Scaleform
{
    typedef size_t UPInt;
    typedef __int64 SPInt;
    typedef int SInt32;
    typedef unsigned long UInt32;

    struct AllocInfo;

    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void VirtualSlot01();
        virtual void VirtualSlot02();
        virtual void VirtualSlot03();
        virtual void VirtualSlot04();
        virtual void VirtualSlot05();
        virtual void VirtualSlot06();
        virtual void VirtualSlot07();
        virtual void VirtualSlot08();
        virtual void VirtualSlot09();
        virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
        virtual void* Realloc(void* oldPtr, UPInt newSize);
        virtual void Free(void* ptr);
    };

    namespace UTF8Util
    {
        UInt32 DecodeNextChar_Advance0(const char** putf8Buffer);

        inline UInt32 DecodeNextChar(const char** putf8Buffer)
        {
            UInt32 ch = DecodeNextChar_Advance0(putf8Buffer);
            if (ch == 0)
                (*putf8Buffer)--;
            return ch;
        }
    }

    const char* ScanPathProtocol(const char* url);

    class String
    {
    public:
        enum FlagConstants
        {
            HeapTypeMask = 3
        };

        struct DataDesc
        {
            void AddRef() { _InterlockedExchangeAdd(reinterpret_cast<long*>(const_cast<SInt32*>(&RefCount)), 1); }

            UPInt Size;
            volatile SInt32 RefCount;
            char Data[1];
        };

        String(const char* data);
        String(const char* data, UPInt buflen);

        DataDesc* GetData() const { return reinterpret_cast<DataDesc*>(HeapTypeBits & ~UPInt(HeapTypeMask)); }
        const char* ToCStr() const { return GetData()->Data; }

        String GetExtension() const;

        union
        {
            DataDesc* pData;
            UPInt HeapTypeBits;
        };
    };

    // Finds where the file name and its extension (the last dot after the last slash) begin.
    inline void ScanFilePath(const char* url, const char** pfilename, const char** pext)
    {
        const char* urlStart = url;
        const char* filename = 0;
        const char* lastDot = 0;

        UInt32 charVal = UTF8Util::DecodeNextChar(&url);
        while (charVal != 0)
        {
            if ((charVal == '/') || (charVal == 0x5C)) // '/' or backslash
            {
                filename = url;
                lastDot = 0;
            }
            else if (charVal == '.')
            {
                lastDot = url - 1;
            }
            charVal = UTF8Util::DecodeNextChar(&url);
        }

        if (pfilename)
        {
            if (filename)
                *pfilename = filename;
            else
                *pfilename = urlStart;
        }
        if (pext)
            *pext = lastDot;
    }
}

// src: PC_PDB_2019 0x142125fc0
Scaleform::String Scaleform::String::GetExtension() const
{
    const char* ext = 0;
    ScanFilePath(ToCStr(), 0, &ext);
    return String(ext);
}
}   // namespace ns_Scaleform_String_GetExtension

// @f4 0x142126050  Scaleform/kernel/SF_String_PathUtil.cpp:162
namespace ns_Scaleform_String_GetFilename {
namespace Scaleform
{
    typedef size_t UPInt;
    typedef __int64 SPInt;
    typedef int SInt32;
    typedef unsigned long UInt32;

    struct AllocInfo;

    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void VirtualSlot01();
        virtual void VirtualSlot02();
        virtual void VirtualSlot03();
        virtual void VirtualSlot04();
        virtual void VirtualSlot05();
        virtual void VirtualSlot06();
        virtual void VirtualSlot07();
        virtual void VirtualSlot08();
        virtual void VirtualSlot09();
        virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
        virtual void* Realloc(void* oldPtr, UPInt newSize);
        virtual void Free(void* ptr);
    };

    namespace UTF8Util
    {
        UInt32 DecodeNextChar_Advance0(const char** putf8Buffer);

        inline UInt32 DecodeNextChar(const char** putf8Buffer)
        {
            UInt32 ch = DecodeNextChar_Advance0(putf8Buffer);
            if (ch == 0)
                (*putf8Buffer)--;
            return ch;
        }
    }

    const char* ScanPathProtocol(const char* url);

    class String
    {
    public:
        enum FlagConstants
        {
            HeapTypeMask = 3
        };

        struct DataDesc
        {
            void AddRef() { _InterlockedExchangeAdd(reinterpret_cast<long*>(const_cast<SInt32*>(&RefCount)), 1); }

            UPInt Size;
            volatile SInt32 RefCount;
            char Data[1];
        };

        String(const char* data);
        String(const char* data, UPInt buflen);

        DataDesc* GetData() const { return reinterpret_cast<DataDesc*>(HeapTypeBits & ~UPInt(HeapTypeMask)); }
        const char* ToCStr() const { return GetData()->Data; }

        String GetFilename() const;

        union
        {
            DataDesc* pData;
            UPInt HeapTypeBits;
        };
    };

    // Finds where the file name and its extension (the last dot after the last slash) begin.
    inline void ScanFilePath(const char* url, const char** pfilename, const char** pext)
    {
        const char* filename = url;
        const char* lastDot = 0;

        UInt32 charVal = UTF8Util::DecodeNextChar(&url);
        while (charVal != 0)
        {
            if ((charVal == '/') || (charVal == 0x5C)) // '/' or backslash
            {
                filename = url;
                lastDot = 0;
            }
            else if (charVal == '.')
            {
                lastDot = url - 1;
            }
            charVal = UTF8Util::DecodeNextChar(&url);
        }

        if (pfilename)
            *pfilename = filename;
        if (pext)
            *pext = lastDot;
    }
}

// src: PC_PDB_2019 0x142126050
Scaleform::String Scaleform::String::GetFilename() const
{
    const char* filename = 0;
    ScanFilePath(ToCStr(), &filename, 0);
    return String(filename);
}
}   // namespace ns_Scaleform_String_GetFilename

// @f4 0x1421260d0  Scaleform/kernel/SF_String_PathUtil.cpp:145
namespace ns_Scaleform_String_GetPath {
// src: PC_PDB_2019 0x1421260d0
namespace Scaleform {
namespace UTF8Util {
unsigned long DecodeNextChar_Advance0(const char** cursor);
inline unsigned long DecodeNextChar(const char** cursor) {
    unsigned long ch = DecodeNextChar_Advance0(cursor);
    if (!ch) --*cursor;
    return ch;
}
}
class String {
    struct DataDesc { size_t size; long refCount; char data[1]; };
    uintptr_t tagged;
    const DataDesc* desc() const { return reinterpret_cast<const DataDesc*>(tagged & ~uintptr_t(3)); }
public:
    String(const char*, size_t);
    String GetPath() const;
};
String String::GetPath() const {
    const char* cursor = desc()->data;
    const char* end = cursor;
    unsigned long ch = UTF8Util::DecodeNextChar(&cursor);
    while (ch) {
        if (ch == '/' || ch == '\\') end = cursor;
        ch = UTF8Util::DecodeNextChar(&cursor);
    }
    return String(desc()->data, end ? end - desc()->data : desc()->size & (SIZE_MAX >> 1));
}
}
}   // namespace ns_Scaleform_String_GetPath

// @f4 0x142126180  Scaleform/kernel/SF_String_PathUtil.cpp:156
namespace ns_Scaleform_String_GetProtocol {
namespace Scaleform
{
    typedef size_t UPInt;
    typedef __int64 SPInt;
    typedef int SInt32;
    typedef unsigned long UInt32;

    struct AllocInfo;

    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void VirtualSlot01();
        virtual void VirtualSlot02();
        virtual void VirtualSlot03();
        virtual void VirtualSlot04();
        virtual void VirtualSlot05();
        virtual void VirtualSlot06();
        virtual void VirtualSlot07();
        virtual void VirtualSlot08();
        virtual void VirtualSlot09();
        virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
        virtual void* Realloc(void* oldPtr, UPInt newSize);
        virtual void Free(void* ptr);
    };

    namespace UTF8Util
    {
        UInt32 DecodeNextChar_Advance0(const char** putf8Buffer);

        inline UInt32 DecodeNextChar(const char** putf8Buffer)
        {
            UInt32 ch = DecodeNextChar_Advance0(putf8Buffer);
            if (ch == 0)
                (*putf8Buffer)--;
            return ch;
        }
    }

    void ScanFilePath(const char* url, const char** pfilename, const char** pext);
    const char* ScanPathProtocol(const char* url);

    class String
    {
    public:
        enum FlagConstants
        {
            HeapTypeMask = 3
        };

        struct DataDesc
        {
            void AddRef() { _InterlockedExchangeAdd(reinterpret_cast<long*>(const_cast<SInt32*>(&RefCount)), 1); }

            UPInt Size;
            volatile SInt32 RefCount;
            char Data[1];
        };

        String(const char* data);
        String(const char* data, UPInt buflen);

        DataDesc* GetData() const { return reinterpret_cast<DataDesc*>(HeapTypeBits & ~UPInt(HeapTypeMask)); }
        const char* ToCStr() const { return GetData()->Data; }

        String GetProtocol() const;

        union
        {
            DataDesc* pData;
            UPInt HeapTypeBits;
        };
    };
}

// src: PC_PDB_2019 0x142126180
Scaleform::String Scaleform::String::GetProtocol() const
{
    const char* protocolEnd = ScanPathProtocol(ToCStr());
    return String(ToCStr(), protocolEnd ? (protocolEnd - ToCStr()) : 0);
}
}   // namespace ns_Scaleform_String_GetProtocol

// @f4 0x1421261e0  Scaleform/kernel/SF_String_PathUtil.cpp:82
namespace ns_Scaleform_String_HasAbsolutePath {
namespace Scaleform {
namespace UTF8Util {
unsigned long DecodeNextChar_Advance0(const char** putf8Buffer);
inline unsigned long DecodeNextChar(const char** putf8Buffer)
{
    unsigned long c = DecodeNextChar_Advance0(putf8Buffer);
    if (c == 0)
        (*putf8Buffer)--;
    return c;
}
}
class String {
public:
    static bool HasAbsolutePath(const char* url);
};

// src: PC_PDB_2019 0x1421261e0
bool String::HasAbsolutePath(const char* url)
{
    if (!url || !*url)
        return true;
    {
        unsigned long c = UTF8Util::DecodeNextChar(&url);
        if (c == '/' || c == 0x5c)
            return true;
        while (c != 0)
        {
            if (c == ':')
            {
                unsigned long c2 = UTF8Util::DecodeNextChar(&url);
                if (c2 == '/' || c2 == 0x5c)
                    return true;
            }
            else if (c == '/' || c == 0x5c)
                return false;
            c = UTF8Util::DecodeNextChar(&url);
        }
    }
    return false;
}
}
}   // namespace ns_Scaleform_String_HasAbsolutePath

// @f4 0x142126270  Scaleform/kernel/SF_String_PathUtil.cpp:133
namespace ns_Scaleform_String_HasExtension {
namespace Scaleform
{
    typedef size_t UPInt;
    typedef unsigned long UInt32;

    namespace UTF8Util
    {
        UInt32 DecodeNextChar_Advance0(const char** putf8Buffer);

        inline UInt32 DecodeNextChar(const char** putf8Buffer)
        {
            UInt32 ch = DecodeNextChar_Advance0(putf8Buffer);
            if (ch == 0)
                (*putf8Buffer)--;
            return ch;
        }
    }

    void ScanFilePath(const char* url, const char** pfilename, const char** pext);

    class String
    {
    public:
        struct DataDesc;

        static bool HasExtension(const char* path);

        union
        {
            DataDesc* pData;
            UPInt HeapTypeBits;
        };
    };
}

// Finds where the file name and its extension (the last dot after the last slash) begin.
void Scaleform::ScanFilePath(const char* url, const char** pfilename, const char** pext)
{
    const char* urlStart = url;
    const char* filename = 0;
    const char* lastDot = 0;

    UInt32 charVal = UTF8Util::DecodeNextChar(&url);
    while (charVal != 0)
    {
        if ((charVal == '/') || (charVal == 0x5C)) // '/' or backslash
        {
            filename = url;
            lastDot = 0;
        }
        else if (charVal == '.')
        {
            lastDot = url - 1;
        }
        charVal = UTF8Util::DecodeNextChar(&url);
    }

    if (pfilename)
    {
        if (filename)
            *pfilename = filename;
        else
            *pfilename = urlStart;
    }
    if (pext)
        *pext = lastDot;
}

// src: PC_PDB_2019 0x142126270
bool Scaleform::String::HasExtension(const char* path)
{
    const char* ext = 0;
    ScanFilePath(path, 0, &ext);
    return ext != 0;
}
}   // namespace ns_Scaleform_String_HasExtension

// @f4 0x1421262f0  Scaleform/kernel/SF_String_PathUtil.cpp:139
void* Scaleform_ScanPathProtocol();

bool Scaleform_String_HasProtocol()
{
    return (Scaleform_ScanPathProtocol() != 0);
}

// @f4 0x142126310  Scaleform/kernel/SF_String_PathUtil.cpp:27
namespace ns_Scaleform_ScanFilePath {
namespace Scaleform
{
    typedef size_t UPInt;
    typedef __int64 SPInt;
    typedef int SInt32;
    typedef unsigned long UInt32;

    struct AllocInfo;

    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void VirtualSlot01();
        virtual void VirtualSlot02();
        virtual void VirtualSlot03();
        virtual void VirtualSlot04();
        virtual void VirtualSlot05();
        virtual void VirtualSlot06();
        virtual void VirtualSlot07();
        virtual void VirtualSlot08();
        virtual void VirtualSlot09();
        virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
        virtual void* Realloc(void* oldPtr, UPInt newSize);
        virtual void Free(void* ptr);
    };

    namespace UTF8Util
    {
        UInt32 DecodeNextChar_Advance0(const char** putf8Buffer);

        inline UInt32 DecodeNextChar(const char** putf8Buffer)
        {
            UInt32 ch = DecodeNextChar_Advance0(putf8Buffer);
            if (ch == 0)
                (*putf8Buffer)--;
            return ch;
        }
    }

    const char* ScanPathProtocol(const char* url);

    class String
    {
    public:
        enum FlagConstants
        {
            HeapTypeMask = 3
        };

        struct DataDesc
        {
            void AddRef() { _InterlockedExchangeAdd(reinterpret_cast<long*>(const_cast<SInt32*>(&RefCount)), 1); }

            UPInt Size;
            volatile SInt32 RefCount;
            char Data[1];
        };

        String(const char* data);
        String(const char* data, UPInt buflen);

        DataDesc* GetData() const { return reinterpret_cast<DataDesc*>(HeapTypeBits & ~UPInt(HeapTypeMask)); }
        const char* ToCStr() const { return GetData()->Data; }

        union
        {
            DataDesc* pData;
            UPInt HeapTypeBits;
        };
    };

    // src: PC_PDB_2019 0x142126310
    // Finds where the file name and its extension (the last dot after the last slash) begin.
    void ScanFilePath(const char* url, const char** pfilename, const char** pext)
    {
        const char* filename = url;
        const char* lastDot = 0;

        UInt32 charVal = UTF8Util::DecodeNextChar(&url);
        while (charVal != 0)
        {
            if ((charVal == '/') || (charVal == 0x5C)) // '/' or backslash
            {
                filename = url;
                lastDot = 0;
            }
            else if (charVal == '.')
            {
                lastDot = url - 1;
            }
            charVal = UTF8Util::DecodeNextChar(&url);
        }

        if (pfilename)
            *pfilename = filename;
        if (pext)
            *pext = lastDot;
    }
}
}   // namespace ns_Scaleform_ScanFilePath

// @f4 0x1421263c0  Scaleform/kernel/SF_String_PathUtil.cpp:58
namespace ns_Scaleform_ScanPathProtocol {
namespace Scaleform
{
    typedef size_t UPInt;
    typedef __int64 SPInt;
    typedef int SInt32;
    typedef unsigned long UInt32;

    struct AllocInfo;

    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void VirtualSlot01();
        virtual void VirtualSlot02();
        virtual void VirtualSlot03();
        virtual void VirtualSlot04();
        virtual void VirtualSlot05();
        virtual void VirtualSlot06();
        virtual void VirtualSlot07();
        virtual void VirtualSlot08();
        virtual void VirtualSlot09();
        virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
        virtual void* Realloc(void* oldPtr, UPInt newSize);
        virtual void Free(void* ptr);
    };

    namespace UTF8Util
    {
        UInt32 DecodeNextChar_Advance0(const char** putf8Buffer);

        inline UInt32 DecodeNextChar(const char** putf8Buffer)
        {
            UInt32 ch = DecodeNextChar_Advance0(putf8Buffer);
            if (ch == 0)
                (*putf8Buffer)--;
            return ch;
        }
    }

    void ScanFilePath(const char* url, const char** pfilename, const char** pext);
    const char* ScanPathProtocol(const char* url);

    class String
    {
    public:
        enum FlagConstants
        {
            HeapTypeMask = 3
        };

        struct DataDesc
        {
            void AddRef() { _InterlockedExchangeAdd(reinterpret_cast<long*>(const_cast<SInt32*>(&RefCount)), 1); }

            UPInt Size;
            volatile SInt32 RefCount;
            char Data[1];
        };

        String(const char* data);
        String(const char* data, UPInt buflen);

        DataDesc* GetData() const { return reinterpret_cast<DataDesc*>(HeapTypeBits & ~UPInt(HeapTypeMask)); }
        const char* ToCStr() const { return GetData()->Data; }

        union
        {
            DataDesc* pData;
            UPInt HeapTypeBits;
        };
    };
}

// Returns the position just past "://" ending the protocol, or 0.
// src: PC_PDB_2019 0x1421263c0
const char* Scaleform::ScanPathProtocol(const char* url)
{
    UInt32 charVal = UTF8Util::DecodeNextChar(&url);
    UInt32 charVal2;

    while (charVal != 0)
    {
        if (charVal == ':')
        {
            charVal2 = UTF8Util::DecodeNextChar(&url);
            charVal = UTF8Util::DecodeNextChar(&url);
            if ((charVal == '/') && (charVal2 == '/'))
                return url;
        }
        charVal = UTF8Util::DecodeNextChar(&url);
    }
    return 0;
}
}   // namespace ns_Scaleform_ScanPathProtocol

// @f4 0x142126450  Scaleform/kernel/SF_String_PathUtil.cpp:175
namespace ns_Scaleform_String_StripExtension {
namespace Scaleform {
namespace UTF8Util {
unsigned long DecodeNextChar_Advance0(const char** putf8Buffer);
inline unsigned long DecodeNextChar(const char** putf8Buffer) {
    unsigned long ch = DecodeNextChar_Advance0(putf8Buffer);
    if (ch == 0)
        (*putf8Buffer)--;
    return ch;
}
}
class String {
public:
    struct DataDesc { size_t Size; volatile int RefCount; char Data[1]; };
    const char* ToCStr() const { return reinterpret_cast<DataDesc*>(HeapTypeBits & ~static_cast<uintptr_t>(3))->Data; }
    void AssignString(const char* putf8str, size_t size);
    String& StripExtension();
    uintptr_t HeapTypeBits;
};
}

// src: PC_PDB_2019 0x142126450
Scaleform::String& Scaleform::String::StripExtension() {
    const char* str = ToCStr();
    const char* pos = 0;
    unsigned long c = UTF8Util::DecodeNextChar(&str);
    while (c != 0) {
        if (c == '/' || c == '\\')
            pos = 0;
        else if (c == '.')
            pos = str - 1;
        c = UTF8Util::DecodeNextChar(&str);
    }
    if (pos)
        AssignString(ToCStr(), pos - ToCStr());
    return *this;
}
}   // namespace ns_Scaleform_String_StripExtension

// @f4 0x1421264f0  Scaleform/kernel/SF_String_PathUtil.cpp:184
namespace ns_Scaleform_String_StripProtocol {
struct String
{
    uintptr_t unk00;
    String* StripProtocol();
};

char* Scaleform_ScanPathProtocol(uintptr_t key);
void Scaleform_String_AssignString(String* self, const char* text, size_t length);

String* String::StripProtocol()
{
    char* text = Scaleform_ScanPathProtocol((unk00 & ~3ull) + 0xc);
    if (text != 0)
        Scaleform_String_AssignString(this, text, strlen(text));
    return this;
}
}   // namespace ns_Scaleform_String_StripProtocol
