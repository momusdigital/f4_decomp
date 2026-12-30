// Functions of game/savegame/buffers/BGSLoadGameBuffer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiMatrix3.h"
#include <stdint.h>
#include <string.h>
#include "shared/BGSSaveLoadScrapBuffer.h"
#include "NiPoint3A.h"
#include "shared/NiQuaternion.h"
#include "types/ScrapHeap.h"

// @f4 0x140d069a0  game/savegame/buffers/BGSLoadGameBuffer.cpp:21
namespace ns_BGSLoadGameBuffer_ctor {
struct BGSLoadGameBuffer
{
	void** pVtable;
	unsigned __int64 Buffer_pBuffer;
	unsigned __int64 Buffer_pScrapHeap;
	unsigned int Buffer_uiSize;
	char pad1c[0x4];
	unsigned __int64 u20;
};
extern void* BGSLoadGameBuffer_vftable[];

BGSLoadGameBuffer* BGSLoadGameBuffer_ctor(BGSLoadGameBuffer* apThis)
{
	apThis->pVtable = BGSLoadGameBuffer_vftable;
	apThis->Buffer_pBuffer = 0;
	apThis->Buffer_pScrapHeap = 0;
	apThis->Buffer_uiSize = 0;
	apThis->u20 = 0;
	return apThis;
}
}   // namespace ns_BGSLoadGameBuffer_ctor

// @f4 0x140d069d0  game/savegame/buffers/BGSLoadGameBuffer.cpp:25
extern uint8_t BGSLoadGameBuffer_vftable[];
void ScrapHeap_Deallocate(uint64_t, uint64_t);

void BGSLoadGameBuffer_dtor(uint64_t *self)

{
  *self = (uint64_t)BGSLoadGameBuffer_vftable;
  ScrapHeap_Deallocate((uint64_t)(self[2]),(uint64_t)(self[1]));
  self[1] = 0;
  self[2] = 0;
  *(uint32_t *)(self + 3) = 0;
  return;
}

// @f4 0x140d06a10  game/savegame/buffers/BGSLoadGameBuffer.cpp:37
extern "C" void LoadGameDataFromFileFunction(void* self, void* src, uint32_t size);
extern "C" void BGSLoadGameBuffer_Load_uint(void* self, void* dst, uint32_t size);

extern "C" void BGSLoadGameBuffer_Load(void* self, void* dst)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    LoadGameDataFromFileFunction(dst, p + 0x20, 4);
    uint32_t size = *reinterpret_cast<uint32_t*>(p + 0x20);
    BGSLoadGameBuffer_Load_uint(self, dst, size);
}

// @f4 0x140d06a60  game/savegame/buffers/BGSLoadGameBuffer.cpp:47
namespace ns_BGSLoadGameBuffer_Load_uint {
class BGSSaveLoadFile;
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct Scope
{
    uint32_t saved;
    Scope(uint32_t v) throw() { saved = etMemContextS; etMemContextS = v; }
    ~Scope() throw() { etMemContextS = saved; }
};

void BGSSaveLoadScrapBuffer_AllocateBuffer(void* buffer, uint32_t count) throw();
void BGSSaveLoadFile_Read(void* dst, void* src, uint32_t count) throw();

struct BGSLoadGameBuffer
{
    uint64_t pad0;
    void* Buffer_pBuffer;
    uint64_t Buffer_pScrapHeap;
    uint64_t pad18;
    uint32_t iBufferSize;

    void BGSLoadGameBuffer_Load_uint(BGSSaveLoadFile* dst, uint32_t n);
};

void BGSLoadGameBuffer::BGSLoadGameBuffer_Load_uint(BGSSaveLoadFile* apFile, uint32_t aiSize)
{
    Scope scope(0x58);
    iBufferSize = aiSize;
    BGSSaveLoadScrapBuffer_AllocateBuffer(&Buffer_pBuffer, aiSize);
    BGSSaveLoadFile_Read(apFile, Buffer_pBuffer, iBufferSize);
}
}   // namespace ns_BGSLoadGameBuffer_Load_uint

// @f4 0x140d06af0  game/savegame/buffers/BGSLoadGameBuffer.cpp:62
// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void BGSLoadGameBuffer_SetBuffer(char* self, char* arBuffer, uint32_t aiSize, uint32_t aiPosition)
{
    char* value1 = *reinterpret_cast<char**>(arBuffer);
    *reinterpret_cast<char**>((self + 0x8)) = value1;
    char* value2 = *reinterpret_cast<char**>((arBuffer + 0x8));
    *reinterpret_cast<char**>((self + 0x10)) = value2;
    char* value3 = *reinterpret_cast<char**>((arBuffer + 0x10));
    *reinterpret_cast<uint32_t*>((self + 0x20)) = aiSize;
    *reinterpret_cast<char**>((self + 0x18)) = value3;
    *reinterpret_cast<uint32_t*>((self + 0x24)) = aiPosition;
}

// @f4 0x140d06b20  game/savegame/buffers/BGSLoadGameBuffer.cpp:73
namespace ns_BGSLoadGameBuffer_SetBufferSize {
class BGSSaveLoadScrapBuffer
{
public:
    void AllocateBuffer(unsigned int auiSize);

    void* data;
    ScrapHeap* heap;
    unsigned int capacity;
};

void ScrapHeap_Deallocate(void* heap, void* pData);

class BGSLoadGameBuffer
{
public:
    virtual void Unk00();
    void SetBufferSize(unsigned int auiSize);

    BGSSaveLoadScrapBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

// src: PC_PDB_2019 0x140d06b20
void BGSLoadGameBuffer::SetBufferSize(unsigned int auiSize)
{
    BGSSaveLoadScrapBuffer* buffer = &Buffer;
    if (buffer->capacity < auiSize)
    {
        if (buffer->data)
        {
            ScrapHeap_Deallocate(buffer->heap, buffer->data);
            buffer->data = 0;
            buffer->heap = 0;
            buffer->capacity = 0;
        }

        buffer->AllocateBuffer(auiSize);
    }

    iBufferSize = auiSize;
    iBufferPosition = 0;
}
}   // namespace ns_BGSLoadGameBuffer_SetBufferSize

// @f4 0x140d06ba0  game/savegame/buffers/BGSLoadGameBuffer.cpp:30
extern void* pSaveLoadGame;
void BGSSaveLoadGame_GetCurrentMinorVersion(void*);

void BGSLoadGameBuffer_GetVersion()
{
    BGSSaveLoadGame_GetCurrentMinorVersion(pSaveLoadGame);
}

// @f4 0x140d06bc0  game/savegame/buffers/BGSLoadGameBuffer.cpp:98
struct Bytes3_BGSLoadGameBuffer_LoadFormID { uint8_t a, b, c; };

uint32_t BGSNumericIDIndex_GetNumericID(Bytes3_BGSLoadGameBuffer_LoadFormID* v);

struct Reader_BGSLoadGameBuffer_LoadFormID
{
    char pad0[8];
    char* buffer;       // 0x08
    char pad10[0x14];
    uint32_t pos;       // 0x24

    bool BGSLoadGameBuffer_LoadFormID(uint32_t* out);
};

bool Reader_BGSLoadGameBuffer_LoadFormID::BGSLoadGameBuffer_LoadFormID(uint32_t* out)
{
    Bytes3_BGSLoadGameBuffer_LoadFormID v = {0, 0, 0};
    uint32_t p = pos;
    const Bytes3_BGSLoadGameBuffer_LoadFormID* src = (const Bytes3_BGSLoadGameBuffer_LoadFormID*)(p + buffer);
    v = *src;
    pos = p + 3;
    uint32_t r = BGSNumericIDIndex_GetNumericID(&v);
    *out = r;
    return (v.a || v.b || v.c) && r == 0;
}

// @f4 0x140d06d40  game/savegame/buffers/BGSLoadGameBuffer.cpp:135
namespace ns_BGSLoadGameBuffer_LoadStringA_BSFixedString {
class BGSLoadGameBuffer;
class BSFixedString
{
public:
    BSFixedString& operator=(const char* source);
};

extern "C" void BGSLoadGameBuffer_LoadStringA_char(void* object, char* buffer);

void BGSLoadGameBuffer_LoadStringA_BSFixedString(BGSLoadGameBuffer* object, BSFixedString* arFixedString)
{
    char pstring[0x3f0];
    BGSLoadGameBuffer_LoadStringA_char(object, pstring);
    *arFixedString = pstring;
}
}   // namespace ns_BGSLoadGameBuffer_LoadStringA_BSFixedString

// @f4 0x140d06d80  game/savegame/buffers/BGSLoadGameBuffer.cpp:144
namespace ns_BGSLoadGameBuffer_LoadStringA_BSFixedStringCS {
class BGSLoadGameBuffer;
// The parsed description the reader fills.  src: reasoned name
struct ParsedDescription {
    char bytes[0x3F0];
};

// Reads the description from the source.  src: reasoned name
extern "C" void BGSLoadGameBuffer_LoadStringA_char(void* source, ParsedDescription* description);

// Applies the description to the target.  src: reasoned name
extern "C" void BSFixedStringCS_operator_shl(void* target, ParsedDescription* description);

// Reads the description and applies it to the target.  src: reasoned name
void BGSLoadGameBuffer_LoadStringA_BSFixedStringCS(BGSLoadGameBuffer* source, void* arFixedString)
{
    ParsedDescription pstring;
    BGSLoadGameBuffer_LoadStringA_char(source, &pstring);
    BSFixedStringCS_operator_shl(arFixedString, &pstring);
}
}   // namespace ns_BGSLoadGameBuffer_LoadStringA_BSFixedStringCS

// @f4 0x140d06dc0  game/savegame/buffers/BGSLoadGameBuffer.cpp:203
namespace ns_BGSLoadGameBuffer_LoadVariableSizedValue {
// src: PC_PDB_2019 0x140d06dc0
// v18: off, then self=this, then Buffer.pData via implicit this ([rcx+8]), then add off.
// Case 0 reads through a second summed pointer so the tag peek is not reused.

class BGSSaveLoadScrapBuffer {
public:
	uint8_t* pData;
	uint8_t _pad[16];
};

class BGSLoadGameBuffer {
public:
	void* __vftable;
	BGSSaveLoadScrapBuffer Buffer;
	unsigned int iBufferSize;
	unsigned int iBufferPosition;

	unsigned int LoadVariableSizedValue();
};

unsigned int BGSLoadGameBuffer::LoadVariableSizedValue()
{
	unsigned int off = iBufferPosition;
	BGSLoadGameBuffer* self = this;
	uint8_t* p = Buffer.pData;
	p = reinterpret_cast<uint8_t*>(reinterpret_cast<uintptr_t>(p) + off);
	uint8_t* q = self->Buffer.pData;
	q = reinterpret_cast<uint8_t*>(reinterpret_cast<uintptr_t>(q) + off);
	switch (static_cast<int8_t>(*p) & 3) {
	case 0: {
		unsigned char cvalue = *q;
		unsigned int newPos = off + 1;
		self->iBufferPosition = newPos;
		return static_cast<unsigned int>(cvalue) >> 2;
	}
	case 1: {
		unsigned short svalue = *reinterpret_cast<unsigned short*>(p);
		unsigned int newPos = off + 2;
		self->iBufferPosition = newPos;
		return static_cast<unsigned int>(svalue) >> 2;
	}
	case 2: {
		unsigned int ivalue = *reinterpret_cast<unsigned int*>(p);
		self->iBufferPosition = off + 4;
		return ivalue >> 2;
	}
	}
	return 0;
}
}   // namespace ns_BGSLoadGameBuffer_LoadVariableSizedValue

// @f4 0x140d06e20  game/savegame/buffers/BGSLoadGameBuffer.cpp:179
// Copies the next bytes of the save data into the caller's storage and moves the read position past them; the
// element size is not used here.
// Written after the matched Skyrim SE source of the same function (skyrim_decomp, CC0).


// Private stand-in until include/ has the type (the buffer LoadGame receives, CommonLibF4 TESForms.h); the field
// names are our own words.
class BGSLoadFormBuffer
{
public:
    void BGSLoadGameBuffer_LoadDataEndian(void* data, uint32_t size, uint32_t elementSize);

    uint8_t unknown000[0x8];
    const uint8_t* buffer;   // 08
    uint8_t unknown010[0x14];
    uint32_t position;       // 24
};

void BGSLoadFormBuffer::BGSLoadGameBuffer_LoadDataEndian(void* data, uint32_t size, uint32_t elementSize)
{
    memcpy(data, buffer + position, size);
    position += size;
}

// @f4 0x140d06e60  game/savegame/buffers/BGSLoadGameBuffer.cpp:154
namespace ns_BGSLoadGameBuffer_LoadData_NiMatrix3 {
// addr: 0x140d06e60
// src: PC_PDB_2019 0x140d06e60
// src: reasoned from the loader layout, reads packed quaternions and expands them to rotation matrices

struct NiQuaternion { unsigned long long q[2]; };

extern "C" void NiQuaternion_ToRotation(const NiQuaternion* self, NiMatrix3* out);

struct BGSLoadGameBuffer
{
    char pad00[8];
    char* Buffer;
    char pad10[0x14];
    unsigned int iBufferPosition;
    void LoadData(NiMatrix3* out, unsigned int auiSize);
};

void BGSLoadGameBuffer::LoadData(NiMatrix3* apData, unsigned int auiSize)
{
    unsigned int n = (unsigned int)(auiSize / 0x30ULL);
    if (n)
    {
        unsigned long long i = n;
        do
        {
            unsigned int pos = iBufferPosition;
            char* p = Buffer + pos;
            NiQuaternion quat = *(NiQuaternion*)p;
            iBufferPosition = pos + 0x10;
            NiQuaternion_ToRotation(&quat, apData);
            ++apData;
        } while (--i);
    }
}
}   // namespace ns_BGSLoadGameBuffer_LoadData_NiMatrix3

// @f4 0x140d06ee0  game/savegame/buffers/BGSLoadGameBuffer.cpp:168

struct BGSLoadGameBuffer
{
    uint8_t pad[8];
    uint8_t* Buffer_pBuffer;
    uint8_t pad2[0x14];
    uint32_t iBufferPosition;
    void LoadData(NiPoint3A* apData, unsigned int auiSize);
};

void BGSLoadGameBuffer::LoadData(NiPoint3A* apData, unsigned int auiSize)
{
    unsigned int n = auiSize >> 4;
    for (unsigned int i = 0; i < n; ++i)
    {
        uint8_t* src = Buffer_pBuffer + iBufferPosition;
        uint8_t* dst = (uint8_t*)apData + i * 0x10;
        *(uint64_t*)dst = *(uint64_t*)src;
        *(uint32_t*)(dst + 8) = *(uint32_t*)(src + 8);
        iBufferPosition += 0xc;
    }
}

// @f4 0x140d06f20  game/savegame/buffers/BGSLoadGameBuffer.cpp:249
namespace ns_BGSLoadGameBuffer_LoadDataHalf_float {
namespace BSUtilities
{
float BSUtilities_ConvertHalfToFloat(unsigned short half); // ConvertHalfToFloat
}

class BGSLoadGameBuffer
{
public:
    virtual ~BGSLoadGameBuffer();
    void LoadDataHalf(float* apData, unsigned int auiSize);

private:
    void LoadData(void* apData, unsigned int auiSize)
    {
        memcpy(apData, Buffer.pBuffer + iBufferPosition, auiSize);
        iBufferPosition += auiSize;
    }

    BGSSaveLoadScrapBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

// src: PC_PDB_2019 0x140d06f20
void BGSLoadGameBuffer::LoadDataHalf(float* apData, unsigned int auiSize)
{
    const unsigned int count = auiSize / sizeof(float);
    for (unsigned int index = 0; index < count; ++index) {
        unsigned short half;
        LoadData(&half, sizeof(half));
        *apData++ = BSUtilities::BSUtilities_ConvertHalfToFloat(half);
    }
}
}   // namespace ns_BGSLoadGameBuffer_LoadDataHalf_float

// @f4 0x140d06f80  game/savegame/buffers/BGSLoadGameBuffer.cpp:266
namespace ns_BGSLoadGameBuffer_LoadDataHalf_NiMatrix3 {


class NiQuaternion {
public:
    float x;
    float y;
    float z;
    float w;
};

class BGSSaveLoadScrapBuffer {
public:
    uint8_t* data;
};

float BSUtilities_ConvertHalfToFloat(uint16_t value);
void NiQuaternion_ToRotation(const NiQuaternion* quat, NiMatrix3* matrix);

class BGSLoadGameBuffer {
public:
    virtual ~BGSLoadGameBuffer();
    BGSSaveLoadScrapBuffer Buffer;
    uint64_t Buffer_pScrapHeap;
    uint64_t unk18;
    uint32_t iBufferSize;
    uint32_t iBufferPosition;

    void LoadData(void* apData, unsigned int auiSize)
    {
        memcpy(apData, Buffer.data + iBufferPosition, auiSize);
        iBufferPosition += auiSize;
    }
    void LoadDataHalf(NiMatrix3* apData, unsigned int);
};

// src: PC_PDB_2019 0x140d06f80
void BGSLoadGameBuffer::LoadDataHalf(NiMatrix3* apData, unsigned int)
{
    NiQuaternion quat;
    float* out = &quat.x;
    for (unsigned int i = 0; i < 4; ++i) {
        uint16_t half;
        LoadData(&half, sizeof(half));
        out[i] = BSUtilities_ConvertHalfToFloat(half);
    }
    NiQuaternion_ToRotation(&quat, apData);
}
}   // namespace ns_BGSLoadGameBuffer_LoadDataHalf_NiMatrix3

// @f4 0x140d07000  game/savegame/buffers/BGSLoadGameBuffer.cpp:80
// An output stream over a fixed buffer.  src: reasoned name
struct ByteStream {
    uint8_t m_pad00[8];         // 0x00
    uint8_t* m_pBase;           // 0x08
    uint8_t m_pad10[0x14];      // 0x10
    uint32_t m_uOffset;         // 0x24
};

// Copies the buffer contents to the destination and advances the cursor.
// src: reasoned name
void BGSLoadGameBuffer_LoadDataFromBuffer(ByteStream* self, void* destination, uint32_t size)
{
    memcpy(destination, self->m_pBase + self->m_uOffset, size);
    self->m_uOffset += size;
}

// @f4 0x140d07050
namespace ns_BGSLoadGameBuffer_scalar_deleting_dtor {
struct BGSLoadGameBuffer;

class ScrapHeap;
struct BGSLoadGameBuffer
{
    void* m0; // +0x0
    void* Buffer_pBuffer; // +0x8
    ScrapHeap* Buffer_pScrapHeap; // +0x10
    int Buffer_uiSize; // +0x18
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char BGSLoadGameBuffer_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* ScrapHeap_Deallocate(void*, void*);

void* BGSLoadGameBuffer_scalar_deleting_dtor(BGSLoadGameBuffer* apArg1, int apArg2)
{
    apArg1->m0 = BGSLoadGameBuffer_vftable;
    ScrapHeap_Deallocate(apArg1->Buffer_pScrapHeap, (&apArg1->Buffer_pBuffer)[0]);
    apArg1->Buffer_pBuffer = 0;
    apArg1->Buffer_pScrapHeap = 0;
    apArg1->Buffer_uiSize = 0;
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
}   // namespace ns_BGSLoadGameBuffer_scalar_deleting_dtor

// @f4 0x140d070f0  game/savegame/buffers/BGSLoadGameBuffer.h:105
namespace ns_BGSLoadGameBuffer_LoadDataHalf_NiQuaternion {
namespace BSUtilities
{
float ConvertHalfToFloat(unsigned short half); // ConvertHalfToFloat
}


class BGSLoadGameBuffer
{
public:
    virtual ~BGSLoadGameBuffer();
    void LoadDataHalf(NiQuaternion* apData, unsigned int auiSize);

private:
    void LoadData(void* apData, unsigned int auiSize)
    {
        memcpy(apData, Buffer.pBuffer + iBufferPosition, auiSize);
        iBufferPosition += auiSize;
    }

    BGSSaveLoadScrapBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

// src: PC_PDB_2019 0x140d070f0
void BGSLoadGameBuffer::LoadDataHalf(NiQuaternion* apData, unsigned int auiSize)
{
    const unsigned int count = auiSize / sizeof(float);
    float* components = reinterpret_cast<float*>(apData);
    for (unsigned int index = 0; index < count; ++index) {
        unsigned short half;
        LoadData(&half, sizeof(half));
        *components++ = BSUtilities::ConvertHalfToFloat(half);
    }
}
}   // namespace ns_BGSLoadGameBuffer_LoadDataHalf_NiQuaternion
