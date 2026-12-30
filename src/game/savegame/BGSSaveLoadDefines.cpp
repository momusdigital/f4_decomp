// Functions of game/savegame/BGSSaveLoadDefines in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <stdarg.h>
#include <stdint.h>
#include <string.h>
#include "MemoryManager.h"
#include <intrin.h>
#include <new>
#include "BSTArray.h"
#include "enums/WARNING_TYPES.h"

// @f4 0x140cd9da0  game/savegame/BGSSaveLoadDefines.cpp:25
struct Log;
extern Log* pSaveLoadGame;

void BSCoreMessage_DoWarning(int channel, const char* format, va_list* args);
void BGSSaveLoadGame_SaveGameWarningFunction(Log* log, const char* format, va_list args);

// Logs a message on channel 6 and to the open log, if any.
void SaveGameWarning(const char* format, ...)
{
    va_list args;
    va_start(args, format);
    BSCoreMessage_DoWarning(WARN_SAVELOAD, format, &args);
    if (pSaveLoadGame)
        BGSSaveLoadGame_SaveGameWarningFunction(pSaveLoadGame, format, args);
}

// @f4 0x140cd9e00  game/savegame/BGSSaveLoadDefines.cpp:41
namespace ns_SaveGameDataToFileFunction {
void BGSSaveLoadFile_Write();

void SaveGameDataToFileFunction(void)
{
    BGSSaveLoadFile_Write();
    return;
}
}   // namespace ns_SaveGameDataToFileFunction

// @f4 0x140cd9e10  game/savegame/BGSSaveLoadDefines.cpp:69
namespace ns_LoadGameDataFromFileFunction {
void BGSSaveLoadFile_Read();

void LoadGameDataFromFileFunction(void)
{
    BGSSaveLoadFile_Read();
    return;
}
}   // namespace ns_LoadGameDataFromFileFunction

// @f4 0x140cd9e20  game/savegame/BGSSaveLoadDefines.cpp:87
// Returns 0 when the value fits in 8 bits, 1 when it fits in 16 bits, and 2 otherwise.  src: reasoned name
int GetUnsignedWidthClass(unsigned int value)
{
    if (value <= 0xFF) {
        return 0;
    }
    return value > 0xFFFF ? 2 : 1;
}

// @f4 0x140cd9e40  game/savegame/BGSSaveLoadDefines.cpp:97
extern const uint32_t iSizeTypeSize[]; // a global table

// Reasoned: entry i of the global table.
uint32_t GetSizeTypeSize(int32_t index)
{
    return iSizeTypeSize[index];
}

// @f4 0x140cd9e60  game/savegame/BGSSaveLoadDefines.cpp:102
namespace ns_SaveGameSizeToFile {
struct ByteWriter;
void BGSSaveLoadFile_Write(ByteWriter* writer, const void* data, uint32_t size);

// Writes value as 1, 2 or 4 bytes for size codes 0, 1 and 2.
void SaveGameSizeToFile(ByteWriter* apFile, uint32_t aiSize, uint32_t sizeCode) {
    switch (sizeCode) {
    case 0: {
        uint8_t byteValue = static_cast<uint8_t>(aiSize);
        BGSSaveLoadFile_Write(apFile, &byteValue, 1);
        break;
    }
    case 1: {
        uint16_t wordValue = static_cast<uint16_t>(aiSize);
        BGSSaveLoadFile_Write(apFile, &wordValue, 2);
        break;
    }
    case 2:
        BGSSaveLoadFile_Write(apFile, &aiSize, 4);
        break;
    }
}
}   // namespace ns_SaveGameSizeToFile

// @f4 0x140cd9ed0  game/savegame/BGSSaveLoadDefines.cpp:133
// Reasoned: writes a value of 1, 2 or 4 bytes (size code 0, 1, 2).
void SaveGameSizeToBuffer(void* destination, uint32_t value, int32_t sizeCode)
{
    switch (sizeCode)
    {
    case 0:
        *(uint8_t*)destination = (uint8_t)value;
        break;
    case 1:
        *(uint16_t*)destination = (uint16_t)value;
        break;
    case 2:
        *(uint32_t*)destination = value;
        break;
    }
}

// @f4 0x140cd9ef0  game/savegame/BGSSaveLoadDefines.cpp:164
extern "C" void BGSSaveLoadFile_Read(void* self, void* out, uint32_t size);

extern "C" uint32_t LoadGameSizeFromFile(void* self, uint32_t* out, uint32_t type)
{
    switch (type) {
    case 0: {
        uint8_t buf = 0;
        BGSSaveLoadFile_Read(self, &buf, 1);
        *out = buf;
        return 1;
    }
    case 1: {
        uint16_t buf = 0;
        BGSSaveLoadFile_Read(self, &buf, 2);
        *out = buf;
        return 2;
    }
    case 2:
        BGSSaveLoadFile_Read(self, out, 4);
        return 4;
    default:
        return 0;
    }
}

// @f4 0x140cd9f80  game/savegame/BGSSaveLoadDefines.cpp:200
uint32_t LoadGameSizeFromBuffer_char_uint(const void* source, uint32_t* destination, uint32_t size)
{
    switch (size)
    {
    case 2:
        *destination = *static_cast<const uint32_t*>(source);
        return 4;
    case 1:
        *destination = *static_cast<const uint16_t*>(source);
        return 2;
    case 0:
        *destination = *static_cast<const uint8_t*>(source);
        return 1;
    }
    return 0;
}

// @f4 0x140cd9fc0  game/savegame/BGSSaveLoadDefines.cpp:236
// Returns how many bytes a value takes in an encoding with a 2-bit length prefix: 1 below 2^6, 2 below 2^14,
// 4 below 2^30, and 0 when the value does not fit.  src: reasoned name
int GetPackedUIntSize(unsigned int value)
{
    int size = 0;
    if (value < 0x40) {
        size = 1;
    } else if (value < 0x4000) {
        size = 2;
    } else if (value < 0x40000000) {
        size = 4;
    }
    return size;
}

// @f4 0x140cd9ff0  game/savegame/BGSSaveLoadDefines.cpp:253
extern void* str_Variable_sized_value_08X_is_too_large_to;

void SaveGameWarning_char(void* errorContext);

void SaveVariableSizedValueToBuffer(void* out, uint32_t value)
{
    if (value < 0x40)
    {
        *(uint8_t*)out = (uint8_t)(value << 2);
        return;
    }

    if (value < 0x4000)
    {
        *(uint16_t*)out = (uint16_t)((value << 2) | 1);
        return;
    }

    if (value < 0x40000000)
    {
        *(uint32_t*)out = (value << 2) | 2;
        return;
    }

    SaveGameWarning_char(&str_Variable_sized_value_08X_is_too_large_to);
}

// @f4 0x140cda040  game/savegame/BGSSaveLoadDefines.cpp:292
// src: PC_PDB_2019 0x140cda040
unsigned int LoadVariableSizedValueFromBuffer(char* apBuffer, unsigned int& ariVariableValue)
{
    // src: Reasoned names for the decoded payload and the number of bytes it consumed.
    unsigned int bytesRead = 0;
    // Q14: The cursor advances past the tag before each case reads the complete encoded value.
    switch (*apBuffer++ & 3)
    {
    // Q14: The narrow payload is written in its stored width before zero extension.
    case 0:
    {
        bytesRead = sizeof(uint8_t);
        const uint8_t payload = static_cast<uint8_t>(static_cast<uint8_t>(*--apBuffer) >> 2);
        ariVariableValue = 0;
        memcpy(&ariVariableValue, &payload, sizeof(payload));
        ariVariableValue = static_cast<uint8_t>(ariVariableValue);
        break;
    }
    case 1:
    {
        bytesRead = sizeof(uint16_t);
        const uint16_t payload = static_cast<uint16_t>(*reinterpret_cast<const __unaligned uint16_t*>(--apBuffer) >> 2);
        ariVariableValue = 0;
        memcpy(&ariVariableValue, &payload, sizeof(payload));
        ariVariableValue = static_cast<uint16_t>(ariVariableValue);
        break;
    }
    case 2:
        ariVariableValue = *reinterpret_cast<const __unaligned uint32_t*>(--apBuffer) >> 2;
        bytesRead = sizeof(uint32_t);
        break;
    }

    return bytesRead;
}

// @f4 0x140cda090  game/savegame/BGSSaveLoadDefines.cpp:353
namespace ns_SaveGameStringToFile {
class BGSSaveLoadFile;
extern void BGSSaveLoadFile_Write(void* obj, const void* data, uint32_t len);

// src: reasoned from disassembly
void SaveGameStringToFile(BGSSaveLoadFile* apFile, const char* str) {
    uint16_t len = (uint16_t)(str ? strlen(str) : 0);
    BGSSaveLoadFile_Write(apFile, &len, 2);
    if (str) {
        BGSSaveLoadFile_Write(apFile, str, len);
    }
}
}   // namespace ns_SaveGameStringToFile

// @f4 0x140cda100  game/savegame/BGSSaveLoadDefines.cpp:367
// src: symbol map (??4BSFixedString@@QEAAAEAV0@PEBD@Z)
class BSFixedString
{
public:
    BSFixedString& operator=(const char* string) throw();

    const char* data;
};

struct Reader
{
    uint64_t BGSSaveLoadFile_Read(void* buffer, uint32_t size);
};

const void* BSFixedString_QEmptyString();
void BSFixedString_operator_assign(void* dst, const void* src);
void MemoryManager_AutoScrapBuffer_ctor_uint64(char** buffer, uint64_t size, uint32_t alignment);
void MemoryManager_AutoScrapBuffer_dtor(char** buffer);

bool LoadGameStringFromFile(Reader* reader, BSFixedString* out)
{
    uint16_t length = 0;
    bool ok = reader->BGSSaveLoadFile_Read(&length, 2) == 2;
    if (ok)
    {
        if (length != 0)
        {
            uint64_t n = length;
            char* buffer;
            MemoryManager_AutoScrapBuffer_ctor_uint64(&buffer, n + 1, 8);
            char* data = buffer;
            bool read = reader->BGSSaveLoadFile_Read(data, (uint32_t)n) == n;
            if (read)
            {
                data[n] = 0;
                *out = data;
            }
            MemoryManager_AutoScrapBuffer_dtor(&buffer);
            return read;
        }
        BSFixedString_operator_assign(out, BSFixedString_QEmptyString());
    }
    return ok;
}

// @f4 0x140cda1d0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSSaveLoadDefines_lambda_25cde21e_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool BGSSaveLoadDefines_lambda_25cde21e_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BGSSaveLoadDefines_lambda_25cde21e_operator_call

// @f4 0x140cda2a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSSaveLoadDefines_lambda_4888e1e8_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSSaveLoadDefines_lambda_4888e1e8_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSSaveLoadDefines_lambda_4888e1e8_operator_call

// @f4 0x140cda2c0  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool BGSSaveLoadDefines_lambda_4888e1e8_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, apArg);
	return true;
}

// @f4 0x142a9c320  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSaveLoadDefines {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSaveLoadDefines();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSaveLoadDefines()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSaveLoadDefines);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSaveLoadDefines

// @f4 0x142a9c330  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSSaveLoadDefines {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSSaveLoadDefines();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSSaveLoadDefines()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSSaveLoadDefines);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSSaveLoadDefines

// @f4 0x142a9c340  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSSaveLoadDefines {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSSaveLoadDefines();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSSaveLoadDefines()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSSaveLoadDefines);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSSaveLoadDefines

// @f4 0x142bd7ed0
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSaveLoadDefines()
{
}

// @f4 0x142bd7ee0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSSaveLoadDefines {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSSaveLoadDefines()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSSaveLoadDefines

// @f4 0x142bd7ef0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSSaveLoadDefines {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSSaveLoadDefines()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSSaveLoadDefines
