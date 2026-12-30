// Functions of game/savegame/buffers/BGSSaveLoadStorageWrappers in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <cstdint>
#include <string.h>
#include "types/BGSSaveLoadFile.h"
#include "enums/BSStorageDefs.h"

// @f4 0x140d0a4a0  game/savegame/buffers/BGSSaveLoadStorageWrappers.cpp:33
namespace ns_SaveStorageWrapper_dtor {
extern "C" void BSStorage_dtor(void* storage);

namespace BSStorageDefs
{
enum class ErrorCode : int;

class StreamBuffer
{
public:
    size_t GetSize() const { return position - begin; }
    unsigned char* GetBuffer() const { return begin; }
    void Reset() { position = begin; }

    size_t capacity;
    unsigned char* begin;
    unsigned char* position;
};
}

class BGSSaveLoadFile;

class SaveStorageWrapper
{
public:
    virtual ~SaveStorageWrapper();
    virtual int64_t Cancel();
    virtual uint64_t GetPosition() const;
    virtual BSStorageDefs::ErrorCode Seek(uint64_t position);
    virtual BSStorageDefs::ErrorCode Read(uint64_t size, unsigned char* data);
    virtual BSStorageDefs::ErrorCode Write(uint64_t size, const unsigned char* const data);

protected:
    BSStorageDefs::ErrorCode FlushStreamBuffer()
    {
        if (!streamBuffer->GetSize()) {
            return BSStorageDefs::ErrorCode();
        }
        buffering = false;
        const BSStorageDefs::ErrorCode result = Write(streamBuffer->GetSize(), streamBuffer->GetBuffer());
        buffering = true;
        streamBuffer->Reset();
        return result;
    }

    unsigned int storageFlags;
    BSStorageDefs::StreamBuffer* streamBuffer;
    bool buffering;

private:
    BGSSaveLoadFile& file;
    unsigned int startPosition;
};

// src: PC_PDB_2019 0x140d0a4a0
SaveStorageWrapper::~SaveStorageWrapper()
{
    if (streamBuffer) {
        FlushStreamBuffer();
    }
    BSStorage_dtor(this);
}
}   // namespace ns_SaveStorageWrapper_dtor

// @f4 0x140d0a500  game/savegame/buffers/BGSSaveLoadStorageWrappers.cpp:47
namespace ns_SaveStorageWrapper_GetSize {
// SaveStorageWrapper virtual slot 1: reports failure by returning -1.
// src: RTTI

class SaveStorageWrapper
{
public:
    virtual void slot00();
    virtual long long Cancel();
};

long long SaveStorageWrapper::Cancel()
{
    return -1;
}
}   // namespace ns_SaveStorageWrapper_GetSize

// @f4 0x140d0a510  game/savegame/buffers/BGSSaveLoadStorageWrappers.cpp:54
namespace ns_SaveStorageWrapper_GetPosition {
extern "C" uint32_t BGSSaveLoadFile_GetFilePosition(void* self);

struct SaveStorageWrapper {
    uint64_t unk00;
    uint64_t unk08;
    void* upStreamBuffer;
    uint8_t UseStreamBuffer;
    uint8_t unk19[7];
    void* rFile;
    uint32_t uiStartingFilePosition;
};

struct Sub {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" uint64_t SaveStorageWrapper_GetPosition(const SaveStorageWrapper* self)
{
    uint64_t rdi = 0;
    if (self->UseStreamBuffer != 0) {
        Sub* p = static_cast<Sub*>(self->upStreamBuffer);
        if (p != nullptr) {
            rdi = p->unk10 - p->unk08;
        }
    }
    uint32_t v = BGSSaveLoadFile_GetFilePosition(self->rFile);
    return static_cast<uint64_t>(v - self->uiStartingFilePosition) + rdi;
}
}   // namespace ns_SaveStorageWrapper_GetPosition

// @f4 0x140d0a560  game/savegame/buffers/BGSSaveLoadStorageWrappers.cpp:69
namespace ns_SaveStorageWrapper_Seek {
class SaveStorageWrapper;

unsigned int SaveStorageWrapper_Seek(const SaveStorageWrapper*)
{
    return BSStorageDefs::NOTSUPPORTED;
}
}   // namespace ns_SaveStorageWrapper_Seek

// @f4 0x140d0a570  game/savegame/buffers/BGSSaveLoadStorageWrappers.cpp:78
class SaveStorageWrapper;

unsigned int SaveStorageWrapper_Read(const SaveStorageWrapper*)
{
    return 0x2u;
}

// @f4 0x140d0a580  game/savegame/buffers/BGSSaveLoadStorageWrappers.cpp:87
namespace ns_SaveStorageWrapper_Write {
namespace BSStorageDefs
{
enum ErrorCode // src: PDB 1.10.155
{
    NOTSUPPORTED = 2,
};

struct StreamBuffer // src: PDB 1.10.155
{
    unsigned __int64 Capacity;
    void* pBuffer; // MemoryManager::AutoScrapBuffer::pPtr
    unsigned char* pHead;
};
}

struct SaveStorageWrapper // src: PC_PDB_2019 0x140d0a580
{
    unsigned int uiRefCount;
    BSStorageDefs::StreamBuffer* upStreamBuffer;
    bool UseStreamBuffer;
    void* rFile;
    unsigned int uiStartingFilePosition;

    // src: PC_PDB_2019 0x140d0a580
    virtual BSStorageDefs::ErrorCode Write(unsigned __int64 auiNumBytes, unsigned char const* const aucBytes);
};

extern "C" int BSStorage_PrepareStreamBuffer(void* apStorage, unsigned __int64 auiNumBytes);
extern "C" unsigned __int64 BGSSaveLoadFile_Write(void* apFile, const unsigned char* apBytes, unsigned __int64 auiNumBytes);

BSStorageDefs::ErrorCode SaveStorageWrapper::Write(unsigned __int64 auiNumBytes, const unsigned char* const aucBytes)
{
    if (UseStreamBuffer && upStreamBuffer != nullptr)
    {
        BSStorageDefs::ErrorCode result = (BSStorageDefs::ErrorCode)BSStorage_PrepareStreamBuffer(this, auiNumBytes);
        if (result == 0)
        {
            BSStorageDefs::StreamBuffer* buffer = upStreamBuffer;
            memcpy_s(buffer->pHead, buffer->Capacity + (size_t)((unsigned char*)buffer->pBuffer - buffer->pHead),
                     aucBytes, auiNumBytes);
            buffer->pHead += auiNumBytes;
        }
        return result;
    }
    return (BSStorageDefs::ErrorCode)(BGSSaveLoadFile_Write(rFile, aucBytes, auiNumBytes) != auiNumBytes);
}
}   // namespace ns_SaveStorageWrapper_Write

// @f4 0x140d0a620  game/savegame/buffers/BGSSaveLoadStorageWrappers.cpp:127
namespace ns_LoadStorageWrapper_ctor {

extern uint8_t LoadStorageWrapper_vftable[];

uint32_t BGSSaveLoadFile_GetFilePosition(BGSSaveLoadFile& file);

struct BSStorage
{
    uint8_t* vftable;
    uint32_t uiState;
    uint8_t padc[0x4];
    uint64_t uPosition;
    uint8_t bOpen;
};

struct LoadStorageWrapper
{
    BSStorage base;
    BGSSaveLoadFile* rFile;
    uint32_t uiStartingFilePosition;
};

LoadStorageWrapper* LoadStorageWrapper_ctor(LoadStorageWrapper* thisObj, BGSSaveLoadFile& arFile)
{
    thisObj->base.uiState = 0;
    (&thisObj->base.uPosition)[0] = 0;
    thisObj->base.bOpen = (uint8_t)0;
    uint8_t* vftable = LoadStorageWrapper_vftable;
    thisObj->rFile = &arFile;
    thisObj->base.vftable = vftable;
    thisObj->uiStartingFilePosition = BGSSaveLoadFile_GetFilePosition(arFile);
    return thisObj;
}
}   // namespace ns_LoadStorageWrapper_ctor

// @f4 0x140d0a660  game/savegame/buffers/BGSSaveLoadStorageWrappers.cpp:137
namespace ns_LoadStorageWrapper_GetSize {
// LoadStorageWrapper virtual slot 1: reports failure by returning -1.
// src: RTTI

class LoadStorageWrapper
{
public:
    virtual void slot00();
    virtual long long Cancel();
};

long long LoadStorageWrapper::Cancel()
{
    return -1;
}
}   // namespace ns_LoadStorageWrapper_GetSize

// @f4 0x140d0a670  game/savegame/buffers/BGSSaveLoadStorageWrappers.cpp:144
namespace ns_LoadStorageWrapper_GetPosition {
struct LoadStorageWrapper;

struct LoadStorageWrapper
{
	char pad00[0x20];
	unsigned __int64 rFile;
	unsigned int uiStartingFilePosition;
};

unsigned int BGSSaveLoadFile_GetFilePosition(unsigned __int64);

unsigned int LoadStorageWrapper_GetPosition(const LoadStorageWrapper* apThis)
{
	unsigned int u202 = BGSSaveLoadFile_GetFilePosition(apThis->rFile);
	return (unsigned int)u202 - apThis->uiStartingFilePosition;
}
}   // namespace ns_LoadStorageWrapper_GetPosition

// @f4 0x140d0a6a0  game/savegame/buffers/BGSSaveLoadStorageWrappers.cpp:153
namespace ns_LoadStorageWrapper_Seek {
class LoadStorageWrapper;

unsigned int LoadStorageWrapper_Seek(const LoadStorageWrapper*)
{
    return BSStorageDefs::NOTSUPPORTED;
}
}   // namespace ns_LoadStorageWrapper_Seek

// @f4 0x140d0a6b0  game/savegame/buffers/BGSSaveLoadStorageWrappers.cpp:162
char* BGSSaveLoadFile_Read(char*, char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t LoadStorageWrapper_Read(char* self, char* auiNumBytes, char* aucBytes)
{
    char* value1 = *reinterpret_cast<char**>((self + 0x20));
    char* result2 = BGSSaveLoadFile_Read(value1, aucBytes, auiNumBytes);
    bool value3 = result2 != auiNumBytes;
    return value3;
}

// @f4 0x140d0a6f0  game/savegame/buffers/BGSSaveLoadStorageWrappers.cpp:187
namespace ns_LoadStorageWrapper_Write {
class LoadStorageWrapper;

unsigned int LoadStorageWrapper_Write(const LoadStorageWrapper*)
{
    return BSStorageDefs::NOTSUPPORTED;
}
}   // namespace ns_LoadStorageWrapper_Write

// @f4 0x140d0a700  VC/type_traits:1775
void* std_forward_std_default_delete_BSStorageDefs_StreamBuffer(void* value)
{
    return value;
}

// @f4 0x140d0a710  VC/type_traits:1790
void* std_move_unique_ptr(void* value)
{
    return value;
}

// @f4 0x140d0a720  VC/Memory:1317
void* std_unique_ptr_ctor(void** self, void* value) { *self = value; return self; }

// @f4 0x140d0a730  bssystem/BSStorage.h:68
void MemoryManager_AutoScrapBuffer_ctor_uint64(uint64_t, char*, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* BSStorageDefs_StreamBuffer_ctor(char* self, char* aCapacity)
{
    *reinterpret_cast<char**>(self) = aCapacity;
    uint64_t value1 = reinterpret_cast<uint64_t>(self) + 8;
    MemoryManager_AutoScrapBuffer_ctor_uint64(value1, aCapacity, 8);
    char* value3 = *reinterpret_cast<char**>((self + 0x8));
    *reinterpret_cast<char**>((self + 0x10)) = value3;
    return self;
}

// @f4 0x140d0a770  VC/Memory:1381
void std_unique_ptr_reset_BSStorageDefs(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* std_unique_ptr_operator_assign_BSStorageDefs(char* self, char* _Right)
{
    if (self != _Right) {
        char* value1 = *reinterpret_cast<char**>(_Right);
        *reinterpret_cast<char**>(_Right) = 0;
        std_unique_ptr_reset_BSStorageDefs(self, value1);
    }
    return self;
}

// @f4 0x140d0a7a0
namespace ns_LoadStorageWrapper_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSStorage_dtor(void*, int);

void* LoadStorageWrapper_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSStorage_dtor(apArg1, apArg2);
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
}   // namespace ns_LoadStorageWrapper_scalar_deleting_dtor

// @f4 0x140d0a800
namespace ns_SaveStorageWrapper_scalar_deleting_dtor {
// rewrite: vol (insights L0646)

// src: PC_PDB_2019 0x140d0a800 (declaration types; members are read and written at byte offsets)

extern uint8_t SaveStorageWrapper_vftable[];
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t MemoryManager_Instance_uiinitFence[];
extern uint8_t* SaveStorageWrapper_dtor_data;
void MemoryManager_Deallocate(uint8_t*, uint8_t*, bool);
void MemoryManager_UpdateInitState(uint8_t*, uint8_t*);
void BSStorage_dtor(uint8_t*);

struct Vol_10_uint64_t
{
    uint8_t pad0[0x10];
    uint64_t volatile f;
};

uint64_t SaveStorageWrapper_scalar_deleting_dtor(uint8_t* a0, uint32_t a1)
{
    uint64_t v0;
    uint8_t* v1;
    uint64_t t0;
    uint64_t t1;
    uint64_t t2;
    uint64_t t3;
    t0 = *(uint64_t*)(a0 + 0x10);
    *(uint64_t*)(a0) = (uint64_t)SaveStorageWrapper_vftable;
    if ((t0 != (uint64_t)0)) {
        t1 = ((Vol_10_uint64_t*)((uint8_t*)(uint8_t*)t0))->f;
        if ((t1 != *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x8))) {
            *(uint8_t*)(a0 + 0x18) = (uint8_t)0x0;
            ((void (*)(uint8_t*, uint64_t, uint64_t))SaveStorageWrapper_dtor_data)(a0, (((Vol_10_uint64_t*)((uint8_t*)(uint8_t*)t0))->f - *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x8)), *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x8));
            t2 = *(uint64_t*)(a0 + 0x10);
            *(uint8_t*)(a0 + 0x18) = (uint8_t)0x1;
            t3 = *(uint64_t*)((uint8_t*)(uint8_t*)t2 + 0x8);
            *(uint64_t*)((uint8_t*)(uint8_t*)t2 + 0x10) = t3;
            v0 = t3;
        } else {
            v0 = t1;
        }
        v1 = (uint8_t*)v0;
    } else {
        v1 = SaveStorageWrapper_vftable;
    }
    BSStorage_dtor(a0);
    if (((uint8_t)((uint8_t)a1 & (uint8_t)0x1) != (uint8_t)0x0)) {
        if ((*(uint32_t*)MemoryManager_Instance_uiinitFence != 2)) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, a0, false);
    }
    return (uint64_t)a0;
}
}   // namespace ns_SaveStorageWrapper_scalar_deleting_dtor

// @f4 0x140d0a8c0  VC/Memory:1432
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

void MemoryManager_AutoScrapBuffer_dtor(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void std_unique_ptr_reset_BSStorageDefs(char* self, char* _Ptr)
{
    char* value1 = *reinterpret_cast<char**>(self);
    if (_Ptr != value1) {
        if (value1 != 0) {
            MemoryManager_AutoScrapBuffer_dtor((value1 + 0x8));
            int value3 = MemoryManager_Instance_uiinitFence;
            if (value3 != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(value1, false);
        }
        *reinterpret_cast<char**>(self) = _Ptr;
    }
}
