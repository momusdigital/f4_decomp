// Functions of bsresource/win32/BSResource_Win32 in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <stdint.h>
#include <intrin.h>
#include <windows.h>
#include "BSTArray.h"
#include "BSFixedString.h"

// @f4 0x141b87fa0  bsresource/win32/BSResource_Win32.cpp:96
namespace ns_BSResource_GetModulePath {
extern "C" __declspec(dllimport) unsigned long __stdcall GetModuleFileNameA(void* module, char* fileName, unsigned long size);

// Per-thread cache of the executable's directory.
extern __declspec(thread) char pexePath[0x104];

struct PathPart
{
    char buffer[0x108];
    const char* data;
    uint16_t length;
    uint16_t unk112;

    PathPart() : data(0), length(0), unk112(0) {}

    uint32_t GetLength() const
    {
        if (length == 0xffff)
            return static_cast<uint32_t>(strlen(data));
        return length;
    }
};

void FilePathUtilities_SplitPath(const char* path, PathPart& directory, PathPart& fileName);

void BSResource_GetModulePath(char* apPath, uint32_t auiSize)
{
    if (pexePath[0] == 0)
    {
        PathPart dir;
        PathPart filename;
        GetModuleFileNameA(0, pexePath, 0x104);
        FilePathUtilities_SplitPath(pexePath, dir, filename);
        pexePath[static_cast<size_t>(dir.GetLength()) + 1] = 0;
    }
    strcpy_s(apPath, auiSize, pexePath);
}
}   // namespace ns_BSResource_GetModulePath

// @f4 0x141b88090  bsresource/win32/BSResource_Win32.cpp:86
// Returns the fixed value 0x5c; what the value means is not known yet.
int BSResource_QPathSeparator()
{
    return 0x5c;
}

// @f4 0x141b880a0  bsresource/win32/BSResource_Win32.cpp:82
namespace ns_BSResource_GetCacheDrive {
// src: reasoned; the global at 0x145c08c40 keeps a pointer at +0x20
struct Manager {
    char unk00[0x20];
    void* current;  // 20
};

extern Manager* BSTSingletonSDMBase_pinstanceS_DefaultLocationData;

// src: reasoned; copies the global manager current pointer into *result. Name unknown.
void BSResource_GetCacheDrive(void** arpCacheDrive)
{
    *arpCacheDrive = BSTSingletonSDMBase_pinstanceS_DefaultLocationData->current;
}
}   // namespace ns_BSResource_GetCacheDrive

// @f4 0x141b880c0  bsresource/win32/BSResource_Win32.cpp:69
namespace ns_BSResource_Private_RegisterDefaultLocations {
namespace BSResource
{
class Location;
void RegisterLocation(Location* location, uint32_t priority);
}

struct Holder
{
    char pad00[0x10];
    BSResource::Location* first;    // 0x10
    BSResource::Location* second;   // 0x18
};

extern Holder* BSTSingletonSDMBase_pinstanceS_DefaultLocationData;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_DefaultLocationData;

Holder* BSResource_DefaultLocationData_ctor(void* arg);

void BSResource_Private_RegisterDefaultLocations()
{
    Holder* holder = BSTSingletonSDMBase_pinstanceS_DefaultLocationData;
    if (!holder)
    {
        holder = BSResource_DefaultLocationData_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_DefaultLocationData);
        BSTSingletonSDMBase_pinstanceS_DefaultLocationData = holder;
    }
    BSResource::RegisterLocation(holder->first, 0x100);
    BSResource::RegisterLocation(BSTSingletonSDMBase_pinstanceS_DefaultLocationData->second, 0x100);
}
}   // namespace ns_BSResource_Private_RegisterDefaultLocations

// @f4 0x141b88110  bsresource/win32/BSResource_Win32.cpp:75
extern "C" void BSResource_UnregisterLocation(void* self);
extern "C" void* BSTSingletonSDMBase_pinstanceS_DefaultLocationData;

extern "C" void BSResource_Private_UnregisterDefaultLocations()
{
    void* obj = BSTSingletonSDMBase_pinstanceS_DefaultLocationData;
    BSResource_UnregisterLocation(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(obj) + 0x18));
    obj = BSTSingletonSDMBase_pinstanceS_DefaultLocationData;
    BSResource_UnregisterLocation(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(obj) + 0x10));
    obj = BSTSingletonSDMBase_pinstanceS_DefaultLocationData;
    if (obj != nullptr) {
        void** vtable = *reinterpret_cast<void***>(obj);
        reinterpret_cast<void(*)(void*, void*)>(vtable[0])(obj, nullptr);
        BSTSingletonSDMBase_pinstanceS_DefaultLocationData = nullptr;
    }
}

// @f4 0x141b881d0  bsresource/win32/BSResource_Win32.cpp:28
namespace ns_BSResource_DefaultLocationData_ctor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_DefaultLocationData;
extern const void* const BSResource_DefaultLocationData_vftable[];
extern const void* const BSResource_LooseFileLocation_vftable[];

extern "C" void MemoryManager_UpdateInitState(void*, int*);
extern "C" void* MemoryManager_Allocate(void*, size_t, uint32_t, bool);
extern "C" void BSResource_GetModulePath(char*, uint32_t);
extern "C" void BSAddTrailingSlash(char*, uint32_t);
extern "C" void BSFixedString_ctor_char(void*, const char*);
extern "C" void* BSResource_CacheDrive_ctor(void*, uint32_t, bool, bool);


struct LooseFileLocation
{
    const void* vtable;
    uint8_t flag08;
    uint8_t pad09[7];
    BSFixedString path;
    uint32_t flags;
    uint8_t flag1c;
    uint8_t pad1d[3];
};

struct CacheDrive
{
    uint64_t data[6];
};

namespace BSResource
{
namespace A0x88e34fa2
{
class DefaultLocationData
{
public:
    const void* vtable;
    uint8_t pad08[8];
    LooseFileLocation* modulePath;
    LooseFileLocation* currentDir;
    CacheDrive* cacheDrive;

    DefaultLocationData();
};
}
}

// src: PC_PDB_2019 0x141b881d0
BSResource::A0x88e34fa2::DefaultLocationData::DefaultLocationData()
{
    uint8_t zero = 0;
    char ptempPathA[0x104];

    void* base = (uint8_t*)this + 8;
    if (base)
    {
        base = (uint8_t*)base - 8;
        BSTSingletonSDMBase_pinstanceS_DefaultLocationData = base;
    }
    else
    {
        BSTSingletonSDMBase_pinstanceS_DefaultLocationData = 0;
    }

    modulePath = 0;
    currentDir = 0;
    cacheDrive = 0;
    vtable = BSResource_DefaultLocationData_vftable;

    BSResource_GetModulePath(ptempPathA, 0x104);
    BSAddTrailingSlash(ptempPathA, 0x104);

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    LooseFileLocation* module = (LooseFileLocation*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x20, 0, false);
    const void* const* looseVtable = BSResource_LooseFileLocation_vftable;
    LooseFileLocation* moduleResult;
    if (module)
    {
        module->flag08 = zero;
        module->vtable = looseVtable;
        BSFixedString_ctor_char(&module->path, ptempPathA);
        module->flags = 0x200;
        module->flag1c = 1;
        moduleResult = module;
    }
    else
    {
        moduleResult = 0;
    }
    modulePath = moduleResult;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    CacheDrive* cache = (CacheDrive*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x30, 0, false);
    CacheDrive* cacheResult;
    if (cache)
    {
        cacheResult = (CacheDrive*)BSResource_CacheDrive_ctor(cache, 0x200, false, true);
    }
    else
    {
        cacheResult = 0;
    }
    cacheDrive = cacheResult;

    GetCurrentDirectoryA(0x103, ptempPathA);
    BSAddTrailingSlash(ptempPathA, 0x104);

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    LooseFileLocation* current = (LooseFileLocation*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x20, 0, false);
    if (current)
    {
        current->flag08 = zero;
        current->vtable = looseVtable;
        BSFixedString_ctor_char(&current->path, ptempPathA);
        current->flags = 0x200;
        current->flag1c = 1;
        currentDir = current;
    }
    else
    {
        currentDir = 0;
    }
}
}   // namespace ns_BSResource_DefaultLocationData_ctor

// @f4 0x141b883a0  bsresource/BSResourceLooseFiles.h:45
namespace ns_BSResource_LooseFileLocation_ctor_uint {
extern "C" void* BSResource_LooseFileLocation_vftable;
extern "C" void BSFixedString_ctor_char(void* self);

struct LooseFileLocation {
    void* vtable;
    uint8_t bMounted;
    uint8_t unk09[7];
    uint64_t Prefix_pData;
    uint32_t uiMinimumAsyncPacketSize;
    uint8_t bAsyncSupported;
};

extern "C" LooseFileLocation* BSResource_LooseFileLocation_ctor_uint(LooseFileLocation* self, uint32_t apPrefix, uint32_t auiMinimumAsyncPacketSize, bool abAsyncSupported)
{
    self->bMounted = 0;
    self->vtable = &BSResource_LooseFileLocation_vftable;
    BSFixedString_ctor_char(&self->Prefix_pData);
    self->uiMinimumAsyncPacketSize = auiMinimumAsyncPacketSize;
    self->bAsyncSupported = abAsyncSupported;
    return self;
}
}   // namespace ns_BSResource_LooseFileLocation_ctor_uint

// @f4 0x141b88420  bsresource/win32/BSResource_Win32.cpp:49
namespace ns_BSResource_DefaultLocationData_dtor {
extern "C" void* BSResource_DefaultLocationData_vftable;
extern "C" void* BSTSingletonSDMBase_pinstanceS_DefaultLocationData;

struct DefaultLocationData {
    void* vtable;
    uint64_t unk08;
    void* ptr10;
    void* ptr18;
    void* ptr20;
};

extern "C" void BSResource_DefaultLocationData_dtor(DefaultLocationData* self)
{
    self->vtable = &BSResource_DefaultLocationData_vftable;
    if (self->ptr10 != nullptr) {
        void** vt = *reinterpret_cast<void***>(self->ptr10);
        reinterpret_cast<void(*)(void*, int)>(vt[0])(self->ptr10, 1);
    }
    if (self->ptr18 != nullptr) {
        void** vt = *reinterpret_cast<void***>(self->ptr18);
        reinterpret_cast<void(*)(void*, int)>(vt[0])(self->ptr18, 1);
    }
    if (self->ptr20 != nullptr) {
        void** vt = *reinterpret_cast<void***>(self->ptr20);
        reinterpret_cast<void(*)(void*, int)>(vt[0])(self->ptr20, 1);
    }
    BSTSingletonSDMBase_pinstanceS_DefaultLocationData = nullptr;
}
}   // namespace ns_BSResource_DefaultLocationData_dtor

// @f4 0x141b88480
namespace ns_BSResource_DefaultLocationData_scalar_deleting_dtor {
// Reference: saved FNV niobbroot.cpp owned-polymorphic-child deleting destructor. Target adds three owned children and singleton reset.
struct Child {virtual ~Child();};
struct MemoryManager {void MemoryManager_UpdateInitState(int*);void Deallocate(void*,bool);};extern MemoryManager MemoryManager_Instance_cbuffer;extern int MemoryManager_Instance_uiinitFence;extern void* BSTSingletonSDMBase_pinstanceS_DefaultLocationData;
extern const unsigned char BSResource_DefaultLocationData_vftable[];
namespace BSResource {
// src: RTTI DefaultLocationData in anonymous namespace under BSResource. Explicit ABI view avoids assigning a new anonymous-namespace hash.
struct DefaultLocationData {const void* vtable;void* field8;Child* first;Child* second;Child* third;DefaultLocationData* BSResource_DefaultLocationData_scalar_deleting_dtor(unsigned);};
DefaultLocationData* DefaultLocationData::BSResource_DefaultLocationData_scalar_deleting_dtor(unsigned flags){vtable=BSResource_DefaultLocationData_vftable;delete first;delete second;delete third;BSTSingletonSDMBase_pinstanceS_DefaultLocationData=0;if(flags&1){if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);MemoryManager_Instance_cbuffer.Deallocate(this,false);}return this;}
}
}   // namespace ns_BSResource_DefaultLocationData_scalar_deleting_dtor

// @f4 0x141b88550  bscore/bstsingleton.h:184
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_DefaultLocationData[];
extern void* BSTSingletonSDMBase_pinstanceS_DefaultLocationData;
void* BSResource_DefaultLocationData_ctor(void*);

void BSTSingletonSDM_InitSDM_DefaultLocationData()
{
    if (BSTSingletonSDMBase_pinstanceS_DefaultLocationData == 0)
    {
        BSTSingletonSDMBase_pinstanceS_DefaultLocationData = BSResource_DefaultLocationData_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_DefaultLocationData);
    }
}

// @f4 0x141b88580  bscore/bstsingleton.h:101
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_DefaultLocationData[];
extern void* BSTSingletonSDMBase_pinstanceS_DefaultLocationData;
void* BSResource_DefaultLocationData_ctor(void*);

void BSTSingletonSDMBase_InitSDM_DefaultLocationData()
{
    if (BSTSingletonSDMBase_pinstanceS_DefaultLocationData == 0)
    {
        BSTSingletonSDMBase_pinstanceS_DefaultLocationData = BSResource_DefaultLocationData_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_DefaultLocationData);
    }
}

// @f4 0x141b885b0  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_DefaultLocationData {
// BSResource::`anonymous_namespace'::DefaultLocationData: the singleton object (destroyed through its virtual destructor).
class DefaultLocationData {
public:
    virtual ~DefaultLocationData();
};

extern DefaultLocationData* BSTSingletonSDMBase_pinstanceS_DefaultLocationData_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSResource::`anonymous_namespace'::DefaultLocationData,BSTSingletonSDMOpStaticBuffer>
struct BSResource_Anonymous_namespace_DefaultLocationDataSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSResource_Anonymous_namespace_DefaultLocationDataSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_DefaultLocationData_global) {
        BSTSingletonSDMBase_pinstanceS_DefaultLocationData_global->~DefaultLocationData();
        BSTSingletonSDMBase_pinstanceS_DefaultLocationData_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_DefaultLocationData

// @f4 0x141b885e0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_DefaultLocationData {
// BSResource::`anonymous_namespace'::DefaultLocationData: the singleton object (destroyed through its virtual destructor).
class DefaultLocationData {
public:
    virtual ~DefaultLocationData();
};

extern DefaultLocationData* BSTSingletonSDMBase_pinstanceS_DefaultLocationData_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSResource::`anonymous_namespace'::DefaultLocationData,BSTSingletonSDMOpStaticBuffer<BSResource::`anonymous_namespace'::DefaultLocationData>>>
struct BSResource_Anonymous_namespace_DefaultLocationDataSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSResource_Anonymous_namespace_DefaultLocationDataSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_DefaultLocationData_global) {
        BSTSingletonSDMBase_pinstanceS_DefaultLocationData_global->~DefaultLocationData();
        BSTSingletonSDMBase_pinstanceS_DefaultLocationData_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_DefaultLocationData
