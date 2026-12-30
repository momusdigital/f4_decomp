// Functions of Havok/common/base/system/io/platform/stdio/hkStdioStreamReader in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <new>
#include <stdio.h>
#include <windows.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141896c80  Havok/common/base/system/io/platform/stdio/hkStdioStreamReader.cpp:33
namespace ns_hkStdioStreamReader_ctor {
struct hkStdioStreamReader;

struct hkStdioStreamReader
{
    void* m0; // +0x0
    unsigned int m_memSizeAndRefCount; // +0x8
    uint8_t padc[0x4];
    void* m_handle; // +0x10
    unsigned char m_isOk; // +0x18
};

extern unsigned char hkStdioStreamReader_vftable[];

hkStdioStreamReader* hkStdioStreamReader_ctor(hkStdioStreamReader* apArg1, void* handle)
{
    apArg1->m_memSizeAndRefCount = 0xffff0001;
    apArg1->m0 = hkStdioStreamReader_vftable;
    apArg1->m_handle = handle;
    apArg1->m_isOk = (handle != 0);
    return apArg1;
}
}   // namespace ns_hkStdioStreamReader_ctor

// @f4 0x141896cb0  Havok/common/base/system/io/platform/stdio/hkStdioStreamReader.cpp:37
namespace ns_hkStdioStreamReader_dtor {
extern void* hkStdioStreamReader_vftable;
extern void* hkBaseObject_vftable;
extern void (*imp_fclose)(void* stream);

struct hkStdioStreamReader {
    void* vftable;
    void* unk08;
    void* m_handle;
};

void hkStdioStreamReader_dtor(hkStdioStreamReader* reader)
{
    reader->vftable = &hkStdioStreamReader_vftable;
    if (reader->m_handle != 0)
        imp_fclose(reader->m_handle);
    reader->vftable = &hkBaseObject_vftable;
}
}   // namespace ns_hkStdioStreamReader_dtor

// @f4 0x141896cf0  Havok/common/base/system/io/platform/stdio/hkStdioStreamReader.cpp:45
// hkStdioStreamReader (Havok): stream reader over a stdio file handle.
class hkStdioStreamReader
{
public:
    virtual int read(void* buf, int nbytes);

    int m_memSizeAndRefCount;
    int unk0c;
    void* m_handle;
    char m_isOk;
};

// src: PC_PDB_2019 0x141896cf0
int hkStdioStreamReader::read(void* buf, int nbytes)
{
    int nread = (int)fread(buf, 1, nbytes, (FILE*)m_handle);
    if (nread <= 0)
    {
        m_isOk = false;
    }
    return nread;
}

// @f4 0x141896d30  Havok/common/base/system/io/platform/stdio/hkStdioStreamReader.cpp:56
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

struct Object2
{
    unsigned char m0; // +0x0
};


Object2* hkStdioStreamReader_isOk(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->m18;
    return apArg2;
}

// @f4 0x141896d40  Havok/common/base/system/io/platform/stdio/hkStdioStreamReader.cpp:61
struct Stream
{
    char unk00[0x10];
    FILE* file;
    bool ok;
};

int hkStdioStreamReader_peek(Stream* stream, void* buffer, int count)
{
    FILE* file = stream->file;
    int read = (int)fread(buffer, 1, (size_t)count, file);
    if (fseek(file, -read, 1) < 0 || read == 0)
        stream->ok = false;
    return read;
}

// @f4 0x141896db0  Havok/common/base/system/io/platform/stdio/hkStdioStreamReader.cpp:74
struct FileHandle
{
    uint64_t unk00;
    uint64_t unk08;
    void* stream;
    uint8_t succeeded;
};

int* hkStdioStreamReader_seek(FileHandle* handle, int* result, int offset, int origin)
{
    if (fseek((FILE*)handle->stream, offset, origin) == 0) {
        handle->succeeded = 1;
        *result = 0;
    } else {
        *result = 1;
        handle->succeeded = 0;
    }
    return result;
}

// @f4 0x141896e10  Havok/common/base/system/io/platform/stdio/hkStdioStreamReader.cpp:85
struct StreamHolder
{
    uint64_t unk00;
    uint64_t unk08;
    FILE* file;
};

long hkStdioStreamReader_tell(StreamHolder* holder)
{
    return ftell(holder->file);
}

// @f4 0x141896e20  Havok/common/base/system/io/reader/hkStreamReader.h:53
namespace ns_hkSeekableStreamReader_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class hkMemoryAllocator
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    hkMemoryAllocator* handler;
};

void hkSeekableStreamReader_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkSeekableStreamReader_operator_new

// @f4 0x141896e50
namespace ns_hkStdioStreamReader_scalar_deleting_dtor {
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;




extern void hkStdioStreamReader_dtor(hkReferencedObject* self);

void* hkStdioStreamReader_scalar_deleting_dtor(hkReferencedObject* self, unsigned int flags)
{
    hkStdioStreamReader_dtor(self);
    if (flags & 1)
    {
        hkReferencedObject::operator delete(self, 0x20);
    }
    return self;
}
}   // namespace ns_hkStdioStreamReader_scalar_deleting_dtor
