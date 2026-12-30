// Functions of shared/ai/PackageDataAmbush in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <stddef.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include "shared/TESPackageData.h"
#include "TESForm.h"
#include "types/PackageLocation.h"

// @f4 0x14071fa20  shared/ai/PackageDataAmbush.cpp:30
extern void* TESAmbushPackageData_vftable[];

void** TESAmbushPackageData_ctor(void** apThis)
{
	apThis[1] = 0;
	*apThis = TESAmbushPackageData_vftable;
	return apThis;
}

// @f4 0x14071fa80  shared/ai/PackageDataAmbush.cpp:41
namespace ns_TESAmbushPackageData_Copy {
struct TESAmbushPackageData;
struct PackageLocation;
struct Object3;

struct TESAmbushPackageData
{
    uint8_t pad0[0x8];
    PackageLocation* m8; // +0x8
};

struct PackageLocation
{
    virtual void* vf0(int);
};

struct Object3
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char TESPackageData_RTTI_Type_Descriptor[];
extern unsigned char TESAmbushPackageData_RTTI_Type_Descriptor[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* PackageLocation_ctor(void*);
void* PackageLocation_Copy(void*, void*, int);
void* MemoryManager_Allocate(void*, int, int, int);
void* MemoryManager_UpdateInitState(void*, void*);
Object3* RTDynamicCast(void*, int, void*, void*, int);

void TESAmbushPackageData_Copy(TESAmbushPackageData* apArg1, void* apCopy)
{
    Object3* result = (Object3*)(RTDynamicCast(apCopy, 0, TESPackageData_RTTI_Type_Descriptor, TESAmbushPackageData_RTTI_Type_Descriptor, 0));
    void* value9 = 0;
    if (result != 0)
    {
        if (apArg1->m8 != 0)
        {
            apArg1->m8->vf0(0 + 1);
            apArg1->m8 = 0;
        }
        void* value8 = 0;
        if (result->m8 != 0)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            void* result4 = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0 + 0x20, 0, 0);
            void* value6 = 0;
            if (result4 != 0)
            {
                void* result5 = PackageLocation_ctor(result4);
                value6 = result5;
            }
            apArg1->m8 = (PackageLocation*)value6;
            PackageLocation_Copy(value6, result->m8, 0);
            value8 = value6;
        }
        value9 = value8;
    }
}
}   // namespace ns_TESAmbushPackageData_Copy

// @f4 0x14071fb50  shared/ai/PackageDataAmbush.cpp:60
namespace ns_TESAmbushPackageData_Compare {
// Compares this ambush package data with another package data: they differ when the other is not ambush data, when
// only one has data at +8, or when PackageLocation_Compare says the two differ.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).

// Private stand-ins until include/ has the types.

// The object at +8 of an ambush package data (its type is not named by an allowed source)
class AmbushPackageData008
{
public:
    bool PackageLocation_Compare(const AmbushPackageData008* other) const;   // whether the two differ
};

// src: RTTI (TESAmbushPackageData; TESPackageData first); its field is named by its offset
class TESAmbushPackageData : public TESPackageData
{
public:
    bool Compare(TESPackageData* other);   // TESPackageData slot 02 of the symbol map's TESAmbushPackageData vtable

    AmbushPackageData008* pAmbushLocation;   // 08
};

bool TESAmbushPackageData::Compare(TESPackageData* apCompare)
{
    TESAmbushPackageData* ambush = dynamic_cast<TESAmbushPackageData*>(apCompare);
    if (!ambush)
        return true;
    if (pAmbushLocation)
    {
        if (pAmbushLocation->PackageLocation_Compare(ambush->pAmbushLocation))
            return true;
    }
    else if (ambush->pAmbushLocation)
    {
        return true;
    }
    return false;
}
}   // namespace ns_TESAmbushPackageData_Compare

// @f4 0x14071fbc0  shared/ai/PackageDataAmbush.cpp:80
// src: RTTI .?AVTESAmbushPackageData@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class TESAmbushPackageData {
public:
    virtual void InitItem();  // vtable slot 3
};

// Does nothing in this class.
void TESAmbushPackageData::InitItem()
{
}

// @f4 0x14071fbd0  shared/ai/PackageDataAmbush.cpp:119
namespace ns_TESAmbushPackageData_SaveGame {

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


class TESAmbushPackageData : public TESPackageData
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

    PackageLocation* pAmbushLocation;
};

// src: PC_PDB_2019 0x14071fbd0
void TESAmbushPackageData::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    bool bhasLocation = pAmbushLocation != 0;
    apSaveGameBuffer->SaveData(&bhasLocation, 1, 0);
    if (bhasLocation)
        pAmbushLocation->SaveGame(apSaveGameBuffer);
}
}   // namespace ns_TESAmbushPackageData_SaveGame

// @f4 0x14071fc50  shared/ai/PackageDataAmbush.cpp:129
namespace ns_TESAmbushPackageData_LoadGame {
class BGSLoadFormBuffer;
extern "C" void BGSLoadGameBuffer_LoadDataEndian(void* source, void* destination, uint32_t size, uint32_t count);
extern "C" void* PackageLocation_ctor(void* object);
extern "C" void PackageLocation_LoadGame(void* object, void* source);
extern "C" void MemoryManager_UpdateInitState(void* manager, void* state);

extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer[];

// The object receiving the new element.  src: reasoned name
class PackageLocation;
struct TESAmbushPackageData
{
    uint8_t m_auGap00[8];
    void* pAmbushLocation;  // 0x08
};

// src: reasoned name — creates the element when the source byte is set.
void TESAmbushPackageData_LoadGame(TESAmbushPackageData* self, BGSLoadFormBuffer* apLoadGameBuffer)
{
    uint8_t bhasLocation = 0;
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &bhasLocation, 1, 1);

    if (bhasLocation == 0)
        return;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* object = ((MemoryManager*)MemoryManager_Instance_cbuffer)->Allocate(0x20, 0, false);
    if (object)
        object = PackageLocation_ctor(object);

    self->pAmbushLocation = object;
    PackageLocation_LoadGame(object, apLoadGameBuffer);
}
}   // namespace ns_TESAmbushPackageData_LoadGame

// @f4 0x14071fd00
namespace ns_TESAmbushPackageData_scalar_deleting_dtor {

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}


// Base of package data blocks.
class TESPackageData
{
public:
    virtual ~TESPackageData() {}
};

// Ambush package data; owns one data object.
class TESAmbushPackageData : public TESPackageData
{
public:
    ~TESAmbushPackageData() throw() { delete data; }

    TESAmbushPackageData* TESAmbushPackageData_scalar_deleting_dtor(uint32_t flags);

    PackageLocation* data;  // 0x08
};

// Deleting destructor: destroys the object and frees it when asked to.
TESAmbushPackageData* TESAmbushPackageData::TESAmbushPackageData_scalar_deleting_dtor(uint32_t flags)
{
    this->TESAmbushPackageData::~TESAmbushPackageData();
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace ns_TESAmbushPackageData_scalar_deleting_dtor

// @f4 0x14071fd80
namespace ns_TESPackageData_scalar_deleting_dtor {

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

// Base of package data blocks.
class TESPackageData
{
public:
    virtual ~TESPackageData() {}

    TESPackageData* TESPackageData_scalar_deleting_dtor(uint32_t flags);
};

// Deleting destructor: destroys the object and frees it when asked to.
TESPackageData* TESPackageData::TESPackageData_scalar_deleting_dtor(uint32_t flags)
{
    this->TESPackageData::~TESPackageData();
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace ns_TESPackageData_scalar_deleting_dtor

// @f4 0x14071fdd0  shared/ai/packagedata.h:42
class TESPackageData;

bool TESPackageData_Compare(const TESPackageData*)
{
    return true;
}

// @f4 0x14071fde0  shared/ai/packagedata.h:41
// Does nothing (an empty override or callback).
void TESPackageData_Copy()
{
}

// @f4 0x14071fdf0  shared/ai/packagedata.h:44
// Does nothing (an empty override or callback).
void TESPackageData_InitItem()
{
}

// @f4 0x14071fe00  shared/ai/packagedata.h:54
namespace ns_TESPackageData_LoadGame {
// src: RTTI .?AVTESPackageData@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class TESPackageData {
public:
    virtual void SaveGame();  // vtable slot 4
    virtual void LoadGame();  // vtable slot 5
};

// Does nothing in this class.
void TESPackageData::LoadGame()
{
}
}   // namespace ns_TESPackageData_LoadGame

// @f4 0x14071fe10  shared/ai/packagedata.h:53
namespace ns_TESPackageData_SaveGame {
// src: RTTI .?AVTESPackageData@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class TESPackageData {
public:
    virtual void SaveGame();  // vtable slot 4
    virtual void LoadGame();  // vtable slot 5
};

// Does nothing in this class.
void TESPackageData::SaveGame()
{
}
}   // namespace ns_TESPackageData_SaveGame
