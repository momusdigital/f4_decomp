// Functions of Scaleform/gfx/GFx_ZLibFile in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include <new>
#include <stdint.h>

// @f4 0x1423ffbc0  Scaleform/gfx/GFx_ZLibFile.cpp:400
namespace ns_Scaleform_GFx_ZLibFile_ctor {
// rewrite: vol (insights L0646)

// src: PC_PDB_2019 0x1423ffbc0 (declaration types; members are read and written at byte offsets)

extern uint64_t Scaleform_Memory_pGlobalHeap;
extern uint8_t Scaleform_RefCountImplCore_vftable[];
extern uint8_t Scaleform_GFx_ZLibFile_vftable[];
uint8_t* Scaleform_GFx_ZLibFileImpl_ctor(uint8_t*, uint8_t*);

struct Vol_0_uint64_t
{
    uint64_t volatile f;
};

uint64_t Scaleform_GFx_ZLibFile_ctor(uint8_t* self, uint8_t* psourceFile)
{
    uint32_t h8;
    uint8_t* v0;
    uint8_t* v1;
    uint8_t* v2;
    uint8_t* v3;
    uint8_t* v4;
    uint8_t* v5;
    uint8_t* v6;
    uint64_t t0;
    uint64_t r1;
    uint64_t t2;
    uint64_t t3;
    uint64_t r4;
    uint8_t* t5;
    uint8_t* r6;
    ((Vol_0_uint64_t*)(self))->f = (uint64_t)Scaleform_RefCountImplCore_vftable;
    *(uint32_t*)(self + 0x8) = 1;
    *(uint64_t*)(self + 0x10) = (uint64_t)0;
    *(uint64_t*)(self) = (uint64_t)Scaleform_GFx_ZLibFile_vftable;
    if (((uint64_t)psourceFile != (uint64_t)0)) {
        t0 = *(uint64_t*)(psourceFile);
        r1 = ((uint64_t (*)(uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)t0 + 0x10))(psourceFile);
        if (((uint8_t)r1 != (uint8_t)0x0)) {
            t2 = Scaleform_Memory_pGlobalHeap;
            h8 = 2;
            t3 = *(uint64_t*)((uint8_t*)(uint8_t*)t2);
            r4 = ((uint64_t (*)(uint64_t, uint8_t*, uint32_t, uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)t3 + 0x70))(t2, self, 0x2080, (uint8_t*)&h8);
            t5 = *(uint8_t**)((uint8_t*)(uint8_t*)t3 + 0x70);
            if ((r4 != (uint64_t)0)) {
                r6 = Scaleform_GFx_ZLibFileImpl_ctor((uint8_t*)r4, psourceFile);
                v0 = r6;
                v1 = r6;
            } else {
                v0 = 0;
                v1 = 0;
            }
            *(uint64_t*)(self + 0x10) = (uint64_t)v0;
            v2 = v0;
            v3 = v1;
        } else {
            v2 = 0;
            v3 = 0;
        }
        v4 = psourceFile;
        v5 = v2;
        v6 = v3;
    } else {
        v4 = 0;
        v5 = 0;
        v6 = Scaleform_GFx_ZLibFile_vftable;
    }
    return (uint64_t)self;
}
}   // namespace ns_Scaleform_GFx_ZLibFile_ctor

// @f4 0x1423ffc60  Scaleform/gfx/GFx_ZLibFile.cpp:77
namespace ns_Scaleform_GFx_ZLibFileImpl_ctor {
// The zlib stream state (Windows x64 layout: uLong is 32 bits).  src: zlib 1.2.7 (z_stream)
struct z_stream {
    const uint8_t* next_in;
    uint32_t avail_in;
    uint32_t total_in;
    uint8_t* next_out;
    uint32_t avail_out;
    uint32_t total_out;
    const char* msg;
    void* state;
    void* (*zalloc)(void* opaque, uint32_t items, uint32_t size);
    void (*zfree)(void* opaque, void* address);
    void* opaque;
    int32_t data_type;
    uint32_t adler;
    uint32_t reserved;
};

int32_t inflateInit_2(z_stream* stream, const char* version, int32_t streamSize);

// The zlib version string the stream is checked against ("1.2.7").
extern const char str_1_2_7[];

void* Scaleform_GFx_ZLibAllocFunc(void* opaque, uint32_t items, uint32_t size);
void Scaleform_GFx_ZLibFreeFunc(void* opaque, void* address);

// The stream compressed data is read from.
class File {
public:
    virtual void Unk00();
    virtual void GetFilePath();
    virtual void IsValid();
    virtual void IsWritable();
    virtual uint32_t GetSize();
};

void Scaleform_RefCountImpl_AddRef(File* source);
void Scaleform_RefCountImpl_Release(File* source);

// A counted pointer to a source stream.  src: modding community (BSTSmartPointer)
class SourcePointer {
public:
    SourcePointer() : object(0) {}
    SourcePointer& operator=(File* incoming) {
        if (incoming) {
            Scaleform_RefCountImpl_AddRef(incoming);
        }
        if (object) {
            Scaleform_RefCountImpl_Release(object);
        }
        object = incoming;
        return *this;
    }
    File* operator->() const { return object; }

    File* object;
};

// The part of the inflated output not handed out yet.
struct PendingRange {
    uint32_t offset;
    uint32_t size;
};

// Inflates data read from a source stream.  src: reasoned name (wraps zlib inflate)
struct InflateReader {
    InflateReader(File* source);

    SourcePointer source;
    z_stream stream;
    uint32_t sourceSize;
    uint32_t sourceRead;
    bool finished;
    uint32_t failed;
    uint32_t pending;
    PendingRange range;
};

// Takes source (holding a reference) and starts inflating it.
InflateReader::InflateReader(File* pin) {
    source = pin;
    sourceSize = pin->GetSize();
    sourceRead = 0;
    finished = false;
    failed = 0;
    z_stream* zs = &stream;
    zs->zalloc = Scaleform_GFx_ZLibAllocFunc;
    zs->opaque = this;
    zs->next_in = 0;
    zs->avail_in = 0;
    zs->next_out = 0;
    zs->zfree = Scaleform_GFx_ZLibFreeFunc;
    zs->avail_out = 0;
    zs->data_type = 0;
    zs->adler = 0;
    zs->reserved = 0;
    if (inflateInit_2(zs, str_1_2_7, sizeof(z_stream)) != 0) {
        failed = 1;
    } else {
        range.offset = 0;
        range.size = 0;
        pending = 0;
    }
}
}   // namespace ns_Scaleform_GFx_ZLibFileImpl_ctor

// @f4 0x1423ffd30  Scaleform/gfx/GFx_ZLibFile.cpp:411
namespace ns_Scaleform_GFx_ZLibFile_dtor {
extern "C" void inflateEnd_2(void* self);
extern "C" void Scaleform_RefCountImpl_Release(void* self);
extern "C" void Scaleform_RefCountImplCore_dtor(void* self);

struct Vtbl {
    uint8_t unk_field_1[32];
    int (__fastcall* getSize)(void*);
    uint8_t unk_field_2[72];
    void (__fastcall* setRange)(void*, uint32_t, void*);
};

struct Vtbl2 {
    uint8_t unk_field_3[96];
    void (__fastcall* release)(void*, void*);
};

struct ZLibFile {
    void* vtbl;
    uint8_t unk08[8];
    void* pImpl;
};

extern "C" void* Scaleform_GFx_ZLibFile_vftable;
extern "C" void* Scaleform_Memory_pGlobalHeap;

extern "C" void Scaleform_GFx_ZLibFile_dtor(ZLibFile* self)
{
    void* rdi = self->pImpl;
    self->vtbl = &Scaleform_GFx_ZLibFile_vftable;
    if (rdi != nullptr) {
        if (*reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rdi) + 0x10) > 0) {
            void** obj = *reinterpret_cast<void***>(rdi);
            Vtbl* vtbl = *reinterpret_cast<Vtbl**>(obj);
            int sz = vtbl->getSize(obj);
            uint32_t count = static_cast<uint32_t>(sz) - *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rdi) + 0x10);
            void** obj2 = *reinterpret_cast<void***>(rdi);
            Vtbl* vtbl2 = *reinterpret_cast<Vtbl**>(obj2);
            vtbl2->setRange(obj2, count, nullptr);
        }
        inflateEnd_2(reinterpret_cast<uint8_t*>(self->pImpl) + 8);
        rdi = self->pImpl;
        if (rdi != nullptr) {
            void* inner = *reinterpret_cast<void**>(rdi);
            if (inner != nullptr) {
                Scaleform_RefCountImpl_Release(inner);
            }
            void* mgr = Scaleform_Memory_pGlobalHeap;
            Vtbl2* vtbl3 = *reinterpret_cast<Vtbl2**>(mgr);
            vtbl3->release(mgr, rdi);
        }
    }
    Scaleform_RefCountImplCore_dtor(self);
}
}   // namespace ns_Scaleform_GFx_ZLibFile_dtor

// @f4 0x1423ffdd0
namespace ns_Scaleform_GFx_ZLibFile_scalar_deleting_dtor {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Size();
	virtual void GetMemoryStats();
	virtual void ContainsBlockImpl();
	virtual void AllocateAlignImpl();
	virtual void DeallocateAlignImpl();
	virtual void TryAllocateImpl();
	virtual void GetName();
	virtual void Allocate();
	virtual void Unknown09();
	virtual void PointerInHeap();
	virtual void TotalSize();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_ZLibFile_dtor(void* apThis);

void* Scaleform_GFx_ZLibFile_scalar_deleting_dtor(void* apThis, unsigned int auiFlags)
{
	Scaleform_GFx_ZLibFile_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_ZLibFile_scalar_deleting_dtor

// @f4 0x1423ffe10
namespace ns_Scaleform_GFx_ZLibFileImpl_scalar_deleting_dtor {
extern "C" void Scaleform_RefCountImpl_Release(void* self);
extern "C" void* Scaleform_Memory_pGlobalHeap;

struct ZLibFileImpl {
    void* ptr;
};

extern "C" ZLibFileImpl* Scaleform_GFx_ZLibFileImpl_scalar_deleting_dtor(ZLibFileImpl* self, uint32_t flags)
{
    if (self->ptr != nullptr) {
        Scaleform_RefCountImpl_Release(self->ptr);
    }
    if (flags & 1) {
        void* obj = Scaleform_Memory_pGlobalHeap;
        void** vtbl = *reinterpret_cast<void***>(obj);
        reinterpret_cast<void(*)(void*, void*)>(vtbl[0xC])(obj, self);
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_ZLibFileImpl_scalar_deleting_dtor

// @f4 0x1423ffe50  Scaleform/gfx/GFx_ZLibFile.cpp:492
namespace ns_Scaleform_GFx_ZLibFile_BytesAvailable {
struct ZLibFile;

struct Vtbl {
    uint8_t unk00[0x70];
    int32_t (__fastcall* fn70)(ZLibFile*, int32_t, int32_t);
};

struct ZLibFile {
    Vtbl* vtable;
    uint8_t unk08[8];
    void* pImpl;
};

struct Sub {
    uint8_t unk00[0x6c];
    int32_t field6c;
    int32_t field70;
};

extern "C" int32_t Scaleform_GFx_ZLibFile_BytesAvailable(ZLibFile* self)
{
    Sub* sub = static_cast<Sub*>(self->pImpl);
    if (sub == nullptr) {
        return 0;
    }
    if (sub->field6c != 0) {
        return 0;
    }
    int32_t saved = sub->field70;
    int32_t a = self->vtable->fn70(self, 0, 2);
    int32_t b = self->vtable->fn70(self, saved, 0);
    return a - saved;
}
}   // namespace ns_Scaleform_GFx_ZLibFile_BytesAvailable

// @f4 0x1423ffeb0  Scaleform/gfx/GFx_ZLibFile.cpp:557
// Always false (a trivial override).
bool Scaleform_GFx_ZLibFile_ChangeSize()
{
    return false;
}

// @f4 0x1423ffec0  Scaleform/gfx/GFx_ZLibFile.cpp:571
namespace ns_Scaleform_GFx_ZLibFile_Close {
extern "C" int inflateEnd_2(void* self);
extern "C" void Scaleform_RefCountImpl_Release(void* self);
extern "C" void* Scaleform_Memory_pGlobalHeap;

struct ZLibFile {
    uint8_t unk00[0x10];
    void* pImpl;
};

struct Inner {
    uint8_t unk00[0x10];
    uint32_t unk10;
};

extern "C" bool Scaleform_GFx_ZLibFile_Close(ZLibFile* self)
{
    void* rdi = self->pImpl;
    if (rdi == nullptr) {
        return false;
    }
    if (reinterpret_cast<Inner*>(rdi)->unk10 > 0) {
        void** vtbl = *reinterpret_cast<void***>(*reinterpret_cast<void**>(rdi));
        int eax = reinterpret_cast<int(*)(void*)>(vtbl[4])(*reinterpret_cast<void**>(rdi));
        void* obj = *reinterpret_cast<void**>(rdi);
        void** vtbl2 = *reinterpret_cast<void***>(obj);
        uint32_t edx = static_cast<uint32_t>(eax - reinterpret_cast<Inner*>(rdi)->unk10);
        reinterpret_cast<void(*)(void*, uint32_t, uint32_t)>(vtbl2[0xe])(obj, edx, 0);
    }
    int esi = inflateEnd_2(reinterpret_cast<uint8_t*>(self->pImpl) + 8);
    void* obj2 = *reinterpret_cast<void**>(self->pImpl);
    void** vtbl3 = *reinterpret_cast<void***>(obj2);
    reinterpret_cast<void(*)(void*)>(vtbl3[0x13])(obj2);
    void* rdi2 = self->pImpl;
    if (rdi2 != nullptr) {
        void* inner = *reinterpret_cast<void**>(rdi2);
        if (inner != nullptr) {
            Scaleform_RefCountImpl_Release(inner);
        }
        void* mgr = Scaleform_Memory_pGlobalHeap;
        void** vtbl4 = *reinterpret_cast<void***>(mgr);
        reinterpret_cast<void(*)(void*, void*)>(vtbl4[0xc])(mgr, rdi2);
    }
    self->pImpl = nullptr;
    return esi == 0;
}
}   // namespace ns_Scaleform_GFx_ZLibFile_Close

// @f4 0x1423fff70  Scaleform/gfx/GFx_ZLibFile.cpp:563
// Returns zero.
int Scaleform_GFx_ZLibFile_CopyFromStream() { return 0; }

// @f4 0x1423fff80  Scaleform/gfx/GFx_ZLibFile.cpp:506
// Always true (a trivial override).
bool Scaleform_GFx_ZLibFile_Flush()
{
    return true;
}

// @f4 0x1423fff90  Scaleform/gfx/GFx_ZLibFile.cpp:464
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

int Scaleform_GFx_ZLibFile_GetErrorCode(Obj* self) { return self->m_value ? *(int*)(self->m_value + 0x6c) : 0; }

// @f4 0x1423fffa0  Scaleform/gfx/GFx_ZLibFile.cpp:424
class Scaleform_GFx_ZLibFile_GetFilePath_Object
{
public:
    virtual void  Unk00();
    virtual void* Get(); // 0x08
};

// Reasoned: Get of the object behind the handle at 0x10, or NULL.
struct Scaleform_GFx_ZLibFile_GetFilePath_Owner
{
    void* Scaleform_GFx_ZLibFile_GetFilePath();

    uint8_t                 unk00[0x10];
    Scaleform_GFx_ZLibFile_GetFilePath_Object** handle; // 0x10
};

void* Scaleform_GFx_ZLibFile_GetFilePath_Owner::Scaleform_GFx_ZLibFile_GetFilePath()
{
    if (handle)
        return (*handle)->Get();
    return NULL;
}

// @f4 0x1423fffc0  Scaleform/gfx/GFx_ZLibFile.cpp:445
namespace ns_Scaleform_GFx_ZLibFile_GetLength {
struct ZLibFile;

struct Vtbl {
    uint8_t unk00[0x70];
    int (__fastcall* fn70)(ZLibFile*, int, int);
};

struct ZLibFile {
    Vtbl* vtable;
    uint8_t unk08[8];
    void* pImpl;
};

struct Sub {
    uint8_t unk00[0x6c];
    int f6c;
    int f70;
};

extern "C" int Scaleform_GFx_ZLibFile_GetLength(ZLibFile* self)
{
    Sub* sub = static_cast<Sub*>(self->pImpl);
    if (sub == nullptr) {
        return 0;
    }
    if (sub->f6c != 0) {
        return 0;
    }
    int saved = sub->f70;
    int result = self->vtable->fn70(self, 0, 2);
    self->vtable->fn70(self, saved, 0);
    return result;
}
}   // namespace ns_Scaleform_GFx_ZLibFile_GetLength

// @f4 0x142400020  Scaleform/gfx/GFx_ZLibFile.cpp:147
// Reading decompressed data: serve the part still available in the backtrack
// buffer first, then pull the rest from the zlib stream and update the circular
// backtrack window with what was just produced.

namespace Scaleform {
namespace GFx {

typedef unsigned char UByte;

class ZLibFileImpl
{
public:
    enum ZLibConstants
    {
        ZLib_BuffSize      = 4096,
        ZLib_BacktrackSize = 4096
    };

    int Inflate(void* dst, int bytes);
    int InflateFromStream(void* dst, int bytes);

private:
    void* pIn;
    unsigned char ZStream[0x58];
    int   InitialStreamPos;
    int   LogicalStreamPos;
    bool  AtEofFlag;
    int   ErrorCode;
    int   UserPos;
    int   BacktrackTail;
    int   BacktrackSize;
    UByte BacktrackBuffer[ZLib_BacktrackSize];
    UByte DataBuffer[ZLib_BuffSize];
};

// src: PC_PDB_2019 0x142400020
int ZLibFileImpl::Inflate(void* dst, int bytes)
{
    int bytesOutput = 0;

    // Check the backtrack part of the stream and read/copy it.
    if (UserPos < LogicalStreamPos)
    {
        int backtrackDataPos = LogicalStreamPos - UserPos;
        int backtrackData    = (backtrackDataPos > bytes) ? bytes : backtrackDataPos;
        int backtrackDataSave= backtrackData;

        if (backtrackDataPos > BacktrackTail)
        {
            // Wrap-around can only happen once we have full buffer.
            int copyOffset = BacktrackSize - (backtrackDataPos - BacktrackTail);
            int copySize   = BacktrackSize - copyOffset;
            if (copySize > backtrackData)
                copySize = backtrackData;

            memcpy(dst, BacktrackBuffer + copyOffset, copySize);
            backtrackData -= copySize;
            backtrackDataPos -= copySize;
            dst = ((UByte*)dst) + copySize;
        }

        // The rest of the data comes from the first part before the start.
        if (backtrackData > 0)
        {
            memcpy(dst, BacktrackBuffer + (BacktrackTail - backtrackDataPos), backtrackData);
            dst = ((UByte*)dst) + backtrackData;
        }

        bytes       -= backtrackDataSave;
        bytesOutput += backtrackDataSave;
        UserPos     += backtrackDataSave;
    }

    // Read the data from ZLib.
    if (bytes > 0)
    {
        int bytesRead = InflateFromStream(dst, bytes);

        // If the request would not fit in its entirety in backtrack
        // buffer, remember its last chunk.
        if (bytesRead >= ZLib_BacktrackSize)
        {
            BacktrackTail = ZLib_BacktrackSize;
            BacktrackSize = ZLib_BacktrackSize;
            memcpy(BacktrackBuffer, ((UByte*)dst) + (bytesRead - BacktrackSize), BacktrackSize);
        }
        else if (bytesRead > 0)
        {
            UByte* psrc = (UByte*)dst;

            // Read the piece into the tail of the buffer.
            int tailSpace = ZLib_BacktrackSize - BacktrackTail;
            int copySize  = (tailSpace < bytesRead) ? tailSpace : bytesRead;

            if (copySize > 0)
            {
                memcpy(BacktrackBuffer + BacktrackTail, psrc, copySize);
                psrc += copySize;
                BacktrackTail += copySize;
            }

            // If there is more data, do wrap-around to the beginning of the buffer.
            if (bytesRead > copySize)
            {
                BacktrackTail = bytesRead - copySize;
                memcpy(BacktrackBuffer, psrc, BacktrackTail);
            }

            // Once maximum backtrack size is reached, it doesn't change.
            if (BacktrackSize < ZLib_BacktrackSize)
            {
                BacktrackSize += bytesRead;
                if (BacktrackSize > ZLib_BacktrackSize)
                    BacktrackSize = ZLib_BacktrackSize;
            }
        }

        UserPos = LogicalStreamPos;
        bytesOutput += bytesRead;
    }

    return bytesOutput;
}

}  // namespace GFx
}  // namespace Scaleform

// @f4 0x142400230  Scaleform/gfx/GFx_ZLibFile.cpp:327
namespace ns_Scaleform_GFx_ZLibFileImpl_InflateFromStream {
// src: reasoned name unknown; kept as the placeholder.
// Reads up to `size` decompressed bytes from a zlib-compressed stream, refilling the input buffer as needed.

struct z_stream_s
{
    const uint8_t* next_in;
    uint32_t avail_in;
    uint32_t total_in;
    uint8_t* next_out;
    uint32_t avail_out;
};

int inflate(z_stream_s* stream, int flush);

class File
{
public:
    virtual void v00();
    virtual void GetFilePath();
    virtual void IsValid();
    virtual void IsWritable();
    virtual void Tell();
    virtual void LTell();
    virtual void GetLength();
    virtual void LGetLength();
    virtual void GetErrorCode();
    virtual void Write();
    virtual int Read(uint8_t* buffer, uint32_t size);
};

struct ZLibFileImpl
{
    File* source;
    z_stream_s stream;
    uint8_t unk28[0x64 - 0x28];
    uint32_t LogicalStreamPos;
    uint8_t AtEofFlag;
    uint8_t unk69[3];
    uint32_t ErrorCode;
    uint8_t unk70[0x107c - 0x70];
    uint8_t input[0x1000];

    uint32_t Scaleform_GFx_ZLibFileImpl_InflateFromStream(uint8_t* buffer, int size);
};

uint32_t ZLibFileImpl::Scaleform_GFx_ZLibFileImpl_InflateFromStream(uint8_t* dst, int bytes)
{
    if (ErrorCode)
        return 0;
    stream.next_out = dst;
    stream.avail_out = bytes;
    do
    {
        if (stream.avail_in == 0)
        {
            int read = source->Read(input, 0x1000);
            if (read == 0)
                break;
            stream.next_in = input;
            stream.avail_in = read;
        }
        int result = inflate(&stream, 2);
        if (result == 1)
        {
            AtEofFlag = 1;
            break;
        }
        if (result != 0)
        {
            ErrorCode = 1;
            break;
        }
    } while (stream.avail_out != 0);
    bytes -= stream.avail_out;
    LogicalStreamPos += bytes;
    return bytes;
}
}   // namespace ns_Scaleform_GFx_ZLibFileImpl_InflateFromStream

// @f4 0x1424002d0  Scaleform/gfx/GFx_ZLibFile.cpp:430
namespace ns_Scaleform_GFx_ZLibFile_IsValid {
struct ZLibFile
{
    bool Scaleform_GFx_ZLibFile_IsValid() const;

    uint8_t unk00[0x10];
    void* pImpl; // 0x10
};

// Compares the field with zero.
bool ZLibFile::Scaleform_GFx_ZLibFile_IsValid() const
{
    return pImpl != NULL;
}
}   // namespace ns_Scaleform_GFx_ZLibFile_IsValid

// @f4 0x1424002e0  Scaleform/gfx/GFx_ZLibFile.h:60
// Always false (a trivial override).
bool Scaleform_GFx_ZLibFile_IsWritable()
{
    return false;
}

// @f4 0x1424002f0  Scaleform/gfx/GFx_ZLibFile.cpp:458
namespace ns_Scaleform_GFx_ZLibFile_LGetLength {
// Scaleform_GFx_ZLibFile_LGetLength: returns the object's 32-bit value from virtual slot 6, widened to 64 bits.
// src: reasoned (name unknown)

class ZLibFile {
public:
    virtual void Unk00();
    virtual void GetFilePath();
    virtual void IsValid();
    virtual void IsWritable();
    virtual void Tell();
    virtual void LTell();
    virtual int32_t GetLength();  // 30

    int64_t Scaleform_GFx_ZLibFile_LGetLength();
};

int64_t ZLibFile::Scaleform_GFx_ZLibFile_LGetLength()
{
    return GetLength();
}
}   // namespace ns_Scaleform_GFx_ZLibFile_LGetLength

// @f4 0x142400310  Scaleform/gfx/GFx_ZLibFile.cpp:550
// Reasoned: virtual 0x70 widened to 64 bits.
class Scaleform_GFx_ZLibFile_LSeek_Object
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00A();
    virtual void Unk00B();
    virtual void Unk00C();
    virtual void Unk00D();    virtual int32_t GetValue();

    int64_t Scaleform_GFx_ZLibFile_LSeek();
};

int64_t Scaleform_GFx_ZLibFile_LSeek_Object::Scaleform_GFx_ZLibFile_LSeek()
{
    return GetValue();
}

// @f4 0x142400330  Scaleform/gfx/GFx_ZLibFile.cpp:441
// Reasoned: virtual 0x20 widened to 64 bits.
class Scaleform_GFx_ZLibFile_LTell_Object
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();    virtual int32_t GetValue();

    int64_t Scaleform_GFx_ZLibFile_LTell();
};

int64_t Scaleform_GFx_ZLibFile_LTell_Object::Scaleform_GFx_ZLibFile_LTell()
{
    return GetValue();
}

// @f4 0x142400350  Scaleform/gfx/GFx_ZLibFile.cpp:480
struct Scaleform_GFx_ZLibFile_Read_Object;
int32_t Scaleform_GFx_ZLibFileImpl_Inflate(Scaleform_GFx_ZLibFile_Read_Object* object);

// Reasoned: Scaleform_GFx_ZLibFileImpl_Inflate of the object at 0x10, or -1.
struct Scaleform_GFx_ZLibFile_Read_Owner
{
    int32_t Scaleform_GFx_ZLibFile_Read() const;

    uint8_t               unk00[0x10];
    Scaleform_GFx_ZLibFile_Read_Object* object; // 0x10
};

int32_t Scaleform_GFx_ZLibFile_Read_Owner::Scaleform_GFx_ZLibFile_Read() const
{
    if (!object)
        return -1;
    return Scaleform_GFx_ZLibFileImpl_Inflate(object);
}

// @f4 0x142400370  Scaleform/gfx/GFx_ZLibFile.cpp:117
uint64_t inflateReset_2(uint64_t);
class DispatchInterface_59 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual uint64_t Invoke(uint32_t, uint32_t) = 0;
};

uint64_t Scaleform_GFx_ZLibFileImpl_Reset(uint64_t self)
{
    *reinterpret_cast<uint32_t*>((self + 8) + 0x64) = 0;
    *reinterpret_cast<uint8_t*>((self + 8) + 0x60) = static_cast<uint8_t>(0);
    const uint64_t callResult1 = inflateReset_2((self + 8));
    if (!(static_cast<uint32_t>(callResult1) == 0)) {
        *reinterpret_cast<uint32_t*>(self + 0x6c) = 1;
        return callResult1;
    }
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(self);
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(self + 0x60);
    *reinterpret_cast<uint64_t*>(self + 0x8) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>(self + 0x10) = 0;
    *reinterpret_cast<uint64_t*>(self + 0x18) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>(self + 0x20) = 0;
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface_59*>(value4)->Invoke(value5, 0);
    *reinterpret_cast<uint32_t*>(self + 0x64) = 0;
    *reinterpret_cast<uint64_t*>(self + 0x74) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>(self + 0x70) = 0;
    return callResult2;
}

// @f4 0x1424003f0  Scaleform/gfx/GFx_ZLibFile.cpp:379
struct Scaleform_GFx_ZLibFileImpl_RewindUnusedBytes_Struct {
    void* unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
};

extern "C" void Scaleform_GFx_ZLibFileImpl_RewindUnusedBytes(Scaleform_GFx_ZLibFileImpl_RewindUnusedBytes_Struct* self)
{
    if (self->unk10 > 0) {
        void* obj = self->unk00;
        void** vtable = *reinterpret_cast<void***>(obj);
        typedef uint32_t (*Func20)(void*);
        uint32_t result = reinterpret_cast<Func20>(vtable[4])(obj);
        void* obj2 = self->unk00;
        void** vtable2 = *reinterpret_cast<void***>(obj2);
        uint32_t arg = result - self->unk10;
        typedef void (*Func70)(void*, uint32_t, uint32_t);
        reinterpret_cast<Func70>(vtable2[14])(obj2, arg, 0);
    }
}

// @f4 0x142400430  Scaleform/gfx/GFx_ZLibFile.cpp:513
namespace ns_Scaleform_GFx_ZLibFile_Seek {
struct ZLibFileImpl {
    uint8_t unk00[0x6c];
    int32_t ErrorCode;
    int32_t UserPos;
};

struct ZLibFile {
    void* unk00;
    void* unk08;
    ZLibFileImpl* pImpl;
};

extern "C" void Scaleform_GFx_ZLibFileImpl_SetPosition(ZLibFileImpl* inner, int32_t value);

int32_t Scaleform_GFx_ZLibFile_Seek(ZLibFile* object, int32_t offset, int origin)
{
    ZLibFileImpl* inner = object->pImpl;
    if (inner == 0)
        return -1;
    if (inner->ErrorCode != 0)
        return inner->UserPos;

    switch (origin) {
    case 2:
        Scaleform_GFx_ZLibFileImpl_SetPosition(inner, 0x7fffffff);
        if (offset == 0)
            break;
        inner = object->pImpl;
    case 1:
        offset += inner->UserPos;
    case 0:
        Scaleform_GFx_ZLibFileImpl_SetPosition(inner, offset);
        break;
    }
    return object->pImpl->UserPos;
}
}   // namespace ns_Scaleform_GFx_ZLibFile_Seek

// @f4 0x142400560  Scaleform/gfx/GFx_ZLibFile.cpp:487
namespace ns_Scaleform_GFx_ZLibFile_SkipBytes {
class ZLibFile;

class ZLibFile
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
	virtual void Seek(unsigned __int64, unsigned int);
};

void Scaleform_GFx_ZLibFile_SkipBytes(ZLibFile* apThis, unsigned __int64 numBytes)
{
	apThis->Seek(numBytes, 1);
}
}   // namespace ns_Scaleform_GFx_ZLibFile_SkipBytes

// @f4 0x142400570  Scaleform/gfx/GFx_ZLibFile.cpp:436
struct Target
{
    char pad00[0x70];
    int value;                  // 0x70
};

struct Holder
{
    char pad00[0x10];
    Target* target;   // 0x10

    int Scaleform_GFx_ZLibFile_Tell();
};

int Holder::Scaleform_GFx_ZLibFile_Tell()
{
    if (!target)
        return -1;
    return target->value;
}

// @f4 0x142400590  Scaleform/gfx/GFx_ZLibFile.cpp:473
// Returns zero.
int Scaleform_GFx_ZLibFile_Write() { return 0; }

// @f4 0x1424005a0  Scaleform/gfx/GFx_ZLibFile.cpp:590
namespace ns_Scaleform_GFx_ZLibAllocFunc {
struct MemoryHeap {
    virtual void slot00() {}
    virtual void CreateArena() {}
    virtual void DestroyArena() {}
    virtual void ArenaIsEmpty() {}
    virtual void CreateHeap() {}
    virtual void SetLimitHandler() {}
    virtual void SetLimit() {}
    virtual void AddRef() {}
    virtual void Release() {}
    virtual void slot09() {}
    virtual void slot10() {}
    virtual void Realloc() {}
    virtual void Free() {}
    virtual void slot13() {}
    virtual void dispatch(void* target, int factor, int count) {}
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_GFx_ZLibAllocFunc(void* opaque, unsigned int items, unsigned int size)
{
    Scaleform_Memory_pGlobalHeap->dispatch(opaque, size * items, 0);
}
}   // namespace ns_Scaleform_GFx_ZLibAllocFunc

// @f4 0x1424005c0  Scaleform/gfx/GFx_ZLibFile.cpp:597
namespace ns_Scaleform_GFx_ZLibFreeFunc {
class MemoryHeap;

class MemoryHeap
{

public:
	virtual void V0();
	virtual void CreateArena();
	virtual void DestroyArena();
	virtual void ArenaIsEmpty();
	virtual void CreateHeap();
	virtual void SetLimitHandler();
	virtual void SetLimit();
	virtual void AddRef();
	virtual void Release();
	virtual void V9();
	virtual void V10();
	virtual void Realloc();
	virtual void Free();
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_GFx_ZLibFreeFunc()
{
	Scaleform_Memory_pGlobalHeap->Free();
}
}   // namespace ns_Scaleform_GFx_ZLibFreeFunc

// @f4 0x1424005d0  Scaleform/gfx/GFx_ZLibFile.cpp:604
namespace ns_Scaleform_GFx_ZLibFile_ZLib_InitStream {
extern "C" void Scaleform_GFx_ZLibAllocFunc();
extern "C" void Scaleform_GFx_ZLibFreeFunc();
extern "C" void inflateInit_2(void* self, const char* version, uint32_t size);

struct z_stream_s {
    uint64_t next_in;
    uint32_t avail_in;
    uint32_t total_in;
    uint64_t next_out;
    uint32_t avail_out;
    uint32_t total_out;
    uint64_t msg;
    uint64_t state;
    uint64_t zalloc;
    uint64_t zfree;
    uint64_t opaque;
    uint64_t unk48;
    uint32_t reserved;
    uint32_t unk54;
};

extern "C" void Scaleform_GFx_ZLibFile_ZLib_InitStream(z_stream_s* pstream, uint64_t pallocowner, uint64_t pbuffer, uint32_t bufferSize)
{
    pstream->opaque = pallocowner;
    pstream->next_out = pbuffer;
    pstream->zalloc = reinterpret_cast<uint64_t>(&Scaleform_GFx_ZLibAllocFunc);
    pstream->zfree = reinterpret_cast<uint64_t>(&Scaleform_GFx_ZLibFreeFunc);
    pstream->avail_out = bufferSize;
    pstream->next_in = 0;
    pstream->avail_in = 0;
    pstream->unk48 = 0;
    pstream->reserved = 0;
    inflateInit_2(pstream, "1.2.7", 0x58);
}
}   // namespace ns_Scaleform_GFx_ZLibFile_ZLib_InitStream
