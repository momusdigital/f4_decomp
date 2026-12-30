// Functions of shared/pathfinding/pathing/PathingStreamMasterFile in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <intrin.h>
#include <string.h>
#include <windows.h>
#include "NiPoint3.h"
#include "types/MasterFilePathingStreamWriteToBuffer.h"
#include "enums/BSCRC32.h"

// @f4 0x14077bee0  shared/pathfinding/pathing/PathingStreamMasterFile.cpp:342
extern int PathingStreamMasterFileRead_GetClassType_icrc;
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);

int PathingStreamMasterFileRead_GetType()
{
    if (PathingStreamMasterFileRead_GetClassType_icrc == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&PathingStreamMasterFileRead_GetClassType_icrc, "PathingStreamMasterFileRead", BSCRC32::FORCE_CASE_NONE, 0);
    }
    return PathingStreamMasterFileRead_GetClassType_icrc;
}

// @f4 0x14077bf20  shared/pathfinding/pathing/PathingStreamMasterFile.cpp:23
namespace ns_PathingStreamMasterFileRead_DoRead_bool {
// src: RTTI
class PathingStreamMasterFileRead
{
public:
    bool DoRead(uint8_t* value);

    uint64_t       unk00;
    const uint8_t* cursor; // 0x08
};

// Virtual slot 10: reads one byte.
bool PathingStreamMasterFileRead::DoRead(uint8_t* arRetBool)
{
    memcpy_s(arRetBool, 1, cursor, 1);
    ++cursor;
    return true;
}
}   // namespace ns_PathingStreamMasterFileRead_DoRead_bool

// @f4 0x14077bf60  shared/pathfinding/pathing/PathingStreamMasterFile.cpp:29
namespace ns_PathingStreamMasterFileRead_DoRead_char {
struct PathingStreamMasterFileRead
{
    uint8_t unknown000[8];
    uint8_t* pPointer;
};

bool PathingStreamMasterFileRead_DoRead_char(PathingStreamMasterFileRead* object, uint8_t* arRetChar)
{
    memcpy_s(arRetChar, 1, object->pPointer, 1);
    ++object->pPointer;
    return true;
}
}   // namespace ns_PathingStreamMasterFileRead_DoRead_char

// @f4 0x14077bfa0  shared/pathfinding/pathing/PathingStreamMasterFile.cpp:35
namespace ns_PathingStreamMasterFileRead_DoRead_uchar {
struct PathingStreamMasterFileRead
{
    uint8_t unknown000[8];
    uint8_t* pPointer;
};

bool PathingStreamMasterFileRead_DoRead_uchar(PathingStreamMasterFileRead* object, unsigned char& arRetByte)
{
    memcpy_s(&arRetByte, 1, object->pPointer, 1);
    ++object->pPointer;
    return true;
}
}   // namespace ns_PathingStreamMasterFileRead_DoRead_uchar

// @f4 0x14077bfe0  shared/pathfinding/pathing/PathingStreamMasterFile.cpp:41
namespace ns_PathingStreamMasterFileRead_DoRead_short {
struct PathingStreamMasterFileRead
{
    uint8_t unknown000[0x8];
    uint8_t* pPointer;
};

bool PathingStreamMasterFileRead_DoRead_short(PathingStreamMasterFileRead* object, void* arRetShort)
{
    memcpy_s(arRetShort, 2, object->pPointer, 2);
    object->pPointer += 2;
    return true;
}
}   // namespace ns_PathingStreamMasterFileRead_DoRead_short

// @f4 0x14077c020  shared/pathfinding/pathing/PathingStreamMasterFile.cpp:52
namespace ns_PathingStreamMasterFileRead_DoRead_ushort {
struct PathingStreamMasterFileRead
{
    uint8_t unknown000[0x8];
    uint8_t* pPointer;
};

bool PathingStreamMasterFileRead_DoRead_ushort(PathingStreamMasterFileRead* object, void* arRetShort)
{
    memcpy_s(arRetShort, 2, object->pPointer, 2);
    object->pPointer += 2;
    return true;
}
}   // namespace ns_PathingStreamMasterFileRead_DoRead_ushort

// @f4 0x14077c060  shared/pathfinding/pathing/PathingStreamMasterFile.cpp:62
namespace ns_PathingStreamMasterFileRead_DoRead_int {
struct PathingStreamMasterFileRead
{
    uint8_t unknown000[0x8];
    uint8_t* pPointer;
};

bool PathingStreamMasterFileRead_DoRead_int(PathingStreamMasterFileRead* object, void* arRetInt)
{
    memcpy_s(arRetInt, 4, object->pPointer, 4);
    object->pPointer += 4;
    return true;
}
}   // namespace ns_PathingStreamMasterFileRead_DoRead_int

// @f4 0x14077c0a0  shared/pathfinding/pathing/PathingStreamMasterFile.cpp:72
namespace ns_PathingStreamMasterFileRead_DoRead_uint {
struct PathingStreamMasterFileRead
{
    uint8_t unknown000[0x8];
    uint8_t* pPointer;
};

bool PathingStreamMasterFileRead_DoRead_uint(PathingStreamMasterFileRead* object, void* arRetInt)
{
    memcpy_s(arRetInt, 4, object->pPointer, 4);
    object->pPointer += 4;
    return true;
}
}   // namespace ns_PathingStreamMasterFileRead_DoRead_uint

// @f4 0x14077c0e0  shared/pathfinding/pathing/PathingStreamMasterFile.cpp:82
namespace ns_PathingStreamMasterFileRead_DoRead_int64 {
struct PathingStreamMasterFileRead
{
    uint8_t unknown000[0x8];
    uint8_t* pPointer;
};

bool PathingStreamMasterFileRead_DoRead_int64(PathingStreamMasterFileRead* object, void* arRetInt)
{
    uint8_t* source = object->pPointer;
    memcpy_s(arRetInt, 8, source, 8);
    object->pPointer += 8;
    return true;
}
}   // namespace ns_PathingStreamMasterFileRead_DoRead_int64

// @f4 0x14077c120  shared/pathfinding/pathing/PathingStreamMasterFile.cpp:92
namespace ns_PathingStreamMasterFileRead_DoRead_uint64 {
struct PathingStreamMasterFileRead
{
    uint8_t unknown000[0x8];
    uint8_t* pPointer;
};

bool PathingStreamMasterFileRead_DoRead_uint64(PathingStreamMasterFileRead* object, void* arRetInt)
{
    uint8_t* source = object->pPointer;
    memcpy_s(arRetInt, 8, source, 8);
    object->pPointer += 8;
    return true;
}
}   // namespace ns_PathingStreamMasterFileRead_DoRead_uint64

// @f4 0x14077c160  shared/pathfinding/pathing/PathingStreamMasterFile.cpp:102
namespace ns_PathingStreamMasterFileRead_DoRead_float {
struct PathingStreamMasterFileRead
{
    uint8_t unknown000[0x8];
    uint8_t* pPointer;
};

bool PathingStreamMasterFileRead_DoRead_float(PathingStreamMasterFileRead* object, void* arRetFloat)
{
    memcpy_s(arRetFloat, 4, object->pPointer, 4);
    object->pPointer += 4;
    return true;
}
}   // namespace ns_PathingStreamMasterFileRead_DoRead_float

// @f4 0x14077c1a0  shared/pathfinding/pathing/PathingStreamMasterFile.cpp:112
namespace ns_PathingStreamMasterFileRead_DoReadNumericID {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* dest, size_t destSize, const void* src, size_t count);
extern "C" void TESForm_AddCompileIndex(uint32_t& index, void* file);

class TESFile;
struct PathingStreamMasterFileRead {
    uint64_t unk00;
    uint8_t* pPointer;
    TESFile* pFile;
};

extern "C" bool PathingStreamMasterFileRead_DoReadNumericID(PathingStreamMasterFileRead* self, void* arRetID)
{
    memcpy_s(arRetID, 4, self->pPointer, 4);
    void* unk10 = self->pFile;
    self->pPointer += 4;
    TESForm_AddCompileIndex(*reinterpret_cast<uint32_t*>(arRetID), unk10);
    return true;
}
}   // namespace ns_PathingStreamMasterFileRead_DoReadNumericID

// @f4 0x14077c1f0  shared/pathfinding/pathing/PathingStreamMasterFile.cpp:124
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
};


void PathingStreamMasterFileRead_DoReadNumericID_bool(__int64 self)
{
    (*(__int64*)((char*)((__int64)(self))));
    ((vc0*)((__int64)(self)))->s12();
    return;
}

// @f4 0x14077c310  shared/pathfinding/pathing/PathingStreamMasterFile.cpp:152
struct Object;
struct Type1_10;

struct Object
{
	char pad00[0x10];
	Type1_10* p10;
};

struct Type1_10
{
	char pad00[0x2b0];
	unsigned short u2b0;
};

unsigned int PathingStreamMasterFileRead_GetStaticDataVersionNumber(Object* apThis)
{

	return apThis->p10->u2b0;
}

// @f4 0x14077c330  shared/pathfinding/pathing/PathingStreamMasterFile.cpp:160
class PathingStreamMasterFileRead;

int PathingStreamMasterFileRead_GetDynamicDataVersionNumber(const PathingStreamMasterFileRead*)
{
    return 0;
}

// @f4 0x14077c340  shared/pathfinding/pathing/PathingStreamMasterFile.cpp:343
extern int MasterFilePathingStreamWriteToBuffer_GetClassType_icrc;
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);

int MasterFilePathingStreamWriteToBuffer_GetType()
{
    if (MasterFilePathingStreamWriteToBuffer_GetClassType_icrc == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&MasterFilePathingStreamWriteToBuffer_GetClassType_icrc, "MasterFilePathingStreamWriteToBuffer", BSCRC32::FORCE_CASE_NONE, 0);
    }
    return MasterFilePathingStreamWriteToBuffer_GetClassType_icrc;
}

// @f4 0x14077c380  shared/pathfinding/pathing/PathingStreamMasterFile.cpp:169

bool MasterFilePathingStreamWriteToBuffer_DoWrite_bool(MasterFilePathingStreamWriteToBuffer* object, bool value)
{
    memcpy_s(object->pPointer, 1, &value, 1);
    ++object->pPointer;
    return true;
}

// @f4 0x14077c3c0  shared/pathfinding/pathing/PathingStreamMasterFile.cpp:175

bool MasterFilePathingStreamWriteToBuffer_DoWrite_char(MasterFilePathingStreamWriteToBuffer* object, char value)
{
    memcpy_s(object->pPointer, 1, &value, 1);
    ++object->pPointer;
    return true;
}

// @f4 0x14077c400  shared/pathfinding/pathing/PathingStreamMasterFile.cpp:181

bool MasterFilePathingStreamWriteToBuffer_DoWrite_uchar(MasterFilePathingStreamWriteToBuffer* object, uint8_t value)
{
    memcpy_s(object->pPointer, 1, &value, 1);
    ++object->pPointer;
    return true;
}

// @f4 0x14077c440  shared/pathfinding/pathing/PathingStreamMasterFile.cpp:187
namespace ns_MasterFilePathingStreamWriteToBuffer_DoWrite_short {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* dest, size_t destSize, const void* src, size_t count);


extern "C" bool MasterFilePathingStreamWriteToBuffer_DoWrite_short(MasterFilePathingStreamWriteToBuffer* self, short aShort)
{
    memcpy_s(self->pPointer, 2, &aShort, 2);
    self->pPointer += 2;
    return true;
}
}   // namespace ns_MasterFilePathingStreamWriteToBuffer_DoWrite_short

// @f4 0x14077c480  shared/pathfinding/pathing/PathingStreamMasterFile.cpp:197
class BufferWriter
{
public:
    bool MasterFilePathingStreamWriteToBuffer_DoWrite_ushort(uint16_t value);

    void* start;        // 0x00
    char* cursor;       // 0x08
};

// Appends a 16-bit value at the cursor.
bool BufferWriter::MasterFilePathingStreamWriteToBuffer_DoWrite_ushort(uint16_t value)
{
    memcpy_s(cursor, sizeof(value), &value, sizeof(value));
    cursor += sizeof(value);
    return true;
}

// @f4 0x14077c4c0  shared/pathfinding/pathing/PathingStreamMasterFile.cpp:207
namespace ns_MasterFilePathingStreamWriteToBuffer_DoWrite_int {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* dest, size_t destSize, const void* src, size_t count);


extern "C" bool MasterFilePathingStreamWriteToBuffer_DoWrite_int(MasterFilePathingStreamWriteToBuffer* self, int aInt)
{
    memcpy_s(self->pPointer, 4, &aInt, 4);
    self->pPointer += 4;
    return true;
}
}   // namespace ns_MasterFilePathingStreamWriteToBuffer_DoWrite_int

// @f4 0x14077c500  shared/pathfinding/pathing/PathingStreamMasterFile.cpp:217
namespace ns_MasterFilePathingStreamWriteToBuffer_DoWrite_uint {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* dest, size_t destSize, const void* src, size_t count);


extern "C" bool MasterFilePathingStreamWriteToBuffer_DoWrite_uint(MasterFilePathingStreamWriteToBuffer* self, uint32_t aInt)
{
    memcpy_s(self->pPointer, 4, &aInt, 4);
    self->pPointer += 4;
    return true;
}
}   // namespace ns_MasterFilePathingStreamWriteToBuffer_DoWrite_uint

// @f4 0x14077c540  shared/pathfinding/pathing/PathingStreamMasterFile.cpp:227
namespace ns_MasterFilePathingStreamWriteToBuffer_DoWrite_int64 {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* dest, size_t destSize, const void* src, size_t count);


extern "C" bool MasterFilePathingStreamWriteToBuffer_DoWrite_int64(MasterFilePathingStreamWriteToBuffer* self, const void* aInt)
{
    memcpy_s(self->pPointer, 8, &aInt, 8);
    self->pPointer += 8;
    return true;
}
}   // namespace ns_MasterFilePathingStreamWriteToBuffer_DoWrite_int64

// @f4 0x14077c580  shared/pathfinding/pathing/PathingStreamMasterFile.cpp:237
namespace ns_MasterFilePathingStreamWriteToBuffer_DoWrite_uint64 {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* dest, size_t destSize, const void* src, size_t count);


extern "C" bool MasterFilePathingStreamWriteToBuffer_DoWrite_uint64(MasterFilePathingStreamWriteToBuffer* self, const void* aInt)
{
    memcpy_s(self->pPointer, 8, &aInt, 8);
    self->pPointer += 8;
    return true;
}
}   // namespace ns_MasterFilePathingStreamWriteToBuffer_DoWrite_uint64

// @f4 0x14077c5c0  shared/pathfinding/pathing/PathingStreamMasterFile.cpp:247
namespace ns_MasterFilePathingStreamWriteToBuffer_DoWrite_float {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* dest, size_t destSize, const void* src, size_t count);


extern "C" bool MasterFilePathingStreamWriteToBuffer_DoWrite_float(MasterFilePathingStreamWriteToBuffer* self, float aFloat)
{
    memcpy_s(self->pPointer, 4, &aFloat, 4);
    self->pPointer += 4;
    return true;
}
}   // namespace ns_MasterFilePathingStreamWriteToBuffer_DoWrite_float

// @f4 0x14077c600  shared/pathfinding/pathing/PathingStreamMasterFile.cpp:257
namespace ns_MasterFilePathingStreamWriteToBuffer_DoWriteNumericID {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* dest, size_t destSize, const void* src, size_t count);


extern "C" bool MasterFilePathingStreamWriteToBuffer_DoWriteNumericID(MasterFilePathingStreamWriteToBuffer* self, uint32_t aID)
{
    memcpy_s(self->pPointer, 4, &aID, 4);
    self->pPointer += 4;
    return true;
}
}   // namespace ns_MasterFilePathingStreamWriteToBuffer_DoWriteNumericID

// @f4 0x14077c640  shared/pathfinding/pathing/PathingStreamMasterFile.cpp:267
namespace ns_MasterFilePathingStreamWriteToBuffer_DoWrite_BSFixedString {
extern "C" uint32_t BSFixedString_QLength(void* self);
extern "C" void* BSFixedString_QString(void* self);
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* dest, size_t destSize, const void* src, size_t count);

struct MasterFilePathingStreamWriteToBuffer {
    void** vtable;
    uint8_t* pPointer;
};

extern "C" bool MasterFilePathingStreamWriteToBuffer_DoWrite_BSFixedString(MasterFilePathingStreamWriteToBuffer* self, void* arText)
{
    uint32_t size = BSFixedString_QLength(arText);
    uint32_t ebx = size;
    reinterpret_cast<BSPathingStreamWrite*>(self)->DoWrite(size);
    if (ebx != 0) {
        void* data = BSFixedString_QString(arText);
        memcpy_s(self->pPointer, ebx, data, ebx);
        self->pPointer += ebx;
    }
    return true;
}
}   // namespace ns_MasterFilePathingStreamWriteToBuffer_DoWrite_BSFixedString

// @f4 0x14077c6b0  shared/pathfinding/pathing/PathingStreamMasterFile.cpp:344
extern int MasterFilePathingStreamGetSize_GetClassType_icrc;
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);

int MasterFilePathingStreamGetSize_GetType()
{
    if (MasterFilePathingStreamGetSize_GetClassType_icrc == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&MasterFilePathingStreamGetSize_GetClassType_icrc, "MasterFilePathingStreamGetSize", BSCRC32::FORCE_CASE_NONE, 0);
    }
    return MasterFilePathingStreamGetSize_GetClassType_icrc;
}

// @f4 0x14077c7a0  shared/pathfinding/pathing/PathingStreamMasterFile.cpp:335
uint64_t BSFixedString_QLength(uint64_t);

uint8_t MasterFilePathingStreamGetSize_DoWrite(uint64_t self, uint64_t arText)
{
    *reinterpret_cast<uint32_t*>(self + 0x8) = (*reinterpret_cast<const uint32_t*>(self + 0x8) + 4);
    const uint64_t callResult1 = BSFixedString_QLength(arText);
    *reinterpret_cast<uint32_t*>(self + 0x8) = (*reinterpret_cast<const uint32_t*>(self + 0x8) + static_cast<uint32_t>(callResult1));
    return 1;
}

// @f4 0x14077c7c0  shared/pathfinding/pathing/PathingStreamMasterFile.h:151
extern int MasterFilePathingStreamGetSize_GetClassType_icrc;
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);

int MasterFilePathingStreamGetSize_GetClassType()
{
    if (MasterFilePathingStreamGetSize_GetClassType_icrc == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&MasterFilePathingStreamGetSize_GetClassType_icrc, "MasterFilePathingStreamGetSize", BSCRC32::FORCE_CASE_NONE, 0);
    }
    return MasterFilePathingStreamGetSize_GetClassType_icrc;
}

// @f4 0x14077c800  shared/pathfinding/pathing/PathingStreamMasterFile.h:101
extern int MasterFilePathingStreamWriteToBuffer_GetClassType_icrc;
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);

int MasterFilePathingStreamWriteToBuffer_GetClassType()
{
    if (MasterFilePathingStreamWriteToBuffer_GetClassType_icrc == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&MasterFilePathingStreamWriteToBuffer_GetClassType_icrc, "MasterFilePathingStreamWriteToBuffer", BSCRC32::FORCE_CASE_NONE, 0);
    }
    return MasterFilePathingStreamWriteToBuffer_GetClassType_icrc;
}
