// Functions of Scaleform/kernel/SF_File in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include <new>
#include "shared/MemoryHeap.h"
#include "shared/ScaleformHeap.h"

// @f4 0x14239d8a0  Scaleform/kernel/SF_File.cpp:46
namespace ns_Scaleform_BufferedFile_ctor_SF_File {
// rewrite: vol (insights L0646)

// src: PC_PDB_2019 0x14239d8a0 (declaration types; members are read and written at byte offsets)

extern uint64_t Scaleform_Memory_pGlobalHeap;
extern uint8_t Scaleform_RefCountImplCore_vftable[];
extern uint8_t Scaleform_BufferedFile_vftable[];

struct Vol_8_uint32_t
{
    uint8_t pad0[0x8];
    uint32_t volatile f;
};

uint64_t Scaleform_BufferedFile_ctor_SF_File(uint8_t* self)
{
    uint64_t t0;
    uint64_t t1;
    uint64_t r2;
    uint8_t* t3;
    *(uint64_t*)(self) = (uint64_t)Scaleform_RefCountImplCore_vftable;
    ((Vol_8_uint32_t*)(self))->f = 1;
    *(uint64_t*)(self + 0x10) = (uint64_t)0;
    *(uint64_t*)(self) = (uint64_t)Scaleform_BufferedFile_vftable;
    t0 = Scaleform_Memory_pGlobalHeap;
    t1 = *(uint64_t*)((uint8_t*)(uint8_t*)t0);
    r2 = ((uint64_t (*)(uint64_t, uint32_t, uint32_t, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)t1 + 0x48))(t0, 0x1ff8, 1, 0);
    t3 = *(uint8_t**)((uint8_t*)(uint8_t*)t1 + 0x48);
    *(uint64_t*)(self + 0x20) = (uint64_t)0;
    *(uint64_t*)(self + 0x30) = (uint64_t)0;
    *(uint64_t*)(self + 0x18) = r2;
    *(uint32_t*)(self + 0x28) = 0;
    return (uint64_t)self;
}
}   // namespace ns_Scaleform_BufferedFile_ctor_SF_File

// @f4 0x14239d910  Scaleform/kernel/SF_File.cpp:56
namespace ns_Scaleform_BufferedFile_ctor_File {
// src: PC_PDB_2019 0x14239d910

// Addresses taken from the image: two vftables of the class chain and the
// reflective reference-count helper that File inherits.
extern char Scaleform_RefCountImplCore_vftable;                  // Scaleform::RefCountImplCore vftable
extern char Scaleform_DelegatedFile_vftable;                  // Scaleform::DelegatedFile vftable
extern char Scaleform_BufferedFile_vftable;                  // Scaleform::BufferedFile vftable
extern void Scaleform_RefCountImpl_AddRef(void* pobject);   // Scaleform::RefCountVImpl::AddRef

namespace Scaleform
{
    // The heap the file buffer is taken from. Only the allocation entry point
    // (slot 9) is used here; the earlier slots belong to the heap's own interface.
    class MemoryHeap
    {
    public:
        virtual void Unused00();
        virtual void Unused01();
        virtual void Unused02();
        virtual void Unused03();
        virtual void Unused04();
        virtual void Unused05();
        virtual void Unused06();
        virtual void Unused07();
        virtual void Unused08();
        virtual void* Alloc(unsigned __int64 size, unsigned __int64 align, unsigned int flags);
    };

    // The file interface. Only the 64-bit stream position (slot 5) is used here.
    class File
    {
    public:
        virtual bool IsValid();
        virtual bool IsWritable();
        virtual bool IsReadable();
        virtual int GetErrorCode();
        virtual int Tell();
        virtual unsigned __int64 LTell();
    };

    // A file that reads through its own buffer, delegating the real work to the
    // file it wraps. The inherited reference count and the delegated file live
    // at the top of the object, the buffer state below them.
    class BufferedFile
    {
    public:
        enum BufferModeType
        {
            Mode_Buffered = 0,
            Mode_NotBuffered = 1
        };

        BufferedFile(File* pfile);

        void* volatile vftable;             // 0x00
        volatile int RefCount;              // 0x08
        unsigned int RefCountPad;           // 0x0c
        File* volatile pFile;               // 0x10
        unsigned char* volatile pBuffer;    // 0x18
        BufferModeType BufferMode;          // 0x20
        unsigned int Pos;                   // 0x24
        unsigned int DataSize;              // 0x28
        unsigned int DataSizePad;           // 0x2c
        unsigned __int64 volatile FilePos;  // 0x30
    };

    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // the streaming heap
}

using Scaleform::BufferedFile;
using Scaleform::File;
using Scaleform::MemoryHeap;

Scaleform::BufferedFile::BufferedFile(Scaleform::File* pfile)
{
    // Start as a plain reference-counted core, then as the delegating file,
    // then hand the buffer over to the file it wraps.
    vftable = &Scaleform_RefCountImplCore_vftable;
    RefCount = 1;
    vftable = &Scaleform_DelegatedFile_vftable;
    if (pfile)
        Scaleform_RefCountImpl_AddRef(pfile);
    pFile = pfile;
    vftable = &Scaleform_BufferedFile_vftable;

    pBuffer = (unsigned char*)Scaleform_Memory_pGlobalHeap->Alloc(0x1ff8, 1, 0);
    BufferMode = Mode_Buffered;
    FilePos = pfile->LTell();
    Pos = 0;
    DataSize = 0;
}
}   // namespace ns_Scaleform_BufferedFile_ctor_File

// @f4 0x14239d9a0  Scaleform/kernel/SF_File.cpp:68
namespace ns_Scaleform_BufferedFile_dtor {
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern void* const Scaleform_BufferedFile_vftable[];

struct RefCountImpl;
struct MovieResource;
void Scaleform_BufferedFile_FlushBuffer(MovieResource* resource);
void Scaleform_RefCountImpl_Release(RefCountImpl* object);
void Scaleform_RefCountImplCore_dtor(MovieResource* resource);

struct MovieResource {
    const void* const* vtable;
    uint64_t unk08;
    RefCountImpl* owner;
    void* buffer;
};

// Destroys the resource (non-deleting).
void Scaleform_BufferedFile_dtor(MovieResource* resource) {
    resource->vtable = Scaleform_BufferedFile_vftable;
    if (resource->owner) {
        Scaleform_BufferedFile_FlushBuffer(resource);
    }
    if (resource->buffer) {
        Scaleform_Memory_pGlobalHeap->Free(resource->buffer);
    }
    if (resource->owner) {
        Scaleform_RefCountImpl_Release(resource->owner);
    }
    Scaleform_RefCountImplCore_dtor(resource);
}
}   // namespace ns_Scaleform_BufferedFile_dtor

// @f4 0x14239d9f0
struct ScaleformReference;


struct ResourceOwner {
    const void* const* dispatch;
    uint32_t referenceCount;
    ScaleformReference* resource;
    void* buffer;
};

extern "C" {
    extern const void* const Scaleform_BufferedFile_vftable[];
    extern ScaleformHeap* Scaleform_Memory_pGlobalHeap;
    void Scaleform_BufferedFile_FlushBuffer(ResourceOwner*);
    void Scaleform_RefCountImpl_Release(ScaleformReference*);
    void Scaleform_RefCountImplCore_dtor(ResourceOwner*);
}

ResourceOwner* Scaleform_BufferedFile_scalar_deleting_dtor(ResourceOwner* owner, unsigned flags)
{
    owner->dispatch = Scaleform_BufferedFile_vftable;
    if (owner->resource)
        Scaleform_BufferedFile_FlushBuffer(owner);
    if (owner->buffer)
        Scaleform_Memory_pGlobalHeap->Free(owner->buffer);
    if (owner->resource)
        Scaleform_RefCountImpl_Release(owner->resource);
    Scaleform_RefCountImplCore_dtor(owner);
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(owner);
    return owner;
}

// @f4 0x14239da70  Scaleform/kernel/SF_File.cpp:401
namespace ns_Scaleform_BufferedFile_BytesAvailable {
typedef int32_t (*Slot)(void *object);

int32_t Scaleform_BufferedFile_BytesAvailable(void *object) {
  char *bytes = static_cast<char *>(object);
  void *nested = *reinterpret_cast<void **>(bytes + 0x10);
  Slot *slots = *static_cast<Slot **>(nested);
  int32_t result = slots[0x0c](nested);
  switch (*reinterpret_cast<int32_t *>(bytes + 0x20)) {
  case 1:
    return *reinterpret_cast<int32_t *>(bytes + 0x28) -
           *reinterpret_cast<int32_t *>(bytes + 0x24) + result;
  case 2:
    result -= *reinterpret_cast<int32_t *>(bytes + 0x24);
    if (result < 0) {
      return 0;
    }
    break;
  default:
    break;
  }
  return result;
}
}   // namespace ns_Scaleform_BufferedFile_BytesAvailable

// @f4 0x14239dac0  Scaleform/kernel/SF_File.cpp:553
namespace ns_Scaleform_BufferedFile_ChangeSize {
struct BufferedFile;
class File;

struct BufferedFile
{
	char pad00[0x10];
	File* p10;
};

class File
{

public:
	virtual void V0();
	virtual void GetFilePath();
	virtual void IsValid();
	virtual void IsWritable();
	virtual void Tell();
	virtual void LTell();
	virtual void GetLength();
	virtual void LGetLength();
	virtual void GetErrorCode();
	virtual void Write();
	virtual void Read();
	virtual void SkipBytes();
	virtual void BytesAvailable();
	virtual void Flush();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17(unsigned int);
};

void Scaleform_BufferedFile_FlushBuffer();

void Scaleform_BufferedFile_ChangeSize(BufferedFile* apThis, int newSize)
{
	Scaleform_BufferedFile_FlushBuffer();
	apThis->p10->V17((unsigned int)newSize);
}
}   // namespace ns_Scaleform_BufferedFile_ChangeSize

// @f4 0x14239daf0  Scaleform/kernel/SF_File.cpp:586
namespace ns_Scaleform_BufferedFile_Close {
extern "C" void Scaleform_BufferedFile_FlushBuffer(void* object);

struct File
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
};

struct BufferedFile
{
    uint8_t unknown000[0x10];
    File* pFile;
    uint8_t unknown018[0x8];
    uint32_t state;
};

void Scaleform_BufferedFile_Close(BufferedFile* object)
{
    switch (object->state)
    {
    case 1:
        object->state = 0;
        break;
    case 2:
        Scaleform_BufferedFile_FlushBuffer(object);
        object->pFile->unknown098();
        return;
    }
    object->pFile->unknown098();
}
}   // namespace ns_Scaleform_BufferedFile_Close

// @f4 0x14239dc10  Scaleform/kernel/SF_File.cpp:421
namespace ns_Scaleform_BufferedFile_Flush {
struct BufferedFile;
class File;

struct BufferedFile
{
	char pad00[0x10];
	File* p10;
};

class File
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
};

void Scaleform_BufferedFile_FlushBuffer();

void Scaleform_BufferedFile_Flush(BufferedFile* apThis)
{
	Scaleform_BufferedFile_FlushBuffer();
	apThis->p10->V13();
}
}   // namespace ns_Scaleform_BufferedFile_Flush

// @f4 0x14239dc30  Scaleform/kernel/SF_File.cpp:118
namespace ns_Scaleform_BufferedFile_FlushBuffer {
struct File
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual int32_t Write(const void* buffer, uint32_t bytes);
    virtual void Slot50();
    virtual void Slot58();
    virtual void Slot60();
    virtual void Slot68();
    virtual void Slot70();
    virtual int64_t Seek(int64_t offset, uint32_t origin);
};

struct BufferedFile
{
    const void* vtable;
    uint32_t referenceCount;
    File* stream;
    void* buffer;
    uint32_t BufferMode;
    int32_t cursor;
    int32_t readLimit;
    int64_t streamPosition;
    void FlushBuffer();
};

void BufferedFile::FlushBuffer()
{
    switch (BufferMode)
    {
    case 2:
        streamPosition += stream->Write(buffer, cursor);
        cursor = 0;
        break;
    case 1:
        if (readLimit != cursor)
            streamPosition = stream->Seek(cursor - readLimit, 1);
        cursor = 0;
        readLimit = 0;
        break;
    }
}
}   // namespace ns_Scaleform_BufferedFile_FlushBuffer

// @f4 0x14239dca0  Scaleform/kernel/SF_File.cpp:195
namespace ns_Scaleform_BufferedFile_GetLength {
struct File
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual int unknown020();
    virtual void unknown028();
    virtual int unknown030();
};

struct BufferedFile
{
    uint8_t unknown000[0x10];
    File* unknown010;
    uint8_t unknown018[0x8];
    uint32_t unknown020;
    uint32_t unknown024;
};

int Scaleform_BufferedFile_GetLength(BufferedFile* object)
{
    int result = object->unknown010->unknown030();
    if (result != -1 && object->unknown020 == 2)
    {
        int total = object->unknown010->unknown020() + object->unknown024;
        if (total > result)
            result = total;
    }
    return result;
}
}   // namespace ns_Scaleform_BufferedFile_GetLength

// @f4 0x14239dcf0  Scaleform/kernel/SF_File.cpp:616
const char* Scaleform_GetShortFilename(const char* path)
{
    uint64_t length = strlen(path);
    while (length != 0)
    {
        char ch = path[length];
        if (ch == '\\' || ch == '/')
            return path + length + 1;
        --length;
    }
    return path;
}

// @f4 0x14239dd30  Scaleform/kernel/SF_File.cpp:207
namespace ns_Scaleform_BufferedFile_LGetLength {
struct File
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual int64_t unknown028();
    virtual void unknown030();
    virtual int64_t unknown038();
};

struct BufferedFile
{
    uint8_t unknown000[0x10];
    File* virtualObject;
    uint8_t unknown018[0x8];
    uint32_t unknown020;
    uint32_t unknown024;
};

int64_t Scaleform_BufferedFile_LGetLength(BufferedFile* object)
{
    int64_t result = object->virtualObject->unknown038();
    if (result != -1)
    {
        if (object->unknown020 == 2)
        {
            int64_t value = object->virtualObject->unknown028() + object->unknown024;
            if (value > result)
                result = value;
        }
    }
    return result;
}
}   // namespace ns_Scaleform_BufferedFile_LGetLength

// @f4 0x14239dd80  Scaleform/kernel/SF_File.cpp:493
namespace ns_Scaleform_BufferedFile_LSeek {
struct File {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void unk60() = 0;
    virtual void unk68() = 0;
    virtual void unk70() = 0;
    virtual uint64_t unk78(uint64_t value, uint32_t direction) = 0;
};

struct BufferedFile {
    uint64_t unk00;
    uint64_t unk08;
    File* source;
    uint64_t unk18;
    uint32_t mode;
    uint32_t current;
    uint32_t maximum;
    uint64_t base;
};

void Scaleform_BufferedFile_FlushBuffer(BufferedFile* timer, uint64_t delta, uint32_t direction);

uint64_t Scaleform_BufferedFile_LSeek(BufferedFile* timer, __int64 offset, int origin)
{
    uint64_t value = offset;
    if (timer->mode == 1) {
        if (origin == 1) {
            uint32_t next = timer->current + (uint32_t)offset;
            if (next <= timer->maximum) {
                timer->current = next;
                return timer->base - timer->maximum + next;
            }
            uint64_t span = timer->base - timer->maximum;
            uint64_t carried = offset + timer->current;
            origin = 0;
            timer->current = 0;
            timer->maximum = 0;
            value = carried + span;
        } else if (origin == 0) {
            uint64_t check = (uint64_t)timer->maximum - timer->base + offset;
            if (check <= timer->maximum) {
                timer->current = timer->maximum - (uint32_t)timer->base + (uint32_t)offset;
                return offset;
            }
            timer->current = 0;
            timer->maximum = 0;
        } else {
            Scaleform_BufferedFile_FlushBuffer(timer, offset, origin);
        }
    } else {
        Scaleform_BufferedFile_FlushBuffer(timer, offset, origin);
    }
    timer->base = timer->source->unk78(value, origin);
    return timer->base;
}
}   // namespace ns_Scaleform_BufferedFile_LSeek

// @f4 0x14239de50  Scaleform/kernel/SF_File.cpp:180
struct Cursor_139de50;

struct CursorSource_139de50 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual int64_t unk28();
};

struct Cursor_139de50 {
    uint64_t unk00;
    uint64_t unk08;
    CursorSource_139de50* source;
    int32_t mode;
    uint32_t unk1C;
    int32_t mode20;
    uint32_t offset24;
    uint32_t base28;
    uint32_t unk2C;
    int64_t baseOffset;
};

int64_t Scaleform_BufferedFile_LTell(Cursor_139de50* cursor)
{
    if (cursor->mode20 == 1)
    {
        uint32_t base = cursor->base28;
        uint64_t length = cursor->offset24;
        return (int64_t)(length - base) + cursor->baseOffset;
    }

    int64_t position = cursor->source->unk28();
    if (position != -1 && cursor->mode20 == 2)
        position += cursor->offset24;
    return position;
}

// @f4 0x14239dea0  Scaleform/kernel/SF_File.cpp:142
// The object whose state is advanced by this routine.  Offsets are the stand-in fields the code touches.
struct Scaleform_BufferedFile_LoadBuffer_Obj {
    void* field00;
    void* field08;
    void* reader;
    void* buffer;
    int state;
    int field24;
    int field28;
    int field2c;
    long long acc;
};

// Read method at vtable slot 0x50 of the reader object.
struct Scaleform_BufferedFile_LoadBuffer_Reader {
    void* unused[10];
    int (*read)(void* self, void* buf, unsigned int size);
};

void Scaleform_BufferedFile_LoadBuffer(Scaleform_BufferedFile_LoadBuffer_Obj* self) {
    if (self->state == 1) {
        Scaleform_BufferedFile_LoadBuffer_Reader* vtbl = *(Scaleform_BufferedFile_LoadBuffer_Reader**)self->reader;
        int result = vtbl->read(self->reader, self->buffer, 0x1ff8);
        self->field24 = 0;
        if (result < 0) result = 0;
        self->field28 = result;
        self->acc += (unsigned int)result;
    }
}

// @f4 0x14239dee0  Scaleform/kernel/SF_File.cpp:271
#pragma push_macro("FILEBUFFER_SIZE")
#pragma push_macro("FILEBUFFER_TOLERANCE")
namespace ns_Scaleform_BufferedFile_Read {
// src: Scaleform GFx 4.3.28, Src/Kernel/SF_File.cpp, BufferedFile::Read
// src: PC_PDB_2019 0x14239dee0

extern "C" void* memcpy(void*, const void*, size_t);

#define FILEBUFFER_SIZE (8192 - 8)
#define FILEBUFFER_TOLERANCE 4096

namespace Scaleform {

typedef unsigned char UByte;
typedef unsigned long long UInt64;

class File
{
public:
    virtual ~File();
    virtual void* v1();
    virtual void* v2();
    virtual void* v3();
    virtual void* v4();
    virtual void* v5();
    virtual void* v6();
    virtual void* v7();
    virtual void* v8();
    virtual void* v9();
    virtual int Read(UByte* pbuffer, int numBytes);
};

class DelegatedFile : public File
{
protected:
    void* pad08;
    File* pFile;
};

class BufferedFile : public DelegatedFile
{
protected:
    enum BufferModeType
    {
        NoBuffer,
        ReadBuffer,
        WriteBuffer
    };

    UByte*         pBuffer;
    BufferModeType BufferMode;
    unsigned       Pos;
    unsigned       DataSize;
    UInt64         FilePos;

    bool SetBufferMode(BufferModeType mode)
    {
        if (!pBuffer)
            return false;
        if (mode == BufferMode)
            return true;

        FlushBuffer();

        BufferMode = mode;
        Pos        = 0;
        DataSize   = 0;
        return 1;
    }
    void FlushBuffer();
    void LoadBuffer()
    {
        if (BufferMode == ReadBuffer)
        {
            int sz   = pFile->Read(pBuffer, FILEBUFFER_SIZE);
            DataSize = sz < 0 ? 0 : (unsigned)sz;
            Pos      = 0;
            FilePos  += DataSize;
        }
    }

public:
    virtual int Read(UByte* pdestBuffer, int numBytes);
};

int BufferedFile::Read(UByte* pdestBuffer, int numBytes)
{
    if ((BufferMode == ReadBuffer) || SetBufferMode(ReadBuffer))
    {
        if ((int)(DataSize - Pos) >= numBytes)
        {
            memcpy(pdestBuffer, pBuffer + Pos, numBytes);
            Pos += numBytes;
            return numBytes;
        }

        int readBytes = DataSize - Pos;
        memcpy(pdestBuffer, pBuffer + Pos, readBytes);
        numBytes    -= readBytes;
        pdestBuffer += readBytes;
        Pos = DataSize;

        if (numBytes > FILEBUFFER_TOLERANCE)
        {
            numBytes = pFile->Read(pdestBuffer, numBytes);
            if (numBytes > 0)
            {
                FilePos += numBytes;
                Pos = DataSize = 0;
            }
            return readBytes + ((numBytes == -1) ? 0 : numBytes);
        }

        LoadBuffer();
        if ((int)(DataSize - Pos) < numBytes)
            numBytes = (int)DataSize - Pos;

        memcpy(pdestBuffer, pBuffer + Pos, numBytes);
        Pos += numBytes;
        return numBytes + readBytes;
    }
    int sz = pFile->Read(pdestBuffer, numBytes);
    if (sz > 0)
        FilePos += sz;
    return sz;
}

}
}   // namespace ns_Scaleform_BufferedFile_Read
#pragma pop_macro("FILEBUFFER_SIZE")
#pragma pop_macro("FILEBUFFER_TOLERANCE")

// @f4 0x14239e030  Scaleform/kernel/SF_File.cpp:428
namespace ns_Scaleform_BufferedFile_Seek {
namespace Scaleform
{

class File
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual int Seek(int offset, int origin);
};

class DelegatedFile
{
public:
    virtual ~DelegatedFile();
    uint32_t refCount;
    File* pFile;
};

class BufferedFile : public DelegatedFile
{
public:
    enum BufferModeType
    {
        NoBuffer = 0,
        ReadBuffer = 1,
        WriteBuffer = 2
    };

    unsigned char* pBuffer;
    BufferModeType BufferMode;
    unsigned int Pos;
    unsigned int DataSize;
    uint64_t FilePos;

protected:
    void FlushBuffer();
public:
    virtual int Seek(int offset, int origin);
};

// src: PC_PDB_2019 0x14239e030
int BufferedFile::Seek(int offset, int origin)
{
    if (BufferMode == ReadBuffer)
    {
        if (origin == 1)
        {
            if (Pos + offset <= DataSize)
            {
                Pos += offset;
                return static_cast<int>(FilePos - DataSize + Pos);
            }
            origin = 0;
            offset += static_cast<int>(FilePos - DataSize + Pos);
            Pos = 0;
            DataSize = 0;
        }
        else if (origin == 0)
        {
            if (static_cast<uint64_t>(static_cast<uint32_t>(offset)) - FilePos + DataSize <= DataSize)
            {
                Pos = static_cast<unsigned int>(offset - (FilePos - DataSize));
                return offset;
            }
            Pos = 0;
            DataSize = 0;
        }
        else
        {
            FlushBuffer();
        }
    }
    else
    {
        FlushBuffer();
    }

    FilePos = pFile->Seek(offset, origin);
    return static_cast<int>(FilePos);
}

} // namespace Scaleform
}   // namespace ns_Scaleform_BufferedFile_Seek

// @f4 0x14239e100  Scaleform/kernel/SF_File.cpp:97
// Switches the controller to a new state: fails without a target (+0x18); same state is a no-op success; otherwise
// leaves the current state (Scaleform_BufferedFile_FlushBuffer), and entering state 2 also needs the handler (+0x10) to agree (virtual
// slot 3). On success the state is stored and its two counters reset. Real names unknown.

class Handler
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual bool CanEnter();   // slot 3
};

struct Controller
{
    bool SetState(int32_t newState);
    void Scaleform_BufferedFile_FlushBuffer();

    char unk00[0x10];
    Handler* handler;   // 10
    void* target;                // 18
    int32_t state;               // 20
    int32_t counter;             // 24
    int32_t elapsed;             // 28
};

bool Controller::SetState(int32_t newState)
{
    if (!target)
        return false;
    if (newState == state)
        return true;
    Scaleform_BufferedFile_FlushBuffer();
    if (newState == 2 && (!handler || !handler->CanEnter()))
        return false;
    state = newState;
    counter = 0;
    elapsed = 0;
    return true;
}

// @f4 0x14239e160  Scaleform/kernel/SF_File.cpp:373
namespace ns_Scaleform_BufferedFile_SkipBytes {
namespace Scaleform {

class DelegatedFile {
public:
    virtual ~DelegatedFile();
    virtual const char* GetFilePath();
    virtual bool IsValid();
    virtual bool IsWritable();
    virtual int Tell();
    virtual uint64_t LTell();
    virtual int GetLength();
    virtual uint64_t LGetLength();
    virtual int GetErrorCode();
    virtual int Write(const unsigned char* pbuffer, int numBytes);
    virtual int Read(unsigned char* pbuffer, int numBytes);
    virtual int SkipBytes(int numBytes);

    int RefCount;
    int Pad0C;
    DelegatedFile* pFile;
};

class BufferedFile : public DelegatedFile {
public:
    enum BufferModeType {
        NoBuffer = 0,
        ReadBuffer = 1,
        WriteBuffer = 2
    };

    virtual int SkipBytes(int numBytes);

    unsigned char* pBuffer;
    BufferModeType BufferMode;
    unsigned int Pos;
    unsigned int DataSize;
    uint64_t FilePos;
};

// src: PC_PDB_2019 0x14239e160
int BufferedFile::SkipBytes(int numBytes) {
    int skipped = 0;

    if (BufferMode == ReadBuffer) {
        skipped = static_cast<int>(DataSize - Pos);
        if (skipped >= numBytes) {
            skipped = numBytes;
        }
        Pos += skipped;
        numBytes -= skipped;
    }

    if (numBytes) {
        int res = pFile->SkipBytes(numBytes);
        if (res != -1) {
            skipped += res;
            Pos = 0;
            DataSize = 0;
            FilePos += res;
        } else if (skipped <= 0) {
            skipped = -1;
        }
    }

    return skipped;
}

} // namespace Scaleform
}   // namespace ns_Scaleform_BufferedFile_SkipBytes

// @f4 0x14239e1d0  Scaleform/kernel/SF_File.cpp:164
namespace ns_Scaleform_BufferedFile_Tell {
class File
{
public:
    virtual void v0();
    virtual void GetFilePath();
    virtual void IsValid();
    virtual void IsWritable();
    virtual int GetSize();
};

struct BufferedFile
{
    char pad0[0x10];
    File* stream;   // 0x10
    char pad1[8];
    int BufferMode;                   // 0x20
    uint32_t Pos;               // 0x24
    uint32_t DataSize;             // 0x28
    char pad2[4];
    uint64_t FilePos;             // 0x30

    int Scaleform_BufferedFile_Tell();
};

int BufferedFile::Scaleform_BufferedFile_Tell()
{
    if (BufferMode == 1)
        return (int)(FilePos + Pos - DataSize);
    int size = stream->GetSize();
    if (size != -1 && BufferMode == 2)
        size += Pos;
    return size;
}
}   // namespace ns_Scaleform_BufferedFile_Tell

// @f4 0x14239e210  Scaleform/kernel/SF_File.cpp:242
namespace ns_Scaleform_BufferedFile_Write {
// The stream a buffered writer sits on (only the slots used here).
class File
{
public:
	virtual void v00();
	virtual void GetFilePath();
	virtual void IsValid();
	virtual bool IsWritable();                                // 0x18
	virtual void Tell(); virtual void LTell(); virtual void GetLength(); virtual void LGetLength(); virtual void GetErrorCode();
	virtual int Write(const void* data, int size);            // 0x48
	virtual void Read(); virtual void SkipBytes(); virtual void BytesAvailable(); virtual void Flush(); virtual void v0e();
	virtual int64_t Seek(int64_t offset, int origin);         // 0x78
};

// A stream with an 0x1ff8-byte buffer that is shared between reading and writing.
class BufferedFile
{
public:
	enum Mode
	{
		kModeRead = 1,
		kModeWrite = 2
	};

	char pad00[0x10];
	File* stream;     // 0x10
	char* buffer;          // 0x18
	int mode;              // 0x20
	int bufferUsed;        // 0x24
	int bufferRead;        // 0x28
	int64_t position;      // 0x30

	void Scaleform_BufferedFile_FlushBuffer();
	int BufferedWrite(const void* data, int size);
};

// Writes size bytes: small writes are gathered in the buffer, large ones go straight to the stream.
// Returns the number of bytes written.
// src: reasoned name (buffered stream write path)
int BufferedFile::BufferedWrite(const void* psourceBuffer, int numBytes)
{
	if (mode != kModeWrite)
	{
		if (!buffer)
			goto direct;
		Scaleform_BufferedFile_FlushBuffer();
		if (!stream || !stream->IsWritable())
			goto direct;
		mode = kModeWrite;
		bufferUsed = 0;
		bufferRead = 0;
	}
	if (0x1ff8 - bufferUsed < numBytes)
	{
		switch (mode)
		{
		case kModeRead:
			if (bufferRead != bufferUsed)
				position = stream->Seek(bufferUsed - bufferRead, 1);
			bufferUsed = 0;
			bufferRead = 0;
			break;
		case kModeWrite:
			position += stream->Write(buffer, bufferUsed);
			bufferUsed = 0;
			break;
		}
		if (numBytes > 0x1000)
		{
direct:
			int written = stream->Write(psourceBuffer, numBytes);
			if (written > 0)
				position += written;
			return written;
		}
	}
	memcpy(buffer + (unsigned int)bufferUsed, psourceBuffer, numBytes);
	bufferUsed += numBytes;
	return numBytes;
}
}   // namespace ns_Scaleform_BufferedFile_Write
