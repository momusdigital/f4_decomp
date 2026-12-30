// Functions of game/ai/movement/PathingStreamSaveLoadGame in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <new>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSScrapArray.h"
#include "BSFixedString.h"
#include <stdlib.h>
#include "shared/BSStream.h"
#include "shared/FactoryCreator.h"
#include "shared/FactoryMapEntry.h"
#include "shared/IBSTCreator.h"
#include "shared/OwnedObject.h"
#include "shared/RefCounted.h"
#include "shared/BSPathingSolution.h"
#include "shared/BSPathingStreamRead.h"
#include "shared/IMovementPlayIdleResult.h"
#include "BSTSingletonImplicit.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/BGSSaveGameBuffer.h"
#include "types/PathingStreamLoadGame.h"
#include "enums/BSCRC32.h"

// @f4 0x140f3fa20  game/ai/movement/PathingStreamSaveLoadGame.cpp:38
namespace ns_PathingStreamLoadGame_ctor {
struct PathingStreamLoadGame {
    void* m_vt;
    void* apLoadGameBuffer;
};

extern "C" char PathingStreamLoadGame_vftable;
PathingStreamLoadGame* PathingStreamLoadGame_ctor(PathingStreamLoadGame* self, BGSLoadGameBuffer* apBuffer) { self->apLoadGameBuffer = apBuffer; self->m_vt = &PathingStreamLoadGame_vftable; return self; }
}   // namespace ns_PathingStreamLoadGame_ctor

// @f4 0x140f3fa40  game/ai/movement/PathingStreamSaveLoadGame.cpp:43
namespace ns_PathingStreamLoadGame_dtor {
// src: RTTI
class BSPathingStreamRead
{
public:
    BSPathingStreamRead() {}
    virtual ~BSPathingStreamRead();

    void PathingStreamLoadGame_dtor();
};

// Installs the class vtable (the body of an empty constructor or destructor).
void BSPathingStreamRead::PathingStreamLoadGame_dtor()
{
    this->BSPathingStreamRead::BSPathingStreamRead();
}
}   // namespace ns_PathingStreamLoadGame_dtor

// @f4 0x140f3fa60  game/ai/movement/PathingStreamSaveLoadGame.cpp:49
namespace ns_PathingStreamLoadGame_GetType {
extern int icrc_PathingStreamSaveLoadGame;
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);

int PathingStreamLoadGame_GetType()
{
    if (icrc_PathingStreamSaveLoadGame == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&icrc_PathingStreamSaveLoadGame, "PathingStreamLoadGame", BSCRC32::FORCE_CASE_NONE, 0);
    }
    return icrc_PathingStreamSaveLoadGame;
}
}   // namespace ns_PathingStreamLoadGame_GetType

// @f4 0x140f3faa0  game/ai/movement/PathingStreamSaveLoadGame.cpp:56
namespace ns_PathingStreamLoadGame_GetClassType {
extern int icrc_PathingStreamSaveLoadGame;
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);

int PathingStreamLoadGame_GetClassType()
{
    if (icrc_PathingStreamSaveLoadGame == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&icrc_PathingStreamSaveLoadGame, "PathingStreamLoadGame", BSCRC32::FORCE_CASE_NONE, 0);
    }
    return icrc_PathingStreamSaveLoadGame;
}
}   // namespace ns_PathingStreamLoadGame_GetClassType

// @f4 0x140f3fae0  game/ai/movement/PathingStreamSaveLoadGame.cpp:101
namespace ns_PathingStreamLoadGame_GetStaticDataVersionNumber {
class PathingStreamLoadGame;

int PathingStreamLoadGame_GetStaticDataVersionNumber(const PathingStreamLoadGame*)
{
    return 0;
}
}   // namespace ns_PathingStreamLoadGame_GetStaticDataVersionNumber

// @f4 0x140f3faf0  game/ai/movement/PathingStreamSaveLoadGame.cpp:110
class PathingStreamLoadGame_GetDynamicDataVersionNumber_Check
{
public:
    virtual void Unk00();
    virtual bool Passes(); // 0x08
};

// Reasoned: the check at 0x08, as 0 or 1.
struct PathingStreamLoadGame_GetDynamicDataVersionNumber_Owner
{
    uint32_t PathingStreamLoadGame_GetDynamicDataVersionNumber();

    uint64_t              unk00;
    PathingStreamLoadGame_GetDynamicDataVersionNumber_Check* check; // 0x08
};

uint32_t PathingStreamLoadGame_GetDynamicDataVersionNumber_Owner::PathingStreamLoadGame_GetDynamicDataVersionNumber()
{
    return check->Passes();
}

// @f4 0x140f3fb10  game/ai/movement/PathingStreamSaveLoadGame.cpp:68
namespace ns_PathingStreamLoadGame_DoRead_bool {
// Read from the save file: buffer, element size, element count.
void BGSLoadGameBuffer_LoadDataEndian(void* loadGame, void* buffer, uint32_t size, uint32_t count);

// Stand-in for PathingStreamLoadGame.
class BGSLoadGameBuffer;
struct PathingStreamLoadGame {
    void* vftable;   // 00
    BGSLoadGameBuffer* apLoadGameBuffer;  // 08

    bool PathingStreamLoadGame_DoRead_bool(void* buffer);
};

// src: RTTI - PathingStreamLoadGame, virtual function slot 10: read one byte from the save.
bool PathingStreamLoadGame::PathingStreamLoadGame_DoRead_bool(void* arRetBool)
{
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, arRetBool, 1, 1);
    return true;
}
}   // namespace ns_PathingStreamLoadGame_DoRead_bool

// @f4 0x140f3fb40  game/ai/movement/PathingStreamSaveLoadGame.cpp:69
namespace ns_PathingStreamLoadGame_DoRead_char {
// Read from the save file: buffer, element size, element count.
void BGSLoadGameBuffer_LoadDataEndian(void* loadGame, void* buffer, uint32_t size, uint32_t count);

// Stand-in for PathingStreamLoadGame.
class BGSLoadGameBuffer;
struct PathingStreamLoadGame {
    void* vftable;   // 00
    BGSLoadGameBuffer* apLoadGameBuffer;  // 08

    bool PathingStreamLoadGame_DoRead_char(void* buffer);
};

// src: RTTI - PathingStreamLoadGame, virtual function slot 10: read one byte from the save.
bool PathingStreamLoadGame::PathingStreamLoadGame_DoRead_char(void* arRetChar)
{
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, arRetChar, 1, 1);
    return true;
}
}   // namespace ns_PathingStreamLoadGame_DoRead_char

// @f4 0x140f3fb70  game/ai/movement/PathingStreamSaveLoadGame.cpp:70
namespace ns_PathingStreamLoadGame_DoRead_uchar {
// Read from the save file: buffer, element size, element count.
void BGSLoadGameBuffer_LoadDataEndian(void* loadGame, void* buffer, uint32_t size, uint32_t count);

// Stand-in for PathingStreamLoadGame.
class BGSLoadGameBuffer;
struct PathingStreamLoadGame {
    void* vftable;   // 00
    BGSLoadGameBuffer* apLoadGameBuffer;  // 08

    bool PathingStreamLoadGame_DoRead_uchar(void* buffer);
};

// src: RTTI - PathingStreamLoadGame, virtual function slot 10: read one byte from the save.
bool PathingStreamLoadGame::PathingStreamLoadGame_DoRead_uchar(void* arRetByte)
{
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, arRetByte, 1, 1);
    return true;
}
}   // namespace ns_PathingStreamLoadGame_DoRead_uchar

// @f4 0x140f3fba0  game/ai/movement/PathingStreamSaveLoadGame.cpp:71
extern void BGSLoadGameBuffer_LoadDataEndian(void*, void*, uint32_t, uint32_t);

// src: REASONED reads the fixed-width record from the bound stream and reports success.
bool Read2BytesFromBoundStream(void* const* stream, void* destination) {
    BGSLoadGameBuffer_LoadDataEndian(stream[1], destination, 2, 2);
    return true;
}

// @f4 0x140f3fbd0  game/ai/movement/PathingStreamSaveLoadGame.cpp:72
namespace ns_PathingStreamLoadGame_DoRead_ushort {
extern void BGSLoadGameBuffer_LoadDataEndian(void*, void*, uint32_t, uint32_t);

// src: REASONED reads the fixed-width record from the bound stream and reports success.
bool Read2BytesFromBoundStream(void* const* stream, void* arRetShort) {
    BGSLoadGameBuffer_LoadDataEndian(stream[1], arRetShort, 2, 2);
    return true;
}
}   // namespace ns_PathingStreamLoadGame_DoRead_ushort

// @f4 0x140f3fc00  game/ai/movement/PathingStreamSaveLoadGame.cpp:73
namespace ns_PathingStreamLoadGame_DoRead_int {
extern void BGSLoadGameBuffer_LoadDataEndian(void*, void*, uint32_t, uint32_t);

// src: REASONED reads the fixed-width record from the bound stream and reports success.
bool Read4BytesFromBoundStream(void* const* stream, void* arRetInt) {
    BGSLoadGameBuffer_LoadDataEndian(stream[1], arRetInt, 4, 4);
    return true;
}
}   // namespace ns_PathingStreamLoadGame_DoRead_int

// @f4 0x140f3fc30  game/ai/movement/PathingStreamSaveLoadGame.cpp:74
namespace ns_PathingStreamLoadGame_DoRead_uint {
extern void BGSLoadGameBuffer_LoadDataEndian(void*, void*, uint32_t, uint32_t);

// src: REASONED reads the fixed-width record from the bound stream and reports success.
bool Read4BytesFromBoundStream(void* const* stream, void* arRetInt) {
    BGSLoadGameBuffer_LoadDataEndian(stream[1], arRetInt, 4, 4);
    return true;
}
}   // namespace ns_PathingStreamLoadGame_DoRead_uint

// @f4 0x140f3fc60  game/ai/movement/PathingStreamSaveLoadGame.cpp:75
extern void BGSLoadGameBuffer_LoadDataEndian(void*, void*, uint32_t, uint32_t);

// src: REASONED reads the fixed-width record from the bound stream and reports success.
bool Read8BytesFromBoundStream(void* const* stream, void* destination) {
    BGSLoadGameBuffer_LoadDataEndian(stream[1], destination, 8, 8);
    return true;
}

// @f4 0x140f3fc90  game/ai/movement/PathingStreamSaveLoadGame.cpp:76
namespace ns_PathingStreamLoadGame_DoRead_uint64 {
extern void BGSLoadGameBuffer_LoadDataEndian(void*, void*, uint32_t, uint32_t);

// src: REASONED reads the fixed-width record from the bound stream and reports success.
bool Read8BytesFromBoundStream(void* const* stream, void* arRetInt) {
    BGSLoadGameBuffer_LoadDataEndian(stream[1], arRetInt, 8, 8);
    return true;
}
}   // namespace ns_PathingStreamLoadGame_DoRead_uint64

// @f4 0x140f3fcc0  game/ai/movement/PathingStreamSaveLoadGame.cpp:77
namespace ns_PathingStreamLoadGame_DoRead_float {
extern void BGSLoadGameBuffer_LoadDataEndian(void*, void*, uint32_t, uint32_t);

// src: REASONED reads the fixed-width record from the bound stream and reports success.
bool Read4BytesFromBoundStream(void* const* stream, void* arRetFloat) {
    BGSLoadGameBuffer_LoadDataEndian(stream[1], arRetFloat, 4, 4);
    return true;
}
}   // namespace ns_PathingStreamLoadGame_DoRead_float

// @f4 0x140f3fcf0  game/ai/movement/PathingStreamSaveLoadGame.cpp:78
namespace ns_PathingStreamLoadGame_DoReadNumericID_PathingStreamSaveLoadGame {
// PathingStreamLoadGame_DoReadNumericID_PathingStreamSaveLoadGame: 20 bytes.
// Forwarder on PathingStreamLoadGame (src: RTTI): passes the pointer stored
// at offset 8 of the object on to the callee. Always returns true.
// Only that pointer field is modelled; the shared headers do not define
// the class yet.

struct PathingStreamLoadGameTarget;

struct PathingStreamLoadGame
{
    void* vtable;
    PathingStreamLoadGameTarget* linked;
};

void BGSLoadGameBuffer_LoadFormID(PathingStreamLoadGameTarget* object);

bool PathingStreamLoadGame_DoReadNumericID_PathingStreamSaveLoadGame(PathingStreamLoadGame* object)
{
    BGSLoadGameBuffer_LoadFormID(object->linked);
    return true;
}
}   // namespace ns_PathingStreamLoadGame_DoReadNumericID_PathingStreamSaveLoadGame

// @f4 0x140f3fd10  game/ai/movement/PathingStreamSaveLoadGame.cpp:79
namespace ns_PathingStreamLoadGame_DoReadNumericID_bool {
uint64_t BGSLoadGameBuffer_LoadFormID(uint64_t);

uint8_t PathingStreamLoadGame_DoReadNumericID_bool(PathingStreamLoadGame* self, uint64_t arRetID, uint64_t arbSavedNonNull)
{
    const uint64_t value1 = reinterpret_cast<uint64_t>(self->apLoadGameBuffer);
    const uint64_t callResult1 = BGSLoadGameBuffer_LoadFormID(value1);
    *reinterpret_cast<uint8_t*>(arbSavedNonNull) = static_cast<uint8_t>(callResult1);
    return 1;
}
}   // namespace ns_PathingStreamLoadGame_DoReadNumericID_bool

// @f4 0x140f3fd40  game/ai/movement/PathingStreamSaveLoadGame.cpp:80
namespace ns_PathingStreamLoadGame_DoRead_BSFixedString {
// PathingStreamLoadGame_DoRead_BSFixedString: 20 bytes.
// Forwarder on PathingStreamLoadGame (src: RTTI): passes the pointer stored
// at offset 8 of the object on to the callee. Always returns true.
// Only that pointer field is modelled; the shared headers do not define
// the class yet.

struct PathingStreamLoadGameTarget;

struct PathingStreamLoadGame
{
    void* vtable;
    PathingStreamLoadGameTarget* linked;
};

void BGSLoadGameBuffer_LoadStringA_BSFixedString(PathingStreamLoadGameTarget* object);

bool PathingStreamLoadGame_DoRead_BSFixedString(PathingStreamLoadGame* object)
{
    BGSLoadGameBuffer_LoadStringA_BSFixedString(object->linked);
    return true;
}
}   // namespace ns_PathingStreamLoadGame_DoRead_BSFixedString

// @f4 0x140f3fd60  game/ai/movement/PathingStreamSaveLoadGame.cpp:82
namespace ns_PathingStreamLoadGame_DoReadPathingRequest {
extern unsigned tls_index;                     // _tls_index  // src: PDB 1.10.155

// Thread-local pathing request map at .tls offset 0x8d8.
extern __declspec(thread) void* PathingStreamScrapMaps_pInstance;

// BSTPathingSmartPointerMap::Read  // src: PDB 1.10.155
extern "C" bool __fastcall BSTPathingSmartPointerMap_Read(void* apMap, void* apStream, void* apRetRequest);

struct PathingStreamLoadGame
{
    bool __fastcall DoReadPathingRequest(void* aspRetRequest);  // src: PDB 1.10.155
};

bool __fastcall PathingStreamLoadGame::DoReadPathingRequest(void* aspRetRequest)
{
    void* pRequestMap = PathingStreamScrapMaps_pInstance;
    return BSTPathingSmartPointerMap_Read(pRequestMap, this, aspRetRequest);
}
}   // namespace ns_PathingStreamLoadGame_DoReadPathingRequest

// @f4 0x140f3fd90  game/ai/movement/PathingStreamSaveLoadGame.cpp:87
namespace ns_PathingStreamLoadGame_DoReadPathingSolution {
struct BSTSmartPointerIntrusiveRefCount {};
template<class T, class R> class BSTSmartPointer {};
template<class T, int N> class BSTSmartPointerPathingFactoryManager {};

template<class T, class F, class A>
class BSTPathingSmartPointerMap {
public:
    bool Read(BSPathingStreamRead& stream,
              BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>& solution);
};

struct PathingManagerData {
    void* allocator;
    void* factory;
    void* lock;
    void* context;
    BSTPathingSmartPointerMap<BSPathingSolution,
        BSTSmartPointerPathingFactoryManager<BSPathingSolution, 0x40>,
        BSScrapArrayAllocator> solutions;
};

extern __declspec(thread) PathingManagerData* PathingStreamScrapMaps_pInstance;

bool PathingStreamLoadGame_DoReadPathingSolution(BSPathingStreamRead* self,
                   BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>& aspRetSolution)
{
    PathingManagerData* manager = PathingStreamScrapMaps_pInstance;
    return manager->solutions.Read(*self, aspRetSolution);
}
}   // namespace ns_PathingStreamLoadGame_DoReadPathingSolution

// @f4 0x140f3fdd0  game/ai/movement/PathingStreamSaveLoadGame.cpp:92
namespace ns_PathingStreamLoadGame_DoReadPlayIdleResult {

struct IMovementPlayIdleResultDummyFactory;
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class Policy>
class BSTSmartPointer {
public:
    T* ptr;
};

template <class T, class Factory, class Allocator>
class BSTPathingSmartPointerMap {
public:
    bool Read(BSPathingStreamRead& reader, BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>& result);
};

// The thread's pathing data lives in the TLS block at offset 0x8d8.  The map
// used by the game's load path is a member at offset 0x40 of that block.
struct PathingThreadData {
    char reserved[0x40];
    BSTPathingSmartPointerMap<IMovementPlayIdleResult, IMovementPlayIdleResultDummyFactory, BSScrapArrayAllocator> playIdleMap;
};

extern __declspec(thread) PathingThreadData* PathingStreamScrapMaps_pInstance;

class PathingStreamLoadGame : public BSPathingStreamRead {
public:
    bool DoReadPlayIdleResult(BSTSmartPointer<IMovementPlayIdleResult, BSTSmartPointerIntrusiveRefCount>& result);
};

// PathingStreamLoadGame::DoReadPlayIdleResult  // src: PDB 1.10.155
bool PathingStreamLoadGame::DoReadPlayIdleResult(BSTSmartPointer<IMovementPlayIdleResult, BSTSmartPointerIntrusiveRefCount>& aspRetPlayIdleResult)
{
    PathingThreadData* threadData = PathingStreamScrapMaps_pInstance;
    return threadData->playIdleMap.Read(*this, aspRetPlayIdleResult);
}
}   // namespace ns_PathingStreamLoadGame_DoReadPlayIdleResult

// @f4 0x140f3fe10  game/ai/movement/PathingStreamSaveLoadGame.cpp:121
namespace ns_PathingStreamSaveGame_ctor {
struct PathingStreamSaveGame {
    void* m_vt;
    void* apSaveGameBuffer;
};

extern "C" char PathingStreamSaveGame_vftable;
PathingStreamSaveGame* PathingStreamSaveGame_ctor(PathingStreamSaveGame* self, BGSSaveGameBuffer* apBuffer) { self->apSaveGameBuffer = apBuffer; self->m_vt = &PathingStreamSaveGame_vftable; return self; }
}   // namespace ns_PathingStreamSaveGame_ctor

// @f4 0x140f3fe30  game/ai/movement/PathingStreamSaveLoadGame.cpp:126
namespace ns_PathingStreamSaveGame_dtor {
// src: RTTI
class BSPathingStreamWrite
{
public:
    BSPathingStreamWrite() {}
    virtual ~BSPathingStreamWrite();

    void PathingStreamSaveGame_dtor();
};

// Installs the class vtable (the body of an empty constructor or destructor).
void BSPathingStreamWrite::PathingStreamSaveGame_dtor()
{
    this->BSPathingStreamWrite::BSPathingStreamWrite();
}
}   // namespace ns_PathingStreamSaveGame_dtor

// @f4 0x140f3fe50  game/ai/movement/PathingStreamSaveLoadGame.cpp:132
extern int icrc_PathingStreamSaveLoadGame_2;
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);

int PathingStreamSaveGame_GetType()
{
    if (icrc_PathingStreamSaveLoadGame_2 == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&icrc_PathingStreamSaveLoadGame_2, "PathingStreamSaveGame", BSCRC32::FORCE_CASE_NONE, 0);
    }
    return icrc_PathingStreamSaveLoadGame_2;
}

// @f4 0x140f3fe90  game/ai/movement/PathingStreamSaveLoadGame.cpp:139
namespace ns_PathingStreamSaveGame_GetClassType {
extern int icrc_PathingStreamSaveLoadGame_2;
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);

int PathingStreamSaveGame_GetClassType()
{
    if (icrc_PathingStreamSaveLoadGame_2 == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&icrc_PathingStreamSaveLoadGame_2, "PathingStreamSaveGame", BSCRC32::FORCE_CASE_NONE, 0);
    }
    return icrc_PathingStreamSaveLoadGame_2;
}
}   // namespace ns_PathingStreamSaveGame_GetClassType

// @f4 0x140f3fed0  game/ai/movement/PathingStreamSaveLoadGame.cpp:150
namespace ns_PathingStreamSaveGame_DoWrite_bool {
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t count);

struct PathingStreamSaveGame {
    uint64_t unk00;
    void* apSaveGameBuffer;
};

struct Inner {
    uint64_t unk00;
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;
};

extern "C" bool PathingStreamSaveGame_DoWrite_bool(PathingStreamSaveGame* self, bool aBool)
{
    Inner* inner = static_cast<Inner*>(self->apSaveGameBuffer);
    uint32_t newSize = inner->size + 1;
    if (newSize > inner->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(inner, newSize);
    }
    inner->data[inner->size] = aBool;
    inner->size = newSize;
    return true;
}
}   // namespace ns_PathingStreamSaveGame_DoWrite_bool

// @f4 0x140f3ff20  game/ai/movement/PathingStreamSaveLoadGame.cpp:151
namespace ns_PathingStreamSaveGame_DoWrite_char {
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t count);

struct PathingStreamSaveGame {
    uint64_t unk00;
    void* apSaveGameBuffer;
};

struct Inner {
    uint64_t unk00;
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;
};

extern "C" bool PathingStreamSaveGame_DoWrite_char(PathingStreamSaveGame* self, char aChar)
{
    Inner* inner = static_cast<Inner*>(self->apSaveGameBuffer);
    uint32_t newSize = inner->size + 1;
    if (newSize > inner->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(inner, newSize);
    }
    inner->data[inner->size] = aChar;
    inner->size = newSize;
    return true;
}
}   // namespace ns_PathingStreamSaveGame_DoWrite_char

// @f4 0x140f3ff70  game/ai/movement/PathingStreamSaveLoadGame.cpp:152
namespace ns_PathingStreamSaveGame_DoWrite_uchar {
// src: reasoned name. Appends a byte to a dynamically sized buffer.
void BGSSaveGameBuffer_ExpandBuffer(void* arr, uint32_t newCount);

struct Buffer
{
    uint8_t pad0[8];      // 0x00
    unsigned char* data;  // 0x08
    uint32_t capacity;    // 0x10
    uint32_t count;       // 0x14
};
struct PathingStreamSaveGame { uint8_t pad[8]; Buffer* buf; };

bool PathingStreamSaveGame_DoWrite_uchar(PathingStreamSaveGame* self, unsigned char aByte)
{
    Buffer* b = self->buf;
    uint32_t n = b->count + 1;
    if (n > b->capacity)
        BGSSaveGameBuffer_ExpandBuffer(b, n);
    uint32_t pos = b->count;
    b->data[pos] = aByte;
    b->count = n;
    return true;
}
}   // namespace ns_PathingStreamSaveGame_DoWrite_uchar

// @f4 0x140f3ffc0  game/ai/movement/PathingStreamSaveLoadGame.cpp:153
namespace ns_PathingStreamSaveGame_DoWrite_short {
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t count);

struct PathingStreamSaveGame {
    uint64_t unk00;
    void* apSaveGameBuffer;
};

struct Inner {
    uint64_t unk00;
    uint16_t* data;
    uint32_t capacity;
    uint32_t size;
};

extern "C" bool PathingStreamSaveGame_DoWrite_short(PathingStreamSaveGame* self, short aShort)
{
    Inner* inner = static_cast<Inner*>(self->apSaveGameBuffer);
    uint32_t newSize = inner->size + 2;
    if (newSize > inner->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(inner, newSize);
    }
    uint32_t size = inner->size;
    uint16_t* data = inner->data;
    *reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(data) + size) = aShort;
    inner->size = newSize;
    return true;
}
}   // namespace ns_PathingStreamSaveGame_DoWrite_short

// @f4 0x140f40020  game/ai/movement/PathingStreamSaveLoadGame.cpp:154
namespace ns_PathingStreamSaveGame_DoWrite_ushort {
// The array block used by the pathing stream saver.  The grow routine resizes
// the block to the requested byte count; offsets are byte offsets.
struct BGSSaveGameBuffer {
    void* reserved;
    void* Buffer;
    uint32_t iBufferSize;
    uint32_t iBufferPosition;
};

// PathingStreamSaveGame (src: RTTI).  The array lives at offset 8.
struct PathingStreamSaveGame {
    void* reserved;
    BGSSaveGameBuffer* array;
};

// Grows the array block to hold at least the given number of bytes.
void BGSSaveGameBuffer_ExpandBuffer(BGSSaveGameBuffer* array, uint32_t minBytes);

bool PathingStreamSaveGame_DoWrite_ushort(PathingStreamSaveGame* self, uint16_t aShort) {
    BGSSaveGameBuffer* a = self->array;
    uint32_t newUsed = a->iBufferPosition + 2;
    if (newUsed > a->iBufferSize) {
        BGSSaveGameBuffer_ExpandBuffer(a, newUsed);
    }
    *(uint16_t*)((char*)a->Buffer + a->iBufferPosition) = aShort;
    a->iBufferPosition = newUsed;
    return true;
}
}   // namespace ns_PathingStreamSaveGame_DoWrite_ushort

// @f4 0x140f40080  game/ai/movement/PathingStreamSaveLoadGame.cpp:155
namespace ns_PathingStreamSaveGame_DoWrite_int {
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t newCapacity);

struct BGSSaveGameBuffer {
    uint64_t unk00;
    uint32_t* Buffer;
    uint32_t iBufferSize;
    uint32_t iBufferPosition;
};

struct PathingStreamSaveGame {
    uint64_t unk00;
    BGSSaveGameBuffer* apSaveGameBuffer;
};

extern "C" bool PathingStreamSaveGame_DoWrite_int(PathingStreamSaveGame* self, int aInt)
{
    BGSSaveGameBuffer* buf = self->apSaveGameBuffer;
    uint32_t newSize = buf->iBufferPosition + 4;
    if (newSize > buf->iBufferSize) {
        BGSSaveGameBuffer_ExpandBuffer(buf, newSize);
    }
    uint32_t offset = buf->iBufferPosition;
    uint32_t* data = buf->Buffer;
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(data) + offset) = aInt;
    buf->iBufferPosition = newSize;
    return true;
}
}   // namespace ns_PathingStreamSaveGame_DoWrite_int

// @f4 0x140f400d0  game/ai/movement/PathingStreamSaveLoadGame.cpp:156
namespace ns_PathingStreamSaveGame_DoWrite_uint {
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t newCapacity);

struct BGSSaveGameBuffer {
    uint64_t unk00;
    uint32_t* Buffer;
    uint32_t iBufferSize;
    uint32_t iBufferPosition;
};

struct PathingStreamSaveGame {
    uint64_t unk00;
    BGSSaveGameBuffer* apSaveGameBuffer;
};

extern "C" bool PathingStreamSaveGame_DoWrite_uint(PathingStreamSaveGame* self, uint32_t aInt)
{
    BGSSaveGameBuffer* buf = self->apSaveGameBuffer;
    uint32_t newSize = buf->iBufferPosition + 4;
    if (newSize > buf->iBufferSize) {
        BGSSaveGameBuffer_ExpandBuffer(buf, newSize);
    }
    uint32_t offset = buf->iBufferPosition;
    uint32_t* data = buf->Buffer;
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(data) + offset) = aInt;
    buf->iBufferPosition = newSize;
    return true;
}
}   // namespace ns_PathingStreamSaveGame_DoWrite_uint

// @f4 0x140f40120  game/ai/movement/PathingStreamSaveLoadGame.cpp:157
namespace ns_PathingStreamSaveGame_DoWrite_int64 {
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t size);

struct Buffer {
    uint64_t unk00;
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;
};

extern "C" bool PathingStreamSaveGame_DoWrite_int64(Buffer* self, __int64 aInt)
{
    Buffer* buf = reinterpret_cast<Buffer*>(self->data);
    uint32_t newSize = buf->size + 8;
    if (newSize > buf->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(buf, newSize);
    }
    *reinterpret_cast<uint64_t*>(buf->data + buf->size) = aInt;
    buf->size = newSize;
    return true;
}
}   // namespace ns_PathingStreamSaveGame_DoWrite_int64

// @f4 0x140f40180  game/ai/movement/PathingStreamSaveLoadGame.cpp:158
namespace ns_PathingStreamSaveGame_DoWrite_uint64 {
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t size);

struct Buffer {
    uint64_t unk00;
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;
};

extern "C" bool PathingStreamSaveGame_DoWrite_uint64(Buffer* self, uint64_t aInt)
{
    Buffer* buf = reinterpret_cast<Buffer*>(self->data);
    uint32_t newSize = buf->size + 8;
    if (newSize > buf->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(buf, newSize);
    }
    *reinterpret_cast<uint64_t*>(buf->data + buf->size) = aInt;
    buf->size = newSize;
    return true;
}
}   // namespace ns_PathingStreamSaveGame_DoWrite_uint64

// @f4 0x140f401e0  game/ai/movement/PathingStreamSaveLoadGame.cpp:159
namespace ns_PathingStreamSaveGame_DoWrite_float {
// Container: data@8, capacity-bytes@0x10, length-bytes@0x14.
struct BGSSaveGameBuffer {
    uint64_t unk00;         // +0x00
    void* Buffer_pBuffer;              // +0x08 data
    uint32_t iBufferSize;           // +0x10 capacity (bytes)
    uint32_t iBufferPosition;           // +0x14 length (bytes)
};

// Stand-in (Q5 flagged until include/ has the class).
class PathingStreamSaveGame {
public:
    uint64_t unk00;         // +0x00
    BGSSaveGameBuffer* apSaveGameBuffer;            // +0x08

    bool PathingStreamSaveGame_DoWrite_float(float v);
};

extern void BGSSaveGameBuffer_ExpandBuffer(BGSSaveGameBuffer*, uint32_t);

bool PathingStreamSaveGame::PathingStreamSaveGame_DoWrite_float(float aFloat)
{
    BGSSaveGameBuffer* c = apSaveGameBuffer;
    uint32_t newlen = c->iBufferPosition + 4;
    if (newlen > c->iBufferSize) {
        BGSSaveGameBuffer_ExpandBuffer(c, newlen);
    }
    uint32_t off = c->iBufferPosition;
    *(float*)((char*)c->Buffer_pBuffer + off) = aFloat;
    c->iBufferPosition = newlen;
    return true;
}
}   // namespace ns_PathingStreamSaveGame_DoWrite_float

// @f4 0x140f40240  game/ai/movement/PathingStreamSaveLoadGame.cpp:160
void BGSSaveGameBuffer_SaveFormID(char*, void*, uint32_t);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint8_t PathingStreamSaveGame_DoWriteNumericID(char* self, void* arRetID)
{
    char* v1 = *reinterpret_cast<char**>((self + 0x8));
    BGSSaveGameBuffer_SaveFormID(v1, arRetID, 0);
    return 1;
}

// @f4 0x140f40260  game/ai/movement/PathingStreamSaveLoadGame.cpp:161
uint64_t BSFixedString_QString(uint64_t);
uint64_t BGSSaveGameBuffer_SaveString(uint64_t, uint64_t, uint32_t);

uint8_t PathingStreamSaveGame_DoWrite_BSFixedString(uint64_t self, uint64_t arText)
{
    const uint64_t callResult1 = BSFixedString_QString(arText);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    BGSSaveGameBuffer_SaveString(value2, callResult1, 0);
    return 1;
}

// @f4 0x140f40290  game/ai/movement/PathingStreamSaveLoadGame.cpp:163
// The thread-local pathing object at .tls offset 0x8d8.  src: reasoned name
extern "C" { extern __declspec(thread) void* PathingStreamScrapMaps_pInstance; }

// Starts the pathing save on the thread's object.  src: traced callee
extern "C" void BSTPathingSmartPointerMap_Write(void* pObject, void* pThis, void* pArg);

// Forwards the call to the thread's pathing object.
// src: RTTI (PathingStreamSaveGame, virtual function slot 12)
void PathingStreamSaveGame_DoWritePathingRequest(void* pThis, void* pArg)
{
    void* pObject = PathingStreamScrapMaps_pInstance;
    BSTPathingSmartPointerMap_Write(pObject ? pObject : NULL, pThis, pArg);
}

// @f4 0x140f402c0  game/ai/movement/PathingStreamSaveLoadGame.cpp:168
namespace ns_PathingStreamSaveGame_DoWritePathingSolution {
// src: PDB 1.10.155
// PathingStreamSaveGame::DoWritePathingSolution writes one pathing solution
// through the pathing solution map of the thread's save-game state.
// Variant: the thread-local object pointer is taken into a local first.


class BSPathingStreamWrite;

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class TRefCount>
class BSTSmartPointer
{
};

template <class T, int N>
class BSTSmartPointerPathingFactoryManager
{
};


template <class T, class TFactory, class TAllocator>
class BSTPathingSmartPointerMap
{
public:
    bool Write(BSPathingStreamWrite& aWrite,
               const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>& aSolution);
};

class PathingStreamSaveGame
{
public:
    static bool DoWritePathingSolution(
        BSPathingStreamWrite& aWrite,
        const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>& aSolution);

    uint8_t unk_00[0x20];
    BSTPathingSmartPointerMap<BSPathingSolution,
                              BSTSmartPointerPathingFactoryManager<BSPathingSolution, 64>,
                              BSScrapArrayAllocator>
        pathingSolutionMap;
};

// The thread's save-game state; .tls starts at 0x146a8c000 (offset 0x8d8).
extern __declspec(thread) PathingStreamSaveGame* PathingStreamScrapMaps_pInstance;

bool PathingStreamSaveGame::DoWritePathingSolution(
    BSPathingStreamWrite& aWrite,
    const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>& aspSolution)
{
    PathingStreamSaveGame* saveGame = PathingStreamScrapMaps_pInstance;
    return saveGame->pathingSolutionMap.Write(aWrite, aspSolution);
}
}   // namespace ns_PathingStreamSaveGame_DoWritePathingSolution

// @f4 0x140f40300  game/ai/movement/PathingStreamSaveLoadGame.cpp:173
namespace ns_PathingStreamSaveGame_DoWritePlayIdleResult {
class BSPathingStreamWrite;
class IMovementPlayIdleResult;
struct IMovementPlayIdleResultDummyFactory;
class BSScrapArrayAllocator;
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCount>
class BSTSmartPointer;

template <class T, class Factory, class Allocator>
struct BSTPathingSmartPointerMap {
    bool Write(BSPathingStreamWrite& stream,
               const BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>& value);
};

typedef BSTPathingSmartPointerMap<IMovementPlayIdleResult,
                                  IMovementPlayIdleResultDummyFactory,
                                  BSScrapArrayAllocator> PlayIdleResultMap;

struct ThreadContextPrefix {
    uint64_t slot0, slot1, slot2, slot3;
    uint64_t slot4, slot5, slot6, slot7;
};

struct PlayIdleThreadContext {
    ThreadContextPrefix prefix;
    PlayIdleResultMap results;
    PlayIdleResultMap& GetMap() { return results; }
};

extern __declspec(thread) PlayIdleThreadContext* PathingStreamScrapMaps_pInstance;

// src: PDB 1.10.155 PathingStreamSaveGame::DoWritePlayIdleResult
bool PathingStreamSaveGame_DoWritePlayIdleResult(BSPathingStreamWrite* self,
                   const BSTSmartPointer<IMovementPlayIdleResult,
                                         BSTSmartPointerIntrusiveRefCount>& aspPlayIdleResult) {
    return PathingStreamScrapMaps_pInstance->GetMap().Write(*self, aspPlayIdleResult);
}
}   // namespace ns_PathingStreamSaveGame_DoWritePlayIdleResult

// @f4 0x140f40330  bssystem/BSTSmartPointer.h:152
namespace ns_BSTSmartPointer_ctor_PathingStreamSaveLoadGame {
class IMovementPlayIdleResult
{
public:
    virtual ~IMovementPlayIdleResult();
    virtual void OnPlayIdleResult();
    virtual void IncRef();
};

class VirtualRefPointer
{
public:
    IMovementPlayIdleResult* ptr;

    VirtualRefPointer(const VirtualRefPointer& other);
};

// src: reasoned name (copy constructor of a smart pointer whose object counts references through virtuals)
VirtualRefPointer::VirtualRefPointer(const VirtualRefPointer& aRhs)
{
    ptr = aRhs.ptr;
    if (aRhs.ptr)
        aRhs.ptr->IncRef();
}
}   // namespace ns_BSTSmartPointer_ctor_PathingStreamSaveLoadGame

// @f4 0x140f40550  bscore/BSTArray.inl:641
namespace ns_BSTArray_Add_IMovementPlayIdleResult {
// addr: 0x140f40550
// src: reasoned name, PC_PDB_2019 0x140f40550


class IMovementPlayIdleResult
{
public:
    virtual void Destroy(uint32_t flags);
    virtual void OnPlayIdleResult();
    virtual void IncRef();
    virtual int DecRef();
};

struct IdleResultPtr
{
    IMovementPlayIdleResult* pPtr;
};

struct IdleResultTuple
{
    IMovementPlayIdleResult* first;
    IMovementPlayIdleResult* second;
};

struct IdleResultArray
{
    void* heap;                         // 0x00
    IdleResultTuple* data;    // 0x08
    uint32_t capacity;                  // 0x10
    uint32_t pad14;
    BSTArrayBase base;                  // 0x18
};

// BSTArray Add of a pointer key and an intrusive smart pointer passed by value
uint32_t BSTArray_Add_IMovementPlayIdleResult(IdleResultArray* array, IMovementPlayIdleResult* aP0, IdleResultPtr* aP1)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(
        reinterpret_cast<BSScrapArrayAllocator*>(array));
    uint32_t index = array->base.AddUninitialized(functor, array->capacity, sizeof(IdleResultTuple));
    if (index != 0xffffffff)
    {
        IMovementPlayIdleResult* tmp = aP1->pPtr;
        if (tmp)
            tmp->IncRef();
        IdleResultTuple temp;
        temp.first = aP0;
        temp.second = tmp;
        IdleResultTuple* slot = array->data + index;
        if (slot)
        {
            *slot = temp;
            if (tmp)
                tmp->IncRef();
        }
        if (tmp && tmp->DecRef() == 0)
            tmp->Destroy(1);
    }
    IMovementPlayIdleResult* p = aP1->pPtr;
    if (p && p->DecRef() == 0)
        p->Destroy(1);
    return index;
}
}   // namespace ns_BSTArray_Add_IMovementPlayIdleResult

// @f4 0x140f40690  bscore/BSTArray.inl:1366
namespace ns_BSTArray_ConstructItems_BSPathingSolution {
extern "C" void BSPathingSolution_dtor(void* object);
extern "C" void MemoryManager_UpdateInitState(void* manager, void* state);
extern "C" void MemoryManager_Deallocate(void* manager, void* object, bool unk);

extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer[];

// A reference-counted object.  src: reasoned name
struct BSPathingSolution
{
    volatile long m_uRefCount;  // 0x00
};

// A smart pointer to a reference-counted object.  src: reasoned name
struct SmartPointer
{
    BSPathingSolution* m_pObject;  // 0x00

    SmartPointer(const SmartPointer& other) : m_pObject(other.m_pObject)
    {
        if (other.m_pObject)
            _InterlockedIncrement(&other.m_pObject->m_uRefCount);
    }

    ~SmartPointer()
    {
        BSPathingSolution* object = m_pObject;
        if (object)
        {
            if (_InterlockedDecrement(&object->m_uRefCount) == 0)
            {
                BSPathingSolution_dtor(object);
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
            }
        }
    }
};

// One array element.  src: reasoned name
struct Element
{
    void* m_pValue;         // 0x00
    SmartPointer m_kPointer; // 0x08

    Element(void* value, const SmartPointer& pointer)
        : m_pValue(value), m_kPointer(pointer)
    {
    }
};

// The array object.  src: reasoned name
struct ElementArray
{
    uint8_t m_auGap00[8];
    Element* m_pData;  // 0x08
};

// src: reasoned name — fills the array with element copies.
void BSTArray_ConstructItems_BSPathingSolution(ElementArray* self, uint32_t aiStartIndex, uint32_t aiCount,
                   void* aP0, SmartPointer aP1)
{
    Element* element = &self->m_pData[aiStartIndex];
    for (uint32_t i = 0; i < aiCount; ++i)
    {
        new (element) Element(aP0, aP1);
        ++element;
    }
}
}   // namespace ns_BSTArray_ConstructItems_BSPathingSolution

// @f4 0x140f40890  bscore/BSTScatterTable.h:342
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt_PathingStreamSaveLoadGame(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}

// @f4 0x140f40900  bscore/BSTScatterTable.h:962
typedef void (*VisitFn)(void* key, void* val);

void BSTScatterTableBase_KillTable_BSPathingSolution(void* self, VisitFn fn, bool resetCount)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint8_t* entries = *reinterpret_cast<uint8_t**>(base + 0x618);
    if (entries != nullptr) {
        uint32_t cap = *reinterpret_cast<uint32_t*>(base + 0x4);
        while (cap != 0) {
            --cap;
            if (*reinterpret_cast<void**>(entries + 0x10) != nullptr) {
                fn(entries, entries + 0x8);
                *reinterpret_cast<void**>(entries + 0x10) = nullptr;
            }
            entries += 0x18;
        }
        if (resetCount) {
            *reinterpret_cast<uint32_t*>(base + 0x4) = 0;
            *reinterpret_cast<void**>(base + 0x618) = nullptr;
        }
    } else {
        *reinterpret_cast<uint32_t*>(base + 0x4) = 0;
    }
    uint32_t cap = *reinterpret_cast<uint32_t*>(base + 0x4);
    *reinterpret_cast<uint32_t*>(base + 0x8) = cap;
    *reinterpret_cast<uint32_t*>(base + 0xc) = cap;
}

// @f4 0x140f40a60  bssystem/BSTSmartPointer.h:126
namespace ns_BSTSmartPointer_ctor_PathingStreamSaveLoadGame_2 {
class IMovementPlayIdleResult
{
public:
    virtual ~IMovementPlayIdleResult();
    virtual void OnPlayIdleResult();
    virtual void IncRef();
};

class VirtualRefPointer
{
public:
    IMovementPlayIdleResult* ptr;

    VirtualRefPointer(const VirtualRefPointer& other);
};

// src: reasoned name (copy constructor of a smart pointer whose object counts references through virtuals)
VirtualRefPointer::VirtualRefPointer(const VirtualRefPointer& aRhs)
{
    ptr = aRhs.ptr;
    if (aRhs.ptr)
        aRhs.ptr->IncRef();
}
}   // namespace ns_BSTSmartPointer_ctor_PathingStreamSaveLoadGame_2

// @f4 0x140f40b00  bscore/bsttuple.h:30
class DispatchInterface_21 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t BSTTuple_ctor_IMovementPlayIdleResult(uint64_t self, uint64_t arFirst, uint64_t arSecond)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arFirst);
    *reinterpret_cast<uint64_t*>(self) = value1;
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arSecond);
    *reinterpret_cast<uint64_t*>(self + 0x8) = value3;
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arSecond);
    if (value5 == 0) {
        return self;
    }
    reinterpret_cast<DispatchInterface_21*>(value5)->Invoke();
    return self;
}

// @f4 0x140f40bc0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BSPathingSolution {
void BSTScatterTableKernel_NoOpFunctor_BSPathingSolution(char* entry, void** value);

// Destroys every occupied entry and resets the hash map to empty.
void BSTScatterTableBase_dtor_BSPathingSolution(char* map)
{
    char* entry = *(char**)(map + 0x618);
    if (entry)
    {
        unsigned int count = *(unsigned int*)(map + 4);
        while (count)
        {
            --count;
            if (*(void**)(entry + 0x10))
            {
                BSTScatterTableKernel_NoOpFunctor_BSPathingSolution(entry, (void**)(entry + 8));
                *(void**)(entry + 0x10) = 0;
            }
            entry += 0x18;
        }
        *(unsigned int*)(map + 4) = 0;
        *(unsigned int*)(map + 8) = 0;
        *(char**)(map + 0x618) = 0;
        *(unsigned int*)(map + 0xc) = 0;
    }
    else
    {
        *(unsigned int*)(map + 4) = 0;
        *(unsigned int*)(map + 8) = 0;
        *(unsigned int*)(map + 0xc) = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_BSPathingSolution

// @f4 0x140f40ca0  bssystem/BSTSmartPointer.h:194
namespace ns_BSTSmartPointer_operator_assign_IMovementPlayIdleResult {
class IMovementPlayIdleResult {
public:
    virtual ~IMovementPlayIdleResult();
    virtual void GetResult() = 0;
    virtual unsigned IncRef() = 0;
    virtual unsigned DecRef() = 0;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCount>
class BSTSmartPointer {
public:
    const BSTSmartPointer& operator=(const BSTSmartPointer& aRhs);
    T* pPtr;
};

typedef BSTSmartPointer<IMovementPlayIdleResult, BSTSmartPointerIntrusiveRefCount> IdleResultPtr;

// src: PC_PDB_2019 0x140f40ca0
template <>
const IdleResultPtr& IdleResultPtr::operator=(const IdleResultPtr& aRhs) {
    IMovementPlayIdleResult* next = aRhs.pPtr;
    if (next != pPtr) {
        IMovementPlayIdleResult* previous = pPtr;
        if (next)
            next->IncRef();
        pPtr = next;
        if (previous && previous->DecRef() == 0)
            delete previous;
    }
    return *this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_IMovementPlayIdleResult

// @f4 0x140f40d90
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSPathingSolution {
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* object, int mode);

void* BSTScatterTableEntry_scalar_deleting_dtor_BSPathingSolution(OwnedObject* object, uint32_t flags)
{
    object->payload = 0;

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSPathingSolution

// @f4 0x140f40de0
namespace ns_PathingStreamLoadGame_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (BSPathingStreamRead, vtable slot 0 is its scalar deleting destructor)
class BSPathingStreamRead
{
public:
	virtual ~BSPathingStreamRead() {}

	void* PathingStreamLoadGame_scalar_deleting_dtor(unsigned int flags);
};

void* BSPathingStreamRead::PathingStreamLoadGame_scalar_deleting_dtor(unsigned int flags)
{
	this->BSPathingStreamRead::~BSPathingStreamRead();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_PathingStreamLoadGame_scalar_deleting_dtor

// @f4 0x140f40e30
namespace ns_PathingStreamSaveGame_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (BSPathingStreamWrite, vtable slot 0 is its scalar deleting destructor)
class BSPathingStreamWrite
{
public:
	virtual ~BSPathingStreamWrite() {}

	void* PathingStreamSaveGame_scalar_deleting_dtor(unsigned int flags);
};

void* BSPathingStreamWrite::PathingStreamSaveGame_scalar_deleting_dtor(unsigned int flags)
{
	this->BSPathingStreamWrite::~BSPathingStreamWrite();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_PathingStreamSaveGame_scalar_deleting_dtor

// @f4 0x140f40e80  bssystem/BSTSmartPointer.h:416
struct Self {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Notify();
};

// Calls the object's third virtual function when the object is not null; returns the object.
Self* BSTSmartPointerIntrusiveRefCount_IMovementPlayIdleResult_Acquire(Self* object)
{
    if (object) {
        object->Notify();
    }
    return object;
}

// @f4 0x140f40ea0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSPathingRequest {
struct BSTTupleBSPathingRequestBSTSmartPointerBSPathingRequestBSTSmartPointerIntrusiveRefCount;  // BSTTuple<BSPathingRequest*,BSTSmartPointer<BSPathingRequest,BSTSmartPointerIntrusiveRefCount>>
class ScrapHeap;

// BSTArray<BSTTuple<BSPathingRequest*,BSTSmartPointer<BSPathingRequest,BSTSmartPointerIntrusiveRefCount>>, BSScrapArrayAllocator>
struct BSTTupleBSPathingRequestBSTSmartPointerBSPathingRequestBSTSmartPointerIntrusiveRefCountArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleBSPathingRequestBSTSmartPointerBSPathingRequestBSTSmartPointerIntrusiveRefCountArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSTTuple<BSPathingRequest*,BSTSmartPointer<BSPathingRequest,BSTSmartPointerIntrusiveRefCount>>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BSPathingRequest

// @f4 0x140f40ee0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSPathingSolution {
struct BSTTupleBSPathingSolutionBSTSmartPointerBSPathingSolutionBSTSmartPointerIntrusiveRefCount;  // BSTTuple<BSPathingSolution*,BSTSmartPointer<BSPathingSolution,BSTSmartPointerIntrusiveRefCount>>
class ScrapHeap;

// BSTArray<BSTTuple<BSPathingSolution*,BSTSmartPointer<BSPathingSolution,BSTSmartPointerIntrusiveRefCount>>, BSScrapArrayAllocator>
struct BSTTupleBSPathingSolutionBSTSmartPointerBSPathingSolutionBSTSmartPointerIntrusiveRefCountArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleBSPathingSolutionBSTSmartPointerBSPathingSolutionBSTSmartPointerIntrusiveRefCountArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSTTuple<BSPathingSolution*,BSTSmartPointer<BSPathingSolution,BSTSmartPointerIntrusiveRefCount>>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BSPathingSolution

// @f4 0x140f40f20  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_IMovementPlayIdleResult {
struct BSTTupleIMovementPlayIdleResultBSTSmartPointerIMovementPlayIdleResultBSTSmartPointerIntrusiveRefCount;  // BSTTuple<IMovementPlayIdleResult*,BSTSmartPointer<IMovementPlayIdleResult,BSTSmartPointerIntrusiveRefCount>>
class ScrapHeap;

// BSTArray<BSTTuple<IMovementPlayIdleResult*,BSTSmartPointer<IMovementPlayIdleResult,BSTSmartPointerIntrusiveRefCount>>, BSScrapArrayAllocator>
struct BSTTupleIMovementPlayIdleResultBSTSmartPointerIMovementPlayIdleResultBSTSmartPointerIntrusiveRefCountArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleIMovementPlayIdleResultBSTSmartPointerIMovementPlayIdleResultBSTSmartPointerIntrusiveRefCountArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSTTuple<IMovementPlayIdleResult*,BSTSmartPointer<IMovementPlayIdleResult,BSTSmartPointerIntrusiveRefCount>>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_IMovementPlayIdleResult

// @f4 0x140f40f60  bssystem/bstcreatefactory.h:79
namespace ns_BSTCreateFactoryManager_unsigned_int_BSPathingSolution_64_Create {
class BSFixedString;
class FactoryManager;

FactoryManager* BSTSingletonImplicit_QInstance_BSPathingSolution();
FactoryCreator* BSTFactoryManager_GetFactory_BSPathingSolution(FactoryManager* manager, const BSFixedString& name);

// src: reasoned name (singleton creator table lookup by name, then the creator's Create slot)
void* CreateByName(const BSFixedString& arIdentifier)
{
    void* result = 0;
    FactoryCreator* creator = BSTFactoryManager_GetFactory_BSPathingSolution(BSTSingletonImplicit_QInstance_BSPathingSolution(), arIdentifier);
    if (creator)
        result = creator->Create();
    return result;
}
}   // namespace ns_BSTCreateFactoryManager_unsigned_int_BSPathingSolution_64_Create

// @f4 0x140f40fd0  bspathfinding/bstpathingsmartpointermap.h:104
struct Cls {
    uint8_t unk00[8];
    void** data;
    uint8_t unk10[8];
    uint32_t count;
};

extern "C" bool BSTPathingSmartPointerMap_GetAt_BSPathingRequest(Cls* self, void** key, void** out)
{
    uint32_t count = self->count;
    uint32_t idx = 0xFFFFFFFF;
    uint32_t i = 0;
    if (count != 0) {
        uint64_t off = 0;
        do {
            if (idx != 0xFFFFFFFF) {
                break;
            }
            void* item = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self->data) + off);
            if (*key == item) {
                idx = i;
            }
            ++i;
            off += 0x10;
        } while (i < count);
    }
    bool found = idx != 0xFFFFFFFF;
    if (found) {
        void** arr = self->data;
        uint64_t slot = static_cast<uint64_t>(idx) * 2 + 1;
        void* newPtr = arr[slot];
        void* oldPtr = *out;
        if (newPtr != oldPtr) {
            if (newPtr != nullptr) {
                _InterlockedIncrement(&reinterpret_cast<RefCounted*>(newPtr)->refCount);
            }
            *out = newPtr;
            if (oldPtr != nullptr) {
                if (_InterlockedDecrement(&reinterpret_cast<RefCounted*>(oldPtr)->refCount) == 0) {
                    void** vtbl = *reinterpret_cast<void***>(oldPtr);
                    reinterpret_cast<void(*)(void*, int)>(vtbl[0])(oldPtr, 1);
                }
            }
        }
    }
    return found;
}

// @f4 0x140f41070  bspathfinding/bstpathingsmartpointermap.h:104
namespace ns_BSTPathingSmartPointerMap_GetAt_BSPathingSolution {
class BSPathingSolution;

class BSTSmartPointerPathingSolution
{
public:
    BSPathingSolution* pPtr;
};

void BSTSmartPointer_operator_assign_BSPathingSolution_BGSDeferredPathHelper(BSTSmartPointerPathingSolution* self, const BSTSmartPointerPathingSolution* other);

struct PointerTuple
{
    BSPathingSolution* first;
    BSTSmartPointerPathingSolution second;
};

class PathingMap
{
public:
    bool GetAt(BSPathingSolution* const& arpPtr1, BSTSmartPointerPathingSolution& aspPtr2) const;

    void* heap;                         // 0x00
    PointerTuple* data;       // 0x08
    uint32_t capacity;                  // 0x10
    uint32_t pad14;
    uint32_t size;                      // 0x18
};

bool PathingMap::GetAt(BSPathingSolution* const& arpPtr1, BSTSmartPointerPathingSolution& aspPtr2) const
{
    uint32_t found = 0xffffffff;
    for (uint32_t i = 0; i < size; ++i)
    {
        if (found != 0xffffffff)
            break;
        if (arpPtr1 == data[i].first)
            found = i;
    }
    bool result = found != 0xffffffff;
    if (result)
        BSTSmartPointer_operator_assign_BSPathingSolution_BGSDeferredPathHelper(&aspPtr2, &data[found].second);
    return result;
}
}   // namespace ns_BSTPathingSmartPointerMap_GetAt_BSPathingSolution

// @f4 0x140f410e0  bspathfinding/bstpathingsmartpointermap.h:104
namespace ns_BSTPathingSmartPointerMap_GetAt_IMovementPlayIdleResult {
struct IMovementPlayIdleResult
{
    virtual ~IMovementPlayIdleResult();
    virtual void ReservedReferenceOperation();
    virtual uint32_t AddReference();
    virtual uint32_t RemoveReference();
};

struct Reference
{
    IMovementPlayIdleResult* object;

    void Assign(IMovementPlayIdleResult* replacement)
    {
        IMovementPlayIdleResult* previous = object;
        if (replacement != previous)
        {
            if (replacement)
                replacement->AddReference();
            object = replacement;
            if (previous && !previous->RemoveReference())
                delete previous;
        }
    }
};

struct Entry
{
    const void* key;
    Reference value;
};

struct EntryArray
{
    void* allocator;
    Entry* entries;
    size_t capacity;
    uint32_t count;

    bool Find(const void* const& key, uint32_t& index) const
    {
        const uint32_t length = count;
        index = static_cast<uint32_t>(-1);
        uint32_t current = 0;
        if (length)
        {
            do
            {
                if (index != static_cast<uint32_t>(-1))
                    break;
                if (key == entries[current].key)
                    index = current;
                ++current;
            } while (current < length);
        }
        return index != static_cast<uint32_t>(-1);
    }
};

bool BSTPathingSmartPointerMap_GetAt_IMovementPlayIdleResult(const EntryArray* array, const void* const& arpPtr1, Reference& aspPtr2)
{
    uint32_t index;
    const bool found = array->Find(arpPtr1, index);
    if (found)
        aspPtr2.Assign(array->entries[index].value.object);
    return found;
}
}   // namespace ns_BSTPathingSmartPointerMap_GetAt_IMovementPlayIdleResult

// @f4 0x140f411b0  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_PathingStreamSaveLoadGame_2 {
// One entry of the hash map: key, value, chain link.
struct Entry {
    uint32_t key;            // 00
    void* value;             // 08
    Entry* next;    // 10 (null when the slot is empty)
};

// A BSTScatterTable keyed by uint32_t.
struct ScatterTable {
    char pad00[4];
    uint32_t capacity;          // 04
    char pad08[8];
    Entry* sentinel;   // 10 (end of chain)

    Entry* BSTScatterTableKernel_GetAt_PathingStreamSaveLoadGame_2(Entry* entries, uint32_t hash, const uint32_t& key);
};

// BSTScatterTable::find: the entry for `key` in the chain of its bucket, or null.
Entry* ScatterTable::BSTScatterTableKernel_GetAt_PathingStreamSaveLoadGame_2(Entry* apTable, uint32_t aHashValue, const uint32_t& aKey)
{
    Entry* result = NULL;
    if (apTable != NULL)
    {
        Entry* entry = &apTable[aHashValue & (capacity - 1)];
        if (entry != NULL && entry->next != NULL)
        {
            do
            {
                if (entry->key == aKey)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != NULL && entry != sentinel);
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_PathingStreamSaveLoadGame_2

// @f4 0x140f41210  bscore/BSTScatterTable.h:1133
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

bool BSTScatterTableBase_GetAtImpl_BSPathingSolution(const void* table, const uint32_t* key, uint64_t* outValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);

    const uint8_t* base = static_cast<const uint8_t*>(table);
    const uint8_t* entries = *reinterpret_cast<const uint8_t* const*>(base + 0x618);
    const uint8_t* found = nullptr;

    if (entries != nullptr) {
        uint32_t capacity = *reinterpret_cast<const uint32_t*>(base + 0x4);
        const uint8_t* entry = entries + static_cast<size_t>(hash & (capacity - 1)) * 0x18;
        if (entry != nullptr && *reinterpret_cast<const uint8_t* const*>(entry + 0x10) != nullptr) {
            do {
                if (*reinterpret_cast<const uint32_t*>(entry) == *key) {
                    found = entry;
                    break;
                }
                entry = *reinterpret_cast<const uint8_t* const*>(entry + 0x10);
            } while (entry != nullptr && entry != *reinterpret_cast<const uint8_t* const*>(base + 0x10));
        }
    }

    bool ok = (found != nullptr);
    if (ok) {
        *outValue = *reinterpret_cast<const uint64_t*>(found + 0x8);
    }
    return ok;
}

// @f4 0x140f412b0  bssystem/bstfactory.h:124
namespace ns_BSTFactoryManager_GetFactory_BSPathingSolution {
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

struct ScatterEntry { uint32_t key; void* value; ScatterEntry* next; };

struct ScatterTable {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry* sentinel;
    uint8_t pad18[0x600];
    ScatterEntry* entries;

    __forceinline ScatterEntry* find(const uint32_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_2(&hash, key, 0);
        ScatterEntry* result = 0;
        if (entries) {
            ScatterEntry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner {
    uint8_t pad0[0x8];
    ScatterTable table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue(Owner* self, const uint32_t& arName)
{
    void* value = 0;
    ScatterEntry* e = self->table.find(arName);
    if (e)
        value = e->value;
    return value;
}
}   // namespace ns_BSTFactoryManager_GetFactory_BSPathingSolution

// @f4 0x140f41390  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BSPathingSolution {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSPathingSolution()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BSPathingSolution

// @f4 0x140f413a0  bscore/bstsingleton.h:412
// src: PC_PDB_2019 0x140f413a0
// BSTSingletonImplicit<BSTFactoryManager<unsigned int,IBSTCreator<BSPathingSolution>,64,BSTSingletonImplicit> >::QInstance

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);


// The scatter tables' shared end-of-chain sentinel ("deadbeef").
extern char BSTScatterTableKernel_deadbeef_BSPathingSolution;

// src: PC_PDB_2019 (BSTFactoryManager: a BSTStaticHashMap<Key, const Creator*, N>, reduced)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    typedef FactoryMapEntry<Key, Creator> Entry;

    BSTFactoryManager() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel((Entry*)&BSTScatterTableKernel_deadbeef_BSPathingSolution), pEntries(0) {}
    ~BSTFactoryManager();

    uint64_t uiHashPad;                 // 00
    uint32_t uiPad08;                   // 08
    uint32_t uiCapacity;                // 0c
    uint32_t uiFree;                    // 10
    uint32_t uiGood;                    // 14
    Entry* pSentinel;                   // 18
    Entry staticEntries[(N<=8?8:N<=16?16:N<=32?32:N<=64?64:N<=128?128:N<=256?256:N<=512?512:1024)];             // 20
    Entry* pEntries;                    // 620 (N = 64)
};


typedef BSTFactoryManager<unsigned int, IBSTCreator<BSPathingSolution>, 64, BSTSingletonImplicit> FactoryInstance;

extern unsigned int BSTSingletonImplicit_initBarrier_BSPathingSolution;
extern uint32_t BSTSingletonImplicit_local_static_guard_BSPathingSolution;
extern FactoryInstance BSTSingletonImplicit_instance_BSPathingSolution;
void atexit_BSTSingletonImplicit_instance_BSPathingSolution();

template <>
FactoryInstance& BSTSingletonImplicit<FactoryInstance>::QInstance()
{
    struct SpinCounter { unsigned int uiCount; };
    unsigned int uiBarrier = BSTSingletonImplicit_initBarrier_BSPathingSolution;
    if (uiBarrier != 2)
    {
        uiBarrier = (unsigned int)_InterlockedCompareExchange((long*)&BSTSingletonImplicit_initBarrier_BSPathingSolution, 1, 0);
        if (uiBarrier == 1)
        {
            SpinCounter spin = { 0 };
            do
            {
                if (spin.uiCount < 10000)
                {
                    ++spin.uiCount;
                    Sleep(0);
                }
                else
                {
                    Sleep(1);
                }
                uiBarrier = BSTSingletonImplicit_initBarrier_BSPathingSolution;
            } while (uiBarrier == 1);
        }
    }

    if (!(BSTSingletonImplicit_local_static_guard_BSPathingSolution & 1))
    {
        BSTSingletonImplicit_local_static_guard_BSPathingSolution |= 1;
        new (&BSTSingletonImplicit_instance_BSPathingSolution) FactoryInstance;
        atexit(atexit_BSTSingletonImplicit_instance_BSPathingSolution);
    }

    if (uiBarrier == 0)
    {
        _mm_mfence();
        BSTSingletonImplicit_initBarrier_BSPathingSolution = 2;
    }
    return BSTSingletonImplicit_instance_BSPathingSolution;
}

// @f4 0x140f414f0  bspathfinding/bstpathingfactory.h:42
namespace ns_BSTPathingFactoryManager_Read_BSPathingRequest {
struct BSPathingRequest {
    void (**vtbl)(void);
    volatile long refCount;

    __forceinline void Read(BSStream* stream) {
        ((void (*)(BSPathingRequest*, BSStream*))vtbl[4])(this, stream);
    }
    __forceinline void Delete() {
        ((void (*)(BSPathingRequest*, int32_t))vtbl[0])(this, 1);
    }
};

struct Creator {
    void (**vtbl)(void);
    __forceinline BSPathingRequest* Create() {
        return ((BSPathingRequest* (*)(Creator*))vtbl[1])(this);
    }
};

struct FactoryEntry {
    uint32_t key;
    uint32_t unk04;
    Creator* creator;
    FactoryEntry* next;
};

struct FactoryManager {
    uint8_t unk00[0x0c];
    uint32_t capacity;
    uint8_t unk10[0x08];
    FactoryEntry* sentinel;
    uint8_t unk20[0x600];
    FactoryEntry* entries;

    __forceinline FactoryEntry* Find(uint32_t key, uint32_t hash) {
        FactoryEntry* found = 0;
        if (entries != 0) {
            FactoryEntry* e = &entries[hash & (capacity - 1)];
            if (e != 0 && e->next != 0) {
                do {
                    if (e->key == key) {
                        found = e;
                        break;
                    }
                    e = e->next;
                } while (e != 0 && e != sentinel);
            }
        }
        return found;
    }
};

struct SmartPtr {
    BSPathingRequest* ptr;

    __forceinline void Assign(BSPathingRequest* p) {
        BSPathingRequest* old = ptr;
        if (p != old) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old) {
                if (_InterlockedDecrement(&old->refCount) == 0) {
                    old->Delete();
                }
            }
        }
    }

    __forceinline void Clear() {
        if (ptr != 0) {
            BSPathingRequest* old = ptr;
            ptr = 0;
            if (old && (_InterlockedExchangeAdd(&old->refCount, -1) - 1) == 0) {
                old->Delete();
            }
        }
    }
};

extern "C" {
FactoryManager& BSTSingletonImplicit_QInstance_BSPathingRequest();
void BSCRC32_GenerateCRC_2(uint32_t& outCrc, uint32_t val, uint32_t seed);
}

// src: PC_PDB_2019 0x140f414f0
bool LocalRead(BSStream* stream, SmartPtr& aspRetObject) {
    uint32_t typeId;
    stream->ReadU32(typeId);
    if (typeId != 0) {
        BSPathingRequest* created = 0;
        FactoryManager& mgr = BSTSingletonImplicit_QInstance_BSPathingRequest();
        uint32_t crc;
        BSCRC32_GenerateCRC_2(crc, typeId, 0);
        FactoryEntry* e = mgr.Find(typeId, crc);
        if (e != 0 && e->creator != 0) {
            created = e->creator->Create();
        }
        aspRetObject.Assign(created);
        aspRetObject.ptr->Read(stream);
    } else {
        aspRetObject.Clear();
    }
    return true;
}
}   // namespace ns_BSTPathingFactoryManager_Read_BSPathingRequest

// @f4 0x140f41610  bspathfinding/bstpathingfactory.h:42
#pragma push_macro("MemoryManager_Instance_cbuffer")
#pragma push_macro("MemoryManager_Instance_uiinitFence")
namespace ns_BSTPathingFactoryManager_Read_BSPathingSolution {
struct BSPathingStreamRead {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(uint32_t& type);
};

struct BSPathingSolution {
    long uiRefCount;
};

struct Creator {
    virtual void unk00();
    virtual BSPathingSolution* Create();
};

struct Entry {
    uint32_t type;
    uint32_t unk04;
    Creator* creator;
    Entry* next;
};

struct Manager {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t bucketCount;
    uint64_t unk10;
    Entry* chainEnd;
    uint8_t unk20[0x600];
    Entry* entries;
};

struct SmartPointer {
    BSPathingSolution* object;
};

extern unsigned char MemoryManager_Instance_minus_10[];
extern unsigned char cbuffer_1136[];
#define MemoryManager_Instance_cbuffer (*(uint64_t*)&MemoryManager_Instance_minus_10[0x10])
#define MemoryManager_Instance_uiinitFence (*(int*)&cbuffer_1136[0x10])

extern "C" {
Manager& BSTSingletonImplicit_QInstance_BSPathingSolution();
void BSCRC32_GenerateCRC_2(uint32_t&, uint32_t, uint32_t);
void BSTSmartPointer_operator_assign_BSPathingSolution_BGSProcedureRange(SmartPointer*, BSPathingSolution*);
void BSPathingSolution_Read(BSPathingSolution*, BSPathingStreamRead*);
void BSPathingSolution_dtor(BSPathingSolution*);
void MemoryManager_UpdateInitState(uint64_t*, int*);
void MemoryManager_Deallocate(uint64_t*, BSPathingSolution*, int);
}
void BSCRC32_GenerateCRC_2(uint32_t& crc, uint32_t type, uint32_t seed);
void BSTSmartPointer_operator_assign_BSPathingSolution_BGSProcedureRange(SmartPointer* pointer, BSPathingSolution* value);
void BSPathingSolution_Read(BSPathingSolution* solution, BSPathingStreamRead* stream);
void BSPathingSolution_dtor(BSPathingSolution* solution);
void MemoryManager_UpdateInitState(uint64_t* allocator, int* state);
void MemoryManager_Deallocate(uint64_t* allocator, BSPathingSolution* object, int flags);

// src: PC_PDB_2019 0x140f41610
bool BSTPathingFactoryManager_Read_BSPathingSolution(BSPathingStreamRead* arStream, SmartPointer* aspRetObject)
{
    uint32_t itype;
    arStream->unk20(itype);

    if (itype != 0)
    {
        BSPathingSolution* found = nullptr;
        Manager* manager = &BSTSingletonImplicit_QInstance_BSPathingSolution();
        uint32_t crc;
        BSCRC32_GenerateCRC_2(crc, itype, 0);

        if (manager->entries != nullptr)
        {
            uint32_t index = (manager->bucketCount - 1) & crc;
            Entry* entry = &manager->entries[index];
            if (entry != nullptr && entry->next != nullptr)
            {
                Entry* matched = nullptr;
                Entry* current = entry;
                while (true)
                {
                    if (current->type == itype)
                    {
                        matched = current;
                        break;
                    }
                    current = current->next;
                    if (current == nullptr)
                        break;
                    if (current != manager->chainEnd)
                        continue;
                    break;
                }
                Entry* pm = matched;
                if (pm != nullptr && pm->creator != nullptr)
                    found = pm->creator->Create();
            }
        }

        BSTSmartPointer_operator_assign_BSPathingSolution_BGSProcedureRange(aspRetObject, found);
        BSPathingSolution_Read(aspRetObject->object, arStream);
        return true;
    }

    if (aspRetObject->object != nullptr)
    {
        BSPathingSolution* previous = aspRetObject->object;
        (&aspRetObject->object)[0] = nullptr;
        if (previous != nullptr)
        {
            if (_InterlockedDecrement(&previous->uiRefCount) == 0)
            {
                BSPathingSolution_dtor(previous);
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, previous, 0);
            }
        }
    }

    return true;
}
}   // namespace ns_BSTPathingFactoryManager_Read_BSPathingSolution
#pragma pop_macro("MemoryManager_Instance_cbuffer")
#pragma pop_macro("MemoryManager_Instance_uiinitFence")

// @f4 0x140f41b40  bspathfinding/bstpathingsmartpointermap.h:118
namespace ns_BSTPathingSmartPointerMap_SetAt_BSPathingRequest {
extern "C" void BSTArray_Add_BSPathingRequest(void* self, void* key, void* value);

// A reference-counted object.  src: reasoned name
struct BSPathingRequest
{
    void (**m_pVtable)(void* self, int flags);  // 0x00
    long uiRefCount;                           // 0x08
};

// A pointer that keeps its object alive.  src: reasoned name
struct RefPtr
{
    BSPathingRequest* m_pObject;

    RefPtr(const RefPtr& rhs) : m_pObject(rhs.m_pObject)
    {
        if (m_pObject)
            _InterlockedIncrement(&m_pObject->uiRefCount);
    }

    RefPtr& operator=(const RefPtr& rhs)
    {
        BSPathingRequest* p = rhs.m_pObject;
        BSPathingRequest* old = m_pObject;
        if (p == old)
            return *this;
        if (p)
            _InterlockedIncrement(&p->uiRefCount);
        m_pObject = p;
        if (old && _InterlockedDecrement(&old->uiRefCount) == 0)
        {
            void (**vt)(void*, int) = old->m_pVtable;
            vt[0](old, 1);
        }
        return *this;
    }
};

// One key/value entry.  src: reasoned name
struct Element
{
    BSPathingRequest* m_pKey;  // 0x00
    RefPtr m_pValue;    // 0x08
};

// src: reasoned name — a keyed array.
struct Map
{
    uint8_t m_auGap00[8];
    Element* m_pData;      // 0x08
    uint32_t m_uCapacity;  // 0x10
    uint8_t m_auGap14[4];
    uint32_t m_uSize;      // 0x18
};

// src: reasoned name — sets the value for a key, appending when absent.
void BSTPathingSmartPointerMap_SetAt_BSPathingRequest(Map* self, BSPathingRequest** arpPtr1, RefPtr* aspPtr2)
{
    uint32_t found = (uint32_t)-1;
    for (uint32_t i = 0; i < self->m_uSize && found == (uint32_t)-1; ++i)
    {
        if (*arpPtr1 == self->m_pData[i].m_pKey)
            found = i;
    }

    if (found != (uint32_t)-1)
    {
        self->m_pData[found].m_pValue = *aspPtr2;
    }
    else
    {
        RefPtr temp = *aspPtr2;
        BSTArray_Add_BSPathingRequest(self, *arpPtr1, &temp);
    }
}
}   // namespace ns_BSTPathingSmartPointerMap_SetAt_BSPathingRequest

// @f4 0x140f41bf0  bspathfinding/bstpathingsmartpointermap.h:118
namespace ns_BSTPathingSmartPointerMap_SetAt_BSPathingSolution {
struct RefObject {
    long refCount;
};

struct Entry {
    uint64_t key;
    RefObject* value;
};

struct Container {
    uint64_t unk00;
    Entry* entries;
    uint64_t unk10;
    uint32_t count;
};

extern "C" void BSTSmartPointer_operator_assign_BSPathingSolution_BGSDeferredPathHelper(RefObject** slot, RefObject** value);
extern "C" void BSTArray_Add_BSPathingSolution(Container* container, uint64_t key, RefObject** value);

// src: PC_PDB_2019 0x140f41bf0
void BSTPathingSmartPointerMap_SetAt_BSPathingSolution(Container* container, uint64_t* arpPtr1, RefObject** aspPtr2)
{
    uint32_t count = container->count;
    uint32_t found = UINT32_MAX;
    uint32_t index = 0;
    while (index < count) {
        if (found != UINT32_MAX)
            break;
        uint64_t currentKey = container->entries[index].key;
        if (*arpPtr1 == currentKey)
            found = index;
        ++index;
    }
    if (found == UINT32_MAX) {
        RefObject* object = *aspPtr2;
        if (object)
            _InterlockedIncrement(&object->refCount);
        BSTArray_Add_BSPathingSolution(container, *arpPtr1, &object);
        return;
    }
    return BSTSmartPointer_operator_assign_BSPathingSolution_BGSDeferredPathHelper(&container->entries[found].value, aspPtr2);
}
}   // namespace ns_BSTPathingSmartPointerMap_SetAt_BSPathingSolution

// @f4 0x140f41c80  bspathfinding/bstpathingsmartpointermap.h:118
namespace ns_BSTPathingSmartPointerMap_SetAt_IMovementPlayIdleResult {
struct IMovementPlayIdleResult
{
    virtual ~IMovementPlayIdleResult() throw();
    virtual void Dispose() throw();
    virtual void AddRef() throw();
    virtual uint32_t Release() throw();
};

struct ValuePointer
{
    IMovementPlayIdleResult* object;

    ValuePointer(const ValuePointer& other) throw() : object(other.object)
    {
        if (object)
            object->AddRef();
    }

    ~ValuePointer() throw();

    void Assign(IMovementPlayIdleResult* replacement) throw()
    {
        IMovementPlayIdleResult* previous = object;
        if (replacement != previous)
        {
            if (replacement)
                replacement->AddRef();
            object = replacement;
            if (previous && previous->Release() == 0)
                delete previous;
        }
    }
};

struct Entry
{
    const void* key;
    ValuePointer value;
};

struct ValueTable
{
    void* scratchHeap;
    Entry* entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    uint32_t Find(const void* const& key) const
    {
        uint32_t position = UINT32_MAX;
        const uint32_t length = count;
        for (uint32_t index = 0; index < length; ++index)
        {
            if (position != UINT32_MAX)
                break;
            if (key == entries[index].key)
                position = index;
        }
        return position;
    }

    uint32_t BSTArray_Add_IMovementPlayIdleResult(const void* key, ValuePointer value);
    void BSTPathingSmartPointerMap_SetAt_IMovementPlayIdleResult(const void* const& key, const ValuePointer& value);
};

void ValueTable::BSTPathingSmartPointerMap_SetAt_IMovementPlayIdleResult(const void* const& arpPtr1, const ValuePointer& aspPtr2)
{
    const uint32_t position = Find(arpPtr1);
    if (position != UINT32_MAX)
        entries[position].value.Assign(aspPtr2.object);
    else
        BSTArray_Add_IMovementPlayIdleResult(arpPtr1, aspPtr2);
}
}   // namespace ns_BSTPathingSmartPointerMap_SetAt_IMovementPlayIdleResult

// @f4 0x140f41d60  bspathfinding/bstpathingfactory.h:67
// BSTPathingFactoryManager_Write_BSPathingRequest: writes an object to a stream: its 32-bit type (the object's virtual at +8) through the stream's
// virtual at +0x20, then the object itself (its virtual at +0x18); for no object only a 0 is written. Always returns
// true. The stream and the object are private stand-ins with their virtuals named by offset.

class SaveStream
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020(uint32_t value);   // writes a 32-bit value
};

class SavedObject
{
public:
    virtual void unknown000();
    virtual uint32_t unknown008();             // the object's type
    virtual void unknown010();
    virtual void unknown018(SaveStream& stream);   // writes the object
};

bool BSTPathingFactoryManager_Write_BSPathingRequest(SaveStream& stream, SavedObject* const& object)
{
    if (object)
    {
        uint32_t type = object->unknown008();
        stream.unknown020(type);
        object->unknown018(stream);
    }
    else
    {
        stream.unknown020(0);
    }
    return true;
}

// @f4 0x140f41dc0  bspathfinding/bstpathingfactory.h:67
namespace ns_BSTPathingFactoryManager_Write_BSPathingSolution {
struct Obj;

struct BSPathingStreamWrite
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Write(uint32_t value);
    bool BSTPathingFactoryManager_Write_BSPathingSolution(Obj** pp);
};

uint32_t BSPathingSolution_GetType(Obj* o);
void BSPathingSolution_Write(Obj* o, BSPathingStreamWrite* s);

bool BSPathingStreamWrite::BSTPathingFactoryManager_Write_BSPathingSolution(Obj** aspObject)
{
    if (*aspObject)
    {
        uint32_t id = BSPathingSolution_GetType(*aspObject);
        Write(id);
        BSPathingSolution_Write(*aspObject, this);
    }
    else
    {
        Write(0);
    }
    return true;
}
}   // namespace ns_BSTPathingFactoryManager_Write_BSPathingSolution

// @f4 0x142ab00e0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_PathingStreamSaveLoadGame {
extern float DEG_1_PathingStreamSaveLoadGame;
extern float DEG_15_PathingStreamSaveLoadGame;

// Derives one global setting from another at startup.
void init_DEG_15_PathingStreamSaveLoadGame()
{
    DEG_15_PathingStreamSaveLoadGame = DEG_1_PathingStreamSaveLoadGame * 15.0f;
}
}   // namespace ns_init_DEG_15_PathingStreamSaveLoadGame

// @f4 0x142ab0100  bscore/bscoremath.h:44
namespace ns_init_DEG_1_PathingStreamSaveLoadGame {
extern float DEG_TO_RAD_PathingStreamSaveLoadGame;
extern float DEG_1_PathingStreamSaveLoadGame;

void init_DEG_1_PathingStreamSaveLoadGame()
{
    DEG_1_PathingStreamSaveLoadGame = DEG_TO_RAD_PathingStreamSaveLoadGame;
}
}   // namespace ns_init_DEG_1_PathingStreamSaveLoadGame

// @f4 0x142ab0120  bspathfinding/MovementDefines.h:247
extern float DEG_15_PathingStreamSaveLoadGame;
extern float fMaxAngleToConsiderForwardC_PathingStreamSaveLoadGame;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_PathingStreamSaveLoadGame()
{
    fMaxAngleToConsiderForwardC_PathingStreamSaveLoadGame = DEG_15_PathingStreamSaveLoadGame;
}

// @f4 0x142ab0140  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_PathingStreamSaveLoadGame {
extern float DEG_1_PathingStreamSaveLoadGame;
extern float fSmallAngleS_PathingStreamSaveLoadGame;

void init_Movement_Constants_fSmallAngleS_PathingStreamSaveLoadGame()
{
    fSmallAngleS_PathingStreamSaveLoadGame = DEG_1_PathingStreamSaveLoadGame;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_PathingStreamSaveLoadGame

// @f4 0x142ab0160  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PathingStreamSaveLoadGame {
extern float DEG_1_PathingStreamSaveLoadGame;
extern float fSmallAngleSpeedS_PathingStreamSaveLoadGame;

void init_Movement_Constants_fSmallAngleSpeedS_PathingStreamSaveLoadGame()
{
    fSmallAngleSpeedS_PathingStreamSaveLoadGame = DEG_1_PathingStreamSaveLoadGame;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PathingStreamSaveLoadGame

// @f4 0x142be57e0
namespace ns_atexit_BSTSingletonImplicit_instance_BSPathingSolution {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char instance_at_8_PathingStreamSaveLoadGame;
void BSTScatterTableBase_dtor_BSPathingSolution(void *object);

void atexit_BSTSingletonImplicit_instance_BSPathingSolution() { BSTScatterTableBase_dtor_BSPathingSolution(&instance_at_8_PathingStreamSaveLoadGame); }
}   // namespace ns_atexit_BSTSingletonImplicit_instance_BSPathingSolution
