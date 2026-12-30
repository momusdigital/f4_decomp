// Functions of game/misc/SeenData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "Setting.h"
#include <intrin.h>
#include <stdint.h>
#include <string.h>
#include <atomic>
#include <stddef.h>
#include <new>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "MemoryManager.h"

// @f4 0x140d56b70  game/misc/SeenData.cpp:40
namespace ns_SeenData_ctor {
struct SeenData
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned __int64 u20;
};
extern void* SeenData_vftable[];

SeenData* SeenData_ctor(SeenData* apThis)
{
	apThis->pVtable = SeenData_vftable;
	apThis->u8 = 0;
	apThis->u10 = 0;
	apThis->u18 = 0;
	apThis->u20 = 0;
	return apThis;
}
}   // namespace ns_SeenData_ctor

// @f4 0x140d56ba0  game/misc/SeenData.cpp:46
namespace ns_SeenData_dtor {
// The destructor of SeenData: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

// src: RTTI
class SeenData {
public:
    virtual ~SeenData();
};

SeenData::~SeenData()
{
}
}   // namespace ns_SeenData_dtor

// @f4 0x140d56bc0  game/misc/SeenData.cpp:54
struct Bits
{
    uint8_t unknown000[8];
    uint32_t words[1];
};

bool SeenData_IsSeenBitTrue(Bits* object, uint32_t index, uint32_t slot)
{
    uint32_t position = (slot << 4) + index;
    uint32_t word_index = position >> 5;
    uint32_t word = object->words[word_index];
    uint32_t bit = position - (word_index << 5);
    return (word & (1u << bit)) != 0;
}

// @f4 0x140d56bf0  game/misc/SeenData.cpp:64
namespace ns_SeenData_IsSeenBitTrue_2 {
struct SeenData {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t words[1];
    bool IsSeenBitTrue(unsigned int index);
};

bool SeenData::IsSeenBitTrue(unsigned int aiPos)
{
    int wordIndex = (int)((uint32_t)aiPos >> 5);
    int bitIndex = (int)(aiPos - ((uint32_t)wordIndex << 5));

    return (words[wordIndex] & (1 << bitIndex)) != 0;
}
}   // namespace ns_SeenData_IsSeenBitTrue_2

// @f4 0x140d56c20  game/misc/SeenData.cpp:83
namespace ns_SeenData_SetSeenBit {
class SeenData
{
public:
    virtual ~SeenData();
    bool SetSeenBit(unsigned int aiX, unsigned int aiY, bool abVal);

    unsigned int pSeenBits[8];
};

// src: PC_PDB_2019 0x140d56c20
bool SeenData::SetSeenBit(unsigned int aiX, unsigned int aiY, bool abVal)
{
    unsigned int uiIndex = aiX + (aiY << 4);
    unsigned int uiWord = uiIndex / 32;
    unsigned int uiBit = uiIndex - uiWord * 32;
    unsigned int* pBits = &pSeenBits[uiWord];
    bool bWasSet = (*pBits & (1 << uiBit)) != 0;
    if (abVal)
        *pBits |= 1 << uiBit;
    else
        *pBits &= ~(1 << uiBit);
    return bWasSet;
}
}   // namespace ns_SeenData_SetSeenBit

// @f4 0x140d56c70  game/misc/SeenData.cpp:94
namespace ns_SeenData_SetSeenBit_2 {
struct SeenData
{
    char pad00[8];
    uint32_t words[1];      // 0x08

    bool SeenData_SetSeenBit(uint32_t index, bool value);
};

bool SeenData::SeenData_SetSeenBit(uint32_t aiPos, bool abVal)
{
    uint32_t word = aiPos >> 5;
    uint32_t bit = aiPos - (word << 5);
    uint32_t* p = &words[word];
    bool old = (*p & (1 << bit)) != 0;
    if (abVal)
        *p |= 1 << bit;
    else
        *p &= ~(1 << bit);
    return old;
}
}   // namespace ns_SeenData_SetSeenBit_2

// @f4 0x140d56cc0  game/misc/SeenData.cpp:114
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* SeenData_GetBits(UnkObject* self) {
    return &self->unk08;
}

// @f4 0x140d56f90  game/misc/SeenData.cpp:199
namespace ns_SeenData_GetPosForCoord {
// src: PC_PDB_2019 0x140d56f90

extern "C" float SeenData_fPosSize;

class SeenData {
public:
    virtual ~SeenData();
    unsigned int* pSeenBits;

    static void GetPosForCoord(NiPoint3 const& aCoord, bool abInterior, int& aiOutX, int& aiOutY);
};

static __forceinline float FastFloor(float f) {
    float fi = (float)(int)f;
    if (f - fi >= 0.0f)
        return fi;
    return fi - 1.0f;
}
void SeenData::GetPosForCoord(NiPoint3 const& aCoord, bool abInterior, int& aiOutX, int& aiOutY) {
    if (abInterior) {
        int xGrid = ((int)aCoord.x - 2048) & 0xFFFFF000;
        int yGrid = ((int)aCoord.y - 2048) & 0xFFFFF000;
        aiOutX = (int)aCoord.x - xGrid - 2048;
        aiOutX /= (int)SeenData_fPosSize;
        aiOutY = (int)aCoord.y - yGrid - 2048;
        aiOutY /= (int)SeenData_fPosSize;
    } else {
        int xFloor = (int)FastFloor(aCoord.x);
        int yFloor = (int)FastFloor(aCoord.y);
        aiOutX = (int)FastFloor(aCoord.x) - (xFloor & 0xFFFFF000);
        aiOutX /= (int)SeenData_fPosSize;
        aiOutY = (int)FastFloor(aCoord.y) - (yFloor & 0xFFFFF000);
        aiOutY /= (int)SeenData_fPosSize;
    }
}
}   // namespace ns_SeenData_GetPosForCoord

// @f4 0x140d570c0  game/misc/SeenData.cpp:256
namespace ns_SeenData_SaveGame {
class BGSSaveFormBuffer;
// Appends a fixed block of values to the destination array.
void BGSSaveGameBuffer_SaveDataEndian(void* array, const void* src, uint32_t byteCount, uint32_t itemSize, uint32_t arg5);

// src: reasoned name (virtual function slot 1)
struct SeenData {
    void* owner;        // +0x00
    uint32_t values[8]; // +0x08
};

void SeenData_SaveGame(SeenData* self, BGSSaveFormBuffer* apSaveGameBuffer)
{
    BGSSaveGameBuffer_SaveDataEndian(apSaveGameBuffer, self->values, 0x20, 4, 0);
}
}   // namespace ns_SeenData_SaveGame

// @f4 0x140d570f0  game/misc/SeenData.cpp:263
namespace ns_SeenData_LoadGame {
class BGSLoadFormBuffer;
// src: RTTI owner SeenData (virtual function slot 2). The vtable slot carries no
// method name, and the body only forwards to one helper, so no member name is
// asserted here and the address placeholder is kept.

struct SeenData
{
    unsigned char reserved[8];
    unsigned char data[0x20];
};

extern void* BGSLoadGameBuffer_LoadDataEndian(void* source, void* dest, unsigned int size, unsigned int count);

void* SeenData_LoadGame(SeenData* self, BGSLoadFormBuffer* apLoadGameBuffer)
{
    return BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, self->data, 32, 4);
}
}   // namespace ns_SeenData_LoadGame

// @f4 0x140d57110  game/misc/SeenData.cpp:269
// src: PC_PDB_2019 0x140d57110 (class layout from the same build)
class SeenData
{
public:
    SeenData() { memset(unk08, 0, sizeof(unk08)); }
    virtual ~SeenData();

    uint8_t unk08[32];   // 08
};

class IntSeenData : public SeenData
{
public:
    IntSeenData(char acSectionX, char acSectionY);

    char cSectionX;              // 28
    char cSectionY;              // 29
    IntSeenData* pNextSection;   // 30
};

IntSeenData::IntSeenData(char acSectionX, char acSectionY)
    : cSectionX(acSectionX), cSectionY(acSectionY), pNextSection(0)
{
}

// @f4 0x140d57150  game/misc/SeenData.cpp:277
namespace ns_IntSeenData_dtor {
class SeenValue
{
public:
    virtual ~SeenValue() throw();
};

class SeenData
{
public:
    virtual ~SeenData() throw() {}

    char pad08[0x28];
};

class IntSeenData : public SeenData
{
public:
    virtual ~IntSeenData() throw()
    {
        delete value;
    }

    void IntSeenData_dtor();

    SeenValue* value;           // 0x30
};

void IntSeenData::IntSeenData_dtor()
{
    this->IntSeenData::~IntSeenData();
}
}   // namespace ns_IntSeenData_dtor

// @f4 0x140d57190  game/misc/SeenData.cpp:305
namespace ns_IntSeenData_SaveGame {
struct BGSSaveFormBuffer
{
    char pad00[8];
    uint8_t* Buffer;              // 0x08
    uint32_t iBufferSize;          // 0x10
    uint32_t iBufferPosition;              // 0x14
};

int BGSSaveGameBuffer_StartVariableSizedValue(BGSSaveFormBuffer* writer);
void BGSSaveGameBuffer_SaveVariableSizedValue_2(BGSSaveFormBuffer* writer, uint32_t count, int marker);
void BGSSaveGameBuffer_SaveDataEndian(BGSSaveFormBuffer* writer, const void* src, uint32_t elemSize, uint32_t count, int flags);
void BGSSaveGameBuffer_ExpandBuffer(BGSSaveFormBuffer* writer, uint32_t newCapacity);

// src: RTTI (class name; virtual slot 1)
class IntSeenData
{
public:
    virtual ~IntSeenData();
    virtual void SaveGame(BGSSaveFormBuffer* writer);

    char pad08[0x28 - 0x8];
    uint8_t flag28;             // 0x28
    uint8_t flag29;             // 0x29
    char pad2A[0x30 - 0x2A];
    IntSeenData* next;          // 0x30
};

void IntSeenData::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    uint32_t count = 0;
    int marker = BGSSaveGameBuffer_StartVariableSizedValue(apSaveGameBuffer);
    for (IntSeenData* node = this; node; node = node->next)
    {
        uint8_t value = node->flag28;
        uint32_t newSize = apSaveGameBuffer->iBufferPosition + 1;
        if (newSize > apSaveGameBuffer->iBufferSize)
            BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, newSize);
        apSaveGameBuffer->Buffer[apSaveGameBuffer->iBufferPosition] = value;
        apSaveGameBuffer->iBufferPosition = newSize;
        value = node->flag29;
        newSize = apSaveGameBuffer->iBufferPosition + 1;
        if (newSize > apSaveGameBuffer->iBufferSize)
            BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, newSize);
        apSaveGameBuffer->Buffer[apSaveGameBuffer->iBufferPosition] = value;
        apSaveGameBuffer->iBufferPosition = newSize;
        BGSSaveGameBuffer_SaveDataEndian(apSaveGameBuffer, &node->pad08, 0x20, 4, 0);
        ++count;
    }
    BGSSaveGameBuffer_SaveVariableSizedValue_2(apSaveGameBuffer, count, marker);
}
}   // namespace ns_IntSeenData_SaveGame

// @f4 0x140d573f0
namespace ns_IntSeenData_scalar_deleting_dtor {
struct IntSeenData;
struct Object2;

struct IntSeenData
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    Object2* pNextSection; // +0x30
};

struct Object2
{
    virtual void* vf0(int);
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char SeenData_vftable[];
extern unsigned char IntSeenData_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* IntSeenData_scalar_deleting_dtor(IntSeenData* apArg1, int apArg2)
{
    apArg1->m0 = IntSeenData_vftable;
    if (apArg1->pNextSection != 0)
    {
        apArg1->pNextSection->vf0(1);
    }
    apArg1->m0 = SeenData_vftable;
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
}   // namespace ns_IntSeenData_scalar_deleting_dtor

// @f4 0x140d57470
namespace ns_SeenData_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (SeenData, vtable slot 0 is its scalar deleting destructor)
class SeenData
{
public:
	virtual ~SeenData() {}

	void* SeenData_scalar_deleting_dtor(unsigned int flags);
};

void* SeenData::SeenData_scalar_deleting_dtor(unsigned int flags)
{
	this->SeenData::~SeenData();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_SeenData_scalar_deleting_dtor

// @f4 0x142aa3b20  game/misc/SeenData.cpp:33
extern float CELL_WIDTH_FLOAT;
extern float real_3d800000;
extern float SeenData_fPosSize;

void init_SeenData_fPosSize()
{
	SeenData_fPosSize = real_3d800000 * CELL_WIDTH_FLOAT;
}
