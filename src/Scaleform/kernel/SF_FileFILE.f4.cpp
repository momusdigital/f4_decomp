// Functions of Scaleform/kernel/SF_FileFILE in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdio.h>

// @f4 0x14241bf70  Scaleform/kernel/SF_FileFILE.cpp:193
namespace ns_Scaleform_FILEFile_ctor_String {
struct _iobuf;

extern const void* Scaleform_RefCountImplCore_vftable[];
extern const void* Scaleform_FILEFile_vftable[];

namespace Scaleform
{
    class String
    {
    public:
        struct DataDesc;

        String(const String& src);

        union
        {
            DataDesc* pData;
            uint64_t HeapTypeBits;
        };
    };

    // Reference-counted base: its own vtable, a count that starts at one, then the derived class vtable.
    class RefCountImplCore
    {
    public:
        explicit RefCountImplCore(const void* const* apVtable) : vtable(Scaleform_RefCountImplCore_vftable), RefCount(1) { vtable = apVtable; }

        ~RefCountImplCore();

        const void* const* vtable;   // 0x00
        volatile int RefCount;       // 0x08
    };

    class File : public RefCountImplCore
    {
    public:
        explicit File(const void* const* apVtable) : RefCountImplCore(apVtable) {}
    };

    class FILEFile : public File
    {
    public:
        FILEFile(const String& fileName, int flags, int mode);

    private:
        void init();

        String FileName;   // 0x10
        bool Opened;       // 0x18
        _iobuf* fs;        // 0x20
        int OpenFlags;     // 0x28
        int ErrorCode;     // 0x2C
        int LastOp;        // 0x30
    };

    // Remembers the name and open flags, then opens the file.
    // src: PC_PDB_2019 0x14241bf70
    FILEFile::FILEFile(const String& fileName, int flags, int mode)
        : File(Scaleform_FILEFile_vftable), FileName(fileName)
    {
        OpenFlags = flags;
        init();
    }
}
}   // namespace ns_Scaleform_FILEFile_ctor_String

// @f4 0x14241c060  Scaleform/kernel/SF_FileFILE.cpp:201
namespace ns_Scaleform_FILEFile_ctor_char {
extern "C" const void* const Scaleform_RefCountImplCore_vftable[];
extern "C" const void* const Scaleform_FILEFile_vftable[];

namespace Scaleform {
class String {
    uintptr_t heapAndData;

public:
    explicit String(const char* value);
    ~String();
};

class RefCountImplCore {
protected:
    const void* const* vtable;
    volatile long refCount;

    explicit RefCountImplCore(const void* const* derivedDispatch) : vtable(Scaleform_RefCountImplCore_vftable), refCount(1)
    {
        vtable = derivedDispatch;
    }
    ~RefCountImplCore();
};

class FILEFile : public RefCountImplCore {
    String fileName;
    bool opened;
    FILE* stream;
    int openFlags;
    int errorCode;
    int lastOperation;

    void init();

public:
    FILEFile(const char* path, int flags, int mode);
};

// src: reasoned; initializes the file object, copies the path, then opens the stream.
FILEFile::FILEFile(const char* pfileName, int flags, int)
    : RefCountImplCore(Scaleform_FILEFile_vftable), fileName(pfileName)
{
    openFlags = flags;
    init();
}
}
}   // namespace ns_Scaleform_FILEFile_ctor_char
