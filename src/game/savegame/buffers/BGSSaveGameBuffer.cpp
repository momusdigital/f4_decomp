// Functions of game/savegame/buffers/BGSSaveGameBuffer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiMatrix3.h"
#include <cstring>
#include "TESObjectREFR.h"
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "MemoryManager.h"
#include <cstdint>
#include "shared/BGSSaveLoadManager.h"
#include "shared/BGSSaveLoadBuffer.h"
#include "types/BGSNumericIDIndex.h"
#include "shared/NiQuaternion.h"

// @f4 0x140d098b0  game/savegame/buffers/BGSSaveGameBuffer.cpp:25
namespace ns_BGSSaveGameBuffer_ctor {
extern const void* const BGSSaveGameBuffer_vftable[];

struct BGSSaveGameBuffer
{
    const void* const* dispatch;
    unsigned char* Buffer;
    size_t size;
};

BGSSaveGameBuffer* BGSSaveGameBuffer_ctor(BGSSaveGameBuffer* buffer)
{
    buffer->dispatch = BGSSaveGameBuffer_vftable;
    buffer->Buffer = 0;
    buffer->size = 0;
    return buffer;
}
}   // namespace ns_BGSSaveGameBuffer_ctor

// @f4 0x140d098d0  game/savegame/buffers/BGSSaveGameBuffer.cpp:32
namespace ns_BGSSaveGameBuffer_dtor {
extern int MemoryManager_Instance_uiinitFence;

// src: RTTI (vtable ??_7BGSSaveGameBuffer@@6B@)
struct MemoryManager_x
{
    void MemoryManager_UpdateInitState(int* state) throw();
    void MemoryManager_Deallocate(void* memory, bool aligned) throw();
};
extern MemoryManager_x MemoryManager_Instance_cbuffer;

static inline MemoryManager_x& GetMM()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}
struct SaveBufferStorage
{
    ~SaveBufferStorage() throw()
    {
        char* p = buffer;
        GetMM().MemoryManager_Deallocate(p, false);
        buffer = 0;
    }
    char* buffer;
};
class BGSSaveGameBuffer : public SaveBufferStorage
{
public:
    virtual ~BGSSaveGameBuffer() throw();
};

BGSSaveGameBuffer::~BGSSaveGameBuffer() throw()
{
}
}   // namespace ns_BGSSaveGameBuffer_dtor

// @f4 0x140d09940  game/savegame/buffers/BGSSaveGameBuffer.cpp:39
namespace ns_BGSSaveGameBuffer_GetVersion {
extern void* pSaveLoadManager;
void BGSSaveLoadManager_GetMinorVersion(void*);

void BGSSaveGameBuffer_GetVersion()
{
    BGSSaveLoadManager_GetMinorVersion(pSaveLoadManager);
}
}   // namespace ns_BGSSaveGameBuffer_GetVersion

// @f4 0x140d09960  game/savegame/buffers/BGSSaveGameBuffer.cpp:46
void SaveGameDataToFileFunction(char*, char*, uint32_t);
void BGSSaveLoadFile_Write(char*, char*, uint32_t);
extern char* pSaveLoadManager;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BGSSaveGameBuffer_Save(char* self, char* apFile)
{
    SaveGameDataToFileFunction(apFile, (self + 0x14), 4);
    char* value2 = pSaveLoadManager;
    uint32_t value3 = *reinterpret_cast<uint32_t*>((self + 0x14));
    uint8_t value4 = *((value2 + 0x3C));
    if (value4 != 0) {
        if (value3 != 0) {
            BGSSaveLoadFile_Write(apFile, 0, value3);
        }
        return;
    }
    char* value5 = *reinterpret_cast<char**>((self + 0x8));
    if (value5 != 0) {
        if (value3 != 0) {
            BGSSaveLoadFile_Write(apFile, value5, value3);
        }
    }
}

// @f4 0x140d09a20  game/savegame/buffers/BGSSaveGameBuffer.cpp:118
namespace ns_BGSSaveGameBuffer_SaveFormID {
// src: PC_PDB_2019 0x140d09a20
// Packs a numeric form ID into a 3-byte index and writes it to the buffer.

// Q5: private types the shared headers lack; layouts from the PDB, the data pointer inferred.
class BGSSaveLoadBuffer {
public:
	uint8_t* pData;
};

extern BGSSaveLoadManager* pSaveLoadManager_global;


class BGSSaveGameBuffer {
public:
	void* __vftable;
	BGSSaveLoadBuffer Buffer;
	unsigned int iBufferSize;
	unsigned int iBufferPosition;

	void SaveFormID(unsigned int aiFormID, unsigned int aiUnusuedMetaDataArg);

protected:
	void ExpandBuffer(unsigned int aiNewSize);

private:
	void WriteBytes(const void* apData, unsigned int aiSize, unsigned int aiOffset);
};

inline void BGSSaveGameBuffer::WriteBytes(const void* apData, unsigned int aiSize, unsigned int aiOffset)
{
	unsigned int end = aiOffset + aiSize;
	if (end > iBufferSize) {
		ExpandBuffer(end);
	}
	if (!pSaveLoadManager_global->bSkipWrites) {
		memcpy(Buffer.pData + aiOffset, apData, aiSize);
	}
	if (end > iBufferPosition) {
		iBufferPosition = end;
	}
}

void BGSSaveGameBuffer::SaveFormID(unsigned int aiFormID, unsigned int aiUnusuedMetaDataArg)
{
	BGSNumericIDIndex formIDIndex;
	formIDIndex.cData1 = 0;
	formIDIndex.cData2 = 0;
	formIDIndex.cData3 = 0;
	formIDIndex.SetNumericID(aiFormID);
	WriteBytes(&formIDIndex, 3, iBufferPosition);
}
}   // namespace ns_BGSSaveGameBuffer_SaveFormID

// @f4 0x140d09aa0  game/savegame/buffers/BGSSaveGameBuffer.cpp:126
namespace ns_BGSSaveGameBuffer_SaveFormID_TESForm {
// src: PC_PDB_2019 0x140d09aa0
// Packs a form's numeric ID into a 3-byte index and writes it to the buffer.

// Q5: private types the shared headers lack; layouts from the PDB, the data pointer inferred.
class BGSSaveLoadBuffer {
public:
	uint8_t* pData;
};

extern BGSSaveLoadManager* pSaveLoadManager_global;


class TESForm {
public:
	uint8_t _pad[0x14];
	unsigned int formID;
};

class BGSSaveGameBuffer {
public:
	void* __vftable;
	BGSSaveLoadBuffer Buffer;
	unsigned int iBufferSize;
	unsigned int iBufferPosition;

	void SaveFormID(const TESForm* apForm, unsigned int aiUnusuedMetaDataArg);

protected:
	void ExpandBuffer(unsigned int aiNewSize);

private:
	void WriteBytes(const void* apData, unsigned int aiSize, unsigned int aiOffset);
};

inline void BGSSaveGameBuffer::WriteBytes(const void* apData, unsigned int aiSize, unsigned int aiOffset)
{
	unsigned int end = aiOffset + aiSize;
	if (end > iBufferSize) {
		ExpandBuffer(end);
	}
	if (!pSaveLoadManager_global->bSkipWrites) {
		memcpy(Buffer.pData + aiOffset, apData, aiSize);
	}
	if (end > iBufferPosition) {
		iBufferPosition = end;
	}
}

void BGSSaveGameBuffer::SaveFormID(const TESForm* apForm, unsigned int aiUnusuedMetaDataArg)
{
	unsigned int formID = apForm ? apForm->formID : 0;
	BGSNumericIDIndex formIDIndex;
	formIDIndex.cData1 = 0;
	formIDIndex.cData2 = 0;
	formIDIndex.cData3 = 0;
	formIDIndex.SetNumericID(formID);
	WriteBytes(&formIDIndex, 3, iBufferPosition);
}
}   // namespace ns_BGSSaveGameBuffer_SaveFormID_TESForm

// @f4 0x140d09b30  game/savegame/buffers/BGSSaveGameBuffer.cpp:137
namespace ns_BGSSaveGameBuffer_SaveString {
// src: PC_PDB_2019 0x140d09b30
// Writes a 2-byte length, then the string bytes if the length is non-zero.

// Q5: private types the shared headers lack; layouts from the PDB, the data pointer inferred.
class BGSSaveLoadBuffer {
public:
	uint8_t* pData;
};

extern BGSSaveLoadManager* pSaveLoadManager_global;

class BGSSaveGameBuffer {
public:
	void* __vftable;
	BGSSaveLoadBuffer Buffer;
	unsigned int iBufferSize;
	unsigned int iBufferPosition;

	void SaveString(const char* apString, unsigned int aiUnusuedMetaDataArg);

protected:
	void ExpandBuffer(unsigned int aiNewSize);

private:
	void WriteBytes(const void* apData, unsigned int aiSize, unsigned int aiOffset);
};

inline void BGSSaveGameBuffer::WriteBytes(const void* apData, unsigned int aiSize, unsigned int aiOffset)
{
	unsigned int end = aiOffset + aiSize;
	if (end > iBufferSize) {
		ExpandBuffer(end);
	}
	if (!pSaveLoadManager_global->bSkipWrites) {
		memcpy(Buffer.pData + aiOffset, apData, aiSize);
	}
	if (end > iBufferPosition) {
		iBufferPosition = end;
	}
}

void BGSSaveGameBuffer::SaveString(const char* apString, unsigned int aiUnusuedMetaDataArg)
{
	unsigned short usLength = apString ? static_cast<unsigned short>(strlen(apString)) : 0;
	unsigned short usSavedLength = usLength;
	WriteBytes(&usLength, 2, iBufferPosition);
	if (usSavedLength) {
		unsigned int n = usSavedLength;
		unsigned int pos = iBufferPosition;
		unsigned int end = pos + n;
		if (end > iBufferSize) {
			ExpandBuffer(end);
		}
		if (!pSaveLoadManager_global->bSkipWrites) {
			memcpy(Buffer.pData + pos, apString, n);
		}
		if (end > iBufferPosition) {
			iBufferPosition = end;
		}
	}
}
}   // namespace ns_BGSSaveGameBuffer_SaveString

// @f4 0x140d09c10  game/savegame/buffers/BGSSaveGameBuffer.cpp:218
namespace ns_BGSSaveGameBuffer_StartVariableSizedValue {
// src: PC_PDB_2019 0x140d09c10
// Writes a '#' marker at the current position and returns the prior position.

// Q5: private types the shared headers lack; layouts from the PDB, the data pointer inferred.
class BGSSaveLoadBuffer {
public:
	uint8_t* pData;
};

extern BGSSaveLoadManager* pSaveLoadManager_global;

class BGSSaveGameBuffer {
public:
	void* __vftable;
	BGSSaveLoadBuffer Buffer;
	unsigned int iBufferSize;
	unsigned int iBufferPosition;

	unsigned int StartVariableSizedValue();

protected:
	void ExpandBuffer(unsigned int aiNewSize);

private:
	void WriteBytes(const void* apData, unsigned int aiSize, unsigned int aiOffset);
};

inline void BGSSaveGameBuffer::WriteBytes(const void* apData, unsigned int aiSize, unsigned int aiOffset)
{
	unsigned int end = aiOffset + aiSize;
	if (end > iBufferSize) {
		ExpandBuffer(end);
	}
	if (!pSaveLoadManager_global->bSkipWrites) {
		memcpy(Buffer.pData + aiOffset, apData, aiSize);
	}
	if (end > iBufferPosition) {
		iBufferPosition = end;
	}
}

unsigned int BGSSaveGameBuffer::StartVariableSizedValue()
{
	unsigned int iposition = iBufferPosition;
	char cvalue = 0x23;
	WriteBytes(&cvalue, 1, iBufferPosition);
	return iposition;
}
}   // namespace ns_BGSSaveGameBuffer_StartVariableSizedValue

// @f4 0x140d09c70  game/savegame/buffers/BGSSaveGameBuffer.cpp:230
namespace ns_BGSSaveGameBuffer_SaveVariableSizedValue {
// src: PC_PDB_2019 0x140d09c70
// Writes the value shifted left by 2 with its size class (1, 2 or 4 bytes) in the low 2 bits.

// Q5: private types the shared headers lack; layouts from the PDB, the data pointer inferred.
class BGSSaveLoadBuffer {
public:
	uint8_t* pData;
};

extern BGSSaveLoadManager* pSaveLoadManager_global;
extern const char str_Variable_sized_value_08X_is_too_large_to[];

void SaveGameWarning(const char* apFormat, ...);

class BGSSaveGameBuffer {
public:
	void* __vftable;
	BGSSaveLoadBuffer Buffer;
	unsigned int iBufferSize;
	unsigned int iBufferPosition;

	void SaveVariableSizedValue(unsigned int aiVariableValue);

protected:
	void ExpandBuffer(unsigned int aiNewSize);

private:
	void WriteBytes(const void* apData, unsigned int aiSize, unsigned int aiOffset);
};

inline void BGSSaveGameBuffer::WriteBytes(const void* apData, unsigned int aiSize, unsigned int aiOffset)
{
	unsigned int end = aiOffset + aiSize;
	if (end > iBufferSize) {
		ExpandBuffer(end);
	}
	if (!pSaveLoadManager_global->bSkipWrites) {
		memcpy(Buffer.pData + aiOffset, apData, aiSize);
	}
	if (end > iBufferPosition) {
		iBufferPosition = end;
	}
}

void BGSSaveGameBuffer::SaveVariableSizedValue(unsigned int aiVariableValue)
{
	if (aiVariableValue < 0x40) {
		unsigned char cvalue = static_cast<unsigned char>(aiVariableValue << 2);
		WriteBytes(&cvalue, 1, iBufferPosition);
	} else if (aiVariableValue < 0x4000) {
		unsigned short svalue = static_cast<unsigned short>((aiVariableValue << 2) | 1);
		WriteBytes(&svalue, 2, iBufferPosition);
	} else if (aiVariableValue < 0x40000000) {
		unsigned int ivalue = (aiVariableValue << 2) | 2;
		WriteBytes(&ivalue, 4, iBufferPosition);
	} else {
		SaveGameWarning(str_Variable_sized_value_08X_is_too_large_to, aiVariableValue);
	}
}
}   // namespace ns_BGSSaveGameBuffer_SaveVariableSizedValue

// @f4 0x140d09d80  game/savegame/buffers/BGSSaveGameBuffer.cpp:260
namespace ns_BGSSaveGameBuffer_SaveVariableSizedValue_2 {
// src: PC_PDB_2019 0x140d09d80
// Writes the value shifted left by 2 with its size class at aiPosition, shifting the buffer when the encoding grows.

// Q5: private types the shared headers lack; layouts from the PDB, the data pointer inferred.
class BGSSaveLoadBuffer {
public:
	uint8_t* pData;
};

extern BGSSaveLoadManager* pSaveLoadManager_global;
extern const char str_Variable_sized_value_08X_is_too_large_to[];

void SaveGameWarning(const char* apFormat, ...);

class BGSSaveGameBuffer {
public:
	void* __vftable;
	BGSSaveLoadBuffer Buffer;
	unsigned int iBufferSize;
	unsigned int iBufferPosition;

	void SaveVariableSizedValue(unsigned int aiVariableValue, unsigned int aiPosition);

protected:
	void ExpandBuffer(unsigned int aiNewSize);
	void ShiftBuffer(unsigned int aiPosition, int aiExtraBytes);

private:
	void WriteBytes(const void* apData, unsigned int aiSize, unsigned int aiOffset);
};

inline void BGSSaveGameBuffer::WriteBytes(const void* apData, unsigned int aiSize, unsigned int aiOffset)
{
	unsigned int end = aiOffset + aiSize;
	if (end > iBufferSize) {
		ExpandBuffer(end);
	}
	if (!pSaveLoadManager_global->bSkipWrites) {
		memcpy(Buffer.pData + aiOffset, apData, aiSize);
	}
	if (end > iBufferPosition) {
		iBufferPosition = end;
	}
}

void BGSSaveGameBuffer::SaveVariableSizedValue(unsigned int aiVariableValue, unsigned int aiPosition)
{
	if (aiVariableValue < 0x40) {
		unsigned char cvalue = static_cast<unsigned char>(aiVariableValue << 2);
		WriteBytes(&cvalue, 1, aiPosition);
	} else if (aiVariableValue < 0x4000) {
		ShiftBuffer(aiPosition, 1);
		unsigned short svalue = static_cast<unsigned short>((aiVariableValue << 2) | 1);
		WriteBytes(&svalue, 2, aiPosition);
	} else if (aiVariableValue < 0x40000000) {
		ShiftBuffer(aiPosition, 3);
		unsigned int ivalue = (aiVariableValue << 2) | 2;
		WriteBytes(&ivalue, 4, aiPosition);
	} else {
		SaveGameWarning(str_Variable_sized_value_08X_is_too_large_to, aiVariableValue);
	}
}
}   // namespace ns_BGSSaveGameBuffer_SaveVariableSizedValue_2

// @f4 0x140d09eb0  game/savegame/buffers/BGSSaveGameBuffer.cpp:185
namespace ns_BGSSaveGameBuffer_SaveDataEndian {
struct StreamSettings {
    uint8_t unk00[0x3c];
    bool readOnly;
};

extern StreamSettings* pSaveLoadManager;

struct BGSSaveGameBuffer {
    void BGSSaveGameBuffer_SaveDataEndian(const void* source, uint32_t count);

    uint64_t unk00;
    uint8_t* Buffer;
    uint32_t iBufferSize;
    uint32_t iBufferPosition;
};

void BGSSaveGameBuffer_ExpandBuffer(BGSSaveGameBuffer* buffer, uint32_t capacity);

// Appends count bytes, growing as needed.
void BGSSaveGameBuffer::BGSSaveGameBuffer_SaveDataEndian(const void* apData, uint32_t auiSize) {
    uint32_t offset = iBufferPosition;
    uint32_t end = offset + auiSize;
    if (end > iBufferSize) {
        BGSSaveGameBuffer_ExpandBuffer(this, end);
    }
    if (!pSaveLoadManager->readOnly) {
        memcpy(Buffer + offset, apData, auiSize);
    }
    if (end > iBufferPosition) {
        iBufferPosition = end;
    }
}
}   // namespace ns_BGSSaveGameBuffer_SaveDataEndian

// @f4 0x140d09f30  game/savegame/buffers/BGSSaveGameBuffer.cpp:156
namespace ns_BGSSaveGameBuffer_SaveData_NiMatrix3 {



class BGSSaveGameBuffer {
public:
    virtual ~BGSSaveGameBuffer();

    template <class T>
    void SaveData(T aValue) {
        unsigned int uiNewPosition = iBufferPosition + sizeof(T);
        if (uiNewPosition > iBufferSize) {
            ExpandBuffer(uiNewPosition);
        }
        *reinterpret_cast<T*>(pBuffer + iBufferPosition) = aValue;
        iBufferPosition = uiNewPosition;
    }

    void SaveData(const NiMatrix3* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg);

protected:
    void ExpandBuffer(unsigned int auiNewSize);

    char* pBuffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

// src: PC_PDB_2019 0x140d09f30
void BGSSaveGameBuffer::SaveData(const NiMatrix3* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg) {
    const unsigned int uiCount = auiSize / sizeof(NiMatrix3);
    for (unsigned int i = 0; i < uiCount; ++i) {
        NiQuaternion quat;
        quat.FromRotation(apData[i]);
        SaveData(quat);
    }
}
}   // namespace ns_BGSSaveGameBuffer_SaveData_NiMatrix3

// @f4 0x140d09fd0  game/savegame/buffers/BGSSaveGameBuffer.cpp:172
namespace ns_BGSSaveGameBuffer_SaveData_NiPoint3A {
struct NiPoint4
{
    float x;
    float y;
    float z;
    float w;
};

struct BGSSaveGameBuffer
{
    void* unk00;        // 00
    uint8_t* Buffer;      // 08
    uint32_t iBufferSize;  // 10
    uint32_t iBufferPosition;      // 14

    void BGSSaveGameBuffer_ExpandBuffer(uint32_t required);
    void BGSSaveGameBuffer_SaveData_NiPoint3A(const NiPoint4* points, uint32_t byteCount);
};

// Appends the xyz part of each 16-byte point as a packed 12-byte point.
void BGSSaveGameBuffer::BGSSaveGameBuffer_SaveData_NiPoint3A(const NiPoint4* apData, uint32_t auiSize)
{
    uint32_t count = auiSize >> 4;
    for (uint32_t i = 0; i < count; ++i)
    {
        float x = apData[i].x;
        float y = apData[i].y;
        float z = apData[i].z;
        uint32_t newSize = iBufferPosition + 12;
        if (newSize > iBufferSize)
            BGSSaveGameBuffer_ExpandBuffer(newSize);
        float* out = reinterpret_cast<float*>(Buffer + iBufferPosition);
        out[0] = x;
        out[1] = y;
        out[2] = z;
        iBufferPosition = newSize;
    }
}
}   // namespace ns_BGSSaveGameBuffer_SaveData_NiPoint3A

// @f4 0x140d0a090  game/savegame/buffers/BGSSaveGameBuffer.cpp:75
namespace ns_BGSSaveGameBuffer_SaveDataToBuffer {
extern "C" void* memcpy_2(void* dst, const void* src, size_t size);
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t count);
extern "C" uint8_t* pSaveLoadManager;

struct BGSSaveGameBuffer {
    uint8_t unk00[8];
    void* Buffer;
    uint32_t iBufferSize;
    uint32_t iBufferPosition;
};

extern "C" void BGSSaveGameBuffer_SaveDataToBuffer(BGSSaveGameBuffer* self, const void* apData, uint32_t aiSize, uint32_t aiPosition)
{
    uint32_t total = aiSize + aiPosition;
    if (total > self->iBufferSize) {
        BGSSaveGameBuffer_ExpandBuffer(self, total);
    }
    if (pSaveLoadManager[0x3c] == 0) {
        memcpy_2(static_cast<uint8_t*>(self->Buffer) + aiPosition, apData, aiSize);
    }
    if (total > self->iBufferPosition) {
        self->iBufferPosition = total;
    }
}
}   // namespace ns_BGSSaveGameBuffer_SaveDataToBuffer

// @f4 0x140d0a220  game/savegame/buffers/BGSSaveGameBuffer.cpp:332
namespace ns_BGSSaveGameBuffer_ShiftBuffer {

class BGSSaveGameBuffer
{
public:
    void* vtable;
    BGSSaveLoadBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;

protected:
    void ExpandBuffer(unsigned int aiNewSize);
    void ShiftBuffer(unsigned int aiPosition, int aiAmount);
};

struct BGSSaveGameFlagData
{
    unsigned char pad00[0x3c];
    unsigned char flag3c;
};

extern BGSSaveGameFlagData* pSaveLoadManager;

extern "C" __declspec(dllimport) int __cdecl memmove_s(void* dest, size_t destSize, const void* src, size_t count);

// src: PC_PDB_2019 0x140d0a220
void BGSSaveGameBuffer::ShiftBuffer(unsigned int aiPosition, int aiAmount)
{
    int newBufferSize = static_cast<int>(iBufferPosition) + aiAmount;
    if (newBufferSize > 0)
    {
        ExpandBuffer(static_cast<unsigned int>(newBufferSize));
        if (pSaveLoadManager->flag3c == 0)
        {
            BGSSaveLoadBuffer block = Buffer;
            memmove_s(block.pBuffer + aiPosition + aiAmount, iBufferSize - aiPosition - aiAmount, block.pBuffer + aiPosition, iBufferPosition - aiPosition);
        }
        iBufferPosition = static_cast<unsigned int>(newBufferSize);
    }
}
}   // namespace ns_BGSSaveGameBuffer_ShiftBuffer

// @f4 0x140d0a2a0
namespace ns_BGSSaveGameBuffer_scalar_deleting_dtor {
// src: PC_PDB_2019 0x140d0a2a0
// Game/SaveGame/Buffers/BGSSaveGameBuffer.cpp

class MemoryManager
{
public:
    static MemoryManager& GetSingleton();
    void Deallocate(void* pvMem, bool bAligned);

protected:
    static void UpdateInitState(char* pcInstance, unsigned int* puiState);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

// The heap block behind a save-game buffer; it frees the block when destroyed.
class BGSSaveLoadBuffer
{
public:
    static void Free(void* pvMem) { MemoryManager::GetSingleton().Deallocate(pvMem, false); }

    ~BGSSaveLoadBuffer()
    {
        Free(pBuffer);
        pBuffer = 0;
    }

    char* pBuffer;
};

class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer() {}

    BGSSaveLoadBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

// BGSSaveGameBuffer::`scalar deleting destructor'
void* BGSSaveGameBuffer_scalar_deleting_dtor(BGSSaveGameBuffer* p, unsigned int uiFlags)
{
    p->BGSSaveGameBuffer::~BGSSaveGameBuffer();
    if (uiFlags & 1)
        MemoryManager::GetSingleton().Deallocate(p, false);
    return p;
}
}   // namespace ns_BGSSaveGameBuffer_scalar_deleting_dtor

// @f4 0x140d0a340  game/savegame/buffers/BGSSaveGameBuffer.h:118
namespace ns_BGSSaveGameBuffer_GetActor {
class BGSSaveGameBuffer;

int BGSSaveGameBuffer_GetActor(const BGSSaveGameBuffer*)
{
    return 0;
}
}   // namespace ns_BGSSaveGameBuffer_GetActor

// @f4 0x140d0a350  game/savegame/buffers/BGSSaveGameBuffer.h:116
class BGSSaveGameBuffer;

int BGSSaveGameBuffer_GetForm(const BGSSaveGameBuffer*)
{
    return 0;
}

// @f4 0x140d0a360  game/savegame/buffers/BGSSaveGameBuffer.h:117
namespace ns_BGSSaveGameBuffer_GetReference {
class BGSSaveGameBuffer;

int BGSSaveGameBuffer_GetReference(const BGSSaveGameBuffer*)
{
    return 0;
}
}   // namespace ns_BGSSaveGameBuffer_GetReference
