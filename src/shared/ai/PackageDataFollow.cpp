// Functions of shared/ai/PackageDataFollow in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <new>
#include <intrin.h>
#include <stdint.h>
#include <stddef.h>
#include "shared/BGSSaveLoadBuffer.h"
#include "shared/TESPackageData.h"

// @f4 0x140723500  shared/ai/PackageDataFollow.cpp:37
namespace ns_TESFollowPackageData_ctor_PackageDataFollow {
struct TESFollowPackageData
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned int u10;
};
extern void* TESFollowPackageData_vftable[];

TESFollowPackageData* TESFollowPackageData_ctor_PackageDataFollow(TESFollowPackageData* apThis)
{
	apThis->pVtable = TESFollowPackageData_vftable;
	apThis->u8 = 0;
	apThis->u10 = 0;
	return apThis;
}
}   // namespace ns_TESFollowPackageData_ctor_PackageDataFollow

// @f4 0x140723520  shared/ai/PackageDataFollow.cpp:43
namespace ns_TESFollowPackageData_ctor_PACK_FOLLOW_DATA {
class TESFollowPackageData {
public:
    TESFollowPackageData(float v)
    {
        value = v;
        pStartLocation = 0;
    }
    virtual void Reset() {}
    uint64_t pStartLocation;
    float value;
};

TESFollowPackageData* TESFollowPackageData_ctor_PACK_FOLLOW_DATA(TESFollowPackageData* rcx, int32_t eFolData)
{
    __assume(rcx != 0);
    float v = *(float*)&eFolData;
    new (rcx) TESFollowPackageData(v);
    return rcx;
}
}   // namespace ns_TESFollowPackageData_ctor_PACK_FOLLOW_DATA

// @f4 0x140723590  shared/ai/PackageDataFollow.cpp:56
namespace ns_TESFollowPackageData_Copy {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

inline MemoryManager* GetMemoryManager() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

class PackageTarget {
public:
    virtual ~PackageTarget();

    PackageTarget* PackageLocation_ctor();
    void PackageLocation_Copy(PackageTarget* source, bool flag);
};

class TESFollowPackageData : public TESPackageData {
public:
    void Copy(TESPackageData* other);

    PackageTarget* target;
    uint32_t distance;
};

// Copies another follow package's data.
void TESFollowPackageData::Copy(TESPackageData* apCopy) {
    TESFollowPackageData* source = dynamic_cast<TESFollowPackageData*>(apCopy);
    if (source) {
        distance = source->distance;
        if (target) {
            delete target;
            target = 0;
        }
        if (source->target) {
            void* memory = GetMemoryManager()->Allocate(0x20, 0, false);
            target = memory ? static_cast<PackageTarget*>(memory)->PackageLocation_ctor() : 0;
            target->PackageLocation_Copy(source->target, false);
        }
    }
}
}   // namespace ns_TESFollowPackageData_Copy

// @f4 0x1407236e0  shared/ai/PackageDataFollow.cpp:99
// src: RTTI .?AVTESFollowPackageData@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class TESFollowPackageData {
public:
    virtual void InitItem();  // vtable slot 3
};

// Does nothing in this class.
void TESFollowPackageData::InitItem()
{
}

// @f4 0x1407236f0  shared/ai/PackageDataFollow.cpp:147
namespace ns_TESFollowPackageData_SaveGame {
// src: PC_PDB_2019 0x1407236f0 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts, the save helpers' layering)

// src: PDB 1.10.155 (members, the virtual destructor, SaveDataEndian, ExpandBuffer, the SaveData overloads used here
// and SaveSimpleData, with their parameters); SaveData writes a value of its own size directly and hands any other
// size to SaveDataEndian, and SaveSimpleData grows the buffer when needed, as the game's own copies of them do
// (SaveData for float 0x1400088c0 and for bool 0x140006c00)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiElementSize,
                        unsigned int aiUnusuedMetaDataArg);

    void SaveData(const float* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(float))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(float), aiUnusuedMetaDataArg);
    }

    void SaveData(const bool* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(bool))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(bool), aiUnusuedMetaDataArg);
    }

    template <class T>
    void SaveSimpleData(T aData)
    {
        unsigned int newPosition = iBufferPosition + sizeof(T);
        if (newPosition > iBufferSize)
            ExpandBuffer(newPosition);
        *reinterpret_cast<T*>(Buffer.pBuffer + iBufferPosition) = aData;
        iBufferPosition = newPosition;
    }

protected:
    void ExpandBuffer(unsigned int);

    BGSSaveLoadBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
};

// src: PDB 1.10.155 (SaveGame)
class PackageLocation
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
};


// src: PDB 1.10.155 (base, members, SaveGame)
class TESFollowPackageData : public TESPackageData
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

private:
    PackageLocation* pStartLocation;
    float fTriggerRadius;
};

// Saves the trigger radius, whether there is a start location and, if there is, the location. The metadata
// argument is unused by these writes and the game's code shows no value for it: written 0.
void TESFollowPackageData::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    apSaveGameBuffer->SaveData(&fTriggerRadius, sizeof(fTriggerRadius), 0);
    bool bhasLocation = pStartLocation != 0;
    apSaveGameBuffer->SaveData(&bhasLocation, sizeof(bhasLocation), 0);
    if (bhasLocation)
        pStartLocation->SaveGame(apSaveGameBuffer);
}
}   // namespace ns_TESFollowPackageData_SaveGame

// @f4 0x1407237a0  shared/ai/PackageDataFollow.cpp:158
namespace ns_TESFollowPackageData_LoadGame {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

inline MemoryManager* GetMemoryManager() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct SaveStream;
void BGSLoadGameBuffer_LoadDataEndian(SaveStream* stream, void* buffer, uint32_t size, uint32_t count);

struct LoadedData;
LoadedData* PackageLocation_ctor(void* memory);
void PackageLocation_LoadGame(LoadedData* data, SaveStream* stream);

struct TESFollowPackageData {
    void TESFollowPackageData_LoadGame(SaveStream* stream);

    uint64_t unk00;
    LoadedData* pStartLocation;
    uint32_t fTriggerRadius;
};

// Loads the value and, when present, the attached data.
void TESFollowPackageData::TESFollowPackageData_LoadGame(SaveStream* apLoadGameBuffer) {
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &fTriggerRadius, 4, 4);
    bool bhasLocation = false;
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &bhasLocation, 1, 1);
    if (bhasLocation) {
        void* memory = GetMemoryManager()->Allocate(0x20, 0, false);
        LoadedData* loaded = memory ? PackageLocation_ctor(memory) : 0;
        pStartLocation = loaded;
        PackageLocation_LoadGame(loaded, apLoadGameBuffer);
    }
}
}   // namespace ns_TESFollowPackageData_LoadGame

// @f4 0x140723840
namespace ns_TESFollowPackageData_scalar_deleting_dtor {
struct TESFollowPackageData;
struct PackageLocation;

struct TESFollowPackageData
{
    void* m0; // +0x0
    PackageLocation* pStartLocation; // +0x8
};

struct PackageLocation
{
    virtual void* vf0(int);
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char TESPackageData_vftable[];
extern unsigned char TESFollowPackageData_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* TESFollowPackageData_scalar_deleting_dtor(TESFollowPackageData* apArg1, int apArg2)
{
    apArg1->m0 = TESFollowPackageData_vftable;
    if (apArg1->pStartLocation != 0)
    {
        apArg1->pStartLocation->vf0(1);
    }
    apArg1->m0 = TESPackageData_vftable;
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
}   // namespace ns_TESFollowPackageData_scalar_deleting_dtor
