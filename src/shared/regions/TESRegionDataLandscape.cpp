// Functions of shared/regions/TESRegionDataLandscape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include <stddef.h>
#include "MemoryManager.h"
#include "BSSimpleList.h"
#include "BSFixedString.h"
#include "shared/TESRegionData.h"
#include "enums/REGION_DATA_ID.h"

// @f4 0x14028cc70  shared/regions/TESRegionDataLandscape.cpp:28
namespace ns_TESRegionDataLandscape_ctor {
struct TESRegionDataLandscape;
struct Object2;

struct TESRegionDataLandscape
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

extern __declspec(thread) int etMemContextS;
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char TESRegionDataLandscape_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
Object2* TESTexture_ctor(void*);
void* TESRegionData_ctor(void*);
void* MemoryManager_Allocate(void*, int, int, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_operator_shl(void*, const char*);

void* TESRegionDataLandscape_ctor(TESRegionDataLandscape* apArg1)
{
    TESRegionData_ctor(apArg1);
    apArg1->m0 = TESRegionDataLandscape_vftable;
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result3 = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0 + 0x10, 0, 0);
    Object2* value6;
    if (result3 != 0)
    {
        Object2* result4 = TESTexture_ctor(result3);
        value6 = result4;
    }
    else
    {
        value6 = 0;
    }
    apArg1->m10 = value6;
    int value7 = etMemContextS;
    etMemContextS = 0x62;
    BSFixedString_operator_shl(&value6->m8, "Trees\\CanopyShadow.dds");
    etMemContextS = value7;
    return apArg1;
}
}   // namespace ns_TESRegionDataLandscape_ctor

// @f4 0x14028cee0  shared/regions/TESRegionDataLandscape.cpp:54
namespace ns_TESRegionDataLandscape_dtor {
extern "C" void* TESRegionDataLandscape_vftable;
extern "C" void TESRegionData_dtor(void* self);

struct TESRegionDataLandscape {
    void* vtable;
    uint64_t unk08;
    void* ptr10;
};

extern "C" void TESRegionDataLandscape_dtor(TESRegionDataLandscape* self)
{
    self->vtable = &TESRegionDataLandscape_vftable;
    void* p = self->ptr10;
    if (p != nullptr) {
        void** vt = *reinterpret_cast<void***>(p);
        reinterpret_cast<void(*)(void*, int)>(vt[0])(p, 1);
    }
    TESRegionData_dtor(self);
}
}   // namespace ns_TESRegionDataLandscape_dtor

// @f4 0x14028cf20  shared/regions/TESRegionDataLandscape.cpp:63
namespace ns_TESRegionDataLandscape_LoadRegionDataLandscape {
struct TESFile;
struct RegionIcon;

uint32_t TESFile_GetTESChunk(TESFile* file);
void TESTexture_LoadTextureChunk(RegionIcon* icon, TESFile* file);

struct TESRegionDataLandscape
{
    const void* vtable;
    uint32_t regionFlags;
    RegionIcon* icon;

    bool LoadRegionDataLandscape(TESFile* file);
};

bool TESRegionDataLandscape::LoadRegionDataLandscape(TESFile* apFile)
{
    if (!apFile)
    {
        return false;
    }

    const uint32_t iconChunk = 'I' | ('C' << 8) | ('O' << 16) | ('N' << 24);
    if (TESFile_GetTESChunk(apFile) == iconChunk)
    {
        TESTexture_LoadTextureChunk(icon, apFile);
    }
    return true;
}
}   // namespace ns_TESRegionDataLandscape_LoadRegionDataLandscape

// @f4 0x14028cf70  shared/regions/TESRegionDataLandscape.cpp:88
namespace ns_TESRegionDataLandscape_GetID {
class TESRegionDataLandscape;

unsigned int TESRegionDataLandscape_GetID(const TESRegionDataLandscape*)
{
    return REGION_DATA_LANDSCAPE_ID;
}
}   // namespace ns_TESRegionDataLandscape_GetID

// @f4 0x14028cf80  shared/regions/TESRegionDataLandscape.cpp:96
namespace ns_TESRegionDataLandscape_GetCanopyShadowTexture {
class TESRegionDataLandscape;
extern "C" void* BSFixedString_QString(void* self);
extern "C" void BSStringT_char_1_DynamicMemoryManagementPol_Set(void* self, const char* str, uint32_t flag);
extern "C" const char str_empty;

extern "C" void TESRegionDataLandscape_GetCanopyShadowTexture(void* self, void* aDest)
{
    void* ptr = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x10);
    if (ptr == nullptr) {
        BSStringT_char_1_DynamicMemoryManagementPol_Set(aDest, &str_empty, 0);
        return;
    }
    void* result = BSFixedString_QString(reinterpret_cast<uint8_t*>(ptr) + 8);
    BSStringT_char_1_DynamicMemoryManagementPol_Set(aDest, static_cast<const char*>(result), 0);
}
}   // namespace ns_TESRegionDataLandscape_GetCanopyShadowTexture

// @f4 0x14028cfd0  shared/regions/TESRegionDataLandscape.cpp:110
namespace ns_TESRegionDataLandscape_SetCanopyShadowTexture {
// Stand-in owner for the RTTI class of virtual slot 10 (Q5 flagged until include/ has it).
class TESRegionDataLandscape {
public:
    void* unk00;    // +0x00
    void* unk08;    // +0x08
    char* pCanopyShadowTexture;    // +0x10

    bool TESRegionDataLandscape_SetCanopyShadowTexture(const char** arg);
};

extern "C" int BSFixedString_QLength(char*);
extern "C" const char* BSFixedString_QString(char*);
extern "C" void BSFixedString_operator_shl(char*, const char*);

extern "C" __declspec(thread) int etMemContextS;

bool TESRegionDataLandscape::TESRegionDataLandscape_SetCanopyShadowTexture(const char** aCanopyShadowTexture)
{
    if (!this->pCanopyShadowTexture
        || (BSFixedString_QLength(this->pCanopyShadowTexture + 8)
            && _stricmp(BSFixedString_QString(this->pCanopyShadowTexture + 8), *aCanopyShadowTexture ? *aCanopyShadowTexture : "") == 0))
        return false;

    const char* name = *aCanopyShadowTexture ? *aCanopyShadowTexture : "";
    char* lock = this->pCanopyShadowTexture;
    int saved = etMemContextS;
    etMemContextS = 0x62;
    BSFixedString_operator_shl(lock + 8, name);
    etMemContextS = saved;
    return true;
}
}   // namespace ns_TESRegionDataLandscape_SetCanopyShadowTexture

// @f4 0x14028d0a0  shared/regions/TESRegionDataLandscape.cpp:123
namespace ns_TESRegionDataLandscape_Copy {
class TESRegionDataLandscape;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

void TESRegionDataLandscape_ctor_2(void*, void*);
void* MemoryManager_Allocate(void*, int, int, int);
void MemoryManager_UpdateInitState(void*, void*);

void TESRegionDataLandscape_Copy(void* object)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 24, 0, 0);
    if (result != 0) {
        TESRegionDataLandscape_ctor_2(result, object);
    }
}
}   // namespace ns_TESRegionDataLandscape_Copy

// @f4 0x14028d100  shared/regions/TESRegionDataLandscape.cpp:133
namespace ns_TESRegionDataLandscape_Blend {
// Makes a copy of this region data: creates a new object of the same kind, copies the source into it with option
// 2, and returns it.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; virtual slots named by their offsets.
class TESRegionData
{
public:
    virtual ~TESRegionData();
    virtual void LoadRegionData();
    virtual void Initialize();
    virtual void GetID();
    virtual TESRegionData* Copy();
    virtual TESRegionData* Blend(TESRegionData* source);
    virtual void BlendInto(TESRegionData* source, uint32_t option);
};

// src: RTTI (TESRegionDataLandscape)
class TESRegionDataLandscape : public TESRegionData
{
public:
    TESRegionData* Blend(TESRegionData* source);
};

TESRegionData* TESRegionDataLandscape::Blend(TESRegionData* apRegionData)
{
    TESRegionData* copy = Copy();
    copy->BlendInto(apRegionData, 2);
    return copy;
}
}   // namespace ns_TESRegionDataLandscape_Blend

// @f4 0x14028d300  shared/regions/TESRegionDataLandscape.cpp:202
// Whether the landscape region data is loaded: it has a texture at +0x10 whose name QLength reports as set.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.


// src: RTTI (TESTexture), textureName after CommonLibF4 FormComponents.h
class TESTexture
{
public:
    virtual ~TESTexture();

    BSFixedString textureName;   // 08
};


// src: RTTI (TESRegionDataLandscape; TESRegionData first); its field is named by its offset
class TESRegionDataLandscape : public TESRegionData
{
public:
    bool Validate() const;   // TESRegionData slot 07 of the symbol map's TESRegionDataLandscape vtable

    unsigned char unknown008[0x8];
    TESTexture* pCanopyShadowTexture;   // 010
};

bool TESRegionDataLandscape::Validate() const
{
    if (pCanopyShadowTexture && pCanopyShadowTexture->textureName.QLength())
        return true;
    return false;
}

// @f4 0x14028d340  bsmain/BSQueuedResourceCollection.h:216
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESRegionDataLandscape_lambda_1804a26a_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, item, key);
    }
    return false;
}

// @f4 0x14028d3d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESRegionDataLandscape_lambda_ab671488_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool TESRegionDataLandscape_lambda_ab671488_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TESRegionDataLandscape_lambda_ab671488_operator_call

// @f4 0x14028d3f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESRegionDataLandscape_lambda_ab671488_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool TESRegionDataLandscape_lambda_ab671488_helper_func_cdecl(void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TESRegionDataLandscape_lambda_ab671488_helper_func_cdecl

// @f4 0x14028d460
namespace ns_TESRegionDataLandscape_scalar_deleting_dtor {
// src: the import's mangled name
class MemoryManager
{
public:
    void Deallocate(void* block, bool aligned);
    static MemoryManager& GetSingleton();
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t      MemoryManager_Instance_uiinitFence; // 2 once the heap is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

extern void* TESRegionDataLandscape_vftable[]; // ??_7TESRegionDataLandscape@@6B@

// An object deleted through its first virtual (the deleting destructor).
class TESTexture
{
public:
    virtual void DeleteThis(uint32_t flags);
};

// src: RTTI
class TESRegionDataLandscape
{
public:
    TESRegionDataLandscape* TESRegionDataLandscape_scalar_deleting_dtor(uint32_t flags);
    void TESRegionData_dtor(); // TESRegionData destructor

    void**               vtable; // 0x00
    uint64_t             unk08;
    TESTexture* data;   // 0x10
};

// The scalar deleting destructor.
TESRegionDataLandscape* TESRegionDataLandscape::TESRegionDataLandscape_scalar_deleting_dtor(uint32_t flags)
{
    vtable = TESRegionDataLandscape_vftable;
    if (data)
        data->DeleteThis(1);
    TESRegionData_dtor();
    if (flags & 1)
        MemoryManager::GetSingleton().Deallocate(this, false);
    return this;
}
}   // namespace ns_TESRegionDataLandscape_scalar_deleting_dtor
