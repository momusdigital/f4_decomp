// Functions of gamebryo/corelibs/nisystem/win32/NiFile_Win32 in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <ctype.h>
#include <stdint.h>
#include <stdlib.h>
#include <windows.h>
#include "shared/NiBinaryStream.h"
#include "shared/BSSystemFile.h"

// @f4 0x141b3e8f0  gamebryo/corelibs/nisystem/win32/NiFile_Win32.cpp:143
namespace ns_NiFile_dtor {
extern "C" void* NiFile_vftable;
extern "C" void NiFile_Flush(void* self);
extern "C" void NiFree_NiMemoryDefines(void* self);
extern "C" void BSSystemFile_dtor(void* self);
extern "C" void NiBinaryStream_dtor(void* self);

struct NiFile {
    void* vtable;
    uint8_t unk08[0x28];
    void* ptr30;
    uint8_t unk38[0x14];
    uint8_t flag4c;
};

extern "C" void NiFile_dtor(NiFile* self)
{
    self->vtable = &NiFile_vftable;
    if (self->flag4c != 0) {
        NiFile_Flush(self);
    }
    NiFree_NiMemoryDefines(self->ptr30);
    BSSystemFile_dtor(&self->unk38);
    NiBinaryStream_dtor(self);
}
}   // namespace ns_NiFile_dtor

// @f4 0x141b3e940  gamebryo/corelibs/nisystem/win32/NiFile_Win32.cpp:160
namespace ns_NiFile_Seek_int {
// src: RTTI (.?AVNiFile@@, a NiBinaryStream); fields from this function, names from the modding community (Gamebryo NiFile)
struct NiFile {
    void* vtable;                // 00
    int64_t m_uiAbsoluteCurrentPos;    // 08
    void* m_uiBufferAllocSize;
    int64_t m_uiBufferReadSize;     // 18 bytes held in the buffer
    int64_t m_uiPos;           // 20
    int64_t m_uiCurrentFilePos;         // 28 file offset of the buffer
    void* m_pBuffer;
    struct SystemFile {
        uint32_t status;         // low 31 bits: last system error; top bit kept
        uint32_t pad04;
    } system;                    // 38
    void* m_kSystemFile_hFile;
    int32_t m_eMode;                // 48 0 = read
    bool m_bGood;                   // 4C
};

void NiFile_Flush(NiFile* file);  // NiFile::Flush (modding-community name): writes or drops the buffer
uint32_t BSSystemFile_DoSeek(NiFile::SystemFile* system, int64_t offset, int whence, int64_t* newPosition);  // system seek; 0 on success

// src: modding community (NiFile::Seek(offset, whence), slot 7) and RTTI. Seeks within the buffer when it can,
// otherwise flushes and seeks the underlying file.
void Seek(NiFile* file, int64_t aiOffset, int aiWhence)
{
    if (!file->m_bGood) {
        return;
    }
    if (aiWhence == 1) {
        int64_t inBuffer = file->m_uiPos + aiOffset;
        if (inBuffer >= 0 && inBuffer < file->m_uiBufferReadSize) {
            file->m_uiPos = inBuffer;
            file->m_uiAbsoluteCurrentPos += aiOffset;
            return;
        }
        if (file->m_eMode == 0) {
            aiOffset += file->m_uiPos - file->m_uiBufferReadSize;
        }
    }
    NiFile_Flush(file);
    int64_t newPosition;
    uint32_t error = BSSystemFile_DoSeek(&file->system, aiOffset, aiWhence, &newPosition);
    file->system.status = (file->system.status & 0x80000000) | error;
    file->m_bGood = error == 0;
    if (file->m_bGood) {
        file->m_uiCurrentFilePos = newPosition;
        file->m_uiAbsoluteCurrentPos = newPosition;
    }
}
}   // namespace ns_NiFile_Seek_int

// @f4 0x141b3ea00  gamebryo/corelibs/nisystem/win32/NiFile_Win32.cpp:369
uint64_t BSSystemFile_DoGetSize(uint64_t, uint64_t);

uint64_t NiFile_GetFileSize(uint64_t self)
{
    uint64_t outputValue1;
    const uint64_t callResult1 = BSSystemFile_DoGetSize(self + 0x38, reinterpret_cast<uintptr_t>(&outputValue1));
    *reinterpret_cast<uint32_t*>(self + 0x38) = (*reinterpret_cast<const uint32_t*>(self + 0x38) & 0x80000000u);
    *reinterpret_cast<uint32_t*>(self + 0x38) = (*reinterpret_cast<const uint32_t*>(self + 0x38) | static_cast<uint32_t>(callResult1));
    const uint64_t value4 = outputValue1;
    return value4;
}

// @f4 0x141b3ea30  gamebryo/corelibs/nisystem/win32/NiFile_Win32.cpp:211
namespace ns_NiFile_DoRead {
class NiFile;
void NiFile_Flush(NiFile* file);
uint64_t NiFile_DiskRead(NiFile* file, void* buffer, uint64_t size);

class NiFile
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual uint64_t DoRead(void* dst, uint64_t size);

    char pad08[0x10 - 0x08];
    uint64_t bufferSize;        // 0x10
    uint64_t bytesInBuffer;     // 0x18
    uint64_t position;          // 0x20
    char pad28[0x30 - 0x28];
    char* buffer;               // 0x30
    char pad38[0x4c - 0x38];
    bool isOpen;                // 0x4c
};

uint64_t NiFile::DoRead(void* pBuffer, uint64_t uiBytes)
{
    if (isOpen) {
        char* out = (char*)pBuffer;
        uint64_t available = bytesInBuffer - position;
        uint64_t copied = 0;
        if (uiBytes > available) {
            if (available != 0) {
                memcpy_s(out, available, buffer + position, available);
                out += available;
                uiBytes -= available;
                copied = available;
            }
            NiFile_Flush(this);
            if (uiBytes > bufferSize)
                return NiFile_DiskRead(this, out, uiBytes) + copied;
            uint64_t got = NiFile_DiskRead(this, buffer, bufferSize);
            bytesInBuffer = got;
            if (got < uiBytes)
                uiBytes = got;
        }
        memcpy_s(out, uiBytes, buffer + position, uiBytes);
        position += uiBytes;
        return copied + uiBytes;
    }
    return 0;
}
}   // namespace ns_NiFile_DoRead

// @f4 0x141b3eb20  gamebryo/corelibs/nisystem/win32/NiFile_Win32.cpp:257
namespace ns_NiFile_DoWrite {

class NiFile : public NiBinaryStream
{
public:
    enum OpenMode
    {
        READ_ONLY = 0,
        WRITE_ONLY = 1,
        APPEND_ONLY = 2
    };

    // slot 6 of the vtable
    virtual unsigned __int64 DoWrite(void const* pBuffer, unsigned __int64 uiBytes);

protected:
    bool Flush();
    unsigned __int64 DiskWrite(void const* pBuffer, unsigned __int64 uiBytes);

    unsigned __int64 m_uiBufferAllocSize;
    unsigned __int64 m_uiBufferReadSize;
    unsigned __int64 m_uiPos;
    unsigned __int64 m_uiCurrentFilePos;
    char* m_pBuffer;
    void* m_kSystemFile;
    unsigned __int64 m_kSystemFileSize;
    OpenMode m_eMode;
    bool m_bGood;
};

unsigned __int64 NiFile::DoWrite(void const* pBuffer, unsigned __int64 uiBytes)
{
    if (m_bGood)
    {
        unsigned __int64 uiWritten = 0;
        unsigned __int64 uiAvail = m_uiBufferAllocSize - m_uiPos;
        if (uiBytes > uiAvail)
        {
            if (uiAvail)
            {
                memcpy_s(m_pBuffer + m_uiPos, uiAvail, pBuffer, uiAvail);
                pBuffer = (char*)pBuffer + uiAvail;
                uiBytes -= uiAvail;
                uiWritten = uiAvail;
                m_uiPos = m_uiBufferAllocSize;
            }

            if (!Flush())
                return 0;

            if (uiBytes >= m_uiBufferAllocSize)
                return uiWritten + DiskWrite(pBuffer, uiBytes);
        }

        memcpy_s(m_pBuffer + m_uiPos, uiBytes, pBuffer, uiBytes);
        m_uiPos += uiBytes;
        return uiWritten + uiBytes;
    }
    return 0;
}
}   // namespace ns_NiFile_DoWrite

// @f4 0x141b3ec10  gamebryo/corelibs/nisystem/win32/NiFile_Win32.cpp:311
uint64_t BSSystemFile_DoRead(uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t NiFile_DiskRead(uint64_t self, uint64_t pBuffer, uint64_t auiBytes)
{
    uint64_t outputValue1;
    outputValue1 = 0;
    const uint64_t callResult1 = BSSystemFile_DoRead((self + 0x38), pBuffer, auiBytes, reinterpret_cast<uintptr_t>(&outputValue1));
    *reinterpret_cast<uint32_t*>(self + 0x38) = (*reinterpret_cast<const uint32_t*>(self + 0x38) & 0x80000000u);
    *reinterpret_cast<uint32_t*>(self + 0x38) = (*reinterpret_cast<const uint32_t*>(self + 0x38) | static_cast<uint32_t>(callResult1));
    const uint64_t value5 = outputValue1;
    *reinterpret_cast<uint64_t*>(self + 0x28) = (*reinterpret_cast<const uint64_t*>(self + 0x28) + static_cast<uint64_t>(static_cast<uint32_t>(value5)));
    return value5;
}

// @f4 0x141b3ec60  gamebryo/corelibs/nisystem/win32/NiFile_Win32.cpp:438
extern "C" uint32_t BSSystemFile_DoSeek(void* self, uint32_t a, uint32_t b, void* out);

extern "C" uint64_t NiFile_GetActualFilePosition(void* self)
{
    uint64_t out = 0;
    uint32_t* field = reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x38);
    uint32_t result = BSSystemFile_DoSeek(field, 0, BSSystemFile::SM_CUR, &out);
    *field = (*field & 0x80000000U) | result;
    return out;
}

// @f4 0x141b3eca0  gamebryo/corelibs/nisystem/win32/NiFile_Win32.cpp:44
namespace ns_NiFile_ctor_NiFile_Win32 {
struct NiFile;


struct NiFile
{
	void** pVtable;
	char pad08[0x8];
	unsigned __int64 m_uiBufferAllocSize;
	unsigned __int64 m_uiBufferReadSize;
	unsigned __int64 m_uiPos;
	unsigned __int64 m_uiCurrentFilePos;
	unsigned __int64 m_pBuffer;
	BSSystemFile m_kSystemFile;
	unsigned int m_eMode;
	unsigned char m_bGood;
};

extern void* NiFile_vftable[];
void NiBinaryStream_ctor();
void BSSystemFile_ctor_BSSystemFile_Win32(void*);

NiFile* NiFile_ctor_NiFile_Win32(NiFile* apThis)
{
	NiBinaryStream_ctor();
	apThis->m_uiBufferAllocSize = 0;
	apThis->m_uiBufferReadSize = 0;
	apThis->m_uiPos = 0;
	apThis->m_uiCurrentFilePos = 0;
	apThis->pVtable = NiFile_vftable;
	apThis->m_pBuffer = 0;
	BSSystemFile_ctor_BSSystemFile_Win32(&apThis->m_kSystemFile);
	apThis->m_eMode = 0;
	apThis->m_bGood = 0;
	return apThis;
}
}   // namespace ns_NiFile_ctor_NiFile_Win32

// @f4 0x141b3ed00  gamebryo/corelibs/nisystem/win32/NiFile_Win32.cpp:337
namespace ns_NiFile_Flush {
struct NiFile;

struct NiFile
{
    bool Flush();

    uint8_t unknown000[0x18];
    uint64_t m_uiBufferReadSize;
    int64_t m_uiPos;
    uint8_t unknown028[0x8];
    uint64_t m_pBuffer;
    uint32_t m_kSystemFile_uiFlags;
    uint8_t unknown03c[0xc];
    int m_eMode;
    uint8_t m_bGood;
};

uint32_t BSSystemFile_DoWrite(uint32_t*, uint64_t, int64_t, int64_t*);

// src: PDB 1.10.155 (function name, class names, member names)
bool NiFile::Flush()
{
    uint32_t value;
    int64_t count;

    if (this->m_eMode == 0)
    {
        this->m_uiBufferReadSize = 0;
    }
    else if (this->m_uiPos != 0)
    {
        count = 0;
        value = BSSystemFile_DoWrite(&this->m_kSystemFile_uiFlags, this->m_pBuffer, this->m_uiPos, &count);
        this->m_kSystemFile_uiFlags = this->m_kSystemFile_uiFlags & 0x80000000;
        this->m_kSystemFile_uiFlags = this->m_kSystemFile_uiFlags | value;
        if (count != this->m_uiPos)
        {
            this->m_bGood = 0;
            return false;
        }
    }
    this->m_uiPos = 0;
    return true;
}
}   // namespace ns_NiFile_Flush

// @f4 0x141b3ed80  gamebryo/corelibs/nisystem/win32/NiFile_Win32.cpp:299
uint64_t BSSystemFile_DoWrite(uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t NiFile_DiskWrite(uint64_t self, uint64_t pBuffer, uint64_t auiBytes)
{
    uint64_t outputValue1;
    outputValue1 = 0;
    const uint64_t callResult1 = BSSystemFile_DoWrite(self + 0x38, pBuffer, auiBytes, reinterpret_cast<uintptr_t>(&outputValue1));
    *reinterpret_cast<uint32_t*>(self + 0x38) = (*reinterpret_cast<const uint32_t*>(self + 0x38) & 0x80000000u);
    *reinterpret_cast<uint32_t*>(self + 0x38) = (*reinterpret_cast<const uint32_t*>(self + 0x38) | static_cast<uint32_t>(callResult1));
    const uint64_t value5 = outputValue1;
    return value5;
}

// @f4 0x141b3edc0  gamebryo/corelibs/nisystem/win32/NiFile_Win32.cpp:389
extern "C" int BSSystemDir_MakeDir();
bool NiFile_DefaultCreateDirectoryFunc() { return BSSystemDir_MakeDir() == 0; }

// @f4 0x141b3ede0  gamebryo/corelibs/nisystem/win32/NiFile_Win32.cpp:422
void BSSystemDir_ctor(void* info, void* path);
void BSSystemDir_dtor(void* info);

// src: reasoned; a file information block with its error code at +0x254
struct FileInfo {
    char data[0x254];
    int error;          // 254
    char rest[4];
};

// src: reasoned; true when the file information for the path loads without an error. Name unknown.
bool NiFile_DefaultDirectoryExistsFunc(void* path)
{
    FileInfo info;
    BSSystemDir_ctor(&info, path);
    int error = info.error;
    BSSystemDir_dtor(&info);
    return error == 0;
}

// @f4 0x141b3ee20
namespace ns_NiFile_scalar_deleting_dtor {
struct NiFile;

struct NiFile
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    void* m_pBuffer; // +0x30
    unsigned char m38; // +0x38
    uint8_t pad39[0x13];
    unsigned char m_bGood; // +0x4c
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char NiFile_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, NiFile*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* NiFree_NiMemoryDefines(void*);
void* NiFile_Flush(NiFile*, int);
void* NiBinaryStream_dtor(NiFile*);
void* BSSystemFile_dtor(void*);

NiFile* NiFile_scalar_deleting_dtor(NiFile* apArg1, int apArg2)
{
    apArg1->m0 = NiFile_vftable;
    if (apArg1->m_bGood != 0)
    {
        NiFile_Flush(apArg1, apArg2);
    }
    NiFree_NiMemoryDefines(apArg1->m_pBuffer);
    BSSystemFile_dtor(&apArg1->m38);
    NiBinaryStream_dtor(apArg1);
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
}   // namespace ns_NiFile_scalar_deleting_dtor
