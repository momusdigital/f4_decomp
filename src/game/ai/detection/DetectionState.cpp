// Functions of game/ai/detection/DetectionState in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <new>
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include "TESObjectREFR.h"
#include "MagicTarget.h"
#include <math.h>
#include "TESForm.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/BGSLoadFormBuffer.h"
#include "AITimeStamp.h"
#include "shared/DetectionLevels.h"

// @f4 0x140f61e20  game/ai/detection/DetectionState.cpp:18
namespace ns_DetectionState_ctor {
struct DetectionState;

struct DetectionState
{
    void* m0; // +0x0
    int m_uiRefCount; // +0x8
    uint8_t padc[0x4];
    float Last360LOSLocation_x; // +0x10
    float Last360LOSLocation_y; // +0x14
    float Last360LOSLocation_z; // +0x18
    float LastVisibleLocation_x; // +0x1c
    float LastVisibleLocation_y; // +0x20
    float LastVisibleLocation_z; // +0x24
    float LastDetectedLocation_x; // +0x28
    float LastDetectedLocation_y; // +0x2c
    float LastDetectedLocation_z; // +0x30
    float DetectedEventLocation_x; // +0x34
    float DetectedEventLocation_y; // +0x38
    float DetectedEventLocation_z; // +0x3c
    unsigned int fLast360LOSTimeStamp; // +0x40
    unsigned int fLastDetectedTimeStamp; // +0x44
    unsigned int fDetectionRunTimeStamp; // +0x48
    unsigned int DetectionLevel; // +0x4c
    int m50; // +0x50
};


extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
extern int NiRefObject_ms_uiObjects;
extern unsigned char NiRefObject_vftable[];
extern unsigned char DetectionState_vftable[];

DetectionState* DetectionState_ctor(DetectionState* apArg1)
{
    apArg1->m_uiRefCount = 0;
    apArg1->m0 = NiRefObject_vftable;
    _InterlockedIncrement((long*)&NiRefObject_ms_uiObjects);
    apArg1->m0 = DetectionState_vftable;
    apArg1->Last360LOSLocation_x = NiPoint3_ZERO;
    apArg1->Last360LOSLocation_y = NiPoint3_ZERO_y;
    apArg1->Last360LOSLocation_z = NiPoint3_ZERO_z;
    apArg1->LastVisibleLocation_x = NiPoint3_ZERO;
    apArg1->LastVisibleLocation_y = NiPoint3_ZERO_y;
    apArg1->LastVisibleLocation_z = NiPoint3_ZERO_z;
    apArg1->LastDetectedLocation_x = NiPoint3_ZERO;
    apArg1->LastDetectedLocation_y = NiPoint3_ZERO_y;
    apArg1->LastDetectedLocation_z = NiPoint3_ZERO_z;
    apArg1->DetectedEventLocation_x = NiPoint3_ZERO;
    apArg1->DetectedEventLocation_y = NiPoint3_ZERO_y;
    (&apArg1->DetectedEventLocation_z)[0] = NiPoint3_ZERO_z;
    apArg1->fLast360LOSTimeStamp = 0xff7fffff;
    apArg1->fLastDetectedTimeStamp = 0xff7fffff;
    apArg1->fDetectionRunTimeStamp = 0xff7fffff;
    apArg1->DetectionLevel = 0xfc18fc18;
    (&apArg1->m50)[0] &= -0x80;
    return apArg1;
}
}   // namespace ns_DetectionState_ctor

// @f4 0x140f61f10  game/ai/detection/DetectionState.cpp:23
namespace ns_DetectionState_dtor {
struct DetectionState {
    void* m_vt;
};
extern "C" char NiRefObject_vftable;
extern "C" long NiRefObject_ms_uiObjects;
extern "C" long __cdecl _InterlockedDecrement(long volatile*);
void DetectionState_dtor(DetectionState* self) { self->m_vt = &NiRefObject_vftable; _InterlockedDecrement(&NiRefObject_ms_uiObjects); }
}   // namespace ns_DetectionState_dtor

// @f4 0x140f61f30  game/ai/detection/DetectionState.cpp:36
// The default value the game stores into the entry's float slots when it refreshes them.
extern float AITimer_fTimer;

// One registry entry: position triplets for the base/alternate/active/inactive states, three
// float slots, a short pair, and a 7-bit mode field whose high bits are kept across updates.
struct Entry {
    unsigned int pad00[4];      // +0x00
    unsigned int base[3];       // +0x10
    unsigned int alt[3];        // +0x1c
    unsigned int active[3];     // +0x28
    unsigned int inactive[3];   // +0x34
    unsigned int v40;           // +0x40
    unsigned int v44;           // +0x44
    unsigned int v48;           // +0x48
    union {
        int pair;               // +0x4c as a dword
        struct {
            short countLo;      // +0x4c
            short countHi;      // +0x4e
        };
    };
    union {
        unsigned int modeRaw;   // +0x50
        struct {
            unsigned int m_a : 2;   // bits 0-1
            unsigned int m_b : 1;   // bit 2
            unsigned int m_c : 1;   // bit 3
            unsigned int m_d : 3;   // bits 4-6
        };
    };
};

// A 4-byte flagged-float argument: byte 0 is the flag, the dword view carries the value.
union FlaggedFloat {
    bool flag;
    float value;
    unsigned int bits;
};

void DetectionState_SetDetectionData(Entry* self, int aDetectionLevel, unsigned int aeDetectionType, bool abLOS, FlaggedFloat ab360LOS, int aeLOSLocation, const unsigned int* arTargetLocation, const unsigned int* arDetectedLocation, const unsigned int* arVisibleLocation) {
    self->modeRaw &= 0xFFFFFF80u;
    self->pair = aDetectionLevel;
    unsigned int packed = (unsigned int)(ab360LOS.flag & 1) | ((aeLOSLocation & 7) << 1);
    packed = (packed << 1) | (unsigned int)(abLOS & 1);
    packed = (packed << 2) | (aeDetectionType & 3);
    self->modeRaw |= packed;
    if (self->m_c) {
        ab360LOS.value = AITimer_fTimer;
        self->v40 = ab360LOS.bits;
        self->base[0] = arTargetLocation[0];
        self->base[1] = arTargetLocation[1];
        self->base[2] = arTargetLocation[2];
        self->alt[0] = arVisibleLocation[0];
        self->alt[1] = arVisibleLocation[1];
        self->alt[2] = arVisibleLocation[2];
    }
    int m = (self->countLo > self->countHi) ? self->countLo : self->countHi;
    if (m > 0) {
        ab360LOS.value = AITimer_fTimer;
        self->v44 = ab360LOS.bits;
        self->active[0] = arDetectedLocation[0];
        self->active[1] = arDetectedLocation[1];
        self->active[2] = arDetectedLocation[2];
    } else if (m == 0) {
        self->inactive[0] = arDetectedLocation[0];
        self->inactive[1] = arDetectedLocation[1];
        self->inactive[2] = arDetectedLocation[2];
    }
    ab360LOS.value = AITimer_fTimer;
    self->v48 = ab360LOS.bits;
}

// @f4 0x140f62040  game/ai/detection/DetectionState.cpp:65
namespace ns_DetectionState_Clear {
struct DetectionState;

struct DetectionState
{
    uint8_t pad0[0x10];
    float Last360LOSLocation_x;
    float Last360LOSLocation_y;
    float Last360LOSLocation_z;
    float LastVisibleLocation_x;
    float LastVisibleLocation_y;
    float LastVisibleLocation_z;
    float LastDetectedLocation_x;
    float LastDetectedLocation_y;
    float LastDetectedLocation_z;
    float DetectedEventLocation_x;
    float DetectedEventLocation_y;
    float DetectedEventLocation_z;
    int fLast360LOSTimeStamp;
    int fLastDetectedTimeStamp;
    int fDetectionRunTimeStamp;
    unsigned int DetectionLevel;
    int m50;
    void Clear();
};

extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;

void DetectionState::Clear()
{
    float fLast360LOSTimeStamp = -3.4028234663852886e+38f;

    DetectionLevel = 0xfc18fc18;
    (&m50)[0] &= -0x80;

    this->fLast360LOSTimeStamp = *(int*)&fLast360LOSTimeStamp;
    fLast360LOSTimeStamp = -3.4028234663852886e+38f;
    fLastDetectedTimeStamp = *(int*)&fLast360LOSTimeStamp;
    fLast360LOSTimeStamp = -3.4028234663852886e+38f;
    fDetectionRunTimeStamp = *(int*)&fLast360LOSTimeStamp;

    Last360LOSLocation_x = NiPoint3_ZERO;
    Last360LOSLocation_y = NiPoint3_ZERO_y;
    Last360LOSLocation_z = NiPoint3_ZERO_z;
    LastVisibleLocation_x = NiPoint3_ZERO;
    LastVisibleLocation_y = NiPoint3_ZERO_y;
    LastVisibleLocation_z = NiPoint3_ZERO_z;
    LastDetectedLocation_x = NiPoint3_ZERO;
    LastDetectedLocation_y = NiPoint3_ZERO_y;
    LastDetectedLocation_z = NiPoint3_ZERO_z;
    DetectedEventLocation_x = NiPoint3_ZERO;
    DetectedEventLocation_y = NiPoint3_ZERO_y;
    DetectedEventLocation_z = NiPoint3_ZERO_z;
}
}   // namespace ns_DetectionState_Clear

// @f4 0x140f62120  game/ai/detection/DetectionState.cpp:83
struct Params {
	uint8_t unk00[0x10];
	uint32_t unk10;
	uint32_t unk14;
	uint32_t unk18;
	uint32_t unk1c;
	uint32_t unk20;
	uint32_t unk24;
	uint32_t unk28;
	uint32_t unk2c;
	uint32_t unk30;
	uint8_t unk34[0xc];
	uint32_t unk40;
	uint32_t unk44;
	uint32_t unk48;
	uint32_t unk4c;
	uint32_t modeBits : 2;
	uint32_t flagBit2 : 1;
	uint32_t flagBit3 : 1;
	uint32_t levelBits : 3;
	uint32_t unk50High : 25;
};

void DetectionState_Copy(Params* dest, const Params* source)
{
	if (!source)
		return;
	dest->unk4c = source->unk4c;
	dest->modeBits = source->modeBits;
	dest->flagBit2 = (uint8_t)source->flagBit2;
	dest->flagBit3 = (uint8_t)source->flagBit3;
	dest->levelBits = source->levelBits;
	dest->unk40 = source->unk40;
	dest->unk10 = source->unk10;
	dest->unk14 = source->unk14;
	dest->unk18 = source->unk18;
	dest->unk1c = source->unk1c;
	dest->unk20 = source->unk20;
	dest->unk24 = source->unk24;
	dest->unk44 = source->unk44;
	dest->unk28 = source->unk28;
	dest->unk2c = source->unk2c;
	dest->unk30 = source->unk30;
	dest->unk48 = source->unk48;
}

// @f4 0x140f621f0  game/ai/detection/DetectionState.cpp:103
namespace ns_DetectionState_SaveGame {
struct BGSSaveGameBuffer;
void BGSSaveGameBuffer_ExpandBuffer(BGSSaveGameBuffer* buffer, uint32_t requiredSize);

void BGSSaveGameBuffer_SaveData_NiMatrix3(BGSSaveGameBuffer*, const void*, uint32_t, uint32_t);

struct NiPoint3 {
    float x, y, z;
    NiPoint3(const NiPoint3& source) : x(source.x), y(source.y), z(source.z) {}
    NiPoint3& operator=(const NiPoint3& source) {
        x = source.x;
        y = source.y;
        z = source.z;
        return *this;
    }
};

struct BGSSaveGameBuffer {
    void* unknown00;
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;

    template<class T>
    void Write(T value) {
        const uint32_t end = size + sizeof(value);
        if (end > capacity)
            BGSSaveGameBuffer_ExpandBuffer(this, end);
        *reinterpret_cast<T*>(data + size) = value;
        size = end;
    }
    void WriteByte(uint8_t value) { WriteData(&value, sizeof(value)); }
    void WriteData(const void* source, uint32_t length) {
        switch (length) {
        case 1: Write(*static_cast<const uint8_t*>(source)); break;
        case 2: Write(*static_cast<const uint16_t*>(source)); break;
        case 4: Write(*static_cast<const uint32_t*>(source)); break;
        default: BGSSaveGameBuffer_SaveData_NiMatrix3(this, source, length, 0);
        }
    }
};

void DetectionLevels_SaveGame(const DetectionLevels*, BGSSaveGameBuffer&);
void AITimeStamp_SaveGame(const AITimeStamp*, BGSSaveGameBuffer&);
class DetectionState : public NiRefObject {
public:
    NiPoint3 locations[4];
    AITimeStamp times[3];
    DetectionLevels level;
    uint32_t flags;
    void SaveGame(BGSSaveGameBuffer& buffer) const;
};

// src: DetectionState RTTI, caller in ActorKnowledge and the paired level/time serializers.
void DetectionState::SaveGame(BGSSaveGameBuffer& apSaveGameBuffer) const
{
    DetectionLevels_SaveGame(&level, apSaveGameBuffer);
    apSaveGameBuffer.WriteByte((flags >> 2) & 1);
    apSaveGameBuffer.WriteByte((flags >> 3) & 1);
    apSaveGameBuffer.WriteByte((flags >> 4) & 7);
    apSaveGameBuffer.WriteByte(flags & 3);
    apSaveGameBuffer.Write(locations[0]);
    apSaveGameBuffer.Write(locations[1]);
    apSaveGameBuffer.Write(locations[2]);
    apSaveGameBuffer.Write(locations[3]);
    AITimeStamp_SaveGame(&times[0], apSaveGameBuffer);
    AITimeStamp_SaveGame(&times[1], apSaveGameBuffer);
    AITimeStamp_SaveGame(&times[2], apSaveGameBuffer);
}
}   // namespace ns_DetectionState_SaveGame

// @f4 0x140f62420  game/ai/detection/DetectionState.cpp:122
namespace ns_DetectionState_LoadGame {




// src: PC_PDB_2019
class DetectionState : public NiRefObject
{
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    NiPoint3 Last360LOSLocation;            // 10
    NiPoint3 LastVisibleLocation;           // 1c
    NiPoint3 LastDetectedLocation;          // 28
    NiPoint3 DetectedEventLocation;         // 34
    AITimeStamp fLast360LOSTimeStamp;       // 40
    AITimeStamp fLastDetectedTimeStamp;     // 44
    AITimeStamp fDetectionRunTimeStamp;     // 48
    DetectionLevels DetectionLevel;         // 4c
    uint32_t nDetectionType : 2;            // 50
    uint32_t bLOS : 1;
    uint32_t b360LOS : 1;
    uint32_t nLOSLocation : 3;
};

// src: PC_PDB_2019 0x140f62420
void DetectionState::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    DetectionLevel.LoadGame(apLoadGameBuffer);
    {
        uint8_t data;
        apLoadGameBuffer->LoadDataEndian(&data, sizeof(data), sizeof(data));
        bLOS = data;
        apLoadGameBuffer->LoadDataEndian(&data, sizeof(data), sizeof(data));
        b360LOS = data;
        apLoadGameBuffer->LoadDataEndian(&data, sizeof(data), sizeof(data));
        nLOSLocation = data;
        apLoadGameBuffer->LoadDataEndian(&data, sizeof(data), sizeof(data));
        nDetectionType = data;
    }
    apLoadGameBuffer->LoadDataEndian(&Last360LOSLocation, sizeof(NiPoint3), sizeof(float));
    apLoadGameBuffer->LoadDataEndian(&LastVisibleLocation, sizeof(NiPoint3), sizeof(float));
    apLoadGameBuffer->LoadDataEndian(&LastDetectedLocation, sizeof(NiPoint3), sizeof(float));
    apLoadGameBuffer->LoadDataEndian(&DetectedEventLocation, sizeof(NiPoint3), sizeof(float));
    fLast360LOSTimeStamp.LoadGame(apLoadGameBuffer);
    fLastDetectedTimeStamp.LoadGame(apLoadGameBuffer);
    fDetectionRunTimeStamp.LoadGame(apLoadGameBuffer);
}
}   // namespace ns_DetectionState_LoadGame

// @f4 0x140f62560
namespace ns_DetectionState_scalar_deleting_dtor {
extern char NiRefObject_vftable;
extern long NiRefObject_ms_uiObjects;
extern int MemoryManager_Instance_uiinitFence;
extern BSSpinLock MemoryManager_Instance_cbuffer;
extern void MemoryManager_UpdateInitState(BSSpinLock*, int*);
extern void MemoryManager_Deallocate(BSSpinLock*, void*, int);

// Stand-in (Q5 flagged until include/ has the class).
class DetectionState {
public:
    void* vtbl;         // +0x00

    DetectionState* DetectionState_scalar_deleting_dtor(int flags);
};

DetectionState* DetectionState::DetectionState_scalar_deleting_dtor(int flags)
{
    vtbl = &NiRefObject_vftable;
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}
}   // namespace ns_DetectionState_scalar_deleting_dtor
