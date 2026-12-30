// Functions of game/ai/animation/AnimationStreamSaveLoadGame in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include <cstdint>
#include <string.h>
#include <new>
#include "shared/IAnimationStreamWrite.h"
#include "shared/BGSSaveLoadBuffer.h"
#include "fields/AnimationStreamLoadGame.h"
#include "fields/AnimationStreamSaveGame.h"
#include "types/BGSSaveGameBuffer.h"
#include "types/BGSLoadGameBuffer.h"
#include "shared/SubgraphIdentifier.h"

// @f4 0x140f8f910  game/ai/animation/AnimationStreamSaveLoadGame.cpp:21
// src: RTTI
class IAnimationStreamRead
{
public:
    IAnimationStreamRead() {}
    virtual ~IAnimationStreamRead();

    void AnimationStreamLoadGame_dtor();
};

// Installs the class vtable (the body of an empty constructor or destructor).
void IAnimationStreamRead::AnimationStreamLoadGame_dtor()
{
    this->IAnimationStreamRead::IAnimationStreamRead();
}

// @f4 0x140f8f930  game/ai/animation/AnimationStreamSaveLoadGame.cpp:25
namespace ns_AnimationStreamLoadGame_DoGetVersion {

struct AnimationStreamLoadGame {
    uint64_t unk00;  // 00
    BGSLoadGameBuffer* inner;  // 08

    void AnimationStreamLoadGame_DoGetVersion();
};

void AnimationStreamLoadGame::AnimationStreamLoadGame_DoGetVersion()
{
    inner->GetVersion();
}
}   // namespace ns_AnimationStreamLoadGame_DoGetVersion

// @f4 0x140f8f950  game/ai/animation/AnimationStreamSaveLoadGame.cpp:34
namespace ns_AnimationStreamLoadGame_ReadImpl_BSFixedString {
class BGSLoadGameBuffer;
struct AnimationStreamLoadGame
{
    uint8_t unknown000[0x8];
    BGSLoadGameBuffer* apLoadGameBuffer;
};

void BGSLoadGameBuffer_LoadStringA_BSFixedString(void* target);

bool AnimationStreamLoadGame_ReadImpl_BSFixedString(AnimationStreamLoadGame* object)
{
    BGSLoadGameBuffer_LoadStringA_BSFixedString(object->apLoadGameBuffer);
    return true;
}
}   // namespace ns_AnimationStreamLoadGame_ReadImpl_BSFixedString

// @f4 0x140f8f970  game/ai/animation/AnimationStreamSaveLoadGame.cpp:42
namespace ns_AnimationStreamLoadGame_ReadImpl_uint64 {
extern void BGSLoadGameBuffer_LoadDataEndian(void*, void*, uint32_t, uint32_t);

// src: REASONED reads the fixed-width record from the bound stream and reports success.
bool AnimationStreamLoadGame_ReadImpl_uint64(void* const* stream, void* arulInt) {
    BGSLoadGameBuffer_LoadDataEndian(stream[1], arulInt, 8, 8);
    return true;
}
}   // namespace ns_AnimationStreamLoadGame_ReadImpl_uint64

// @f4 0x140f8f9a0  game/ai/animation/AnimationStreamSaveLoadGame.cpp:50
namespace ns_AnimationStreamLoadGame_ReadImpl_uint {
extern void BGSLoadGameBuffer_LoadDataEndian(void*, void*, uint32_t, uint32_t);

// src: REASONED reads the fixed-width record from the bound stream and reports success.
bool AnimationStreamLoadGame_ReadImpl_uint(void* const* stream, void* aruiInt) {
    BGSLoadGameBuffer_LoadDataEndian(stream[1], aruiInt, 4, 4);
    return true;
}
}   // namespace ns_AnimationStreamLoadGame_ReadImpl_uint

// @f4 0x140f8f9d0  game/ai/animation/AnimationStreamSaveLoadGame.cpp:59
namespace ns_AnimationStreamLoadGame_ReadImpl_int {
extern void BGSLoadGameBuffer_LoadDataEndian(void*, void*, uint32_t, uint32_t);

// src: REASONED reads the fixed-width record from the bound stream and reports success.
bool Read4BytesFromBoundStream(void* const* stream, void* ariInt) {
    BGSLoadGameBuffer_LoadDataEndian(stream[1], ariInt, 4, 4);
    return true;
}
}   // namespace ns_AnimationStreamLoadGame_ReadImpl_int

// @f4 0x140f8fa00  game/ai/animation/AnimationStreamSaveLoadGame.cpp:68
namespace ns_AnimationStreamLoadGame_ReadImpl_ushort {
extern void BGSLoadGameBuffer_LoadDataEndian(void*, void*, uint32_t, uint32_t);

// src: REASONED reads the fixed-width record from the bound stream and reports success.
bool AnimationStreamLoadGame_ReadImpl_ushort(void* const* stream, void* arusInt) {
    BGSLoadGameBuffer_LoadDataEndian(stream[1], arusInt, 2, 2);
    return true;
}
}   // namespace ns_AnimationStreamLoadGame_ReadImpl_ushort

// @f4 0x140f8fa30  game/ai/animation/AnimationStreamSaveLoadGame.cpp:76
namespace ns_AnimationStreamLoadGame_ReadImpl_short {
extern void BGSLoadGameBuffer_LoadDataEndian(void*, void*, uint32_t, uint32_t);

// src: REASONED reads the fixed-width record from the bound stream and reports success.
bool Read2BytesFromBoundStream(void* const* stream, void* arsInt) {
    BGSLoadGameBuffer_LoadDataEndian(stream[1], arsInt, 2, 2);
    return true;
}
}   // namespace ns_AnimationStreamLoadGame_ReadImpl_short

// @f4 0x140f8fa60  game/ai/animation/AnimationStreamSaveLoadGame.cpp:84
namespace ns_AnimationStreamLoadGame_ReadImpl_uchar {
// Read from the save file: buffer, element size, element count.
void BGSLoadGameBuffer_LoadDataEndian(void* loadGame, void* buffer, uint32_t size, uint32_t count);

// Stand-in for PathingStreamLoadGame.
class BGSLoadGameBuffer;
struct AnimationStreamLoadGame {
    void* vftable;   // 00
    BGSLoadGameBuffer* apLoadGameBuffer;  // 08

    bool AnimationStreamLoadGame_ReadImpl_uchar(void* buffer);
};

// src: RTTI - PathingStreamLoadGame, virtual function slot 10: read one byte from the save.
bool AnimationStreamLoadGame::AnimationStreamLoadGame_ReadImpl_uchar(void* arByte)
{
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, arByte, 1, 1);
    return true;
}
}   // namespace ns_AnimationStreamLoadGame_ReadImpl_uchar

// @f4 0x140f8fa90  game/ai/animation/AnimationStreamSaveLoadGame.cpp:92
namespace ns_AnimationStreamLoadGame_ReadImpl_bool {
// Read from the save file: buffer, element size, element count.
void BGSLoadGameBuffer_LoadDataEndian(void* loadGame, void* buffer, uint32_t size, uint32_t count);

// Stand-in for PathingStreamLoadGame.
class BGSLoadGameBuffer;
struct AnimationStreamLoadGame {
    void* vftable;   // 00
    BGSLoadGameBuffer* apLoadGameBuffer;  // 08

    bool AnimationStreamLoadGame_ReadImpl_bool(void* buffer);
};

// src: RTTI - PathingStreamLoadGame, virtual function slot 10: read one byte from the save.
bool AnimationStreamLoadGame::AnimationStreamLoadGame_ReadImpl_bool(void* arbBool)
{
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, arbBool, 1, 1);
    return true;
}
}   // namespace ns_AnimationStreamLoadGame_ReadImpl_bool

// @f4 0x140f8fac0  game/ai/animation/AnimationStreamSaveLoadGame.cpp:100
namespace ns_AnimationStreamLoadGame_ReadImpl_float {
uint64_t BGSLoadGameBuffer_LoadDataEndian(uint64_t, uint64_t, uint32_t, uint32_t);

uint8_t AnimationStreamLoadGame_ReadImpl_float(uint64_t self, uint64_t arfFloat)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    BGSLoadGameBuffer_LoadDataEndian(value1, arfFloat, 4, 4);
    return 1;
}
}   // namespace ns_AnimationStreamLoadGame_ReadImpl_float

// @f4 0x140f8faf0  game/ai/animation/AnimationStreamSaveLoadGame.cpp:108
namespace ns_AnimationStreamLoadGame_ReadImpl_BSResource {

namespace BSResource {
    struct FileID {
        uint32_t file;
        uint32_t ext;
        FileID() {}
        FileID(uint32_t a, uint32_t b);
    };
    struct ID : public FileID {
        uint32_t dir;
        ID(uint32_t f, uint32_t e, uint32_t d) : FileID(f, e), dir(d) {}
        void SetFile(FileID fid) {
            file = fid.file;
            ext = fid.ext;
        }
    };
}

struct AnimationStreamLoadGame {
    uint64_t pad00;
    BGSLoadGameBuffer* apLoadGameBuffer;
};

bool AnimationStreamLoadGame_ReadImpl_BSResource(AnimationStreamLoadGame* self, BSResource::ID* out) {
    uint32_t dir;
    uint32_t uifile;
    uint32_t ext;
    self->apLoadGameBuffer->LoadDataEndian(&dir, 4, 4);
    self->apLoadGameBuffer->LoadDataEndian(&uifile, 4, 4);
    self->apLoadGameBuffer->LoadDataEndian(&ext, 4, 4);
    BSResource::ID id(uifile, ext, dir);
    uint64_t packed = (static_cast<uint64_t>(id.ext) << 32) | id.file;
    out->dir = id.dir;
    out->file = static_cast<uint32_t>(packed);
    out->ext = static_cast<uint32_t>(packed >> 32);
    return true;
}
}   // namespace ns_AnimationStreamLoadGame_ReadImpl_BSResource

// @f4 0x140f8fb90  game/ai/animation/AnimationStreamSaveLoadGame.cpp:122
extern "C" {
    void BGSLoadGameBuffer_LoadDataEndian(void* param_rcx, void* param_rdx, uint32_t param_r8, uint32_t param_r9);
}

int8_t AnimationStreamLoadGame_ReadImpl_hkVector4f(void* self, void* arVector, void* param_r8, uint32_t param_r9)
{
    void* param_rcx_8 = *(void* *)&((fields::AnimationStreamLoadGame *)self)->apLoadGameBuffer;
    uint32_t param_r8_adj = 0x10;

    BGSLoadGameBuffer_LoadDataEndian(param_rcx_8, arVector, param_r8_adj, 4);

    return 1;
}

// @f4 0x140f8fbc0  game/ai/animation/AnimationStreamSaveLoadGame.cpp:130
extern "C" {
    void BGSLoadGameBuffer_LoadDataEndian(void* param_rcx, void* param_rdx, uint32_t param_r8, uint32_t param_r9);
}

int8_t AnimationStreamLoadGame_ReadImpl_hkQuaternionf(void* self, void* arQuaternion, void* param_r8, uint32_t param_r9)
{
    void* param_rcx_8 = *(void* *)&((fields::AnimationStreamLoadGame *)self)->apLoadGameBuffer;
    uint32_t param_r8_adj = 0x10;

    BGSLoadGameBuffer_LoadDataEndian(param_rcx_8, arQuaternion, param_r8_adj, 4);

    return 1;
}

// @f4 0x140f8fbf0  game/ai/animation/AnimationStreamSaveLoadGame.cpp:138
namespace ns_AnimationStreamLoadGame_ReadImpl_hkQsTransformf {
// AnimationStreamLoadGame, virtual function slot 3 (src: RTTI, owner tag in pack).
// Appends two 16-byte records to the stream's buffer and dispatches the payload
// at offset 0x10 to the next virtual method.
void BGSLoadGameBuffer_LoadDataEndian(void* dest, void* src, uint32_t size, uint32_t count);

class BGSLoadGameBuffer;
class AnimationStreamLoadGame {
public:
    virtual void vfn0() = 0;
    virtual void vfn1() = 0;
    virtual void vfn2() = 0;
    virtual void vfn3() = 0;
    virtual void vfn4(void* p) = 0;

    BGSLoadGameBuffer* mBuffer;

    bool LoadGame(void* data);
};

bool AnimationStreamLoadGame::LoadGame(void* arTransform)
{
    BGSLoadGameBuffer_LoadDataEndian(mBuffer, arTransform, 16, 4);
    BGSLoadGameBuffer_LoadDataEndian(mBuffer, (char*)arTransform + 0x20, 16, 4);
    vfn4((char*)arTransform + 0x10);
    return true;
}
}   // namespace ns_AnimationStreamLoadGame_ReadImpl_hkQsTransformf

// @f4 0x140f8fc50  game/ai/animation/AnimationStreamSaveLoadGame.cpp:148
namespace ns_AnimationStreamLoadGame_ReadImpl_SubgraphIdentifier {

class AnimationStreamLoadGame {
public:
    virtual void Slot0();
    virtual void DoGetVersion();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void ReadHandle(void** value);
};

extern SubgraphIdentifier* SubgraphIdentifier_ctor_uint64(SubgraphIdentifier* handle, void* value);

bool AnimationStreamLoadGame_ReadImpl_SubgraphIdentifier(AnimationStreamLoadGame* stream, SubgraphIdentifier* result)
{
    void* value;
    stream->ReadHandle(&value);

    SubgraphIdentifier handle;
    *result = *SubgraphIdentifier_ctor_uint64(&handle, value);
    return true;
}
}   // namespace ns_AnimationStreamLoadGame_ReadImpl_SubgraphIdentifier

// @f4 0x140f8fc90  game/ai/animation/AnimationStreamSaveLoadGame.cpp:156
namespace ns_AnimationStreamSaveGame_dtor {
// src: RTTI
class IAnimationStreamWrite
{
public:
    IAnimationStreamWrite() {}
    virtual ~IAnimationStreamWrite();

    void AnimationStreamSaveGame_dtor();
};

// Installs the class vtable (the body of an empty constructor or destructor).
void IAnimationStreamWrite::AnimationStreamSaveGame_dtor()
{
    this->IAnimationStreamWrite::IAnimationStreamWrite();
}
}   // namespace ns_AnimationStreamSaveGame_dtor

// @f4 0x140f8fcb0  game/ai/animation/AnimationStreamSaveLoadGame.cpp:164
extern "C" {
    void BGSSaveGameBuffer_SaveString(void* param_rcx, void* param_rdx, uint32_t param_r8);
}

uint8_t AnimationStreamSaveGame_WriteImpl_char(void* self, void* apString)
{
    void* param_rdx_deref = *(void**)apString;
    void* param_rcx_deref_1 = *(void* *)&((fields::AnimationStreamSaveGame *)self)->apSaveGameBuffer;

    BGSSaveGameBuffer_SaveString(param_rcx_deref_1, param_rdx_deref, 0);

    return 1;
}

// @f4 0x140f8fcd0  game/ai/animation/AnimationStreamSaveLoadGame.cpp:173
namespace ns_AnimationStreamSaveGame_WriteImpl_uint64 {
struct BGSSaveGameBuffer {
    char unknown[8];
    unsigned char* Buffer;
    uint32_t iBufferSize;
    uint32_t iBufferPosition;
};

void BGSSaveGameBuffer_ExpandBuffer(BGSSaveGameBuffer* buffer, uint32_t newCapacity);

struct AnimationStreamSaveGame {
    char unknown[8];
    BGSSaveGameBuffer* buffer;

    bool WriteImpl(const uint64_t& value);
};

bool AnimationStreamSaveGame::WriteImpl(const uint64_t& arulInt)
{
    BGSSaveGameBuffer* writer = buffer;
    const uint64_t savedValue = arulInt;
    const uint32_t newSize = writer->iBufferPosition + sizeof(savedValue);
    if (newSize > writer->iBufferSize) {
        BGSSaveGameBuffer_ExpandBuffer(writer, newSize);
    }
    memcpy(writer->Buffer + writer->iBufferPosition, &savedValue, sizeof(savedValue));
    writer->iBufferPosition = newSize;
    return true;
}
}   // namespace ns_AnimationStreamSaveGame_WriteImpl_uint64

// @f4 0x140f8fd30  game/ai/animation/AnimationStreamSaveLoadGame.cpp:182
namespace ns_AnimationStreamSaveGame_WriteImpl_uint {
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t size);

struct BGSSaveGameBuffer {
    uint32_t unk00;
    uint32_t unk04;
    void* Buffer;
    uint32_t iBufferSize;
    uint32_t iBufferPosition;
};

struct AnimationStreamSaveGame {
    uint64_t unk00;
    BGSSaveGameBuffer* apSaveGameBuffer;
};

extern "C" bool AnimationStreamSaveGame_WriteImpl_uint(AnimationStreamSaveGame* self, const unsigned int& aruiInt)
{
    BGSSaveGameBuffer* c = self->apSaveGameBuffer;
    uint32_t v = aruiInt;
    uint32_t newSize = c->iBufferPosition + 4;
    if (newSize > c->iBufferSize) {
        BGSSaveGameBuffer_ExpandBuffer(c, newSize);
    }
    uint32_t offset = c->iBufferPosition;
    uint8_t* data = static_cast<uint8_t*>(c->Buffer);
    *reinterpret_cast<uint32_t*>(data + offset) = v;
    c->iBufferPosition = newSize;
    return true;
}
}   // namespace ns_AnimationStreamSaveGame_WriteImpl_uint

// @f4 0x140f8fd80  game/ai/animation/AnimationStreamSaveLoadGame.cpp:191
namespace ns_AnimationStreamSaveGame_WriteImpl_int {
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t size);

struct BGSSaveGameBuffer {
    uint32_t unk00;
    uint32_t unk04;
    void* Buffer;
    uint32_t iBufferSize;
    uint32_t iBufferPosition;
};

struct AnimationStreamSaveGame {
    uint64_t unk00;
    BGSSaveGameBuffer* container;
};

extern "C" bool AnimationStreamSaveGame_WriteImpl_int(AnimationStreamSaveGame* self, uint32_t* ariInt)
{
    BGSSaveGameBuffer* c = self->container;
    uint32_t v = *ariInt;
    uint32_t newSize = c->iBufferPosition + 4;
    if (newSize > c->iBufferSize) {
        BGSSaveGameBuffer_ExpandBuffer(c, newSize);
    }
    uint32_t offset = c->iBufferPosition;
    uint8_t* data = static_cast<uint8_t*>(c->Buffer);
    *reinterpret_cast<uint32_t*>(data + offset) = v;
    c->iBufferPosition = newSize;
    return true;
}
}   // namespace ns_AnimationStreamSaveGame_WriteImpl_int

// @f4 0x140f8fdd0  game/ai/animation/AnimationStreamSaveLoadGame.cpp:200
namespace ns_AnimationStreamSaveGame_WriteImpl_ushort {
class AnimationStreamSaveGame;
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t count);

struct Cls {
    uint8_t unk00[8];
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;
};

extern "C" bool AnimationStreamSaveGame_WriteImpl_ushort(AnimationStreamSaveGame* self, const unsigned short& arusInt)
{
    Cls* arr = *reinterpret_cast<Cls**>(reinterpret_cast<uint8_t*>(self) + 8);
    uint16_t val = arusInt;
    uint32_t newSize = arr->size + 2;
    if (newSize > arr->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(arr, newSize);
    }
    uint32_t idx = arr->size;
    *reinterpret_cast<uint16_t*>(arr->data + idx) = val;
    arr->size = newSize;
    return true;
}
}   // namespace ns_AnimationStreamSaveGame_WriteImpl_ushort

// @f4 0x140f8fe30  game/ai/animation/AnimationStreamSaveLoadGame.cpp:208
namespace ns_AnimationStreamSaveGame_WriteImpl_short {
struct BGSSaveGameBuffer {
    char unknown[8];
    unsigned char* Buffer;
    uint32_t iBufferSize;
    uint32_t iBufferPosition;
};

void BGSSaveGameBuffer_ExpandBuffer(BGSSaveGameBuffer* buffer, uint32_t newCapacity);

struct AnimationStreamSaveGame {
    char unknown[8];
    BGSSaveGameBuffer* buffer;

    bool WriteImpl(const uint16_t& value);
};

bool AnimationStreamSaveGame::WriteImpl(const uint16_t& arsInt)
{
    BGSSaveGameBuffer* writer = buffer;
    const uint16_t savedValue = arsInt;
    const uint32_t newSize = writer->iBufferPosition + sizeof(savedValue);
    if (newSize > writer->iBufferSize) {
        BGSSaveGameBuffer_ExpandBuffer(writer, newSize);
    }
    memcpy(writer->Buffer + writer->iBufferPosition, &savedValue, sizeof(savedValue));
    writer->iBufferPosition = newSize;
    return true;
}
}   // namespace ns_AnimationStreamSaveGame_WriteImpl_short

// @f4 0x140f8fe90  game/ai/animation/AnimationStreamSaveLoadGame.cpp:216
namespace ns_AnimationStreamSaveGame_WriteImpl_uchar {
// The growing byte buffer.  src: reasoned name
struct BGSSaveGameBuffer {
    char pad00[0x08];
    uint8_t* Buffer;       // +0x08
    uint32_t iBufferSize;   // +0x10
    uint32_t iBufferPosition;      // +0x14
};

// The owner of the buffer.  src: reasoned name
struct AnimationStreamSaveGame {
    char pad00[0x08];
    BGSSaveGameBuffer* buffer;  // +0x08
};

extern "C" void BGSSaveGameBuffer_ExpandBuffer(BGSSaveGameBuffer* buffer, uint32_t needed);

// Appends the byte to the owner's buffer.
bool AnimationStreamSaveGame_WriteImpl_uchar(AnimationStreamSaveGame* self, const unsigned char& arByte)
{
    BGSSaveGameBuffer* buffer = self->buffer;
    uint8_t byte = arByte;

    uint32_t needed = buffer->iBufferPosition + 1;
    if (needed > buffer->iBufferSize)
        BGSSaveGameBuffer_ExpandBuffer(buffer, needed);

    buffer->Buffer[buffer->iBufferPosition] = byte;
    buffer->iBufferPosition = needed;

    return true;
}
}   // namespace ns_AnimationStreamSaveGame_WriteImpl_uchar

// @f4 0x140f8fee0  game/ai/animation/AnimationStreamSaveLoadGame.cpp:224


// src: PDB 1.10.155
class AnimationStreamSaveGame : public IAnimationStreamWrite
{
public:
    bool WriteImpl(const bool* arbBool);

    BGSSaveGameBuffer* apSaveGameBuffer;
};

void BGSSaveGameBuffer_ExpandBuffer(BGSSaveGameBuffer* apSaveGameBuffer, unsigned int newSize); // BGSSaveGameBuffer::ExpandBuffer  // src: PDB 1.10.155

// AnimationStreamSaveGame::WriteImpl  // src: PDB 1.10.155
bool AnimationStreamSaveGame::WriteImpl(const bool* arbBool)
{
    BGSSaveGameBuffer* apSaveGameBuffer = this->apSaveGameBuffer;
    bool value = *arbBool;
    unsigned int iNewPosition = apSaveGameBuffer->iBufferPosition + 1;

    if (iNewPosition > apSaveGameBuffer->iBufferSize)
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, iNewPosition);

    apSaveGameBuffer->Buffer.pBuffer[apSaveGameBuffer->iBufferPosition] = value;
    apSaveGameBuffer->iBufferPosition = iNewPosition;
    return true;
}

// @f4 0x140f8ff30  game/ai/animation/AnimationStreamSaveLoadGame.cpp:233
namespace ns_AnimationStreamSaveGame_WriteImpl_float {
struct BGSSaveGameBuffer {
    char base[8];
    char* Buffer;
    uint32_t iBufferSize;
    uint32_t iBufferPosition;
};

struct AnimationStreamSaveGame {
    char base[8];
    BGSSaveGameBuffer* apSaveGameBuffer;
};

extern void BGSSaveGameBuffer_ExpandBuffer(BGSSaveGameBuffer*, uint32_t);

bool AnimationStreamSaveGame_WriteImpl_float(AnimationStreamSaveGame* stream, const float& arfFloat)
{
    BGSSaveGameBuffer* buffer = stream->apSaveGameBuffer;
    const float value = arfFloat;
    const uint32_t next = buffer->iBufferPosition + sizeof(value);
    if (next > buffer->iBufferSize)
        BGSSaveGameBuffer_ExpandBuffer(buffer, next);

    *reinterpret_cast<float*>(buffer->Buffer + buffer->iBufferPosition) = value;
    buffer->iBufferPosition = next;
    return true;
}
}   // namespace ns_AnimationStreamSaveGame_WriteImpl_float

// @f4 0x140f8ff90  game/ai/animation/AnimationStreamSaveLoadGame.cpp:241
namespace ns_AnimationStreamSaveGame_WriteImpl_BSResource {
namespace BSResource
{
    struct FileID
    {
        unsigned int uiFile;   // name guessed: file name hash
        unsigned int uiExt;    // name guessed: extension
    };

    struct ID : public FileID
    {
        unsigned int uiDir;
    };
}

class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* apData, unsigned auiLength, unsigned auiSize, unsigned auiVersion);
    void SaveData(const unsigned* apValues, unsigned auiLength, unsigned auiVersion)
    {
        if (auiLength == 1) {
            unsigned uiValue = *apValues;
            unsigned uiEnd = uiPosition + sizeof(uiValue);
            if (uiEnd > uiCapacity)
                ExpandBuffer(uiEnd);
            *reinterpret_cast<unsigned*>(pBuffer + uiPosition) = uiValue;
            uiPosition = uiEnd;
        } else {
            SaveDataEndian(apValues, auiLength, sizeof(unsigned), auiVersion);
        }
    }

protected:
    void ExpandBuffer(unsigned auiSize);
    // Field names inferred from the buffer operations.
    unsigned char* pBuffer;
    unsigned uiCapacity;
    unsigned uiPosition;
};

class AnimationStreamSaveGame : public IAnimationStreamWrite
{
private:
    virtual bool WriteImpl(const BSResource::ID& arResourceID);

    BGSSaveGameBuffer* apSaveGameBuffer;
};

// src: PC_PDB_2019 0x140f8ff90
bool AnimationStreamSaveGame::WriteImpl(const BSResource::ID& arResourceID)
{
    unsigned int uitemp = arResourceID.uiDir;
    apSaveGameBuffer->SaveData(&uitemp, 1, 4);
    uitemp = arResourceID.uiFile;
    apSaveGameBuffer->SaveData(&uitemp, 1, 4);
    uitemp = arResourceID.uiExt;
    apSaveGameBuffer->SaveData(&uitemp, 1, 4);
    return true;
}
}   // namespace ns_AnimationStreamSaveGame_WriteImpl_BSResource

// @f4 0x140f90050  game/ai/animation/AnimationStreamSaveLoadGame.cpp:255
namespace ns_AnimationStreamSaveGame_WriteImpl_hkVector4f {
extern "C" void BGSSaveGameBuffer_SaveDataEndian(void* buffer, const void* data, unsigned int size,
                              unsigned int count, int endianFlag);

class BGSSaveGameBuffer;
struct AnimationStreamSaveGame {
    void* vtable;
    BGSSaveGameBuffer* apSaveGameBuffer;
};

char AnimationStreamSaveGame_WriteImpl_hkVector4f(AnimationStreamSaveGame* self, const void* arVector)  // AnimationStreamSaveGame::WriteImpl  // src: PDB 1.10.155
{
    BGSSaveGameBuffer_SaveDataEndian(self->apSaveGameBuffer, arVector, 16, 4, 0);
    return 1;
}
}   // namespace ns_AnimationStreamSaveGame_WriteImpl_hkVector4f

// @f4 0x140f90080  game/ai/animation/AnimationStreamSaveLoadGame.cpp:263
namespace ns_AnimationStreamSaveGame_WriteImpl_hkQuaternionf {
// AnimationStreamSaveGame, virtual function slot 3 (src: RTTI). The real name of
// this slot is not published, so the address placeholder is kept.
class BGSSaveGameBuffer;
class AnimationStreamSaveGame {
public:
    void* unk00;
    BGSSaveGameBuffer* apSaveGameBuffer;
};

extern "C" void BGSSaveGameBuffer_SaveDataEndian(void* a1, void* a2, unsigned int a3, unsigned int a4, unsigned int a5);

bool AnimationStreamSaveGame_WriteImpl_hkQuaternionf(AnimationStreamSaveGame* self, void* arQuaternion)
{
    BGSSaveGameBuffer_SaveDataEndian(self->apSaveGameBuffer, arQuaternion, 16u, 4u, 0u);
    return true;
}
}   // namespace ns_AnimationStreamSaveGame_WriteImpl_hkQuaternionf

// @f4 0x140f900b0  game/ai/animation/AnimationStreamSaveLoadGame.cpp:271
namespace ns_AnimationStreamSaveGame_WriteImpl_hkQsTransformf {
struct AnimationSaveBuffer;

struct hkQsTransformf {
    float translation[4];
    float rotation[4];
    float scale[4];
};

void BGSSaveGameBuffer_SaveDataEndian(AnimationSaveBuffer* buffer, const void* data, uint32_t bytes,
    uint32_t elementSize, uint32_t writeFlags);

class AnimationStreamSaveGame {
public:
    virtual void Destroy();
    virtual void WriteValue();
    virtual bool WriteImpl(const hkQsTransformf& transform);
    virtual bool WriteRotation(const float* rotation);

    AnimationSaveBuffer* buffer;
};

bool AnimationStreamSaveGame::WriteImpl(const hkQsTransformf& arTransform)
{
    BGSSaveGameBuffer_SaveDataEndian(buffer, arTransform.translation, sizeof(arTransform.translation), sizeof(float), 0);
    BGSSaveGameBuffer_SaveDataEndian(buffer, arTransform.scale, sizeof(arTransform.scale), sizeof(float), 0);
    WriteRotation(arTransform.rotation);
    return true;
}
}   // namespace ns_AnimationStreamSaveGame_WriteImpl_hkQsTransformf

// @f4 0x140f90120  game/ai/animation/AnimationStreamSaveLoadGame.cpp:281
class DispatchInterface_14 {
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
    virtual uint64_t Invoke(uint64_t) = 0;
};

uint8_t AnimationStreamSaveGame_WriteImpl_SubgraphIdentifier(uint64_t self, uint64_t arIdentifierC)
{
    uint64_t outputValue1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arIdentifierC);
    outputValue1 = value1;
    reinterpret_cast<DispatchInterface_14*>(self)->Invoke(reinterpret_cast<uintptr_t>(&outputValue1));
    return 1;
}

// @f4 0x140f90170  game/savegame/buffers/BGSSaveGameBuffer.h:97
namespace ns_BGSSaveGameBuffer_SaveData_hkQuaternionf {
void BGSSaveGameBuffer_SaveDataEndian(unsigned __int64, unsigned __int64, unsigned __int64, unsigned int, unsigned int);

void BGSSaveGameBuffer_SaveData_hkQuaternionf(unsigned __int64 auiArg0, unsigned __int64 apData, unsigned __int64 auiSize, unsigned int aiUnusuedMetaDataArg)
{
	BGSSaveGameBuffer_SaveDataEndian(auiArg0, apData, auiSize, 4, (unsigned int)aiUnusuedMetaDataArg);
}
}   // namespace ns_BGSSaveGameBuffer_SaveData_hkQuaternionf

// @f4 0x142ab38f0  bsanimation/BSSubGraphDataTypes.h:71
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_AnimationStreamSaveLoadGame {
extern unsigned char EmptyIdentifierSC_AnimationStreamSaveLoadGame[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_AnimationStreamSaveLoadGame()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_AnimationStreamSaveLoadGame, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_AnimationStreamSaveLoadGame
