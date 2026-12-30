// Functions of shared/ai/PackageDataUseItem in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <new>
#include <intrin.h>
#include <stdint.h>
#include <stddef.h>
#include "shared/TESPackageData.h"
#include "TESForm.h"
#include "types/PackageLocation.h"

// @f4 0x140723c20  shared/ai/PackageDataUseItem.cpp:30
extern void* TESUseItemPackageData_vftable[];

void** TESUseItemPackageData_ctor(void** apThis)
{
	apThis[1] = 0;
	*apThis = TESUseItemPackageData_vftable;
	return apThis;
}

// @f4 0x140723c80  shared/ai/PackageDataUseItem.cpp:41
namespace ns_TESUseItemPackageData_Copy {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

PackageLocation* PackageLocation_ctor(void* memory);
void PackageLocation_Copy(PackageLocation* location, PackageLocation* source, int32_t flags);

class TESUseItemPackageData : public TESPackageData {
public:
    PackageLocation* location;
    void Copy(TESPackageData* source);
};

inline void* AllocatePackageLocation()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, false);
}

void TESUseItemPackageData::Copy(TESPackageData* apCopy)
{
    TESUseItemPackageData* useItem = dynamic_cast<TESUseItemPackageData*>(apCopy);
    if (useItem) {
        if (location) {
            delete location;
            location = 0;
        }
        if (useItem->location) {
            void* memory = AllocatePackageLocation();
            location = memory ? PackageLocation_ctor(memory) : 0;
            PackageLocation_Copy(location, useItem->location, 0);
        }
    }
}
}   // namespace ns_TESUseItemPackageData_Copy

// @f4 0x140723d50  shared/ai/PackageDataUseItem.cpp:60
namespace ns_TESUseItemPackageData_Compare {
// src: New Vegas reference; FO4 target uses its address-specific name.
class AF50Location
{
  public:
    bool PackageLocation_Compare(AF50Location* pkOther);
};

class TESUseItemPackageData : public TESPackageData
{
  public:
    virtual ~TESUseItemPackageData();
    bool Compare(TESPackageData* pkOtherData);

    AF50Location* m_pkLocation;
};

bool TESUseItemPackageData::Compare(TESPackageData* apCompare)
{
    TESUseItemPackageData* pkOther = dynamic_cast<TESUseItemPackageData*>(apCompare);
    if (!pkOther)
        return true;

    if (m_pkLocation)
    {
        if (m_pkLocation->PackageLocation_Compare(pkOther->m_pkLocation))
            return true;
    }
    else if (pkOther->m_pkLocation)
    {
        return true;
    }
    return false;
}
}   // namespace ns_TESUseItemPackageData_Compare

// @f4 0x140723dc0  shared/ai/PackageDataUseItem.cpp:80
// src: RTTI .?AVTESUseItemPackageData@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class TESUseItemPackageData {
public:
    virtual void InitItem();  // vtable slot 3
};

// Does nothing in this class.
void TESUseItemPackageData::InitItem()
{
}

// @f4 0x140723dd0  shared/ai/PackageDataUseItem.cpp:119
namespace ns_TESUseItemPackageData_SaveGame {

class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();
    void SaveDataEndian(const void* apData, unsigned auiLength, unsigned auiSize, unsigned auiVersion);
    void SaveData(const bool* apValues, unsigned auiLength, unsigned auiVersion)
    {
        if (auiLength == 1) {
            bool bValue = *apValues;
            unsigned uiEnd = uiPosition + 1;
            if (uiEnd > uiCapacity)
                ExpandBuffer(uiEnd);
            pBuffer[uiPosition] = bValue;
            uiPosition = uiEnd;
        } else {
            SaveDataEndian(apValues, auiLength, 1, auiVersion);
        }
    }

protected:
    void ExpandBuffer(unsigned auiSize);
    // Field names inferred from the buffer operations.
    unsigned char* pBuffer;
    unsigned uiCapacity;
    unsigned uiPosition;
};

class BGSSaveFormBuffer : public BGSSaveGameBuffer {};

class PackageLocation
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
};


class TESUseItemPackageData : public TESPackageData
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

    PackageLocation* pSearchLocation;
};

// src: PC_PDB_2019 0x140723dd0
void TESUseItemPackageData::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    bool bhasLocation = pSearchLocation != 0;
    apSaveGameBuffer->SaveData(&bhasLocation, 1, 0);
    if (bhasLocation)
        pSearchLocation->SaveGame(apSaveGameBuffer);
}
}   // namespace ns_TESUseItemPackageData_SaveGame

// @f4 0x140723e50  shared/ai/PackageDataUseItem.cpp:129
namespace ns_TESUseItemPackageData_LoadGame {
struct Local18;
struct TESUseItemPackageData;

struct Local18
{
	unsigned char u0;
	char pad01[0x7];
};

struct TESUseItemPackageData
{
	char pad00[0x8];
	unsigned __int64 pSearchLocation;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
unsigned __int64 BGSLoadGameBuffer_LoadDataEndian(unsigned __int64, void*, unsigned int, unsigned int);
void MemoryManager_UpdateInitState(void*, void*);
unsigned __int64 PackageLocation_ctor(unsigned __int64);
unsigned __int64 PackageLocation_LoadGame(unsigned __int64, unsigned __int64);

void TESUseItemPackageData_LoadGame(TESUseItemPackageData* apThis, unsigned __int64 apLoadGameBuffer)
{
	Local18 bhasLocation;
	bhasLocation.u0 = 0;
	unsigned __int64 loadDataEndian = BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &bhasLocation, 1, 1);
	unsigned __int64 v1;
	v1 = loadDataEndian;
	if (bhasLocation.u0)
	{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	unsigned __int64 r2 = (unsigned __int64)MemoryManager_Instance_cbuffer.Allocate(0x20, 0, false);
	unsigned __int64 v0;
	v0 = r2;
	if (r2)
	{
	unsigned __int64 r3 = PackageLocation_ctor(r2);
	v0 = r3;
	}
	apThis->pSearchLocation = v0;
	unsigned __int64 loadGame = PackageLocation_LoadGame(v0, apLoadGameBuffer);
	v1 = loadGame;
	}
}
}   // namespace ns_TESUseItemPackageData_LoadGame

// @f4 0x140723ee0
namespace ns_TESUseItemPackageData_scalar_deleting_dtor {
struct TESUseItemPackageData;
struct PackageLocation;

struct TESUseItemPackageData
{
    void* m0; // +0x0
    PackageLocation* pSearchLocation; // +0x8
};

struct PackageLocation
{
    virtual void* vf0(int);
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char TESPackageData_vftable[];
extern unsigned char TESUseItemPackageData_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* TESUseItemPackageData_scalar_deleting_dtor(TESUseItemPackageData* apArg1, int apArg2)
{
    apArg1->m0 = TESUseItemPackageData_vftable;
    if (apArg1->pSearchLocation != 0)
    {
        apArg1->pSearchLocation->vf0(1);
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
}   // namespace ns_TESUseItemPackageData_scalar_deleting_dtor
