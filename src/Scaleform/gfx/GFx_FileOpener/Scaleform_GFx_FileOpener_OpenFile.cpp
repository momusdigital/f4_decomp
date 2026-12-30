#include <intrin.h>

namespace Scaleform {

class MemoryHeap {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9();
    virtual void* Alloc(unsigned __int64 size, void* pinfo); // +0x50
    virtual void v11();
    virtual void Free(void* ptr); // +0x60
};

}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

class String {
public:
    struct DataDesc {
        unsigned __int64 Size;
        volatile long RefCount;
        char Data[1];

        void Release() {
            if (_InterlockedDecrement(&RefCount) == 0)
                Scaleform_Memory_pGlobalHeap->Free(this);
        }
    };

    union {
        DataDesc* pData;
        unsigned __int64 HeapTypeBits;
    };

    String(const char* pdata);
    ~String() {
        DataDesc* d = reinterpret_cast<DataDesc*>(HeapTypeBits & ~static_cast<unsigned __int64>(3));
        d->Release();
    }
};

class SysFile {
public:
    char pad00[0x18];

    void* operator new(unsigned __int64 size) {
        return Scaleform_Memory_pGlobalHeap->Alloc(size, 0);
    }

    SysFile(const String& fileName, int flags, int mode);
};

class FileOpener {
public:
    SysFile* OpenFile(const char* purl, int flags, int mode);
};

SysFile* FileOpener::OpenFile(const char* purl, int flags, int modes) {
    return new SysFile(purl, flags, modes);
}

}
