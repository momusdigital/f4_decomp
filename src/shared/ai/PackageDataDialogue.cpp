// Functions of shared/ai/PackageDataDialogue in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>
#include <new>
#include "TESForm.h"
#include "shared/TESPackageData.h"
#include "types/PackageLocation.h"
#include "types/TESTopic.h"
#include "enums/PDIAL_TRIGGER_TYPE.h"

// @f4 0x140722760  shared/ai/PackageDataDialogue.cpp:43
namespace ns_TESDialoguePackageData_ctor_PackageDataDialogue {
struct TESDialoguePackageData
{
	void** pVtable;
	unsigned int fFov;
	char pad0c[0x4];
	unsigned __int64 ptopic;
	unsigned __int64 pTargetLocation;
	unsigned short u20;
	char pad22[0x2];
	unsigned int fDistanceStartTalking;
	unsigned char bSayTo;
	char pad29[0x3];
	unsigned int eTriggerType;
};
extern void* TESDialoguePackageData_vftable[];

TESDialoguePackageData* TESDialoguePackageData_ctor_PackageDataDialogue(TESDialoguePackageData* apThis)
{
	apThis->fFov = 0x42c80000;
	apThis->pVtable = TESDialoguePackageData_vftable;
	apThis->ptopic = 0;
	apThis->pTargetLocation = 0;
	apThis->u20 = 0;
	apThis->bSayTo = 0;
	apThis->eTriggerType = PDTT_NONE;
	apThis->fDistanceStartTalking = 0;
	return apThis;
}
}   // namespace ns_TESDialoguePackageData_ctor_PackageDataDialogue

// @f4 0x1407227a0  shared/ai/PackageDataDialogue.cpp:56
namespace ns_TESDialoguePackageData_ctor_PACK_DIALOGUE_DATA {
extern void* const TESDialoguePackageData_vftable[];

struct TESDialoguePackageDataSrc
{
    uint32_t unk00;
    uint32_t unk04;
    uint8_t unk08;
    uint8_t unk09;
    uint8_t unk0a;
    uint8_t unk0b;
    uint32_t unk0c;
    uint8_t unk10;
    uint8_t unk11;
    uint8_t unk12;
    uint8_t unk13;
    uint32_t unk14;
};

// src: RTTI
struct TESDialoguePackageData
{
    void* vfptr;
    uint32_t fFov;
    uint32_t unk0c;
    uint64_t ptopic;
    uint64_t pTargetLocation;
    uint8_t bNOHeadtracking;
    uint8_t bDoNotControlTarget;
    uint8_t bSpeakerMoveTalk;
    uint8_t unk23;
    uint32_t fDistanceStartTalking;
    uint8_t bSayTo;
    uint8_t unk29;
    uint8_t unk2a;
    uint8_t unk2b;
    uint32_t eTriggerType;
};

TESDialoguePackageData* TESDialoguePackageData_ctor_PACK_DIALOGUE_DATA(TESDialoguePackageData* self, TESDialoguePackageDataSrc* eDialData)
{
    self->vfptr = (void*)TESDialoguePackageData_vftable;
    self->fFov = eDialData->unk00;
    self->bNOHeadtracking = eDialData->unk08;
    self->ptopic = eDialData->unk04;
    self->fDistanceStartTalking = eDialData->unk0c;
    self->pTargetLocation = 0;
    self->bDoNotControlTarget = eDialData->unk09;
    self->bSayTo = eDialData->unk10;
    self->eTriggerType = eDialData->unk14;
    return self;
}
}   // namespace ns_TESDialoguePackageData_ctor_PACK_DIALOGUE_DATA

// @f4 0x1407227f0  shared/ai/PackageDataDialogue.cpp:70
namespace ns_TESDialoguePackageData_dtor {
extern "C" void* TESDialoguePackageData_vftable;
extern "C" void* TESPackageData_vftable;

struct TESDialoguePackageData {
    void* vtable;
    uint64_t unk08;
    uint64_t ptopic;
    PackageLocation* pTargetLocation;
};

extern "C" void TESDialoguePackageData_dtor(TESDialoguePackageData* self)
{
    self->vtable = &TESDialoguePackageData_vftable;
    void* p = self->pTargetLocation;
    if (p != nullptr) {
        typedef void (*Fn)(void*, int);
        delete reinterpret_cast<PackageLocation*>(p);
    }
    self->vtable = &TESPackageData_vftable;
}
}   // namespace ns_TESDialoguePackageData_dtor

// @f4 0x140722830  shared/ai/PackageDataDialogue.cpp:76
namespace ns_TESDialoguePackageData_Copy {
struct Object;
struct TESDialoguePackageData;
struct PackageLocation;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    void* m18; // +0x18
    unsigned char m20; // +0x20
    unsigned char m21; // +0x21
    uint8_t pad22[0x2];
    int m24; // +0x24
    unsigned char m28; // +0x28
    uint8_t pad29[0x3];
    int m2c; // +0x2c
};

class TESTopic;
struct TESDialoguePackageData
{
    uint8_t pad0[0x8];
    int fFov; // +0x8
    uint8_t padc[0x4];
    void* ptopic; // +0x10
    PackageLocation* pTargetLocation; // +0x18
    unsigned char bNOHeadtracking; // +0x20
    unsigned char bDoNotControlTarget; // +0x21
    uint8_t pad22[0x2];
    int fDistanceStartTalking; // +0x24
    unsigned char bSayTo; // +0x28
    uint8_t pad29[0x3];
    int eTriggerType; // +0x2c
};

struct PackageLocation
{
    virtual void* vf0(int);
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char TESPackageData_RTTI_Type_Descriptor[];
extern unsigned char TESDialoguePackageData_RTTI_Type_Descriptor[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* PackageLocation_ctor(void*);
void* PackageLocation_Copy(void*, void*, int);
void* MemoryManager_Allocate(void*, int, int, int);
void* MemoryManager_UpdateInitState(void*, void*);
Object* RTDynamicCast(void*, int, void*, void*, int);

void TESDialoguePackageData_Copy(TESDialoguePackageData* apArg1, void* apCopy)
{
    Object* result = (Object*)(RTDynamicCast(apCopy, 0, TESPackageData_RTTI_Type_Descriptor, TESDialoguePackageData_RTTI_Type_Descriptor, 0));
    void* value10 = 0;
    if (result != 0)
    {
        apArg1->fFov = result->m8;
        apArg1->fDistanceStartTalking = result->m24;
        apArg1->bNOHeadtracking = result->m20;
        if (apArg1->pTargetLocation != 0)
        {
            apArg1->pTargetLocation->vf0(0 + 1);
            apArg1->pTargetLocation = 0;
        }
        void* value9 = 0;
        if (result->m18 != 0)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            void* result4 = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0 + 0x20, 0, 0);
            void* value7 = 0;
            if (result4 != 0)
            {
                void* result5 = PackageLocation_ctor(result4);
                value7 = result5;
            }
            apArg1->pTargetLocation = (PackageLocation*)value7;
            PackageLocation_Copy(value7, result->m18, 0);
            value9 = value7;
        }
        apArg1->ptopic = result->m10;
        apArg1->bDoNotControlTarget = result->m21;
        apArg1->bSayTo = result->m28;
        apArg1->eTriggerType = result->m2c;
        value10 = value9;
    }
}
}   // namespace ns_TESDialoguePackageData_Copy

// @f4 0x140722a00  shared/ai/PackageDataDialogue.cpp:143
uint64_t TESForm_GetFile(uint64_t, uint32_t);
uint64_t TESForm_AddCompileIndex(uint64_t, uint64_t);
uint64_t TESForm_GetFormByNumericID(uint32_t);
uint64_t RTDynamicCast(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);

extern unsigned char TESTopic_RTTI_Type_Descriptor[];
extern unsigned char TESForm_RTTI_Type_Descriptor[];

uint64_t TESDialoguePackageData_InitItem(uint64_t self, uint64_t apOwner)
{
    uint32_t outputValue1;
    const uint32_t value61 = *reinterpret_cast<const uint32_t*>(self + 0x10);
    outputValue1 = value61;
    const uint64_t callResult251 = TESForm_GetFile(apOwner, (static_cast<uint32_t>(apOwner) | 0xffffffffu));
    TESForm_AddCompileIndex(reinterpret_cast<uintptr_t>(&outputValue1), callResult251);
    const uint32_t value431 = outputValue1;
    const uint64_t callResult471 = TESForm_GetFormByNumericID(value431);
    const uint64_t callResult791 = RTDynamicCast(callResult471, 0, reinterpret_cast<uintptr_t>(TESForm_RTTI_Type_Descriptor), reinterpret_cast<uintptr_t>(TESTopic_RTTI_Type_Descriptor), 0);
    *reinterpret_cast<uint64_t*>(self + 0x10) = callResult791;
    return callResult791;
}

// @f4 0x140722a70  shared/ai/PackageDataDialogue.cpp:245
namespace ns_TESDialoguePackageData_SaveGame {


// src: PC_PDB_2019 (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* form, uint32_t flags);
    void SaveVariableSizedValue(uint32_t value);
    void SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t flags);

    // writes count copies of value; values wider than 16 bytes go through SaveDataEndian
    template <class T>
    __forceinline void Write(const T& value, uint32_t count = 1)
    {
        for (uint32_t i = 0; i < count; ++i) {
            if (sizeof(T) > 16) {
                SaveDataEndian(&value, sizeof(T), sizeof(T), 0);
            } else {
                WriteValue(value);
            }
        }
    }

    // copies one value into the buffer
    template <class T>
    void WriteValue(T value)
    {
        const uint32_t size = m_size + sizeof(T);
        if (size > m_capacity)
            ExpandBuffer(size);
        *(T*)(m_buffer + m_size) = value;
        m_size = size;
    }

protected:
    void ExpandBuffer(uint32_t size);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};


// src: PC_PDB_2019 (BGSSaveFormBuffer)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    uint8_t Header[0x10];   // 18
    TESForm* pForm;         // 28
};

// src: PC_PDB_2019 (PackageLocation)
class PackageLocation
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
};


// src: PC_PDB_2019 (PDIAL_TRIGGER_TYPE)
enum PDIAL_TRIGGER_TYPE
{
};

// src: PC_PDB_2019 (TESDialoguePackageData)
class TESDialoguePackageData : public TESPackageData
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

    float fFov;                         // 08
    TESTopic* ptopic;                   // 10
    PackageLocation* pTargetLocation;   // 18
    bool bNOHeadtracking;               // 20
    bool bDoNotControlTarget;           // 21
    bool bSpeakerMoveTalk;              // 22
    float fDistanceStartTalking;        // 24
    bool bSayTo;                        // 28
    PDIAL_TRIGGER_TYPE eTriggerType;    // 2c
};

// src: PC_PDB_2019 0x140722a70
void TESDialoguePackageData::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    apSaveGameBuffer->Write(fFov);
    apSaveGameBuffer->Write(bNOHeadtracking);
    apSaveGameBuffer->Write(bDoNotControlTarget);
    apSaveGameBuffer->Write(bSpeakerMoveTalk);
    apSaveGameBuffer->Write(fDistanceStartTalking);
    apSaveGameBuffer->Write(bSayTo);
    apSaveGameBuffer->SaveDataEndian(&eTriggerType, 4, 4, 0);
    apSaveGameBuffer->SaveFormID(ptopic, 0);
    bool bhasLocation = pTargetLocation != 0;
    apSaveGameBuffer->Write(bhasLocation);
    if (bhasLocation)
        pTargetLocation->SaveGame(apSaveGameBuffer);
}
}   // namespace ns_TESDialoguePackageData_SaveGame

// @f4 0x140722d70
namespace ns_TESDialoguePackageData_scalar_deleting_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);


class TESPackageData
{
public:
    virtual ~TESPackageData() throw() {}
    void* package;
    void* location;
};

class TESDialoguePackageData : public TESPackageData
{
public:
    virtual __forceinline ~TESDialoguePackageData() throw()
    {
        delete condition;
    }

    TESDialoguePackageData* TESDialoguePackageData_scalar_deleting_dtor(uint32_t flags);
    PackageLocation* condition;
};

TESDialoguePackageData* TESDialoguePackageData::TESDialoguePackageData_scalar_deleting_dtor(uint32_t flags)
{
    this->TESDialoguePackageData::~TESDialoguePackageData();
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }

    return this;
}
}   // namespace ns_TESDialoguePackageData_scalar_deleting_dtor
