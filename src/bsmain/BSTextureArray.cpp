// Functions of bsmain/BSTextureArray in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include <new>
#include <intrin.h>
#include "MemoryManager.h"
#include <string.h>
#include "BSTArray.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include "BSScrapArray.h"
#include "BSReadWriteLock.h"
#include <stdint.h>
#include "BSTArray_inst.h"
#include "NiPoint3.h"
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include <math.h>
#include "Setting.h"
#include "shared/ArrayCount.h"
#include "shared/CountedList.h"
#include "shared/HandleOwner.h"
#include "shared/RefBase.h"
#include "shared/ResourceId.h"
#include "shared/SortedRange.h"
#include "shared/BSIntToType.h"
#include "NiPointer.h"
#include "BSTSingletonSDM.h"
#include "shared/BSAutoLockWriteLockPolicy.h"

// @f4 0x141ce5bd0  bsmain/BSTextureArray.cpp:1186
namespace ns_BSTextureArray_Texture_dtor {
struct Texture;

struct Texture
{
	void** pVtable;
	char pad08[0x40];
	unsigned __int64 u48;
	unsigned __int64 u50;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern char BSGraphics_gRenderer[];
extern void* BSTextureArray_Texture_vftable[];
void BSGraphics_Renderer_DecRef_StructuredBuffer(void*, unsigned __int64);
void MemoryManager_UpdateInitState(void*, void*);
void NiTexture_dtor(Texture*);

void BSTextureArray_Texture_dtor(Texture* apThis)
{
	unsigned __int64 u502 = apThis->u50;
	apThis->pVtable = BSTextureArray_Texture_vftable;
	BSGraphics_Renderer_DecRef_StructuredBuffer(BSGraphics_gRenderer, u502);
	unsigned __int64 u482 = apThis->u48;
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	MemoryManager_Instance_cbuffer.Deallocate((void*)u482, false);
	NiTexture_dtor(apThis);
}
}   // namespace ns_BSTextureArray_Texture_dtor

// @f4 0x141ce5c50  bsmain/BSTextureArray.cpp:1181
namespace ns_BSTextureArray_Texture_IsBSTextureArray {
void* BSTextureArray_Texture_IsBSTextureArray(void* value)
{
    return value;
}
}   // namespace ns_BSTextureArray_Texture_IsBSTextureArray

// @f4 0x141ce5c90  bsmain/BSTextureArray.cpp:1146
namespace ns_BSTextureArray_Texture_PreRender {
extern "C" void BSGraphics_Renderer_WriteToStructuredBuffer(void* self, void* rdx, void* r8, uint32_t r9d, uint32_t stackArg);
extern "C" void* BSGraphics_gRenderer;

struct Texture {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    void* unk48;
    void* unk50;
    uint8_t unk58;
};

extern "C" void BSTextureArray_Texture_PreRender(Texture* self)
{
    if (self->unk58 != 0) {
        void* r8 = self->unk48;
        void* rdx = self->unk50;
        BSGraphics_Renderer_WriteToStructuredBuffer(&BSGraphics_gRenderer, rdx, r8, 4, 0x200);
        self->unk58 = 0;
    }
}
}   // namespace ns_BSTextureArray_Texture_PreRender

// @f4 0x141ce5ce0  bsmain/BSTextureArray.cpp:1159
namespace ns_BSTextureArray_Texture_AddDataFromTexture {
typedef int (*Callback)(__int64, __int64);
extern unsigned char str_noname[];
__int64 BSResource_ID_ctor_char_BSResourceID(__int64, __int64);
void BSTextureDB_NameContext_ctor(__int64, __int64, int);
void BSTextureDB_NameContext_dtor(__int64);

int BSTextureArray_Texture_AddDataFromTexture(__int64 obj, __int64 apName)
{
    struct Locals {
        __int64 first;
        __int64 second;
        __int64 third;
        __int64 fourth;
        __int64 fifth;
        __int64 sixth;
        __int64 seventh;
        __int64 eighth;
        __int64 ninth;
        __int64 tenth;
        __int64 eleventh;
        __int64 twelfth;
        __int64 item13;
        __int64 item14;
        __int64 item15;
        __int64 item16;
        __int64 item17;
        __int64 item18;
        __int64 item19;
        __int64 item20;
        __int64 item21;
        __int64 item22;
        __int64 item23;
        __int64 item24;
        __int64 item25;
        __int64 item26;
        __int64 item27;
        __int64 item28;
        __int64 item29;
        __int64 item30;
        __int64 item31;
        __int64 item32;
        __int64 item33;
        __int64 item34;
        __int64 item35;
        __int64 item36;
    } locals;
    unsigned int value;
    unsigned int item362;
    __int64 third2;
    unsigned int result;
    if (apName != 0) {
        if (*(unsigned char*)apName != 0) {
            value = 0;
            goto done;
        }
    }
    value = 1;
    done:
    BSTextureDB_NameContext_ctor((__int64)&locals.third, (unsigned char)value == 0 ? apName : (__int64)str_noname, value);
    item362 = ((Callback)*(__int64*)((char*)*(__int64*)obj + 0x150))(obj, BSResource_ID_ctor_char_BSResourceID((__int64)&locals, (__int64)locals.item36));
    third2 = (__int64)&locals.third;
    result = item362;
    BSTextureDB_NameContext_dtor(third2);
    return result;
}
}   // namespace ns_BSTextureArray_Texture_AddDataFromTexture

// @f4 0x141ce5d70  bsmain/BSTextureArray.cpp:1168
namespace ns_BSTextureArray_Texture_AddDataFromTexture_BSGraphics {
struct BuiltPath {
    char text[0x108];
    void* interned;
};

struct ParsedPath {
    char storage[0x10];
};

extern "C" {
    void BSTextureDB_NameContext_ctor(BuiltPath* out, const char* name);
    void BSTextureDB_NameContext_dtor(BuiltPath* obj);
    void* BSResource_ID_ctor_char_BSResourceID(ParsedPath* out, const void* path);
}

struct HostVTable {
    char unused[0x148];
    uint32_t (*load)(void* self, const ParsedPath* path, void* arg);
};

struct Texture {
    HostVTable* vtable;
};

uint32_t BSTextureArray_Texture_AddDataFromTexture_BSGraphics(Texture* self, const char* apName, void* apRendererTexture)
{
    BuiltPath ctx;
    ParsedPath parsed;

    uint32_t useDefault = (apName == nullptr) || (apName[0] == '\0');
    const char* chosen = (useDefault & 0xffu) == 0 ? apName : "nonname";

    BSTextureDB_NameContext_ctor(&ctx, chosen);

    HostVTable* vt = self->vtable;
    void* parsedPtr = BSResource_ID_ctor_char_BSResourceID(&parsed, ctx.interned);
    uint32_t result = vt->load(self, static_cast<const ParsedPath*>(parsedPtr), apRendererTexture);

    BSTextureDB_NameContext_dtor(&ctx);
    return result;
}
}   // namespace ns_BSTextureArray_Texture_AddDataFromTexture_BSGraphics

// @f4 0x141ce5e10  bsmain/BSTextureArray.cpp:1175
namespace ns_BSTextureArray_Texture_GetVirtualTextureIndex {
namespace BSResource {
    struct ID {
        unsigned file;
        unsigned extension;
        unsigned directory;
        unsigned entry;
        ID(const char*);
    };
}

extern const char str_nonname[];  // "nonname"

struct PathBuffer_141ce5e10
{
    char pad00[0x108];
    const char* path;                   // 0x108
};

void BSTextureDB_NameContext_ctor(PathBuffer_141ce5e10* self, const char* name);
void BSTextureDB_NameContext_dtor(PathBuffer_141ce5e10* self);

class Texture
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual int Load(const BSResource::ID& id);

    int BSTextureArray_Texture_GetVirtualTextureIndex(const char* name);
};

int Texture::BSTextureArray_Texture_GetVirtualTextureIndex(const char* apName)
{
    int empty = !apName || !apName[0];
    const char* s = str_nonname;
    if (!(uint8_t)empty) s = apName;
    PathBuffer_141ce5e10 ctx;
    BSTextureDB_NameContext_ctor(&ctx, s);
    int result = Load(BSResource::ID(ctx.path));
    BSTextureDB_NameContext_dtor(&ctx);
    return result;
}
}   // namespace ns_BSTextureArray_Texture_GetVirtualTextureIndex

// @f4 0x141ce5ea0  bsmain/BSTextureArray.cpp:1118
namespace ns_BSTextureArray_Texture_ctor {
struct Texture;
struct Info;

struct Texture
{
    void* m0;
    uint8_t pad8[0x8];
    unsigned char m10;
    uint8_t pad11[0x7];
    int m18;
    uint8_t pad1c[0x14];
    void* m30;
    void* m38;
    unsigned short m40;
    unsigned char m42;
    uint8_t pad43[0x5];
    void* m48;
    void* m50;
    unsigned char m58;
};

struct Info
{
    int m0;
    int m4;
    int m8;
    int mc;
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char NiTexture_vftable[];
extern unsigned char BSTextureArray_Texture_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned char BSGraphics_gRenderer[];
void BSsprintf_char_uint64(char* a, uint64_t b, const char* c, ...);
void* MemoryManager_Allocate(void*, int, int, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_ctor(void*);
void* BSFixedString_ctor_char(void*, void*);
void BSFixedString_dtor(void*);
void BSFixedString_operator_assign(void*, void*);
void NiObject_ctor(void*);
void NiTexture_AddTextureToList(void*);
void* BSGraphics_Renderer_CreateStructuredBuffer(void*, int, int, int, unsigned char, void*, unsigned char, unsigned char);

Texture* BSTextureArray_Texture_ctor(Texture* apArg1, Info* arInfo)
{
    unsigned char name[272];
    __int64 tmp2;
    NiObject_ctor(apArg1);
    apArg1->m0 = NiTexture_vftable;
    BSFixedString_ctor(&apArg1->m10);
    apArg1->m18 = 0x400;
    (&apArg1->m30)[0] = 0;
    apArg1->m42 |= 3;
    apArg1->m38 = 0;
    apArg1->m40 = 0;
    NiTexture_AddTextureToList(apArg1);
    apArg1->m58 = 1;
    apArg1->m0 = BSTextureArray_Texture_vftable;
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result5 = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x800, 0, 0);
    apArg1->m48 = result5;
    memset(result5, 0, 0x800);
    void* result7 = BSGraphics_Renderer_CreateStructuredBuffer(BSGraphics_gRenderer, 0 + 4, 0x200, 0, 0, apArg1->m48, 0, 0);
    apArg1->m50 = result7;
    BSsprintf_char_uint64((char *)(name), 0x104, "TextureArray: %u %u %u %u", arInfo->m0, arInfo->m4, arInfo->m8, arInfo->mc);
    void* result9 = BSFixedString_ctor_char(&tmp2, name);
    BSFixedString_operator_assign(&apArg1->m10, result9);
    BSFixedString_dtor(&tmp2);
    return apArg1;
}
}   // namespace ns_BSTextureArray_Texture_ctor

// @f4 0x141ce6000  bsmain/BSTextureArray.cpp:1194
namespace ns_BSTextureArray_InitSDM {
extern int BSTextureArray_uiUniquePrefix;
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTextureArray[];
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureArray;
void* BSTextureArray_MasterTextureDB_ctor(void*);

void BSTextureArray_InitSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTextureArray == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BSTextureArray = BSTextureArray_MasterTextureDB_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTextureArray);
    }
    BSTextureArray_uiUniquePrefix = 0x10000;
}
}   // namespace ns_BSTextureArray_InitSDM

// @f4 0x141ce6040  bsmain/BSTextureArray.cpp:1200
namespace ns_BSTextureArray_KillSDM {
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureArray;
void BSTextureArray_MasterTextureDB_dtor(void*);

void BSTextureArray_KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTextureArray != 0)
    {
        BSTextureArray_MasterTextureDB_dtor(BSTSingletonSDMBase_pinstanceS_BSTextureArray);
        BSTSingletonSDMBase_pinstanceS_BSTextureArray = 0;
    }
}
}   // namespace ns_BSTextureArray_KillSDM

// @f4 0x141ce61d0  bsmain/BSTextureArray.cpp:1475
namespace ns_BSTextureArray_StaticTexture_LoadSlices {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

struct SpinBackoff {
    SpinBackoff() : uiSpins(0) {}
    void Yield()
    {
        if (uiSpins < 10000) {
            ++uiSpins;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
    unsigned int uiSpins;
};

namespace BSTextureArray {
class StaticTexture_Base {
public:
    virtual void V00(); virtual void V08(); virtual void V10(); virtual void V18(); virtual void V20();
    virtual void V28(); virtual void V30(); virtual void V38(); virtual void V40(); virtual void V48();
    virtual void V50(); virtual void V58(); virtual void V60(); virtual void V68(); virtual void V70();
    virtual void V78(); virtual void V80(); virtual void V88(); virtual void V90(); virtual void V98();
    virtual void VA0(); virtual void VA8(); virtual void VB0(); virtual void VB8(); virtual void VC0();
    virtual void VC8(); virtual void VD0(); virtual void VD8(); virtual void VE0(); virtual void VE8();
    virtual void VF0(); virtual void VF8(); virtual void V100(); virtual void V108(); virtual void V110();
    virtual void V118(); virtual void V120(); virtual void V128(); virtual void V130(); virtual void V138();
    virtual void V140();
};
class StaticTexture : public StaticTexture_Base {
public:
    struct LoadDesc;
    virtual unsigned int QueueSlices(LoadDesc* apToLoadA, unsigned int auiLoadCount);
    unsigned int LoadSlices(LoadDesc* apToLoadA, unsigned int auiLoadCount);

    unsigned char pad08[0x40];
    unsigned int uiSliceCount;
    unsigned int uiMipCount;
    unsigned int uiLoadCount;
    volatile unsigned int uiStreamLoadedCount;
    unsigned int uiLooseLoadedCount;
    unsigned int uiFailureCount;
};

// src: PC_PDB_2019 0x141ce61d0
unsigned int StaticTexture::LoadSlices(LoadDesc* apToLoadA, unsigned int auiLoadCount)
{
    unsigned int uiQueued = QueueSlices(apToLoadA, auiLoadCount);
    SpinBackoff kBackoff;
    while (uiStreamLoadedCount + uiFailureCount + uiLooseLoadedCount != uiLoadCount)
        kBackoff.Yield();
    return uiQueued;
}
}
}   // namespace ns_BSTextureArray_StaticTexture_LoadSlices

// @f4 0x141ce6570  bsmain/BSTextureArray.cpp:1452
namespace ns_BSTextureArray_StaticTexture_PollLoadSlices {
// Four counters of one block take part in this test: the whole at +0x50, one count that stands on its
// own at +0x54, and the two counts at +0x58 and +0x5C, which are stored next to each other and read
// together as the run they form.
struct StaticTexture
{
    uint8_t head[0x50];
    uint32_t whole;    // +0x50
    uint32_t single;   // +0x54
    uint32_t first;    // +0x58
    uint32_t second;   // +0x5C
    bool PollLoadSlices() const;
};

// BSTextureArray_StaticTexture_PollLoadSlices  // src: unknown
//
// Whether the block's parts fill its whole: the count that stands on its own, plus the two counts
// stored beside each other, against the whole. The comparison is made on the summed parts, so the
// answer says nothing about how much is missing when it is no. Nothing is written and nothing is
// called; the yes or no is the only result.
bool StaticTexture::PollLoadSlices() const
{
    const uint32_t* pair = &first;

    return single + pair[0] + pair[1] == whole;
}
}   // namespace ns_BSTextureArray_StaticTexture_PollLoadSlices

// @f4 0x141ce6590  bsmain/BSTextureArray.cpp:1461
namespace ns_BSTextureArray_StaticTexture_WaitLoadSlices {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

namespace BSTextureArray {

class NiTexture {
public:
    uint8_t pad00[0x48];
};

class StaticTexture : public NiTexture {
public:
    uint32_t uiSliceCount;
    uint32_t uiMipCount;
    uint32_t uiLoadCount;
    volatile uint32_t uiStreamLoadedCount;
    uint32_t uiLooseLoadedCount;
    uint32_t uiFailureCount;

    void WaitLoadSlices() const;
};

// src: PC_PDB_2019 0x141ce6590
void StaticTexture::WaitLoadSlices() const
{
    uint32_t spins = 0;
    uint32_t loaded = uiStreamLoadedCount + uiFailureCount + uiLooseLoadedCount;
    if (loaded != uiLoadCount) {
        do {
            unsigned long sleepTime;
            if (spins < 10000) {
                ++spins;
                sleepTime = 0;
            } else {
                sleepTime = 1;
            }
            Sleep(sleepTime);
            loaded = uiStreamLoadedCount + uiFailureCount + uiLooseLoadedCount;
        } while (loaded != uiLoadCount);
    }
}

}
}   // namespace ns_BSTextureArray_StaticTexture_WaitLoadSlices

// @f4 0x141ce68c0  bsmain/BSTextureArray.cpp:1491
namespace ns_BSTextureArray_StaticTextureIndexed_ctor {
struct StaticTextureIndexed;

struct Member60_Object
{
	char data[0x10];
};

struct Member70_Object
{
	char data[0x8];
};

struct StaticTextureIndexed
{
	void** pVtable;
	char pad08[0x58];
	Member60_Object k60;
	Member70_Object k70;
};

extern void* BSTextureArray_StaticTextureIndexed_vftable[];
void BSTextureArray_StaticTexture_ctor();
void BSTArrayHeapAllocator_ctor(void*);
void BSTArrayBase_ctor(void*);
void BSTArray_BSResource_ID_BSTArrayHeapAllocator_SetSize(void*, unsigned int);

StaticTextureIndexed* BSTextureArray_StaticTextureIndexed_ctor(StaticTextureIndexed* apThis, unsigned int auiSliceCount)
{
	BSTextureArray_StaticTexture_ctor();
	apThis->pVtable = BSTextureArray_StaticTextureIndexed_vftable;
	BSTArrayHeapAllocator_ctor(&apThis->k60);
	BSTArrayBase_ctor(&apThis->k70);
	BSTArray_BSResource_ID_BSTArrayHeapAllocator_SetSize(&apThis->k60, (unsigned int)auiSliceCount);
	return apThis;
}
}   // namespace ns_BSTextureArray_StaticTextureIndexed_ctor

// @f4 0x141ce6920  bsmain/BSTextureArray.cpp:1498
namespace ns_BSTextureArray_StaticTextureIndexed_dtor {
class PtrArr : public BSTArrayHeapAllocator, public BSTArrayBase {
};

struct StaticTextureIndexed {
    void* vtable;
    uint8_t pad8[0x58];
    PtrArr ContainedIDs;
};

extern unsigned char BSTextureArray_StaticTextureIndexed_vftable[];
extern unsigned char BSTextureArray_StaticTexture_vftable[];
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_dtor(void*);
void NiTexture_dtor(StaticTextureIndexed*);

static inline void ClearContainedIDs(PtrArr* a)
{
    if (a->data != 0)
    {
        a->Deallocate();
        a->size = 0;
    }
}

void BSTextureArray_StaticTextureIndexed_dtor(StaticTextureIndexed* self)
{
    self->vtable = BSTextureArray_StaticTextureIndexed_vftable;
    ClearContainedIDs(&self->ContainedIDs);
    ClearContainedIDs(&self->ContainedIDs);
    BSTArrayBase_dtor(&self->ContainedIDs.size);
    BSTArrayHeapAllocator_dtor(&self->ContainedIDs);
    self->vtable = BSTextureArray_StaticTexture_vftable;
    NiTexture_dtor(self);
}
}   // namespace ns_BSTextureArray_StaticTextureIndexed_dtor

// @f4 0x141ce69a0  bsmain/BSTextureArray.cpp:1512
namespace ns_BSTextureArray_StaticTextureIndexed_StartLoadSlices {
extern unsigned char BSGraphics_gRenderer[];
struct VolatileSlot
{
    volatile uint32_t value; // +0x0
};

struct LoadDesc
{
    uint32_t ID_uiFile; // +0x0
    uint32_t ID_uiExt; // +0x4
    uint32_t ID_uiDir; // +0x8
    uint32_t uiIndex; // +0xc
    uint32_t uiPriority; // +0x10
    uint32_t m14; // +0x14
};
extern "C" unsigned char BSTextureArray_StaticTexture_LoadSliceFromDesc(__int64, __int64, __int64);
__int64 BSTArray_BSResource_ID_BSTArrayHeapAllocator_SetSize(__int64, int) throw();
void* BSGraphics_Renderer_DecRef_Texture(__int64, __int64);

int BSTextureArray_StaticTextureIndexed_StartLoadSlices(__int64 self, __int64 apToLoadA, unsigned int auiLoadCount)
{
    unsigned int v1007;
    unsigned int v1008;
    __int64 v1009;
    __int64 v1010;
    __int64 v1011;
    __int64 v1012;
    __int64 v1026;
    unsigned int v1027;

    __int64 v1040;
    __int64 v1041;
    __int64 v1042;
    __int64 v1043;
    __int64 v1044;
    __int64 v1045;
    __int64 v1046;
    __int64 v1047;
    __int64 v1048;
    __int64 v1049;
    __int64 v1050;
    __int64 v1051;
    __int64 v1052;
    unsigned int v1053;
    unsigned char v1054;
    __int64 v1056;
    unsigned char v1055;
    __int64 v1058;
    __int64 v1059;
    unsigned char loadSliceFromDesc;
    __int64 v1073;
    __int64 v1074;
    __int64 v1075;
    __int64 v1076;
    unsigned int v1077;
    __int64 v1078;
    __int64 v1079;
    __int64 v1080;
    __int64 v1081;
    __int64 v1082;
    unsigned int v1084;
    unsigned int v1087;
    __int64 t10;
    __int64 t11;
    unsigned char t14;
    __int64 t24;
    __int64 t25;
    v1007 = (unsigned int)((unsigned int)0);
    v1008 = (unsigned int)((unsigned int)(auiLoadCount));
    v1009 = (__int64)((__int64)(apToLoadA));
    v1010 = (__int64)((__int64)(self));
    __int64 setSize;
    if ((unsigned int)(auiLoadCount) > (unsigned int)*(int*)((char*)((__int64)(self)) + 72)) {
        v1011 = (__int64)(*(__int64*)((char*)((__int64)(self)) + 56));
        if (v1011 != (__int64)0) {
            v1012 = (__int64)((__int64)BSGraphics_gRenderer);
            BSGraphics_Renderer_DecRef_Texture((__int64)(v1012), (__int64)(v1011));
            *(__int64*)((char*)(v1010) + 56) = (__int64)(v1007);
        }
        v1026 = (__int64)(v1010 + (__int64)96);
        if ((__int64)*(__int64*)((char*)(v1010) + 96) != v1007) {
            *(int*)((char*)(v1026) + 16) = (int)((unsigned int)(v1007));
        }
        v1027 = (unsigned int)(v1008);
        setSize = (__int64)BSTArray_BSResource_ID_BSTArrayHeapAllocator_SetSize((__int64)(v1026), (int)((int)(v1027)));
        *(int*)((char*)(v1010) + 72) = (int)(v1008);
    }
    ((VolatileSlot*)((char*)(v1010) + 88))->value = (unsigned int)((unsigned int)(v1007));
    *(int*)((char*)(v1010) + 80) = (int)(v1008);
    *(int*)((char*)(v1010) + 92) = (int)(v1008);
    *(int*)((char*)(v1010) + 84) = (int)((unsigned int)(v1007));
    if (v1008 != (unsigned int)0) {
        v1040 = (__int64)(v1009 + (__int64)12);
        do {
            v1041 = (unsigned int)(*(int*)((char*)(v1040)));
            *(unsigned char*)((char*)(v1040) + 8) = (unsigned char)((unsigned char)0);
            if ((unsigned int)(v1041) < (unsigned int)*(int*)((char*)(v1010) + 72)) {
                t10 = (__int64)(v1041 << (int)1);
                v1042 = (__int64)(v1041 + t10);
                v1043 = (__int64)(*(__int64*)((char*)(v1010) + 96));
                v1044 = (unsigned int)(*(int*)((char*)(v1043) + (v1042)*4 + 4));
                t11 = (__int64)(v1042 << (int)2);
                v1045 = (__int64)(v1043 + t11);
                v1046 = (unsigned int)(*(int*)((char*)(v1040) - 8));
                v1047 = (unsigned int)(*(int*)((char*)(v1045)));
                v1048 = (__int64)(v1046 << (unsigned char)32);
                v1049 = (__int64)(v1044 << (unsigned char)32);
                v1050 = (__int64)(v1049 | v1047);
                v1051 = (unsigned int)(*(int*)((char*)(v1040) - 12));
                v1052 = (__int64)(v1048 | v1051);
                v1053 = (unsigned int)(*(int*)((char*)(v1040) - 4));
                v1054 = (unsigned char)(v1050 == v1052);
                v1055 = (bool)((int)*(int*)((char*)(v1045) + 8) == (int)(v1053));
                t14 = (unsigned char)(v1055 & v1054);
                if (t14 != (unsigned char)0) {
                    *(unsigned char*)((char*)(v1040) + 8) = (unsigned char)((unsigned char)1);
                    *(int*)((char*)(v1010) + 92) -= (int)1;
                    *(int*)((char*)(v1010) + 88) += (int)1;
                    continue;
                }
                v1056 = (unsigned int)((unsigned int)(v1007));
                v1058 = (__int64)&((LoadDesc*)(v1009))[v1056];
                v1059 = (__int64)(v1010);
                loadSliceFromDesc = (unsigned char)BSTextureArray_StaticTexture_LoadSliceFromDesc((__int64)(v1059), (__int64)(v1058), (__int64)(v1045));
                if ((__int64)*(__int64*)((char*)(v1010) + 56) == (__int64)0) goto LocalL;
                if ((unsigned char)*(unsigned char*)((char*)(v1040) + 8) != (unsigned char)0) {
                    *(int*)((char*)(v1010) + 92) -= (int)1;
                    if (loadSliceFromDesc != (unsigned char)0) {
                        *(int*)((char*)(v1010) + 88) += (int)1;
                    }
                    v1073 = (unsigned int)(*(int*)((char*)(v1040)));
                    t24 = (v1073 << (int)1);
                    v1074 = (__int64)(v1073 + t24);
                    v1075 = (__int64)(*(__int64*)((char*)(v1010) + 96));
                    t25 = (__int64)(v1074 << (int)2);
                    v1076 = (__int64)(v1075 + t25);
                    v1077 = (unsigned int)(*(int*)((char*)(v1040) - 4));
                    *(int*)((char*)(v1076) + 8) = (int)(v1077);
                    v1078 = (unsigned int)(*(int*)((char*)(v1040) - 8));
                    v1079 = (unsigned int)(*(int*)((char*)(v1040) - 12));
                    v1080 = (__int64)(v1078 << (unsigned char)32);
                    v1081 = (__int64)(v1080 | v1079);
                    *(int*)((char*)(v1076)) = (int)((unsigned int)(v1081));
                    v1082 = (__int64)((unsigned __int64)(v1081) >> (unsigned char)32);
                    *(int*)((char*)(v1076) + 4) = (int)((unsigned int)(v1082));
                }
            }
        } while (((++v1007), (v1040 = (__int64)(v1040 + (__int64)24)), v1007) < v1008);
        LocalL:;
    }
    v1084 = (unsigned int)(v1008 - (unsigned int)*(int*)((char*)(v1010) + 92));
    v1087 = (unsigned int)(v1084);
    return (int)((int)(v1087));
}
}   // namespace ns_BSTextureArray_StaticTextureIndexed_StartLoadSlices

// @f4 0x141ce6b00  bsmain/BSTextureArray.cpp:1593
namespace ns_BSTextureArray_StaticTextureIndexed_CopyFrom {
void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint8_t BSGraphics_gRenderer;

inline void* MemoryManagerAllocate(size_t size) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

inline void MemoryManagerFree(void* memory) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

// BSResource::FileID  // src: PDB 1.10.155
struct BSResourceFileID {
    uint32_t file;   // 00
    uint32_t ext;    // 04

    uint64_t Combined() const { return static_cast<uint64_t>(file) | (static_cast<uint64_t>(ext) << 32); }
};

// BSResource::ID  // src: PDB 1.10.155
struct BSResourceID {
    BSResourceFileID fileID;  // 00
    uint32_t dir;             // 08
};

// BSTextureArray::StaticTexture::LoadDesc  // src: PDB 1.10.155
struct LoadDesc {
    uint32_t idFileLo;   // 00
    uint32_t idFileHi;   // 04
    uint32_t idDir;      // 08
    uint32_t index;      // 0c
    uint32_t priority;   // 10
    bool success;        // 14

    LoadDesc() : idFileLo(0), idFileHi(0), idDir(0) {}

    void SetID(const BSResourceID& id) {
        idDir = id.dir;
        uint64_t file = id.fileID.Combined();
        idFileLo = static_cast<uint32_t>(file);
        idFileHi = static_cast<uint32_t>(file >> 32);
    }

    static void* operator new[](size_t size) { return MemoryManagerAllocate(size); }
    static void operator delete[](void* memory) { MemoryManagerFree(memory); }
};

struct StaticTextureVTable {
    char pad[0x148];
    void (*StartLoadSlices)(void* self, LoadDesc* descs, unsigned int count, unsigned int index);
};

struct ContainedIDsArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// BSTextureArray::StaticTextureIndexed  // src: PDB 1.10.155
struct StaticTextureIndexed {
    StaticTextureVTable* vtbl;
    char pad08[0x18 - 0x08];
    unsigned int uiFlags;
    char pad1C[0x30 - 0x1C];
    void* spStream;
    void* pRendererTexture;
    unsigned char DesiredDegradeLevel;
    char pad41;
    unsigned char m_bIsDDX : 1;
    unsigned char m_bIsSRGB : 1;
    unsigned char padBits : 6;
    char pad43[0x48 - 0x43];
    unsigned int uiSliceCount;
    unsigned int uiMipCount;
    unsigned int uiLoadCount;
    unsigned int uiStreamLoadedCount;
    unsigned int uiLooseLoadedCount;
    unsigned int uiFailureCount;
    ContainedIDsArray ContainedIDs;
    void CopyFrom(StaticTextureIndexed* source, bool shareMemory);
};

void BSTArray_AppendTo_BSResource(ContainedIDsArray* destination, ContainedIDsArray* source);
void BSTSmartPointer_operator_assign_BSResource_TESDataHandler(void* destination, const void* source);
void BSGraphics_Renderer_IncRef_Texture(void* renderer, void* texture);
void BSGraphics_Renderer_DecRef_Texture(void* renderer, void* texture);

// BSTextureArray::StaticTextureIndexed::CopyFrom  // src: PDB 1.10.155
void StaticTextureIndexed::CopyFrom(StaticTextureIndexed* apToCopyFrom, bool shareMemory)
{
    if (apToCopyFrom == this)
        return;

    if (shareMemory) {
        ContainedIDsArray& selfIDs = ContainedIDs;
        if (selfIDs.data != 0)
            selfIDs.size = 0;
        BSTArray_AppendTo_BSResource(&apToCopyFrom->ContainedIDs, &selfIDs);

        void* oldTexture = pRendererTexture;
        if (oldTexture != 0)
            BSGraphics_Renderer_DecRef_Texture(&BSGraphics_gRenderer, oldTexture);

        uiSliceCount = apToCopyFrom->uiSliceCount;
        uiMipCount = apToCopyFrom->uiMipCount;
        uiLoadCount = apToCopyFrom->uiLoadCount;
        uiStreamLoadedCount = apToCopyFrom->uiStreamLoadedCount;
        uiLooseLoadedCount = apToCopyFrom->uiLooseLoadedCount;
        uiFailureCount = apToCopyFrom->uiFailureCount;
        uiFlags = apToCopyFrom->uiFlags;
        BSTSmartPointer_operator_assign_BSResource_TESDataHandler(&spStream, &apToCopyFrom->spStream);

        void* texture = apToCopyFrom->pRendererTexture;
        pRendererTexture = texture;
        BSGraphics_Renderer_IncRef_Texture(&BSGraphics_gRenderer, texture);

        DesiredDegradeLevel = apToCopyFrom->DesiredDegradeLevel;
        StaticTextureIndexed* dst = this;
        const StaticTextureIndexed* srcTex = apToCopyFrom;
        dst->m_bIsDDX = srcTex->m_bIsDDX;
        dst->m_bIsSRGB = srcTex->m_bIsSRGB;
    }
    else {
        uiMipCount = apToCopyFrom->uiMipCount;
        uiSliceCount = 0;
        LoadDesc* descs = new LoadDesc[apToCopyFrom->uiLoadCount];

        uint32_t i;
        for (i = 0; i < apToCopyFrom->uiLoadCount; ++i) {
            const BSResourceID& id = static_cast<BSResourceID*>(apToCopyFrom->ContainedIDs.data)[i];
            LoadDesc& desc = descs[i];
            desc.SetID(id);
            descs[i].index = i;
            descs[i].priority = 0;
            descs[i].success = false;
        }

        vtbl->StartLoadSlices(this, descs, apToCopyFrom->uiLoadCount, i);
        delete[] descs;
    }
}
}   // namespace ns_BSTextureArray_StaticTextureIndexed_CopyFrom

// @f4 0x141ce6d20  bsmain/BSTextureArray.cpp:1660
namespace ns_BSTextureArray_StaticTextureIndexed_FindSlice {
// The engine's dynamic array over the shared bases.  src: RTTI (class key)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t index) { return this->data[index]; }
    const T& operator[](uint32_t index) const { return static_cast<const T*>(this->data)[index]; }
};

namespace BSResource
{
    // src: PDB 1.10.155
    struct FileID
    {
        unsigned int uiFile;
        unsigned int uiExt;

        // The file and extension hashes as one 64-bit key.  src: reasoned name
        uint64_t QKey() const { return (static_cast<uint64_t>(uiExt) << 32) | uiFile; }
        bool operator==(const FileID& arRHS) const { return QKey() == arRHS.QKey(); }
    };

    // src: PDB 1.10.155
    struct ID : FileID
    {
        unsigned int uiDir;

        bool operator==(const ID& arRHS) const { return FileID::operator==(arRHS) & (uiDir == arRHS.uiDir); }
    };
}

// src: RTTI
// src: RTTI; field offsets from public modding-community layouts, field names reasoned
class NiTexture : public NiObject
{
public:
    const char* pName;
    unsigned int uiFormat;
    unsigned int uiFlags;
    NiTexture* pPrev;
    NiTexture* pNext;
    void* pSourceData;
    void* pRendererData;
    unsigned short usWidth;
    unsigned short usHeight;
    unsigned int uiMipLevels;
};

class BSTextureArray
{
public:
    // src: PDB 1.10.155
    class StaticTexture : public NiTexture
    {
    public:
        unsigned int uiSliceCount;
        unsigned int uiMipCount;
        unsigned int uiLoadCount;
        volatile unsigned int uiStreamLoadedCount;
        unsigned int uiLooseLoadedCount;
        unsigned int uiFailureCount;
    };

    // src: PC_PDB_2019 0x141ce6d20 (layout)
    class StaticTextureIndexed : public StaticTexture
    {
    public:
        BSTArray<BSResource::ID, BSTArrayHeapAllocator> ContainedIDs;

        unsigned int FindSlice(BSResource::ID const& arID) const;
    };
};

// src: PC_PDB_2019 0x141ce6d20
unsigned int BSTextureArray::StaticTextureIndexed::FindSlice(BSResource::ID const& arID) const
{
    unsigned int uiSlice = 0xFFFFFFFF;
    for (unsigned int i = 0; i < uiSliceCount; ++i)
    {
        if (ContainedIDs[i] == arID)
        {
            uiSlice = i;
            break;
        }
    }
    return uiSlice;
}
}   // namespace ns_BSTextureArray_StaticTextureIndexed_FindSlice

// @f4 0x141ce70e0  bsmain/BSTextureArray.cpp:609
namespace ns_BSTextureArray_lambda_8b65be40_operator_call {
struct Slot
{
    uint8_t data[0x20];
};

struct LookupRecord
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    struct Slot* baseIndex;
};

struct Params
{
    void* first;
    void* second;
    LookupRecord* record;
};

extern uint8_t BSGraphics_gRenderer;

void BSGraphics_Renderer_AddTextureToArray(void* global, void* first, void* second, uint32_t index);

uint32_t BSTextureArray_lambda_8b65be40_operator_call(Params* params, Slot* apEntry)
{
    LookupRecord* record = params->record;
    void* second = params->second;
    uint32_t index = (uint16_t)(apEntry - record->baseIndex);
    void* first = params->first;
    BSGraphics_Renderer_AddTextureToArray(&BSGraphics_gRenderer, first, second, index);
    return index;
}
}   // namespace ns_BSTextureArray_lambda_8b65be40_operator_call

// @f4 0x141ce71b0  bsmain/BSQueuedResourceCollection.h:216
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_BSTextureDB;

void BSResource_Streamer_RescheduleEntry_NiTexture(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool BSTextureArray_lambda_aeb65394_operator_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_NiTexture((char*)BSTSingletonSDMBase_pinstanceS_BSTextureDB + 0x200, entry, owner->key);
    }
    return false;
}

// @f4 0x141ce7240  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSTextureArray_lambda_68aa4901_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool BSTextureArray_lambda_68aa4901_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
    return true;
}
}   // namespace ns_BSTextureArray_lambda_68aa4901_operator_call

// @f4 0x141ce7260  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSTextureArray_lambda_68aa4901_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* apManager, void* apArg);

bool BSTextureArray_lambda_68aa4901_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
	return true;
}
}   // namespace ns_BSTextureArray_lambda_68aa4901_helper_func_cdecl

// @f4 0x141ce7290  bscore/BSScrapArray.inl:84
namespace ns_BSScrapArray_BSTextureArray_MasterTexture_ctor {
extern void* BSTArray_BSTextureArray_MasterTexture_BSScrapArrayAllocator_ctor(void* destination, const void* source);

// src: reasoned name; delegates copying a pointer array into scratch-backed storage.
void* InitializeScratchArrayFromPointerArray(void* destination, const void* aCopy)
{
    BSTArray_BSTextureArray_MasterTexture_BSScrapArrayAllocator_ctor(destination, aCopy);
    return destination;
}
}   // namespace ns_BSScrapArray_BSTextureArray_MasterTexture_ctor

// @f4 0x141ce72b0  bscore/BSTArray.inl:121
namespace ns_BSTArray_BSTextureArray_MasterTexture_BSScrapArrayAllocator_ctor {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

class ScrapHeap;
namespace BSTextureArray {
class MasterTexture;
}

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 (layout)
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : pScrapHeap(0), pBuffer(0), uiAllocSize(0) {}

    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// BSTArrayBase::BSTArrayBase and BSTArrayBase::InitialReserve.  src: f4decomp_symbols.json
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, Unknown_Functor& functor, uint32_t count, uint32_t itemSize);

// A BSTArray<BSTextureArray::MasterTexture*> on the heap allocator.
class Unknown_Source : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTextureArray::MasterTexture* const* begin() const
    {
        BSTextureArray::MasterTexture* const* first;
        if (size == 0) {
            first = nullptr;
        } else {
            first = static_cast<BSTextureArray::MasterTexture* const*>(data);
        }
        return first;
    }
    BSTextureArray::MasterTexture* const* end() const
    {
        BSTextureArray::MasterTexture* const* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<BSTextureArray::MasterTexture* const*>(data) + size;
        }
        return last;
    }
};

// A BSScrapArray<BSTextureArray::MasterTexture*>.
class Unknown : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // Builds the array as a copy of a heap array.  src: PC_PDB_2019 0x141ce72b0 (converting copy constructor)
    Unknown* BSTArray_BSTextureArray_MasterTexture_BSScrapArrayAllocator_ctor(const Unknown_Source& aCopy);

    void InitialReserve(uint32_t count)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        BSTArrayBase_InitialReserve(this, functor, count, sizeof(BSTextureArray::MasterTexture*));
    }

    void Add(BSTextureArray::MasterTexture* const& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), uiAllocSize, sizeof(BSTextureArray::MasterTexture*));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (static_cast<BSTextureArray::MasterTexture**>(pBuffer) + index) BSTextureArray::MasterTexture*(item);
        }
    }
};

Unknown* Unknown::BSTArray_BSTextureArray_MasterTexture_BSScrapArrayAllocator_ctor(const Unknown_Source& aCopy)
{
    pScrapHeap = 0;
    pBuffer = 0;
    uiAllocSize = 0;
    BSTArrayBase_ctor(this);
    InitialReserve(aCopy.size);
    BSTextureArray::MasterTexture* const* item = aCopy.begin();
    BSTextureArray::MasterTexture* const* last = aCopy.end();
    for (; item != last; ++item) {
        Add(*item);
    }
    return this;
}
}   // namespace ns_BSTArray_BSTextureArray_MasterTexture_BSScrapArrayAllocator_ctor

// @f4 0x141ce73a0  bsmain/BSTextureArray.cpp:415
namespace ns_BSTextureArray_MasterTexture_AddDataFromTexture_lambda_465e89f1 {
namespace BSResource { struct FileID { unsigned int a; unsigned int b; }; struct ID : FileID { unsigned int uiDir; }; }
namespace BSTextureArray
{
class MasterTexture
{
public:
    struct PhysicalEntry
    {
        PhysicalEntry* pPrev;
        PhysicalEntry* pNext;
        unsigned int uiRefCount;
        unsigned int uiVirtualIndex;
        unsigned int uiFlag;
        unsigned int unk1c;
    };
    struct VirtualToPhysicalEntry
    {
        char unk00[0x10];
        PhysicalEntry* pPhysical;
        char unk18[8];
    };
    struct AddFunctor
    {
        BSResource::ID id;
        MasterTexture* pTexture;
    };
    char unk00[0x128];
    VirtualToPhysicalEntry* pVirtualToPhysical;
    char unk130[0x40];
    PhysicalEntry* PhysicalEntryA;
    PhysicalEntry* pFree;
    char unk180[0x1c];
    unsigned int uiUsedSlices;
private:
    unsigned int GetVirtualIndex(const BSResource::ID& arID, bool abCreate);
    unsigned int AddDataToPhysicalEntry(const BSResource::ID& arID, PhysicalEntry* apEntry);
public:
    unsigned int AddDataFromTexture(const BSResource::ID& arID, const AddFunctor& arActionFunctor);
};
// src: PC_PDB_2019 0x141ce73a0
unsigned int MasterTexture::AddDataFromTexture(const BSResource::ID& arID, const AddFunctor& arActionFunctor)
{
    unsigned int idx = GetVirtualIndex(arID, false);
    PhysicalEntry* e = pVirtualToPhysical[idx].pPhysical;
    if (!e)
    {
        e = pFree;
        if (e)
        {
            PhysicalEntry* next = e->pNext;
            if (next == e)
                pFree = 0;
            else
            {
                pFree = next;
                next->pPrev = e->pPrev;
                e->pPrev->pNext = next;
            }
            e->uiRefCount = 0;
            e->pNext = 0;
            e->pPrev = 0;
            e->uiFlag = 1;
            ++uiUsedSlices;
            e->uiVirtualIndex = idx;
            (&e->uiRefCount)[0] = 1;
            e->uiFlag = 0;
            pVirtualToPhysical[idx].pPhysical = e;
            return arActionFunctor.pTexture->AddDataToPhysicalEntry(arActionFunctor.id, e);
        }
        return 0xffffffff;
    }
    ++e->uiRefCount;
    return (unsigned short)(((char*)e - (char*)PhysicalEntryA) >> 5);
}
}
}   // namespace ns_BSTextureArray_MasterTexture_AddDataFromTexture_lambda_465e89f1

// @f4 0x141ce7480  bsmain/BSTextureArray.cpp:415
namespace ns_BSTextureArray_MasterTexture_AddDataFromTexture_lambda_8b65be40 {
// Pooled cache slot; free slots form a circular list.
struct PhysicalEntry
{
	PhysicalEntry* prev;	// 00
	PhysicalEntry* next;	// 08
	int refCount;			// 10
	unsigned int bucket;	// 14
	int pending;			// 18
	int unk1C;

	// Unlinked slot with no references.
	void Reset()
	{
		refCount = 0;
		next = 0;
		prev = 0;
	}
};

struct CacheBucket
{
	void* unk00;
	void* unk08;
	PhysicalEntry* slot;	// 10
	void* unk18;
};

struct MasterTexture;

// Request handed in by the caller: two values passed on, plus the cache that owns the slot.
struct SlotRequest
{
	void* first;
	void* second;
	MasterTexture* cache;
};

struct SlotRegistry;
extern SlotRegistry BSGraphics_gRenderer;
void BSGraphics_Renderer_AddTextureToArray(SlotRegistry* registry, void* first, void* second, unsigned int slotIndex);

struct MasterTexture
{
	uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
	uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
	uint64_t unk080, unk088, unk090, unk098, unk0A0, unk0A8, unk0B0, unk0B8;
	uint64_t unk0C0, unk0C8, unk0D0, unk0D8, unk0E0, unk0E8, unk0F0, unk0F8;
	uint64_t unk100, unk108, unk110, unk118, unk120;
	CacheBucket* buckets;		// 128
	uint64_t unk130, unk138, unk140, unk148, unk150, unk158, unk160, unk168;
	PhysicalEntry* slots;			// 170
	PhysicalEntry* freeSlots;		// 178
	uint64_t unk180, unk188, unk190;
	uint32_t unk198;
	int usedSlots;				// 19c

	unsigned int BSTextureArray_MasterTexture_GetVirtualIndex(const void* key, int flags);
	int BSTextureArray_MasterTexture_AddDataFromTexture_lambda_8b65be40(const void* key, SlotRequest* request);
};

// Returns the slot index for key: an existing slot gains a reference, otherwise
// a free slot is taken and registered. Returns -1 when no slot is free.
int MasterTexture::BSTextureArray_MasterTexture_AddDataFromTexture_lambda_8b65be40(const void* arID, SlotRequest* arActionFunctor)
{
	unsigned int bucket = BSTextureArray_MasterTexture_GetVirtualIndex(arID, 0);
	PhysicalEntry* slot = buckets[bucket].slot;
	if (!slot) {
		slot = freeSlots;
		if (slot) {
			PhysicalEntry* next = slot->next;
			if (next == slot) {
				freeSlots = 0;
			} else {
				freeSlots = next;
				next->prev = slot->prev;
				slot->prev->next = next;
			}
			slot->Reset();
			int& state = slot->pending;
			state = 1;
			++usedSlots;
			slot->bucket = bucket;
			slot->refCount = 1;
			state = 0;
			buckets[bucket].slot = slot;
			unsigned short slotIndex = (unsigned short)(slot - arActionFunctor->cache->slots);
			BSGraphics_Renderer_AddTextureToArray(&BSGraphics_gRenderer, arActionFunctor->first, arActionFunctor->second, slotIndex);
			return slotIndex;
		}
		return -1;
	}
	++slot->refCount;
	return (unsigned short)(slot - slots);
}
}   // namespace ns_BSTextureArray_MasterTexture_AddDataFromTexture_lambda_8b65be40

// @f4 0x141ce7690  bscore/bstarrayalg.inl:49
namespace ns_ArrayPartitionRecursive_lambda_b179ea54 {
// BSTArray<T, Allocator> itself is not in the shared headers yet.
template <class T, class Allocator>
struct BSTArray : Allocator, BSTArrayBase {
    T& operator[](size_t index) { return static_cast<T*>(this->data)[index]; }
};

struct TextureEntry {
    char pad[0x18];
    uint32_t sortKey;
    char pad2[4];
};

struct MasterTexture {
    char pad[0x128];
    TextureEntry* entries;
};

struct TextureSortLambda {
    MasterTexture* owner;
};

inline void SwapItems(unsigned int& a, unsigned int& b)
{
    unsigned int tmp = a;
    a = b;
    b = tmp;
}

// src: PC_PDB_2019 0x141ce7690
unsigned int ArrayPartitionRecursive(BSTArray<unsigned int, BSTArrayHeapAllocator>& arArray, const TextureSortLambda& arFunctor, unsigned int aiLowIndex, unsigned int aiHighIndex)
{
    size_t pivotIndex = aiLowIndex;
    unsigned int& pivotItem = arArray[pivotIndex];
    while (aiLowIndex < aiHighIndex) {
        TextureEntry* entries = arFunctor.owner->entries;
        unsigned int pivot = entries[pivotItem].sortKey;
        while (aiLowIndex < aiHighIndex && entries[arArray[aiHighIndex]].sortKey > pivot)
            --aiHighIndex;
        while (aiLowIndex < aiHighIndex) {
            if (entries[arArray[aiLowIndex]].sortKey > pivot) {
                SwapItems(arArray[aiLowIndex], arArray[aiHighIndex]);
                break;
            }
            ++aiLowIndex;
        }
    }
    unsigned int* pivotSlot = &arArray[pivotIndex];
    unsigned int* highSlot = &arArray[aiHighIndex];
    unsigned int saved = *pivotSlot;
    *pivotSlot = *highSlot;
    *highSlot = saved;
    return aiHighIndex;
}
}   // namespace ns_ArrayPartitionRecursive_lambda_b179ea54

// @f4 0x141ce7770  bscore/bstarrayalg.inl:75
unsigned int ArrayPartitionRecursive_lambda_b179ea54(SortedRange* range, void* items, unsigned int low, unsigned int high);

void ArrayQuickSortRecursive_lambda_b179ea54(SortedRange* range, void* items, unsigned int low, unsigned int high)
{
    while (low < high) {
        unsigned int split = ArrayPartitionRecursive_lambda_b179ea54(range, items, low, high);
        if (split != 0) {
            ArrayQuickSortRecursive_lambda_b179ea54(range, items, low, split - 1);
        }
        if (split >= range->count - 1) {
            break;
        }
        low = split + 1;
    }
}

// @f4 0x141ce7860  bscore/bstarrayalg.inl:99
namespace ns_QuickSort_unsigned_int_lambda_b179ea54_BSTArrayHeapAllocator {
uint32_t ArrayPartitionRecursive_lambda_b179ea54(CountedList* list, void* key, uint32_t first, uint32_t last);
void ArrayQuickSortRecursive_lambda_b179ea54(CountedList* list, void* key, uint32_t first, uint32_t last);

void QuickSort_unsigned_int_lambda_b179ea54_BSTArrayHeapAllocator(CountedList* arArray, void* arFunctor) {
    uint32_t count = arArray->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = ArrayPartitionRecursive_lambda_b179ea54(arArray, arFunctor, 0, last);
            if (found != 0) {
                ArrayQuickSortRecursive_lambda_b179ea54(arArray, arFunctor, 0, found - 1);
            }
            if (found < arArray->count - 1) {
                ArrayQuickSortRecursive_lambda_b179ea54(arArray, arFunctor, found + 1, last);
            }
        }
    }
}
}   // namespace ns_QuickSort_unsigned_int_lambda_b179ea54_BSTArrayHeapAllocator

// @f4 0x141ce7900  bssystem/BSTBTreeFile.h:784
namespace ns_BSBTreeFile_BPTree_ctor_MasterTextureDB {
// src: reasoned name
struct Owner;

// A 0x800-byte block whose last dword holds flags.  src: reasoned name
struct Block {
    char unknown000[0x7fc];
    uint32_t flags;
};

bool BSBTreeFile_MemoryPager_AcquireRoot(Owner* owner, Block** block, void** cursor, uint32_t* isNew);

// The walk position.  src: reasoned name
struct WalkState {
    Block* block;
    void* cursor;
    WalkState() : block(0) {}
};

// Walks an owner's blocks.  src: reasoned name
struct BlockWalker {
    Owner* owner;
    WalkState state;
    uint32_t index;
    uint32_t count;

    BlockWalker(Owner* owner);
};

BlockWalker::BlockWalker(Owner* owner)
    : owner(owner), index(0), count(0)
{
    state.cursor = 0;
    Block* first = 0;
    uint32_t uifresh = 0;
    bool found = BSBTreeFile_MemoryPager_AcquireRoot(this->owner, &first, &state.cursor, &uifresh);
    state.block = first;
    if (uifresh)
        first->flags = 0x80000000;
    count += found;
}
}   // namespace ns_BSBTreeFile_BPTree_ctor_MasterTextureDB

// @f4 0x141ce7970  bssystem/BSTBTreeFile.h:784
namespace ns_BSBTreeFile_BPTree_ctor_MasterTexture {
// src: reasoned name
struct Owner;

// A 0x800-byte block whose last dword holds flags.  src: reasoned name
struct Block {
    char unknown000[0x7fc];
    uint32_t flags;
};

bool BSBTreeFile_MemoryPager_AcquireRoot(Owner* owner, Block** block, void** cursor, uint32_t* isNew);

// The walk position.  src: reasoned name
struct WalkState {
    Block* block;
    void* cursor;
    WalkState() : block(0) {}
};

// Walks an owner's blocks.  src: reasoned name
struct BlockWalker {
    Owner* owner;
    WalkState state;
    uint32_t index;
    uint32_t count;

    BlockWalker(Owner* owner);
};

BlockWalker::BlockWalker(Owner* owner)
    : owner(owner), index(0), count(0)
{
    state.cursor = 0;
    Block* first = 0;
    uint32_t uifresh = 0;
    bool found = BSBTreeFile_MemoryPager_AcquireRoot(this->owner, &first, &state.cursor, &uifresh);
    state.block = first;
    if (uifresh)
        first->flags = 0x80000000;
    count += found;
}
}   // namespace ns_BSBTreeFile_BPTree_ctor_MasterTexture

// @f4 0x141ce79e0  bscore/BSTArray.inl:43
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_BSTextureArray_MasterTexture_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_BSTextureArray_MasterTexture_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}

// @f4 0x141ce7a60  bscore/BSTArray.inl:43
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_BSTextureArray_MasterTexture: construct the array allocator and base, then return it.
void* BSTArray_ctor_BSTextureArray_MasterTexture(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}

// @f4 0x141ce7f60  bsmain/BSTextureArray.cpp:563
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSTextureArray_MasterTexture_ctor_uint {
#define BSTARRAY_SPECIAL_MEMBERS

struct BSReadWriteLock {
  unsigned uiWriterThread;
  volatile unsigned uiLock;
  BSReadWriteLock() throw();
};

namespace BSBTreeFile {
class MemoryPager {
public:
  bool AcquireRoot(void *&, unsigned __int64 &, unsigned &) throw();

protected:
  MemoryPager(unsigned, unsigned) throw();
  unsigned uiPageSize;
};
} // namespace BSBTreeFile
namespace BSGraphics {
class Renderer {
public:
  static bool IsFormatSRGB(unsigned) throw();
};
} // namespace BSGraphics
template <class T> struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
  BSTArray() throw() {}
  explicit BSTArray(unsigned n) throw() {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> f(this);
    InitialReserve(f, n, sizeof(T));
  }
};

class NiTexture : public NiObject {
protected:
  const char *m_kName;
  unsigned uiFlags;
  NiTexture *m_pkPrev, *m_pkNext;
  void *spStream, *pRendererTexture;
  unsigned char DesiredDegradeLevel, SavedDegradeLevel;
  bool m_bIsDDX : 1;
  bool m_bIsSRGB : 1;
};
namespace BSTextureArray {
struct Info {
  unsigned uiWidth, uiHeight, uiFormat, uiUserKey;
  Info() {}
  Info(const Info &o)
      : uiWidth(o.uiWidth), uiHeight(o.uiHeight), uiFormat(o.uiFormat),
        uiUserKey(o.uiUserKey) {}
};
class Texture : public NiTexture {
protected:
  Texture(const Info &arInfo) throw();

public:
  virtual ~Texture() throw();
  float *pfLODLevel;
  void *pLODLevelsBuffer;
  bool bDirty;
};
struct PagerType : BSBTreeFile::MemoryPager {
  PagerType() : MemoryPager(0, 2048) {}
};
struct Tree {
  struct RootPage {
    char entries[2044];
    unsigned header;
  };
  struct Head {
    PagerType *pg;
    void *root;
  } head;
  unsigned __int64 rootIdx;
  unsigned uiActive, uiDepth;
  Tree(PagerType *p) : rootIdx(0), uiActive(0), uiDepth(0) {
    Head init = {p, 0};
    head = init;
    void *page = 0;
    unsigned fresh = 0;
    bool acquired = head.pg->AcquireRoot(page, rootIdx, fresh);
    head.root = page;
    if (fresh)
      static_cast<RootPage *>(page)->header = 0x80000000;
    uiDepth += acquired;
  }
};
struct Cursor {
  struct PageEntry {
    void *pPage;
    unsigned __int64 uiPageIndex;
    PageEntry() : pPage(0), uiPageIndex(0) {}
  };
  PageEntry aPages[7];
  unsigned auiPositions[6];
  unsigned uiDepth, uiLeafPos;
  Cursor() : uiDepth(0), uiLeafPos(0) {
    memset(auiPositions, 0, sizeof(auiPositions));
  }
};

class MasterTexture;
} // namespace BSTextureArray

class BSTextureArray::MasterTexture : public BSTextureArray::Texture {
public:
  MasterTexture(const Info &arInfo, unsigned auiRequiredSliceCount);
  virtual ~MasterTexture() throw();

private:
  void Initialize() throw();

public:
  struct PhysicalEntry;
  struct VirtualToPhysicalEntry {
    unsigned ID[3], uiRefCount;
    PhysicalEntry *pEntry;
    unsigned uiPriority, uiLastPrefetchFrame;
  };
  struct Cursor Cursor;
  Info CreationInfo;
  PagerType Pg;
  Tree IDToVirtualTree;
  BSTArray<VirtualToPhysicalEntry> VirtualToPhysicalA;
  BSTArray<unsigned> VirtualPriorizedA;
  BSTArray<unsigned> VirtualAvailableA;
  PhysicalEntry *PhysicalEntryA;
  PhysicalEntry *pFree;
  PhysicalEntry *pLRU;
  MasterTexture *pNext;
  BSReadWriteLock Lock;
  unsigned uiTotalEntry;
  unsigned uiUsedSlices;
  bool bMappingPending;
};

// src: PC_PDB_2019 0x141ce7f60
BSTextureArray::MasterTexture::MasterTexture(const Info &arInfo,
                                             unsigned auiRequiredSliceCount)
    : Texture(arInfo), CreationInfo(arInfo), IDToVirtualTree(&Pg),
      VirtualToPhysicalA(auiRequiredSliceCount),
      VirtualPriorizedA(auiRequiredSliceCount), PhysicalEntryA(0), pFree(0),
      pLRU(0), pNext(0), Lock(), uiTotalEntry(auiRequiredSliceCount),
      uiUsedSlices(0), bMappingPending(false) {
  m_bIsSRGB = BSGraphics::Renderer::IsFormatSRGB(arInfo.uiFormat);
  Initialize();
}
}   // namespace ns_BSTextureArray_MasterTexture_ctor_uint
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x141ce83a0  bsmain/BSTextureArray.cpp:61
void BSBTreeFile_MemoryPager_ctor(void*, int, int);

void* BSTextureArray_PagerType_ctor(void* apArg1)
{
    BSBTreeFile_MemoryPager_ctor(apArg1, 0, 0x800);
    return apArg1;
}

// @f4 0x141ce8440
namespace ns_BSScrapArray_BSTextureArray_MasterTexture_dtor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_BSTextureArray_MasterTexture_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_BSTextureArray_MasterTexture_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSScrapArray_BSTextureArray_MasterTexture_dtor

// @f4 0x141ce8470  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTextureArray_MasterTexture_BSScrapArrayAllocator_dtor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_BSTextureArray_MasterTexture_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_BSTextureArray_MasterTexture_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_BSTextureArray_MasterTexture_BSScrapArrayAllocator_dtor

// @f4 0x141ce84a0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTextureArray_MasterTexture_BSTArrayHeapAllocator_dtor {
struct BSTextureArray_MasterTexture;  // BSTextureArray::MasterTexture
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTextureArray::MasterTexture*, BSTArrayHeapAllocator>
struct BSTextureArray_MasterTexturePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTextureArray_MasterTexture_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTextureArray_MasterTexturePtrArray::BSTArray_BSTextureArray_MasterTexture_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTextureArray_MasterTexture_BSTArrayHeapAllocator_dtor

// @f4 0x141ce84e0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_VirtualToPhysicalEntry {
struct BSTextureArray_MasterTexture_VirtualToPhysicalEntry;  // BSTextureArray::MasterTexture::VirtualToPhysicalEntry
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTextureArray::MasterTexture::VirtualToPhysicalEntry, BSTArrayHeapAllocator>
struct BSTextureArray_MasterTexture_VirtualToPhysicalEntryArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_VirtualToPhysicalEntry();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTextureArray_MasterTexture_VirtualToPhysicalEntryArray::BSTArray_dtor_VirtualToPhysicalEntry()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_VirtualToPhysicalEntry

// @f4 0x141ce8520  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BSTextureArray_MasterTexture {
struct Elem { RefBase* obj; };

struct ScrapArr {
    Elem* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArrayHeapAllocator_dtor();
    void BSTArray_dtor_BSTextureArray_MasterTexture();
};

void BSTArrayBase_dtor(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr::BSTArray_dtor_BSTextureArray_MasterTexture() {
    Elem* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        BSTArrayHeapAllocator_Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(&size);
    BSTArrayHeapAllocator_dtor();
}
}   // namespace ns_BSTArray_dtor_BSTextureArray_MasterTexture

// @f4 0x141ce8640  bsmain/BSTextureArray.cpp:573
namespace ns_BSTextureArray_MasterTexture_dtor {
extern "C" void MemoryManager_Deallocate(void* manager, void* block, bool annotate) throw();
extern "C" void MemoryManager_UpdateInitState(char* buffer, unsigned* fence) throw();
extern "C" void BSReadWriteLock_LockForWrite(void* lock) throw();
extern "C" void BSReadWriteLock_UnlockWrite(void* lock) throw();
extern "C" void BSTArrayBase_dtor(BSTArrayBase* base) throw();
extern "C" void BSTArrayHeapAllocator_Deallocate(void* allocator) throw();
extern "C" void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator) throw();
extern "C" void BSBTreeFile_MemoryPager_dtor(void* pager) throw();
extern "C" void BSTextureArray_Texture_dtor(void* texture) throw();
extern "C" void BSTextureArray_MasterTextureDB_RemoveAt(void* database, const void* info, void* texture) throw();

extern const unsigned char BSTextureArray_MasterTexture_vftable[];
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureArray;

struct MasterTexture
{
    struct CursorPage
    {
        unsigned __int64 reserved;
        unsigned __int64 uiPageIndex;
    };

    struct MasterCursor
    {
        CursorPage pageA[7];
        unsigned int uiPosA[7];
        unsigned int uiDepth;
    };

    struct CreationInfo
    {
        unsigned char bytes[0x10];
    };

    struct ArrayStorage
    {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase base;
    };

    const unsigned char* vtable;
    char beforeCursor[0x58];
    MasterCursor cursor;
    CreationInfo creationInfo;
    char pager[8];
    char beforeArrays[0x20];
    ArrayStorage virtualToPhysical;
    ArrayStorage virtualPriorized;
    ArrayStorage virtualAvailable;
    void* physicalEntryA;
    void* pFree;
    void* pLRU;
    void* pNext;
    void* lock;
};

struct WriteGuard
{
    void* pLock;

    explicit WriteGuard(void* lock) throw() : pLock(lock)
    {
        BSReadWriteLock_LockForWrite(pLock);
    }

    ~WriteGuard() throw()
    {
        if (pLock != nullptr)
        {
            BSReadWriteLock_UnlockWrite(pLock);
        }
    }
};

// src: PC_PDB_2019 0x141ce8640
extern "C" void BSTextureArray_MasterTexture_dtor(MasterTexture* self)
{
    self->vtable = BSTextureArray_MasterTexture_vftable;

    {
        WriteGuard guard(&self->lock);

        unsigned int depth = self->cursor.uiDepth;
        if (depth != 0)
        {
            unsigned int index = depth - 1;
            do
            {
                self->cursor.pageA[index].uiPageIndex = 0;
                self->cursor.uiPosA[index] = 0;
            } while (index-- != 0);
            self->cursor.uiDepth = 0;
        }

        BSTextureArray_MasterTextureDB_RemoveAt(BSTSingletonSDMBase_pinstanceS_BSTextureArray, &self->creationInfo, self);

        void* physical = self->physicalEntryA;
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, physical, false);
    }

    MasterTexture::ArrayStorage* available = &self->virtualAvailable;
    if (available->allocator.data != nullptr)
    {
        BSTArrayHeapAllocator_Deallocate(&available->allocator);
        available->base.size = 0;
    }
    BSTArrayBase_dtor(&available->base);
    BSTArrayHeapAllocator_dtor(&available->allocator);

    MasterTexture::ArrayStorage* prioritized = &self->virtualPriorized;
    if (prioritized->allocator.data != nullptr)
    {
        BSTArrayHeapAllocator_Deallocate(&prioritized->allocator);
        prioritized->base.size = 0;
    }
    BSTArrayBase_dtor(&prioritized->base);
    BSTArrayHeapAllocator_dtor(&prioritized->allocator);

    MasterTexture::ArrayStorage* mapped = &self->virtualToPhysical;
    if (mapped->allocator.data != nullptr)
    {
        BSTArrayHeapAllocator_Deallocate(&mapped->allocator);
        mapped->base.size = 0;
    }
    BSTArrayBase_dtor(&mapped->base);
    BSTArrayHeapAllocator_dtor(&mapped->allocator);

    BSBTreeFile_MemoryPager_dtor(self->pager);
    BSTextureArray_Texture_dtor(self);
}
}   // namespace ns_BSTextureArray_MasterTexture_dtor

// @f4 0x141ce8b20
namespace ns_NiPointer_BSTextureArray_MasterTexture_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* NiPointer_BSTextureArray_MasterTexture_scalar_deleting_dtor(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[0]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_NiPointer_BSTextureArray_MasterTexture_scalar_deleting_dtor

// @f4 0x141ce8b90
namespace ns_BSTextureArray_MasterTextureDB_Entry_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTextureArray_MasterTextureDB_Entry_scalar_deleting_dtor(void* apArg1, unsigned char apArg2)
{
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
}   // namespace ns_BSTextureArray_MasterTextureDB_Entry_scalar_deleting_dtor

// @f4 0x141ce8be0
namespace ns_BSTextureArray_MasterTexture_IDToVirtualEntry_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTextureArray_MasterTexture_IDToVirtualEntry_scalar_deleting_dtor(void* apArg1, unsigned char apArg2)
{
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
}   // namespace ns_BSTextureArray_MasterTexture_IDToVirtualEntry_scalar_deleting_dtor

// @f4 0x141ce8c30
namespace ns_BSTextureArray_MasterTexture_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSTextureArray_MasterTexture_dtor(void*, int);

void* BSTextureArray_MasterTexture_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSTextureArray_MasterTexture_dtor(apArg1, apArg2);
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
}   // namespace ns_BSTextureArray_MasterTexture_scalar_deleting_dtor

// @f4 0x141ce8c90
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSTextureArray_MasterTextureDB_dtor(void*, int);

void* BSTextureArray_MasterTextureDB_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSTextureArray_MasterTextureDB_dtor(apArg1, apArg2);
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

// @f4 0x141ce8cf0
namespace ns_BSTextureArray_StaticTexture_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// BSTextureArray::Texture's destructor, called on the derived object.
void NiTexture_dtor(void* texture);

namespace BSTextureArray
{
	// src: RTTI (BSTextureArray::StaticTexture, vtable slot 0 is its scalar deleting destructor)
	class StaticTexture
	{
	public:
		virtual ~StaticTexture() { NiTexture_dtor(this); }

		void* BSTextureArray_StaticTexture_scalar_deleting_dtor(unsigned int flags);
	};

	void* StaticTexture::BSTextureArray_StaticTexture_scalar_deleting_dtor(unsigned int flags)
	{
		this->StaticTexture::~StaticTexture();
		if (flags & 1) {
			if (MemoryManager_Instance_uiinitFence != 2)
				MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
			MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
		}
		return this;
	}
}
}   // namespace ns_BSTextureArray_StaticTexture_scalar_deleting_dtor

// @f4 0x141ce8d50
namespace ns_BSTextureArray_StaticTextureIndexed_scalar_deleting_dtor {
struct MemoryManager;
struct StaticTextureIndexed;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence; // 2 once the memory manager is initialised

void BSTextureArray_StaticTextureIndexed_dtor(StaticTextureIndexed* texture);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, uint32_t alignment);

inline void FreeMemory(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
}

struct StaticTextureIndexed
{
    void* vtable;

    StaticTextureIndexed* BSTextureArray_StaticTextureIndexed_scalar_deleting_dtor(uint32_t flags);
};

// Scalar deleting destructor: tears the object down and frees its memory when bit 0 of flags is set.
StaticTextureIndexed* StaticTextureIndexed::BSTextureArray_StaticTextureIndexed_scalar_deleting_dtor(uint32_t flags)
{
    BSTextureArray_StaticTextureIndexed_dtor(this);
    if (flags & 1)
    {
        FreeMemory(this);
    }
    return this;
}
}   // namespace ns_BSTextureArray_StaticTextureIndexed_scalar_deleting_dtor

// @f4 0x141ce8db0
namespace ns_BSTextureArray_Texture_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSTextureArray_Texture_dtor(void*, int);

void* BSTextureArray_Texture_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSTextureArray_Texture_dtor(apArg1, apArg2);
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
}   // namespace ns_BSTextureArray_Texture_scalar_deleting_dtor

// @f4 0x141ce9050  bsmain/BSTextureArray.cpp:597
namespace ns_BSTextureArray_MasterTexture_AddDataFromTexture_BSGraphics {
struct TextureDevice;
struct TextureSource;
struct Texture;
struct MasterTexture;

struct TextureLock
{
    uint32_t threadId;
    uint32_t depth;
};

struct TextureCopyContext
{
    TextureSource* source;
    Texture* destination;
    MasterTexture* array;
};

struct Texture
{
    uint8_t& Format()
    {
        return reinterpret_cast<uint8_t*>(this)[0x3d];
    }
};

extern TextureDevice BSGraphics_gRenderer;
void BSReadWriteLock_LockForWrite(TextureLock* lock);
void BSReadWriteLock_UnlockWrite(TextureLock* lock);
Texture* BSGraphics_Renderer_CreateTextureArrayEmpty_Texture(TextureDevice* device, TextureSource* source, uint32_t layers);
bool BSGraphics_Renderer_CanTextureDegrade(TextureDevice* device, Texture* texture);
int32_t BSTextureArray_MasterTexture_AddDataFromTexture_lambda_8b65be40(MasterTexture* array, const void* key, const TextureCopyContext& copy);

struct TextureArrayTail
{
    TextureLock lock;
    uint32_t layerCount;
};

struct TextureLockGuard
{
    TextureLock* lock;

    void Enter(TextureLock* target)
    {
        lock = target;
        BSReadWriteLock_LockForWrite(lock);
    }

    void Leave()
    {
        if (lock)
        {
            BSReadWriteLock_UnlockWrite(lock);
        }
    }
};

struct MasterTexture
{
    const void* vtable;
    uint32_t referenceCount;
    const char* name;
    uint32_t flags;
    void* rendererData;
    void* sourceData;
    void* streamingData;
    Texture* master;
    uint8_t masterFormat;

    TextureArrayTail& ArrayState()
    {
        return *reinterpret_cast<TextureArrayTail*>(reinterpret_cast<char*>(this) + 0x190);
    }

    int32_t BSTextureArray_MasterTexture_AddDataFromTexture_BSGraphics(const void* key, TextureSource* source);
};

int32_t MasterTexture::BSTextureArray_MasterTexture_AddDataFromTexture_BSGraphics(const void* arID, TextureSource* apRendererTexture)
{
    TextureLockGuard guard;
    guard.Enter(&ArrayState().lock);
    Texture* texture = master;
    if (!texture)
    {
        texture = BSGraphics_Renderer_CreateTextureArrayEmpty_Texture(&BSGraphics_gRenderer, apRendererTexture, ArrayState().layerCount);
        master = texture;
        if (BSGraphics_Renderer_CanTextureDegrade(&BSGraphics_gRenderer, texture))
        {
            flags |= 0x40;
        }
        else
        {
            flags &= ~0x40u;
        }
        masterFormat = texture->Format();
    }
    TextureCopyContext copy = { apRendererTexture, texture, this };
    int32_t result = BSTextureArray_MasterTexture_AddDataFromTexture_lambda_8b65be40(this, arID, copy);
    guard.Leave();
    return result;
}
}   // namespace ns_BSTextureArray_MasterTexture_AddDataFromTexture_BSGraphics

// @f4 0x141ce9120  bsmain/BSTextureArray.cpp:477
namespace ns_BSTextureArray_MasterTexture_AddDataToPhysicalEntry {
// Shared layout names follow the 1.10.155 symbols.
namespace BSResource
{
struct FileID
{
    unsigned int uiFile;
    unsigned int uiExt;
};

struct ID : FileID
{
    unsigned int uiDir;
};
}

namespace BSGraphics
{
struct TextureHeader
{
    union
    {
        unsigned __int64 ui64;
        struct
        {
            unsigned short uiHeight;
            unsigned short uiWidth;
            unsigned char uiMipCount;
            unsigned char uiFormat;
            unsigned char uiFlags;
            unsigned char uiTilemode;
        };
    };
};

struct Texture
{
    void* pSRView;
    void* pTexture2D;
    void* pUAView;
    void* pStreamData;
    void* pRequestEventToWait;
    TextureHeader Header;
    unsigned int PendingRequests;
    unsigned int uiRefCount;
    unsigned int uiCreationFrame;
    unsigned char uiMinLOD;
    unsigned char uiDegradeLevel;
    unsigned char usDesiredDegradeLevel;
    unsigned char usFlags;
};
}

struct BSTextureStreamer
{
struct TextureDescHeader
{
    BSResource::ID ID;
    unsigned char ucDataFileIndex;
    unsigned char ucChunkCount;
    unsigned short usChunkOffset;
};

struct ChunkDesc
{
    unsigned __int64 uiDataFileOffset;
    unsigned int uiSize;
    unsigned int uiUncompressedSize;
    unsigned short usMipFirst;
    unsigned short usMipLast;
    unsigned int uiPadding;
};

struct NativeDesc : TextureDescHeader
{
    BSGraphics::TextureHeader Info;
    ChunkDesc ChunkA[4];
    BSFixedString StreamName;
};
};

struct BSTextureArray
{
struct MasterTexture
{
    struct PhysicalEntry
    {
        PhysicalEntry* pLeft;
        PhysicalEntry* pRight;
        unsigned int uiPinCount;
        unsigned int uiVirtualIndex;
        volatile unsigned int uiReadComplete;
    };

    unsigned char padToFlags[0x18];
    unsigned int uiFlags;
    unsigned char padToRenderer[0x1c];
    BSGraphics::Texture* pRendererTexture;
    unsigned char DesiredDegradeLevel;
    unsigned char SavedDegradeLevel;
    unsigned char m_bIsDDX : 1;
    unsigned char m_bIsSRGB : 1;
    unsigned char padToPhysicalEntries[0x12d];
    PhysicalEntry* PhysicalEntryA;
    unsigned char padToTotalEntry[0x20];
    unsigned int uiTotalEntry;
};
};

extern "C" unsigned char BSGraphics_gRenderer[];

void BSFixedString_ctor(BSFixedString* streamName);
void BSFixedString_dtor(BSFixedString* streamName);
void BSTextureStreamer_ChunkDesc_ctor(BSTextureStreamer::ChunkDesc* chunk);
void BSTextureStreamer_ChunkDesc_dtor(BSTextureStreamer::ChunkDesc* chunk);
void BSTextureStreamer_TextureDescHeader_ctor_ushort(BSTextureStreamer::TextureDescHeader* desc, unsigned short usChunkOffset);
void BSTextureStreamer_TextureDescHeader_dtor(BSTextureStreamer::TextureDescHeader* desc);
bool BSTextureStreamer_GetDesc(const BSResource::ID* arID, BSTextureStreamer::NativeDesc* desc);
bool BSTextureStreamer_RequestLoadForArraySlice(BSTextureArray::MasterTexture* master, BSTextureStreamer::NativeDesc* desc, unsigned short uiSlice, int a4, volatile unsigned int* puiReadComplete);
BSGraphics::Texture* BSGraphics_Renderer_CreateTextureArrayEmpty_TextureHeader_BSGraphicsRenderer_2(void* renderer, BSGraphics::TextureHeader* info, unsigned int uiTotalEntry);
void BSGraphics_Renderer_SetSRGB(BSGraphics::TextureHeader* info, unsigned char isSRGB);
bool BSGraphics_Renderer_CanTextureDegrade(void* renderer, BSGraphics::Texture* texture);

// BSTextureArray::MasterTexture::AddDataToPhysicalEntry  // src: PDB 1.10.155
unsigned int BSTextureArray_MasterTexture_AddDataToPhysicalEntry(BSTextureArray::MasterTexture* master, const BSResource::ID* arID, BSTextureArray::MasterTexture::PhysicalEntry* apEntry)
{
    BSTextureStreamer::NativeDesc desc;
    BSTextureStreamer_TextureDescHeader_ctor_ushort(&desc, 0);
    desc.Info.ui64 = 0;

    BSTextureStreamer::ChunkDesc* chunk = desc.ChunkA;
    int initCount = 3;
    do
    {
        BSTextureStreamer_ChunkDesc_ctor(chunk);
        ++chunk;
    } while (--initCount >= 0);

    BSFixedString_ctor(&desc.StreamName);
    desc.usChunkOffset = 24;

    unsigned int uiSlice = 0xFFFFFFFF;
    if (BSTextureStreamer_GetDesc(arID, &desc))
    {
        BSGraphics_Renderer_SetSRGB(&desc.Info, master->m_bIsSRGB);
        if (master->pRendererTexture == nullptr)
        {
            BSGraphics::Texture* texture = BSGraphics_Renderer_CreateTextureArrayEmpty_TextureHeader_BSGraphicsRenderer_2(BSGraphics_gRenderer, &desc.Info, master->uiTotalEntry);
            if (texture != nullptr)
            {
                master->pRendererTexture = texture;
                if (BSGraphics_Renderer_CanTextureDegrade(BSGraphics_gRenderer, texture))
                    master->uiFlags |= 0x40;
                else
                    master->uiFlags &= ~0x40;
                master->DesiredDegradeLevel = texture->uiDegradeLevel;
            }
        }
        apEntry->uiReadComplete = 0;
        if (BSTextureStreamer_RequestLoadForArraySlice(master, &desc, (unsigned short)(((char*)apEntry - (char*)master->PhysicalEntryA) >> 5), 0, &apEntry->uiReadComplete))
            uiSlice = (unsigned short)(((char*)apEntry - (char*)master->PhysicalEntryA) >> 5);
    }

    BSFixedString_dtor(&desc.StreamName);
    BSTextureStreamer::ChunkDesc* chunkEnd = desc.ChunkA + 4;
    int destroyCount = 3;
    do
    {
        --chunkEnd;
        BSTextureStreamer_ChunkDesc_dtor(chunkEnd);
    } while (--destroyCount >= 0);
    BSTextureStreamer_TextureDescHeader_dtor(&desc);
    return uiSlice;
}
}   // namespace ns_BSTextureArray_MasterTexture_AddDataToPhysicalEntry

// @f4 0x141ce94e0  bssystem/BSTBTreeFile.h:1894
namespace ns_BSBTreeFile_PGFSEDL_BalancedInsert_MasterTextureDB {
// src: PC_PDB_2019 0x141ce94e0
namespace BSTextureArray {
class MasterTexture;

struct Info {
    unsigned int uiWidth;
    unsigned int uiHeight;
    unsigned int uiFormat;
    unsigned int uiUserKey;

    Info(const Info& arOther)
        : uiWidth(arOther.uiWidth),
          uiHeight(arOther.uiHeight),
          uiFormat(arOther.uiFormat),
          uiUserKey(arOther.uiUserKey) {}
};

namespace MasterTextureDB {
struct Entry {
    Info Key;
    MasterTexture* pValue;
};
}
}

namespace BSBTreeFile {
template<class Key, int PageSize>
struct PageBasics {
    struct InteriorNode {
        enum {
            eMaxKeys = (PageSize - sizeof(unsigned int) - sizeof(unsigned __int64)) /
                       (sizeof(Key) + sizeof(unsigned __int64))
        };
        Key KeyA[eMaxKeys];
        unsigned __int64 uiPageIndexA[eMaxKeys + 1];
    };

    static unsigned int* QFlagsAddr(void* apPage) {
        return static_cast<unsigned int*>(apPage) + PageSize / sizeof(unsigned int) - 1;
    }

    static const unsigned int* QFlagsAddr(const void* apPage) {
        return static_cast<const unsigned int*>(apPage) + PageSize / sizeof(unsigned int) - 1;
    }
};

template<class Entry, class Key, int PageSize>
struct PGFSEDL : public PageBasics<Key, PageSize> {
    enum {
        eMaxEntries = ((PageSize - sizeof(unsigned int)) / sizeof(Entry)) & ~1u
    };

    struct LeafNode {
        Entry EntryA[eMaxEntries];
    };

    static unsigned int QActiveCount(const LeafNode* apNode) {
        return *PageBasics<Key, PageSize>::QFlagsAddr(apNode) & 0x7fffffffu;
    }

    static void SetActiveCount(LeafNode* apNode, unsigned int auiCount) {
        *PageBasics<Key, PageSize>::QFlagsAddr(apNode) = auiCount | 0x80000000u;
    }

    static void MoveToNode(LeafNode* __restrict apDest, unsigned int auiDestPos,
                           LeafNode* __restrict apSrc, unsigned int auiSourcePos,
                           unsigned int auiCount) {
        if (auiCount) {
            unsigned int uiBytes = auiCount * static_cast<unsigned int>(sizeof(Entry));
            memcpy_s(&apDest->EntryA[auiDestPos], uiBytes, &apSrc->EntryA[auiSourcePos], uiBytes);
        }
    }

    static void MoveRight(LeafNode* apNode, unsigned int auiStart, unsigned int auiDest,
                          unsigned int auiCount) {
        const unsigned int uiDelta = auiDest - auiStart;
        if (uiDelta && auiCount) {
            unsigned int uiBytes = auiCount * static_cast<unsigned int>(sizeof(Entry));
            memmove_s(&apNode->EntryA[auiDest], uiBytes, &apNode->EntryA[auiStart], uiBytes);
        }
    }

    static void MoveLeft(LeafNode* apNode, unsigned int auiDest, unsigned int auiStart,
                         unsigned int auiCount) {
        const unsigned int uiDelta = auiStart - auiDest;
        if (uiDelta && auiCount) {
            unsigned int uiBytes = auiCount * static_cast<unsigned int>(sizeof(Entry));
            memmove_s(&apNode->EntryA[auiDest], uiBytes, &apNode->EntryA[auiStart], uiBytes);
        }
    }

    static void ShiftRight(LeafNode* apNode, unsigned int auiStart, unsigned int auiEnd) {
        const unsigned int uiCount = auiEnd - auiStart;
        if (uiCount) {
            unsigned int uiBytes = uiCount * static_cast<unsigned int>(sizeof(Entry));
            memmove_s(apNode->EntryA + auiStart + 1, uiBytes, apNode->EntryA + auiStart, uiBytes);
        }
    }

    static bool BalancedInsert(LeafNode* __restrict apLeft, LeafNode* __restrict apRight,
                               LeafNode* __restrict apNode, const Entry& arEntry,
                               unsigned int auiPos,
                               typename PageBasics<Key, PageSize>::InteriorNode* __restrict apParent,
                               unsigned int auiParentPos, unsigned int& aruiDirtyFlags);
};

// src: PC_PDB_2019 0x141ce94e0
template<>
bool PGFSEDL<BSTextureArray::MasterTextureDB::Entry, BSTextureArray::Info, 2048>::BalancedInsert(
    LeafNode* __restrict apLeft, LeafNode* __restrict apRight, LeafNode* __restrict apNode,
    const BSTextureArray::MasterTextureDB::Entry& arEntry, unsigned int auiPos,
    PageBasics<BSTextureArray::Info, 2048>::InteriorNode* __restrict apParent,
    unsigned int auiParentPos, unsigned int& aruiDirtyFlags) {
    unsigned int uiLeftCount = apLeft ? QActiveCount(apLeft) : eMaxEntries;
    unsigned int uiRightCount = apRight ? QActiveCount(apRight) : eMaxEntries;
    bool bResult = false;

    if (uiRightCount < eMaxEntries) {
        const unsigned int uiNewCount = (uiRightCount + eMaxEntries) / 2;
        const unsigned int uiMove = eMaxEntries - uiNewCount;
        MoveRight(apRight, 0, uiMove, uiRightCount);
        if (auiPos <= uiNewCount) {
            MoveToNode(apRight, 0, apNode, uiNewCount, uiMove);
            ShiftRight(apNode, auiPos, uiNewCount);
            new (&apNode->EntryA[auiPos]) BSTextureArray::MasterTextureDB::Entry(arEntry);
        } else {
            const unsigned int uiRightPos = auiPos - uiNewCount;
            MoveToNode(apRight, 0, apNode, uiNewCount + 1, uiRightPos - 1);
            new (&apRight->EntryA[uiRightPos - 1]) BSTextureArray::MasterTextureDB::Entry(arEntry);
            MoveToNode(apRight, uiRightPos, apNode, auiPos, eMaxEntries - auiPos);
        }
        SetActiveCount(apNode, uiNewCount + 1);
        SetActiveCount(apRight, uiRightCount + uiMove);
        apParent->KeyA[auiParentPos] = apNode->EntryA[uiNewCount].Key;
        aruiDirtyFlags = 2;
        bResult = true;
    } else if (uiLeftCount < uiRightCount) {
        const unsigned int uiNewCount = (uiLeftCount + eMaxEntries) / 2;
        const unsigned int uiMove = eMaxEntries - uiNewCount;
        if (uiMove <= auiPos) {
            MoveToNode(apLeft, uiLeftCount, apNode, 0, uiMove);
            const unsigned int uiLeftKeep = auiPos - uiMove;
            MoveLeft(apNode, 0, uiMove, uiLeftKeep);
            new (apNode->EntryA + auiPos - uiMove) BSTextureArray::MasterTextureDB::Entry(arEntry);
            MoveLeft(apNode, uiLeftKeep + 1, auiPos, eMaxEntries - auiPos);
        } else {
            MoveToNode(apLeft, uiLeftCount, apNode, 0, auiPos);
            unsigned int uiInsertPos = uiLeftCount + auiPos;
            unsigned int uiRem = uiMove - auiPos;
            new (&apLeft->EntryA[uiInsertPos]) BSTextureArray::MasterTextureDB::Entry(arEntry);
            ++uiInsertPos;
            --uiRem;
            MoveToNode(apLeft, uiInsertPos, apNode, auiPos, uiRem);
            MoveLeft(apNode, 0, uiRem + auiPos, uiNewCount + 1);
        }
        SetActiveCount(apNode, uiNewCount + 1);
        SetActiveCount(apLeft, uiLeftCount + uiMove);
        apParent->KeyA[auiParentPos - 1] = apLeft->EntryA[uiLeftCount + uiMove - 1].Key;
        aruiDirtyFlags = 1;
        bResult = true;
    } else {
        aruiDirtyFlags = 0;
    }
    return bResult;
}
}
}   // namespace ns_BSBTreeFile_PGFSEDL_BalancedInsert_MasterTextureDB

// @f4 0x141ce9940  bssystem/BSTBTreeFile.h:1894
namespace ns_BSBTreeFile_PGFSEDL_BalancedInsert_MasterTexture {
namespace BSResource {

struct FileID {
    unsigned int uiFile;
    unsigned int uiExt;
};

struct ID : public FileID {
    unsigned int uiDir;

    ID& operator=(const ID& r) {
        uiDir = r.uiDir;
        unsigned long long v = (static_cast<unsigned long long>(r.uiExt) << 32) | r.uiFile;
        uiFile = static_cast<unsigned int>(v);
        uiExt = static_cast<unsigned int>(v >> 32);
        return *this;
    }
};

} // namespace BSResource

namespace BSTextureArray {
class MasterTexture {
public:
    struct IDToVirtualEntry {
        BSResource::ID key;
        unsigned int uiVirtualIndex;
        IDToVirtualEntry(const IDToVirtualEntry& r) {
            key.uiFile = r.key.uiFile;
            key.uiExt = r.key.uiExt;
            key.uiDir = r.key.uiDir;
            uiVirtualIndex = r.uiVirtualIndex;
        }
    };
};
} // namespace BSTextureArray

namespace BSBTreeFile {

template<class TKey, unsigned int PageSize>
struct PageBasics {
    struct InteriorNode {
        TKey keys[200];
    };
};

template<class TEntry, class TKey, unsigned int PageSize>
struct PGFSEDL : public PageBasics<TKey, PageSize> {
    enum {
        MAX_ENTRIES = ((PageSize - 4) / sizeof(TEntry)) & ~1u
    };

    struct LeafNode {
        TEntry entries[MAX_ENTRIES];
        unsigned char pad[PageSize - 4 - sizeof(TEntry) * MAX_ENTRIES];
        unsigned int uiCount;
    };

    static bool BalancedInsert(
        LeafNode* __restrict apLeft,
        LeafNode* __restrict apRight,
        LeafNode* __restrict apNode,
        const TEntry& arEntry,
        unsigned int auiInsertIdx,
        typename PageBasics<TKey, PageSize>::InteriorNode* __restrict apParent,
        unsigned int auiParentChildIdx,
        unsigned int& aruiDirtyMask);
};

template<class TEntry, class TKey, unsigned int PageSize>
bool PGFSEDL<TEntry, TKey, PageSize>::BalancedInsert(
    LeafNode* __restrict apLeft,
    LeafNode* __restrict apRight,
    LeafNode* __restrict apNode,
    const TEntry& arEntry,
    unsigned int auiPos,
    typename PageBasics<TKey, PageSize>::InteriorNode* __restrict apParent,
    unsigned int auiParentPos,
    unsigned int& aruiDirtyFlags)
{
    const unsigned int uiEntrySize = static_cast<unsigned int>(sizeof(TEntry));
    unsigned int uiLeftCount = apLeft ? (apLeft->uiCount & 0x7fffffffu) : static_cast<unsigned int>(MAX_ENTRIES);
    unsigned int uiRightCount = apRight ? (apRight->uiCount & 0x7fffffffu) : static_cast<unsigned int>(MAX_ENTRIES);

    bool bSuccess = false;
    if (uiRightCount < MAX_ENTRIES) {
        unsigned int uiSplit = (uiRightCount + MAX_ENTRIES) >> 1;
        unsigned int uiShift = MAX_ENTRIES - uiSplit;
        if (uiShift != 0 && uiRightCount != 0) {
            unsigned int uiBytes = uiRightCount * uiEntrySize;
            memmove_s(&apRight->entries[uiShift], uiBytes, &apRight->entries[0], uiBytes);
        }

        if (auiPos <= uiSplit) {
            if (uiShift != 0) {
                unsigned int uiBytes = uiShift * uiEntrySize;
                memcpy_s(&apRight->entries[0], uiBytes, &apNode->entries[uiSplit], uiBytes);
            }
            unsigned int uiMove = uiSplit - auiPos;
            if (uiMove != 0) {
                unsigned int uiBytes = uiMove * uiEntrySize;
                memmove_s(&apNode->entries[auiPos] + 1, uiBytes, &apNode->entries[auiPos], uiBytes);
            }
            new (&apNode->entries[auiPos]) TEntry(arEntry);
        } else {
            unsigned int uiRightIdx = auiPos - uiSplit;
            unsigned int uiBefore = uiRightIdx - 1;
            if (uiBefore != 0) {
                unsigned int uiBytes = uiBefore * uiEntrySize;
                memcpy_s(&apRight->entries[0], uiBytes, &apNode->entries[uiSplit + 1], uiBytes);
            }
            new (&apRight->entries[uiRightIdx - 1]) TEntry(arEntry);
            unsigned int uiAfter = MAX_ENTRIES - auiPos;
            if (uiAfter != 0) {
                unsigned int uiBytes = uiAfter * uiEntrySize;
                memcpy_s(&apRight->entries[uiRightIdx], uiBytes, &apNode->entries[auiPos], uiBytes);
            }
        }

        apNode->uiCount = (uiSplit + 1) | 0x80000000u;
        apRight->uiCount = (uiShift + uiRightCount) | 0x80000000u;
        apParent->keys[auiParentPos] = apNode->entries[uiSplit].key;
        aruiDirtyFlags = 2;
        bSuccess = true;
    } else if (uiLeftCount < uiRightCount) {
        unsigned int uiNewNodeCount = (uiLeftCount + MAX_ENTRIES) >> 1;
        unsigned int uiMoveToLeft = MAX_ENTRIES - uiNewNodeCount;

        if (uiMoveToLeft <= auiPos) {
            if (uiMoveToLeft != 0) {
                unsigned int uiBytes = uiMoveToLeft * uiEntrySize;
                memcpy_s(&apLeft->entries[uiLeftCount], uiBytes, &apNode->entries[0], uiBytes);
            }
            unsigned int uiLocalIdx = auiPos - uiMoveToLeft;
            if (uiMoveToLeft != 0 && uiLocalIdx != 0) {
                unsigned int uiBytes = uiLocalIdx * uiEntrySize;
                memmove_s(&apNode->entries[0], uiBytes, &apNode->entries[uiMoveToLeft], uiBytes);
            }
            new (apNode->entries + auiPos - uiMoveToLeft) TEntry(arEntry);
            unsigned int uiTail = MAX_ENTRIES - auiPos;
            unsigned int uiDst = uiLocalIdx + 1;
            if (auiPos != uiDst && uiTail != 0) {
                unsigned int uiBytes = uiTail * uiEntrySize;
                memmove_s(&apNode->entries[uiDst], uiBytes, &apNode->entries[auiPos], uiBytes);
            }
        } else {
            if (auiPos != 0) {
                unsigned int uiBytes = auiPos * uiEntrySize;
                memcpy_s(&apLeft->entries[uiLeftCount], uiBytes, &apNode->entries[0], uiBytes);
            }
            unsigned int uiLeftInsert = uiLeftCount + auiPos;
            unsigned int uiRem = uiMoveToLeft - auiPos;
            new (&apLeft->entries[uiLeftInsert]) TEntry(arEntry);
            --uiRem;
            if (uiRem != 0) {
                unsigned int uiBytes = uiRem * uiEntrySize;
                memcpy_s(&apLeft->entries[uiLeftInsert + 1], uiBytes, &apNode->entries[auiPos], uiBytes);
            }
            unsigned int uiSrcOff = uiRem + auiPos;
            unsigned int uiKeep = uiNewNodeCount + 1;
            if (uiSrcOff != 0 && uiKeep != 0) {
                unsigned int uiBytes = uiKeep * uiEntrySize;
                memmove_s(&apNode->entries[0], uiBytes, &apNode->entries[uiSrcOff], uiBytes);
            }
        }

        unsigned int uiNewLeftCount = uiMoveToLeft + uiLeftCount;
        apNode->uiCount = (uiNewNodeCount + 1) | 0x80000000u;
        apLeft->uiCount = uiNewLeftCount | 0x80000000u;
        apParent->keys[auiParentPos - 1] = apLeft->entries[uiNewLeftCount - 1].key;
        aruiDirtyFlags = 1;
        bSuccess = true;
    } else {
        aruiDirtyFlags = 0;
    }
    return bSuccess;
}

template bool PGFSEDL<BSTextureArray::MasterTexture::IDToVirtualEntry, BSResource::ID, 2048>::BalancedInsert(
    LeafNode* __restrict, LeafNode* __restrict, LeafNode* __restrict,
    const BSTextureArray::MasterTexture::IDToVirtualEntry&, unsigned int,
    PageBasics<BSResource::ID, 2048>::InteriorNode* __restrict, unsigned int, unsigned int&);

} // namespace BSBTreeFile
}   // namespace ns_BSBTreeFile_PGFSEDL_BalancedInsert_MasterTexture

// @f4 0x141ce9da0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTextureArray_MasterTexture_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_BSTextureArray_MasterTexture_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_BSTextureArray_MasterTexture_BSScrapArrayAllocator_Clear(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_BSTextureArray_MasterTexture_BSScrapArrayAllocator_Clear

// @f4 0x141ce9dd0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTextureArray_MasterTexture_BSTArrayHeapAllocator_Clear {
struct BSTextureArray_MasterTexture;  // BSTextureArray::MasterTexture

// BSTArray<BSTextureArray::MasterTexture*, BSTArrayHeapAllocator>
struct BSTextureArray_MasterTexturePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTextureArray_MasterTexturePtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTextureArray_MasterTexture_BSTArrayHeapAllocator_Clear

// @f4 0x141ce9e00  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_VirtualToPhysicalEntry {
struct BSTextureArray_MasterTexture_VirtualToPhysicalEntry;  // BSTextureArray::MasterTexture::VirtualToPhysicalEntry

// BSTArray<BSTextureArray::MasterTexture::VirtualToPhysicalEntry, BSTArrayHeapAllocator>
struct BSTextureArray_MasterTexture_VirtualToPhysicalEntryArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTextureArray_MasterTexture_VirtualToPhysicalEntryArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_VirtualToPhysicalEntry

// @f4 0x141ce9e30  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSTextureArray_MasterTexture {
struct Elem8 {
    RefBase* obj;
};
struct Elem16 {
    RefBase* obj;
    uint64_t unk08;
};

struct ScrapArr {
    Elem8* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArray_Clear_BSTextureArray(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void ScrapArr::BSTArray_Clear_BSTextureArray(bool abFreeMemory) {
    Elem8* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        if (abFreeMemory) {
            BSTArrayHeapAllocator_Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSTextureArray_MasterTexture

// @f4 0x141cea0b0  bssystem/BSTBTreeFile.h:1271
bool BSBTreeFile_BPTree_CursorTrySiblingOverflow_MasterTextureDB(uint64_t object, uint64_t source, uint64_t value, uint64_t context, uint32_t count, uint32_t flags);
void BSBTreeFile_BPTree_CursorInsertSplitNonRoot_MasterTextureDB(uint64_t object, uint64_t source, uint64_t value, uint64_t context, uint32_t count, uint32_t flags);

void BSBTreeFile_BPTree_CursorBalancedInsert_MasterTextureDB(uint64_t object, uint64_t source, uint64_t value, uint64_t context, uint32_t count, uint32_t flags)
{
    if (!BSBTreeFile_BPTree_CursorTrySiblingOverflow_MasterTextureDB(object, source, value, context, count, flags))
        BSBTreeFile_BPTree_CursorInsertSplitNonRoot_MasterTextureDB(object, source, value, context, count, flags);
}

// @f4 0x141cea130  bssystem/BSTBTreeFile.h:1271
bool BSBTreeFile_BPTree_CursorTrySiblingOverflow_MasterTexture(uint64_t object, uint64_t source, uint64_t value, uint64_t context, uint32_t count, uint32_t flags);
void BSBTreeFile_BPTree_CursorInsertSplitNonRoot_MasterTexture(uint64_t object, uint64_t source, uint64_t value, uint64_t context, uint32_t count, uint32_t flags);

void BSBTreeFile_BPTree_CursorBalancedInsert_MasterTexture(uint64_t object, uint64_t source, uint64_t value, uint64_t context, uint32_t count, uint32_t flags)
{
    if (!BSBTreeFile_BPTree_CursorTrySiblingOverflow_MasterTexture(object, source, value, context, count, flags))
        BSBTreeFile_BPTree_CursorInsertSplitNonRoot_MasterTexture(object, source, value, context, count, flags);
}

// @f4 0x141cea1b0  bssystem/BSTBTreeFile.h:859
namespace ns_BSBTreeFile_BPTree_CursorGetAt_MasterTextureDB {
struct Entry
{
    uint32_t a;             // 0x00
    uint32_t b;             // 0x04
    uint32_t c;             // 0x08
    uint32_t d;             // 0x0c
    uint64_t e;             // 0x10
};

struct Page
{
    Entry items[85];    // 0x000 (24 bytes each)
    char pad7f8[4];
    uint32_t countAndFlags;         // 0x7fc

    uint32_t Count() const { return countAndFlags & 0x7fffffff; }
    bool GetAt(uint32_t index, Entry* out) const
    {
        bool result = index < Count();
        if (result)
        {
            const Entry& src = items[index];
            out->a = src.a;
            out->b = src.b;
            out->c = src.c;
            out->d = src.d;
            out->e = src.e;
        }
        return result;
    }
};

struct PageSlot
{
    Page* page;
    void* pad;
};

struct Stack
{
    PageSlot slots[7];    // 0x00
    uint32_t indices[7];            // 0x70
    uint32_t depth;                 // 0x8c
};

struct LocalCursor
{
    char pad00[0x1c];
    uint32_t depth;                 // 0x1c

    bool BSBTreeFile_BPTree_CursorGetAt_MasterTextureDB(Stack* stack, Entry* out);
};

// BSBTreeFile::BPTree<...MasterTextureDB...,7>::CursorGetAt (PC_PDB_2019 0x141cea1b0): this = tree, stack = Cursor
bool LocalCursor::BSBTreeFile_BPTree_CursorGetAt_MasterTextureDB(Stack* arCursor, Entry* arEntry)
{
    uint32_t level = depth;
    if (arCursor->depth != level)
        return false;
    uint32_t last = level - 1;
    Page* page = arCursor->slots[last].page;
    uint32_t index = arCursor->indices[last];
    if (page->GetAt(index, arEntry))
        return true;
    return false;
}
}   // namespace ns_BSBTreeFile_BPTree_CursorGetAt_MasterTextureDB

// @f4 0x141cea220  bssystem/BSTBTreeFile.h:859
namespace ns_BSBTreeFile_BPTree_CursorGetAt_MasterTexture {
struct ID {
    __forceinline ID& operator=(const ID& other) {
        type = other.type;
        uint64_t id = other.Id();
        low = static_cast<uint32_t>(id);
        high = static_cast<uint32_t>(id >> 32);
        return *this;
    }

    __forceinline uint64_t Id() const {
        return (static_cast<uint64_t>(high) << 32) | low;
    }

    uint32_t low;
    uint32_t high;
    uint32_t type;
};

struct IDToVirtualEntry {
    ID key;
    uint32_t value;
};

struct TreeNode {
    IDToVirtualEntry entries[0x7f];
    uint8_t unk7f0[0xc];
    uint32_t count;
};

struct TreeCursor {
    struct Level {
        TreeNode* node;
        uint64_t unk08;
    };

    Level levels[7];
    uint32_t indices[7];
    uint32_t depth;
};

struct EntryTree {
    bool BSBTreeFile_BPTree_CursorGetAt_MasterTexture(TreeCursor* cursor, IDToVirtualEntry* out);

    uint8_t unk00[0x1c];
    uint32_t height;
};

// Copies the entry under the cursor when the cursor is at a valid leaf position.
bool EntryTree::BSBTreeFile_BPTree_CursorGetAt_MasterTexture(TreeCursor* arCursor, IDToVirtualEntry* arEntry) {
    uint32_t levels = height;
    if (arCursor->depth == levels) {
        uint32_t level = levels - 1;
        TreeNode* node = arCursor->levels[level].node;
        uint32_t index = arCursor->indices[level];
        bool valid = index < (node->count & 0x7fffffff);
        if (valid) {
            *arEntry = node->entries[index];
            return true;
        }
        return valid;
    }
    return false;
}
}   // namespace ns_BSBTreeFile_BPTree_CursorGetAt_MasterTexture

// @f4 0x141cea290  bssystem/BSTBTreeFile.h:809
namespace ns_BSBTreeFile_BPTree_CursorGoto_MasterTextureDB {
struct ResourceNode
{
    ResourceNode* const& Child(uint32_t index) const
    {
        const size_t childrenOffset = 0x540;
        const char* bytes = reinterpret_cast<const char*>(this);
        return reinterpret_cast<ResourceNode* const*>(bytes + childrenOffset)[index];
    }

    ResourceNode* Branch()
    {
        const size_t flagsOffset = 0x7fc;
        const uint32_t leafFlag = 0x80000000;
        const char* bytes = reinterpret_cast<const char*>(this);
        return (*reinterpret_cast<const uint32_t*>(bytes + flagsOffset) & leafFlag) ? 0 : this;
    }
};

uint32_t BSBTreeFile_PageBasics_BSTextureArray_Info_2048_QPosForKey(ResourceNode* node, const ResourceId& id);
bool BSBTreeFile_PGFSEDL_Search_MasterTextureDB(ResourceNode* node, const ResourceId& id, uint32_t* index);

struct NodeCursor
{
    ResourceNode* node;
    ResourceNode* cached;
};

struct ResourcePath
{
    NodeCursor levels[7];
    uint32_t indices[7];
    uint32_t depth;
};

struct ResourceTree
{
    void* storage;
    NodeCursor root;
    uint32_t entryCount;
    uint32_t height;

    bool BSBTreeFile_BPTree_CursorGoto_MasterTextureDB(ResourcePath& path, const ResourceId& id);
};

bool ResourceTree::BSBTreeFile_BPTree_CursorGoto_MasterTextureDB(ResourcePath& arCursor, const ResourceId& arKey)
{
    bool found = false;
    uint32_t depth = 0;
    if (arCursor.levels[0].node != root.node)
    {
        arCursor.levels[0].node = root.node;
        arCursor.levels[0].cached = root.cached;
    }

    do
    {
        const uint32_t level = depth;
        ResourceNode* node = arCursor.levels[level].node;
        ResourceNode* branch = node->Branch();
        if (branch)
        {
            const uint32_t index = BSBTreeFile_PageBasics_BSTextureArray_Info_2048_QPosForKey(branch, arKey);
            ++depth;
            arCursor.indices[level] = index;
            ResourceNode* const& child = branch->Child(index);
            if (arCursor.levels[depth].cached != child)
            {
                arCursor.levels[depth].node = child;
                arCursor.levels[depth].cached = child;
            }
        }
        else
        {
            found = BSBTreeFile_PGFSEDL_Search_MasterTextureDB(node, arKey, &arCursor.indices[level]);
            ++depth;
        }
    } while (depth < height);

    arCursor.depth = depth;
    return found;
}
}   // namespace ns_BSBTreeFile_BPTree_CursorGoto_MasterTextureDB

// @f4 0x141cea370  bssystem/BSTBTreeFile.h:809
namespace ns_BSBTreeFile_BPTree_CursorGoto_MasterTexture {
struct ResourceNode
{
    ResourceNode* const& Child(uint32_t index) const
    {
        const size_t childrenOffset = 0x4b0;
        const char* bytes = reinterpret_cast<const char*>(this);
        return reinterpret_cast<ResourceNode* const*>(bytes + childrenOffset)[index];
    }

    ResourceNode* Branch()
    {
        const size_t flagsOffset = 0x7fc;
        const uint32_t leafFlag = 0x80000000;
        const char* bytes = reinterpret_cast<const char*>(this);
        return (*reinterpret_cast<const uint32_t*>(bytes + flagsOffset) & leafFlag) ? 0 : this;
    }
};

uint32_t BSBTreeFile_PageBasics_BSResource_ID_2048_QPosForKey(ResourceNode* node, const ResourceId& id);
bool BSBTreeFile_PGFSEDL_Search_MasterTexture(ResourceNode* node, const ResourceId& id, uint32_t* index);

struct NodeCursor
{
    ResourceNode* node;
    ResourceNode* cached;
};

struct ResourcePath
{
    NodeCursor levels[7];
    uint32_t indices[7];
    uint32_t depth;
};

struct ResourceTree
{
    void* storage;
    NodeCursor root;
    uint32_t entryCount;
    uint32_t height;

    bool BSBTreeFile_BPTree_CursorGoto_MasterTexture(ResourcePath& path, const ResourceId& id);
};

bool ResourceTree::BSBTreeFile_BPTree_CursorGoto_MasterTexture(ResourcePath& arCursor, const ResourceId& arKey)
{
    bool found = false;
    uint32_t depth = 0;
    if (arCursor.levels[0].node != root.node)
    {
        arCursor.levels[0].node = root.node;
        arCursor.levels[0].cached = root.cached;
    }

    do
    {
        const uint32_t level = depth;
        ResourceNode* node = arCursor.levels[level].node;
        ResourceNode* branch = node->Branch();
        if (branch)
        {
            const uint32_t index = BSBTreeFile_PageBasics_BSResource_ID_2048_QPosForKey(branch, arKey);
            ++depth;
            arCursor.indices[level] = index;
            ResourceNode* const& child = branch->Child(index);
            if (arCursor.levels[depth].cached != child)
            {
                arCursor.levels[depth].node = child;
                arCursor.levels[depth].cached = child;
            }
        }
        else
        {
            found = BSBTreeFile_PGFSEDL_Search_MasterTexture(node, arKey, &arCursor.indices[level]);
            ++depth;
        }
    } while (depth < height);

    arCursor.depth = depth;
    return found;
}
}   // namespace ns_BSBTreeFile_BPTree_CursorGoto_MasterTexture

// @f4 0x141cea450  bssystem/BSTBTreeFile.h:1012
namespace ns_BSBTreeFile_BPTree_CursorInsertAt_MasterTextureDB {
// Source: disassembly of 0x141cea450 + library pdb_class (BPTree, Cursor, PageEntry, PagePtr, MasterTextureDB::Entry, Info, PGFSEDL, LeafNode, PagerType, MemoryPager), library brief locals (uinewPage, keysplit), pack callee names.

// Layouts: PC_PDB_2019 class facts (credit mathisto), bssystem/bstbtreefile.h and BSTextureArray.


namespace BSTextureArray {
    struct Info {
        unsigned int uiWidth;    // 0x0
        unsigned int uiHeight;   // 0x4
        unsigned int uiFormat;   // 0x8
        unsigned int uiUserKey;  // 0xc
    };
    class MasterTexture;
    namespace MasterTextureDB {
        struct Entry {
            ~Entry();
            Entry& operator=(const Entry& arEntry) { Key = arEntry.Key; pValue = arEntry.pValue; return *this; }
            Info Key;                 // 0x00
            MasterTexture* pValue;    // 0x10
        };
    }
}

namespace BSBTreeFile {
    class MemoryPager {
    public:
        bool AllocatePage(void*& arpPage, unsigned __int64& aruiPage);
        unsigned int uiPageSize;   // 0x0
    };

    template <class K, unsigned int SIZE>
    struct PageBasics {
        struct InteriorNode;
    };

    template <class E, class K, unsigned int SIZE>
    struct PGFSEDL : public PageBasics<K, SIZE> {
        struct LeafNode {
            E EntryA[(SIZE - 32) / sizeof(E)];   // 2016 bytes for the 24-byte entry
        };
        static bool TryInsertAt(LeafNode* apNode, const E& arEntry, unsigned int auiPos);
        static void InsertSplit(LeafNode* __restrict apNew, LeafNode* __restrict apOld, const E& arEntry, unsigned int auiPos, K& arSplit);
    };
}

namespace BSTextureArray {
    class PagerType : public BSBTreeFile::MemoryPager {};
}

namespace BSBTreeFile {
    template <class P, class F, unsigned int DEPTH>
    class BPTree;

    // src: reasoned (alias for the PDB leaf policy PGFSEDL<MasterTextureDB::Entry, Info, 2048> of this tree)
    typedef PGFSEDL<BSTextureArray::MasterTextureDB::Entry, BSTextureArray::Info, 2048> MasterTextureLeaves;

    template <>
    class BPTree<BSTextureArray::PagerType, MasterTextureLeaves, 7> : public MasterTextureLeaves {
    public:
        // src: reasoned (alias for the PDB entry type BSTextureArray::MasterTextureDB::Entry)
        typedef BSTextureArray::MasterTextureDB::Entry Entry;
        // src: reasoned (alias for the PDB key type BSTextureArray::Info)
        typedef BSTextureArray::Info Key;
        class PagePtr {
        public:
            union {
                PageBasics<Key, 2048>::InteriorNode* pIN;
                LeafNode* pLN;
                void* pV;
            };
        };
        struct Cursor {
            struct PageEntry {
                PagePtr pPage;                  // 0x0
                unsigned __int64 uiPageIndex;   // 0x8
            };
            PageEntry PageA[7];        // 0x00
            unsigned int uiPosA[7];    // 0x70
            unsigned int uiDepth;      // 0x8c
        };

        bool CursorInsertAt(Cursor& arCursor, const Entry& arEntry, Entry& arPrevious, bool abKeyFound);

        BSTextureArray::PagerType* pFPol;   // 0x00
        PagePtr pRoot;                      // 0x08
        unsigned __int64 uiRootPageIndex;   // 0x10
        unsigned int uiActive;              // 0x18
        unsigned int uiDepth;               // 0x1c

    private:
        bool CursorBalancedInsert(Cursor& arCursor, LeafNode* apNode, const Entry& arEntry, unsigned int auiPos, unsigned int auiLevel, BSIntToType<1>);
        void NewRoot(const Key& arKey, unsigned __int64 auiPage);
    };

    // src: reasoned (alias for the PDB class BPTree<PagerType, PGFSEDL<MasterTextureDB::Entry, Info, 2048>, 7>)
    typedef BPTree<BSTextureArray::PagerType, MasterTextureLeaves, 7> MasterTextureTree;

    // src: PC_PDB_2019 0x141cea450
    bool MasterTextureTree::CursorInsertAt(Cursor& arCursor, const Entry& arEntry, Entry& arPrevious, bool abKeyFound)
    {
        bool bResult = false;
        if (arCursor.uiDepth == uiDepth) {
            unsigned int uiLevel = arCursor.uiDepth - 1;
            PagePtr pPage = arCursor.PageA[uiLevel].pPage;
            unsigned int uiPos = arCursor.uiPosA[uiLevel];
            if (abKeyFound) {
                arPrevious = pPage.pLN->EntryA[uiPos];
                pPage.pLN->EntryA[uiPos] = arEntry;
                bResult = true;
            } else {
                bResult = TryInsertAt(pPage.pLN, arEntry, uiPos);
                if (!bResult) {
                    if (uiLevel) {
                        bResult = CursorBalancedInsert(arCursor, pPage.pLN, arEntry, uiPos, uiLevel - 1, BSIntToType<1>());
                    } else {
                        unsigned __int64 uinewPage = 0;
                        void* pnewPage = 0;
                        if (pFPol->AllocatePage(pnewPage, uinewPage)) {
                            Key keysplit;
                            InsertSplit(static_cast<LeafNode*>(pnewPage), pPage.pLN, arEntry, uiPos, keysplit);
                            NewRoot(keysplit, uinewPage);
                            bResult = true;
                        }
                    }
                }
                if (bResult)
                    ++uiActive;
            }
        }
        return bResult;
    }
}
}   // namespace ns_BSBTreeFile_BPTree_CursorInsertAt_MasterTextureDB

// @f4 0x141cea5f0  bssystem/BSTBTreeFile.h:1012
namespace ns_BSBTreeFile_BPTree_CursorInsertAt_MasterTexture {

namespace BSResource
{
// src: reasoned layout (file and extension hashes, then the directory hash: the 12-byte ID before
// IDToVirtualEntry::uiVirtualIndex at 0xc). The game copies the file/extension pair as one 64-bit key
// (two dword loads combined with shl/or, then split stores), and the directory first.
struct FileID
{
    uint64_t QKey() const { return (static_cast<uint64_t>(uiExt) << 32) | uiFile; }
    void SetKey(uint64_t auiKey) { uiFile = static_cast<unsigned int>(auiKey); uiExt = static_cast<unsigned int>(auiKey >> 32); }
    unsigned int uiFile;   // 0x00
    unsigned int uiExt;    // 0x04
};
struct ID : public FileID
{
    ID() { uiFile = 0; uiExt = 0; uiDir = 0; }
    ID& operator=(const ID& aRHS) { uiDir = aRHS.uiDir; SetKey(aRHS.QKey()); return *this; }
    unsigned int uiDir;   // 0x08
};
}  // namespace BSResource

namespace BSBTreeFile
{
class MemoryPager
{
public:
    bool AllocatePage(void*& apPage, uint64_t& auiPageIndex);

    uint32_t uiPageSize;   // 0x00
};

template <class Key, unsigned int PageSize>
struct PageBasics
{
    struct InteriorNode;
};

template <class Value, class Key, unsigned int PageSize>
struct PGFSEDL : public PageBasics<Key, PageSize>
{
    typedef Value ValueType;
    typedef Key KeyType;

    struct LeafNode
    {
        Value EntryA[PageSize / sizeof(Value) - 1];
    };

    static bool TryInsertAt(LeafNode* apNode, const Value& arEntry, unsigned int auiPos);
    static void InsertSplit(LeafNode* __restrict apNewNode, LeafNode* __restrict apNode, const Value& arEntry, unsigned int auiPos,
                            Key& akeysplit);
};

template <class Pager, class Policy, unsigned int Depth>
class BPTree : public Policy
{
public:
    class PagePtr
    {
    public:
        union
        {
            typename Policy::InteriorNode* pIN;
            typename Policy::LeafNode* pLN;
            void* pV;
        };
    };

    struct Cursor
    {
        struct PageEntry
        {
            PagePtr pPage;          // 0x00
            uint64_t uiPageIndex;   // 0x08
        };

        PageEntry PageA[Depth];   // 0x00
        uint32_t uiPosA[Depth];   // 0x70
        uint32_t uiDepth;         // 0x8c
    };

    typedef typename Policy::ValueType Value;
    typedef typename Policy::KeyType Key;

    bool CursorInsertAt(Cursor& arCursor, const Value& arEntry, Value& arPrevious, bool abKeyFound);

private:
    bool CursorBalancedInsert(Cursor& arCursor, typename Policy::LeafNode* apNode, const Value& arEntry, unsigned int auiPos,
                              unsigned int auiLevel, BSIntToType<1>);
    void NewRoot(const Key& akeysplit, uint64_t auiPageIndex);

    Pager* pFPol;               // 0x00
    PagePtr pRoot;              // 0x08
    uint64_t uiRootPageIndex;   // 0x10
    uint32_t uiActive;          // 0x18
    uint32_t uiDepth;           // 0x1c
};
}  // namespace BSBTreeFile

namespace BSTextureArray
{
class PagerType : public BSBTreeFile::MemoryPager
{
};

class MasterTexture
{
public:
    struct IDToVirtualEntry
    {
        BSResource::ID ID;           // 0x00
        unsigned int uiVirtualIndex;   // 0x0c
    };
};
}  // namespace BSTextureArray

typedef BSBTreeFile::PGFSEDL<BSTextureArray::MasterTexture::IDToVirtualEntry, BSResource::ID, 2048> TexturePolicy;
typedef BSBTreeFile::BPTree<BSTextureArray::PagerType, TexturePolicy, 7> TextureTree;
typedef BSTextureArray::MasterTexture::IDToVirtualEntry TextureEntry;

// src: PC_PDB_2019 0x141cea5f0
template <>
bool TextureTree::CursorInsertAt(Cursor& arCursor, const TextureEntry& arEntry, TextureEntry& arPrevious, bool abKeyFound)
{
    bool bResult = false;
    if (arCursor.uiDepth == uiDepth)
    {
        unsigned int uiLevel = arCursor.uiDepth - 1;
        PagePtr pPage = arCursor.PageA[uiLevel].pPage;
        unsigned int uiPos = arCursor.uiPosA[uiLevel];
        if (abKeyFound)
        {
            arPrevious = pPage.pLN->EntryA[uiPos];
            pPage.pLN->EntryA[uiPos] = arEntry;
            bResult = true;
        }
        else
        {
            bResult = TryInsertAt(pPage.pLN, arEntry, uiPos);
            if (!bResult)
            {
                if (uiLevel)
                {
                    bResult = CursorBalancedInsert(arCursor, pPage.pLN, arEntry, uiPos, uiLevel - 1, BSIntToType<1>());
                }
                else
                {
                    BSResource::ID keysplit;
                    uint64_t uinewPage = 0;
                    void* pNewPage = 0;
                    if (pFPol->AllocatePage(pNewPage, uinewPage))
                    {
                        InsertSplit(static_cast<LeafNode*>(pNewPage), pPage.pLN, arEntry, uiPos, keysplit);
                        NewRoot(keysplit, uinewPage);
                        bResult = true;
                    }
                }
            }
            if (bResult)
                ++uiActive;
        }
    }
    return bResult;
}
}   // namespace ns_BSBTreeFile_BPTree_CursorInsertAt_MasterTexture

// @f4 0x141cea7a0  bssystem/BSTBTreeFile.h:1339
namespace ns_BSBTreeFile_BPTree_CursorInsertSplitNonRoot_MasterTextureDB {
// src: PC_PDB_2019 0x141cea7a0
namespace BSTextureArray
{
class PagerType;

struct Info
{
    // src: sibling texture tree
    unsigned int uiWidth;
    unsigned int uiHeight;
    unsigned int uiFormat;
    unsigned int uiUserKey;
};

struct MasterTexture;

namespace MasterTextureDB
{
struct Entry
{
    Info Key;
    MasterTexture* pValue;
};
}
}

namespace BSBTreeFile
{
// src: PC_PDB_2019 0x141b59dd0
class MemoryPager
{
public:
    bool AllocatePage(void*& page, uint64_t& pageIndex);
};

template <class Key, unsigned int PageSize>
struct PageBasics
{
    enum { InteriorCapacity = (PageSize - sizeof(uint64_t) - sizeof(unsigned int)) /
                              (sizeof(Key) + sizeof(uint64_t)) };

    struct InteriorNode
    {
        // src: reasoned names from separator keys, child page references and the page trailer
        Key KeyA[InteriorCapacity];
        uint64_t ChildA[InteriorCapacity + 1];
        uint64_t reservedLink;
        uint64_t reservedIndex;
        unsigned int pageFlags;
        unsigned int uiCount;
    };

    // src: PC_PDB_2019 0x141cee610
    static void ShiftRight(InteriorNode* page, unsigned int position, unsigned int count)
    {
        const unsigned int moveCount = count - position;
        if (moveCount)
        {
            const unsigned int keyBytes = moveCount * sizeof(Key);
            const unsigned int childBytes = moveCount * sizeof(uint64_t);
            memmove_s(&page->KeyA[position] + 1, keyBytes, &page->KeyA[position], keyBytes);
            memmove_s(&page->ChildA[position + size_t(2)], childBytes,
                      &page->ChildA[position + size_t(1)], childBytes);
        }
    }

    // src: PC_PDB_2019 0x141cee880
    static bool TryInsertAt(InteriorNode* page, const Key& key, uint64_t childPage,
                            unsigned int position)
    {
        const unsigned int count = page->uiCount;
        const bool hasRoom = count < InteriorCapacity;
        if (hasRoom)
        {
            ShiftRight(page, position, count);
            new (&page->KeyA[position]) Key(key);
            page->ChildA[position + 1] = childPage;
            page->uiCount = count + 1;
        }
        return hasRoom;
    }

    // src: PC_PDB_2019 0x141cecd10
    static void InsertSplit(InteriorNode* __restrict newPage, InteriorNode* __restrict page, Key& separator,
                            uint64_t childPage, unsigned int position);
    // src: PC_PDB_2019 0x141ceec00
    static bool TryOverflowLeft(InteriorNode* __restrict left, InteriorNode* __restrict page, const Key& separator,
                                uint64_t childPage, unsigned int position, InteriorNode* __restrict parent,
                                unsigned int parentPosition);
    // src: PC_PDB_2019 0x141cef130
    static bool TryOverflowRight(InteriorNode* __restrict right, InteriorNode* __restrict page, const Key& separator,
                                 uint64_t childPage, unsigned int position, InteriorNode* __restrict parent,
                                 unsigned int parentPosition);
};

template <class Entry, class Key, unsigned int PageSize>
struct PGFSEDL : PageBasics<Key, PageSize>
{
    struct LeafNode
    {
        Entry EntryA[(PageSize - 32) / sizeof(Entry)];
    };

    // src: PC_PDB_2019 0x141cec810
    static void InsertSplit(LeafNode* __restrict newPage, LeafNode* __restrict page, const Entry& entry,
                            unsigned int position, Key& separator);
};

template <class Pager, class PageFormat, unsigned int MaxDepth>
class BPTree : public PageFormat
{
    typedef typename PageFormat::InteriorNode InteriorNode;
    typedef typename PageFormat::LeafNode LeafNode;

    // src: sibling texture tree
    class PagePtr
    {
    public:
        union
        {
            InteriorNode* pIN;
            LeafNode* pLN;
            void* pV;
        };
    };

    // src: sibling texture tree
    struct ChildIndex
    {
        uint64_t index;

        operator uint64_t() const { return index; }
    };

    Pager* pFPol;
    PagePtr pRoot;
    uint64_t uiRootPageIndex;
    unsigned int uiActive;
    unsigned int uiDepth;

public:
    struct Cursor
    {
        struct PageEntry
        {
            PagePtr pPage;
            uint64_t uiPageIndex;
        };

        PageEntry PageA[MaxDepth];
        unsigned int uiPosA[MaxDepth];
        unsigned int uiDepth;
    };

private:
    // src: PC_PDB_2019 0x141ced4e0
    void NewRoot(const BSTextureArray::Info& key, uint64_t childPage)
    {
        uint64_t previousRootIndex = 0;
        PagePtr previousRoot;
        previousRoot.pV = 0;
        if (pFPol->AllocatePage(previousRoot.pV, previousRootIndex))
        {
            memcpy_s(previousRoot.pV, sizeof(InteriorNode), pRoot.pV, sizeof(InteriorNode));
            const PagePtr root = pRoot;
            // Q14: Keep the old root's page index in a local before constructing the separator.
            const ChildIndex previousRootPage = { previousRootIndex };
            new (root.pIN->KeyA) BSTextureArray::Info(key);
            root.pIN->ChildA[0] = previousRootPage;
            root.pIN->ChildA[1] = childPage;
            root.pIN->uiCount = 1;
            ++uiDepth;
        }
    }

    bool CursorInsertSplitNonRoot(Cursor& arCursor, LeafNode* apLeaf,
                                 const BSTextureArray::MasterTextureDB::Entry& arEntry,
                                 unsigned int auiLeafPos, unsigned int auiParentIndex);
};
}

namespace BSTextureArray
{
class PagerType : public BSBTreeFile::MemoryPager {};
}

typedef BSBTreeFile::PGFSEDL<BSTextureArray::MasterTextureDB::Entry, BSTextureArray::Info, 2048>
    TexturePageFormat;
typedef BSBTreeFile::PageBasics<BSTextureArray::Info, 2048> TexturePageBasics;

// src: PC_PDB_2019 0x141cea7a0
template <>
bool BSBTreeFile::BPTree<BSTextureArray::PagerType, TexturePageFormat, 7>::CursorInsertSplitNonRoot(
    Cursor& arCursor, LeafNode* apLeaf, const BSTextureArray::MasterTextureDB::Entry& arEntry,
    unsigned int auiLeafPos, unsigned int auiParentIndex)
{
    uint64_t uinewPage = 0;
    PagePtr newLeaf;
    newLeaf.pV = 0;
    if (pFPol->AllocatePage(newLeaf.pV, uinewPage))
    {
        unsigned int depth = auiParentIndex + 1;
        int splitPending = 1;
        uint64_t splitPage = uinewPage;
        BSTextureArray::Info keysplit;
        TexturePageFormat::InsertSplit(newLeaf.pLN, apLeaf, arEntry, auiLeafPos,
                                       keysplit);

        do
        {
            InteriorNode* page = arCursor.PageA[auiParentIndex].pPage.pIN;
            const unsigned int position = arCursor.uiPosA[auiParentIndex];
            if (TexturePageBasics::TryInsertAt(page, keysplit, splitPage, position))
                splitPending = 0;
            else
            {
                if (auiParentIndex)
                {
                    InteriorNode* parent = arCursor.PageA[auiParentIndex - 1].pPage.pIN;
                    const unsigned int parentPosition = arCursor.uiPosA[auiParentIndex - 1];
                    if (parentPosition + 1 <= parent->uiCount &&
                        TexturePageBasics::TryOverflowRight(
                            reinterpret_cast<InteriorNode*>(parent->ChildA[parentPosition + 1]),
                            page, keysplit, splitPage, position, parent, parentPosition))
                        splitPending = 0;
                    if (splitPending && parentPosition &&
                        TexturePageBasics::TryOverflowLeft(
                            reinterpret_cast<InteriorNode*>(parent->ChildA[parentPosition - 1]),
                            page, keysplit, splitPage, position, parent, parentPosition))
                        splitPending = 0;
                }
                if (splitPending)
                {
                    PagePtr newInterior;
                    newInterior.pV = 0;
                    if (pFPol->AllocatePage(newInterior.pV, uinewPage))
                    {
                        TexturePageBasics::InsertSplit(newInterior.pIN, page,
                                                       keysplit, splitPage, position);
                        splitPage = uinewPage;
                        depth = auiParentIndex;
                        --auiParentIndex;
                    }
                }
            }
            if (!depth)
            {
                if (splitPending)
                    NewRoot(keysplit, splitPage);
                return true;
            }
        } while (splitPending);

        return true;
    }
    return false;
}
}   // namespace ns_BSBTreeFile_BPTree_CursorInsertSplitNonRoot_MasterTextureDB

// @f4 0x141ceaae0  bssystem/BSTBTreeFile.h:1339
namespace ns_BSBTreeFile_BPTree_CursorInsertSplitNonRoot_MasterTexture {
namespace BSResource {
    // src: PC_PDB_2019, member names describe the three components of a resource key.
    struct ID {
        ID() : uiFile(0), uiExtension(0), uiDirectory(0) {}

        unsigned int uiFile;
        unsigned int uiExtension;
        unsigned int uiDirectory;
    };
}

namespace BSGraphics {
    struct TextureHeader;  // src: PC_PDB_2019
}

namespace BSTextureStreamer {
    template <class Header>
    struct NativeDesc;  // src: PC_PDB_2019
}

namespace BSBTreeFile {
    // src: PC_PDB_2019 0x141b59dd0
    class MemoryPager {
    public:
        bool AllocatePage(void*& apPage, uint64_t& auiPageIndex);
    };

    // src: PC_PDB_2019, node members describe the stored keys, child indices and entry count.
    template <class Key, unsigned int PageSize>
    struct PageBasics {
        enum { InteriorCapacity = 100 };

        struct InteriorNode {
            Key KeyA[InteriorCapacity];
            uint64_t ChildA[InteriorCapacity + 1];
            unsigned int uiPageMetadata[(PageSize - InteriorCapacity * sizeof(Key) - (InteriorCapacity + 1) * sizeof(uint64_t)) / sizeof(unsigned int) - 1];
            unsigned int uiCount;
        };

        // src: Reasoned name for shifting the entries at and after the insertion point.
        static void ShiftForInsert(InteriorNode* apNode, unsigned int auiPos, unsigned int auiCount)
        {
            const unsigned int shift = auiCount - auiPos;
            if (shift != 0) {
                const unsigned int keyBytes = static_cast<unsigned int>(shift * sizeof(Key));
                const unsigned int childBytes = static_cast<unsigned int>(shift * sizeof(uint64_t));
                Key* keys = apNode->KeyA + auiPos;
                memmove_s(keys + 1, keyBytes, keys, keyBytes);
                memmove_s(apNode->ChildA + auiPos + 2, childBytes,
                          apNode->ChildA + auiPos + 1, childBytes);
            }
        }

        // src: Reasoned name for inserting a separator without splitting the node.
        static bool TryInsert(InteriorNode* __restrict apNode, const Key& arKey,
                              uint64_t auiPageIndex, unsigned int auiPos)
        {
            const unsigned int count = apNode->uiCount;
            const bool hasRoom = count < InteriorCapacity;
            if (hasRoom) {
                ShiftForInsert(apNode, auiPos, count);
                struct KeySlot { Key* p; };
                KeySlot destination = { apNode->KeyA + auiPos };
                if (destination.p) {
                    new (destination.p) Key(arKey);
                }
                apNode->ChildA[auiPos + 1] = auiPageIndex;
                apNode->uiCount = count + 1;
            }
            return hasRoom;
        }

        static void InsertSplit(InteriorNode* __restrict apRight, InteriorNode* __restrict apLeft,
                                Key& arKey, uint64_t auiPageIndex, unsigned int auiPos);
        static bool TryOverflowRight(InteriorNode* __restrict apRight, InteriorNode* __restrict apNode,
                                     const Key& arKey, uint64_t auiPageIndex, unsigned int auiPos,
                                     InteriorNode* __restrict apParent, unsigned int auiParentPos);
        static bool TryOverflowLeft(InteriorNode* __restrict apLeft, InteriorNode* __restrict apNode,
                                    const Key& arKey, uint64_t auiPageIndex, unsigned int auiPos,
                                    InteriorNode* __restrict apParent, unsigned int auiParentPos);
    };

    // src: PC_PDB_2019 0x141cb79b0
    template <class Entry, class Key, unsigned int PageSize>
    struct PGFSEDL : PageBasics<Key, PageSize> {
        typedef Entry EntryType;
        typedef Key KeyType;
        typedef PageBasics<Key, PageSize> Basics;
        enum { PageBytes = PageSize };

        struct LeafNode;
        static void InsertSplit(LeafNode* __restrict apRight, LeafNode* __restrict apLeft,
                                const Entry& arEntry, unsigned int auiPos, Key& arKey);
    };
}

namespace BSTextureArray {
    class PagerType : public BSBTreeFile::MemoryPager {};  // src: PC_PDB_2019
    class MasterTexture {
    public:
        // src: PC_PDB_2019 (16 bytes)
        struct IDToVirtualEntry {
            BSResource::ID ID;
            unsigned int uiVirtualIndex;
        };
    };
}

namespace BSBTreeFile {
    // src: PC_PDB_2019 0x141cb5840
    template <class Pager, class PagePolicy, unsigned int MaxDepth>
    class BPTree : public PagePolicy {
        typedef typename PagePolicy::Basics Basics;
        typedef typename Basics::InteriorNode InteriorNode;
        typedef typename PagePolicy::LeafNode LeafNode;
        typedef typename PagePolicy::EntryType Entry;
        typedef typename PagePolicy::KeyType Key;

        union PagePtr {
            void* pPage;
            LeafNode* pLeaf;
            InteriorNode* pInterior;
        };

        struct Cursor {
            struct PageEntry {
                PagePtr pPage;
                uint64_t uiPageIndex;
            };

            PageEntry PageA[MaxDepth];
            unsigned int uiPosA[MaxDepth];
            unsigned int uiDepth;
        };

        bool CursorInsertSplitNonRoot(Cursor& arCursor, LeafNode* apLeaf, const Entry& arEntry,
                                      unsigned int auiLeafPos, unsigned int auiParentIndex);

        // src: PC_PDB_2019 0x141cb80c0
        void NewRoot(const Key& arKey, uint64_t auiPageIndex)
        {
            uint64_t rootCopyIndex = 0;
            void* rootCopy = 0;
            if (pFPol->AllocatePage(rootCopy, rootCopyIndex)) {
                memcpy_s(rootCopy, PagePolicy::PageBytes, pRoot.pPage, PagePolicy::PageBytes);
                struct ChildHandle { uint64_t v; };
                PagePtr root = pRoot;
                ChildHandle oldRootPage = { rootCopyIndex };
                new (root.pInterior->KeyA) Key(arKey);
                root.pInterior->ChildA[0] = oldRootPage.v;
                root.pInterior->ChildA[1] = auiPageIndex;
                root.pInterior->uiCount = 1;
                ++uiDepth;
            }
        }

        Pager* pFPol;
        PagePtr pRoot;
        uint64_t uiRootPageIndex;
        unsigned int uiActive;
        unsigned int uiDepth;
    };

    // src: PC_PDB_2019 0x141cb5840
    template <class Pager, class PagePolicy, unsigned int MaxDepth>
    bool BPTree<Pager, PagePolicy, MaxDepth>::CursorInsertSplitNonRoot(
        Cursor& arCursor, LeafNode* apLeaf, const Entry& arEntry,
        unsigned int auiLeafPos, unsigned int auiParentIndex)
    {
        uint64_t uinewPage = 0;
        void* newLeaf = 0;
        if (pFPol->AllocatePage(newLeaf, uinewPage)) {
            Key keysplit;
            unsigned int level = auiParentIndex + 1;
            unsigned int nodeIndex = auiParentIndex;
            unsigned int pending = 1;
            uint64_t splitPage = uinewPage;
            PagePolicy::InsertSplit(static_cast<LeafNode*>(newLeaf), apLeaf, arEntry, auiLeafPos, keysplit);

            for (;;) {
                InteriorNode* node = arCursor.PageA[nodeIndex].pPage.pInterior;
                const unsigned int pos = arCursor.uiPosA[nodeIndex];
                if (Basics::TryInsert(node, keysplit, splitPage, pos)) {
                    pending = 0;
                } else {
                    if (nodeIndex != 0) {
                        const unsigned int parentIndex = nodeIndex - 1;
                        InteriorNode* parent = arCursor.PageA[parentIndex].pPage.pInterior;
                        const unsigned int parentPos = arCursor.uiPosA[parentIndex];
                        if (parentPos + 1 <= parent->uiCount &&
                            Basics::TryOverflowRight(
                                reinterpret_cast<InteriorNode*>(parent->ChildA[parentPos + 1]),
                                node, keysplit, splitPage, pos, parent, parentPos)) {
                            pending = 0;
                        }
                        if (pending && parentPos != 0 &&
                            Basics::TryOverflowLeft(
                                reinterpret_cast<InteriorNode*>(parent->ChildA[parentPos - 1]),
                                node, keysplit, splitPage, pos, parent, parentPos)) {
                            pending = 0;
                        }
                    }

                    if (pending) {
                        void* newInterior = 0;
                        if (pFPol->AllocatePage(newInterior, uinewPage)) {
                            Basics::InsertSplit(static_cast<InteriorNode*>(newInterior), node, keysplit, splitPage, pos);
                            splitPage = uinewPage;
                            level = nodeIndex;
                            --nodeIndex;
                        }
                    }
                }
                if (level == 0) {
                    break;
                }
                if (pending == 0) {
                    return true;
                }
            }

            if (pending) {
                NewRoot(keysplit, splitPage);
            }
            return true;
        }
        return false;
    }

    typedef PGFSEDL<BSTextureArray::MasterTexture::IDToVirtualEntry, BSResource::ID, 2048> ArrayPagePolicy;

    template bool BPTree<BSTextureArray::PagerType, ArrayPagePolicy, 7>::CursorInsertSplitNonRoot(
        Cursor&, ArrayPagePolicy::LeafNode*, const ArrayPagePolicy::EntryType&,
        unsigned int, unsigned int);
}
}   // namespace ns_BSBTreeFile_BPTree_CursorInsertSplitNonRoot_MasterTexture

// @f4 0x141ceae10  bssystem/BSTBTreeFile.h:871
namespace ns_BSBTreeFile_BPTree_CursorNext_BSTextureArray {
// src: PC_PDB_2019 0x141ceae10
// src: PC_PDB_2019 0x140369ab0 (BPTree::CursorNext template shape)

namespace BSTextureArray {
class PagerType;
struct Info {
    unsigned unk00;
    unsigned unk04;
    unsigned unk08;
    unsigned unk0C;
};
namespace MasterTextureDB {
struct Entry {
    unsigned unk00;
    unsigned unk04;
    unsigned unk08;
    unsigned unk0C;
    unsigned __int64 unk10;

    Entry& operator=(const Entry& arOther) {
        unk00 = arOther.unk00;
        unk04 = arOther.unk04;
        unk08 = arOther.unk08;
        unk0C = arOther.unk0C;
        unk10 = arOther.unk10;
        return *this;
    }
};
}
}

namespace BSBTreeFile {
template<class Key, int PageSize>
struct PageBasics {
    static const unsigned* QFlagsAddr(const void* page) {
        return static_cast<const unsigned*>(page) + PageSize / sizeof(unsigned) - 1;
    }

    struct InteriorNode {
        enum { keyCapacity = (PageSize - sizeof(unsigned) - sizeof(unsigned __int64)) / (sizeof(Key) + sizeof(unsigned __int64)) };
        Key KeyA[keyCapacity];
        unsigned __int64 uiPageIndexA[keyCapacity + 1];
    };

    static const InteriorNode* QInteriorNode(const void* page) {
        return (*QFlagsAddr(page) & 0x80000000) ? 0 : static_cast<const InteriorNode*>(page);
    }
};

template<class Entry, class Key, int PageSize>
struct PGFSEDL : public PageBasics<Key, PageSize> {
    struct LeafNode {
        Entry EntryA[(PageSize - sizeof(unsigned)) / sizeof(Entry)];
    };

    static bool GetAt(LeafNode* node, unsigned pos, Entry& entry) {
        bool valid = pos < (*PageBasics<Key, PageSize>::QFlagsAddr(node) & 0x7fffffff);
        if (valid)
            entry = node->EntryA[pos];
        return valid;
    }
};

template<class Pager, class Policy, int MaxDepth>
class BPTree : public Policy {
public:
    class PagePtr {
    public:
        operator typename Policy::LeafNode*() const { return pLN; }
        union {
            typename Policy::InteriorNode* pIN;
            typename Policy::LeafNode* pLN;
            void* pV;
        };
    };

    struct Cursor {
        struct PageEntry {
            PagePtr pPage;
            unsigned __int64 uiPageIndex;
        };
        PageEntry PageA[MaxDepth];
        unsigned uiPosA[MaxDepth];
        unsigned uiDepth;
    };

    bool CursorGetAt(const Cursor& cursor, BSTextureArray::MasterTextureDB::Entry& entry) const {
        return cursor.uiDepth == uiDepth &&
               Policy::GetAt(cursor.PageA[uiDepth - 1].pPage, cursor.uiPosA[uiDepth - 1], entry);
    }

    bool CursorNext(Cursor& arCursor, BSTextureArray::MasterTextureDB::Entry& arEntry) const;

    Pager* pFPol;
    PagePtr pRoot;
    unsigned __int64 uiRootPageIndex;
    unsigned uiActive;
    unsigned uiDepth;
};

typedef BSTextureArray::MasterTextureDB::Entry Entry;
typedef BSTextureArray::Info Key;
typedef PGFSEDL<Entry, Key, 2048> Policy;
typedef BPTree<BSTextureArray::PagerType, Policy, 7> Tree;

// src: PC_PDB_2019 0x140369ab0
template<> bool Tree::CursorNext(Cursor& arCursor, Entry& arEntry) const
{
    bool found = GetAt(arCursor.PageA[uiDepth - 1].pPage, arCursor.uiPosA[uiDepth - 1], arEntry);

    if (found) {
        ++arCursor.uiPosA[arCursor.uiDepth - 1];
    } else if (uiDepth > 1) {
        unsigned level = arCursor.uiDepth - 2;
        for (;;) {
            unsigned next = arCursor.uiPosA[level] + 1;
            PagePtr page = arCursor.PageA[level].pPage;
            if (next <= *QFlagsAddr(arCursor.PageA[level].pPage.pIN)) {
                const Policy::InteriorNode* node = QInteriorNode(page.pV);
                do {
                    arCursor.uiPosA[level++] = next;
                    page.pV = reinterpret_cast<void*>(node->uiPageIndexA[next]);
                    arCursor.PageA[level].pPage = page;
                    arCursor.PageA[level].uiPageIndex = node->uiPageIndexA[next];
                    node = QInteriorNode(page.pV);
                    next = 0;
                } while (node);

                arCursor.uiPosA[level] = 0;
                found = CursorGetAt(arCursor, arEntry);
                ++arCursor.uiPosA[level];
                if (found)
                    break;
            } else if (level) {
                --level;
                continue;
            } else {
                break;
            }
        }
    }
    return found;
}
}
}   // namespace ns_BSBTreeFile_BPTree_CursorNext_BSTextureArray

// @f4 0x141ceb020  bssystem/BSTBTreeFile.h:1077
namespace ns_BSBTreeFile_BPTree_CursorRemoveAt_MasterTextureDB {
// src: PC_PDB_2019 0x141ceb020

namespace BSTextureArray {

class PagerType;
class MasterTexture;

struct Info {
	unsigned int uiData[4];

	Info& operator=(const Info& arOther) {
		uiData[0] = arOther.uiData[0];
		uiData[1] = arOther.uiData[1];
		uiData[2] = arOther.uiData[2];
		uiData[3] = arOther.uiData[3];
		return *this;
	}
};

struct MasterTextureDB {
	struct Entry {
		Info Key;
		MasterTexture* pValue;
	};
};

} // namespace BSTextureArray

namespace BSBTreeFile {

template <class TEntry, class TKey, int PageSize>
struct PGFSEDL {
	enum { MAX_ENTRIES = (PageSize - 4) / sizeof(TEntry) };
	enum { MIN_ENTRIES = MAX_ENTRIES / 2 };

	struct LeafNode {
		TEntry Entries[MAX_ENTRIES];
		unsigned int uiPadding;
		unsigned int uiCountAndFlags;

		unsigned int GetCount() const {
			return uiCountAndFlags & 0x7fffffffU;
		}
		void SetLeafCount(unsigned int auiCount) {
			uiCountAndFlags = auiCount | 0x80000000U;
		}
	};

	static bool TryRemoveAt(LeafNode* apLeaf, TEntry& arPrev, unsigned int auiPos, unsigned int& arUnderflow) {
		bool bRemoved = false;
		unsigned int uiCount = apLeaf->GetCount();
		if (auiPos < uiCount) {
			unsigned int uiNewCount = uiCount - 1;
			TEntry* pEntry = &apLeaf->Entries[auiPos];
			arPrev = *pEntry;
			unsigned int uiShift = uiNewCount - auiPos;
			if (uiShift) {
				unsigned int uiBytes = uiShift * (unsigned int)sizeof(TEntry);
				memmove_s(pEntry, uiBytes, pEntry + 1, uiBytes);
			}
			apLeaf->SetLeafCount(uiNewCount);
			arUnderflow = (uiNewCount < MIN_ENTRIES) ? 1 : 0;
			bRemoved = true;
		}
		return bRemoved;
	}
};

template <class TPager, class TPage, int MaxDepth>
class BPTree : public TPage {
public:
	typedef typename TPage::LeafNode LeafNode;

	union PagePtr {
		LeafNode* pLeaf;
		unsigned __int64 uiRaw;
	};

	struct Cursor {
		struct PageEntry {
			PagePtr Ptr;
			unsigned __int64 uiIndex;
		};
		PageEntry PageA[MaxDepth];
		unsigned int uiPosA[MaxDepth];
		unsigned int uiDepth;
	};

private:
	TPager* pFPol;
	PagePtr pRoot;
	unsigned __int64 uiRootPageIndex;
	unsigned int uiActive;
	unsigned int uiDepth;

	bool CursorUnderflow(Cursor& arCursor, LeafNode* apLeaf, unsigned int auiLevel);

public:
	bool CursorRemoveAt(Cursor& arCursor, typename BSTextureArray::MasterTextureDB::Entry& arPrev);
};

template <class TPager, class TPage, int MaxDepth>
bool BPTree<TPager, TPage, MaxDepth>::CursorRemoveAt(Cursor& arCursor, typename BSTextureArray::MasterTextureDB::Entry& arPrev) {
	bool bRemoved = false;
	if (arCursor.uiDepth == uiDepth) {
		unsigned int uiLevel = arCursor.uiDepth - 1;
		unsigned int uiUnderflow = 0;
		unsigned int uiPos = arCursor.uiPosA[uiLevel];
		PagePtr pPage = arCursor.PageA[uiLevel].Ptr;
		bRemoved = TPage::TryRemoveAt(pPage.pLeaf, arPrev, uiPos, uiUnderflow);
		if (bRemoved == true) {
			--uiActive;
			if (uiUnderflow) {
				if (uiLevel > 0) {
					bRemoved = CursorUnderflow(arCursor, pPage.pLeaf, uiLevel - 1);
				} else if (pPage.pLeaf->GetCount() == 0) {
					pRoot.pLeaf->SetLeafCount(0);
					uiDepth = 1;
				}
			}
		}
	}
	return bRemoved;
}

template bool BPTree<BSTextureArray::PagerType, PGFSEDL<BSTextureArray::MasterTextureDB::Entry, BSTextureArray::Info, 2048>, 7>::CursorRemoveAt(
	BPTree<BSTextureArray::PagerType, PGFSEDL<BSTextureArray::MasterTextureDB::Entry, BSTextureArray::Info, 2048>, 7>::Cursor&,
	BSTextureArray::MasterTextureDB::Entry&);

} // namespace BSBTreeFile
}   // namespace ns_BSBTreeFile_BPTree_CursorRemoveAt_MasterTextureDB

// @f4 0x141ceb150  bssystem/BSTBTreeFile.h:1077
namespace ns_BSBTreeFile_BPTree_CursorRemoveAt_MasterTexture {
// src: PC_PDB_2019 0x141ceb150

namespace BSResource {

struct ID {
	unsigned int uiData[3];

	ID& operator=(const ID& arOther) {
		uiData[2] = arOther.uiData[2];
		unsigned __int64 combined = (unsigned __int64)arOther.uiData[0] | ((unsigned __int64)arOther.uiData[1] << 32);
		uiData[0] = (unsigned int)combined;
		uiData[1] = (unsigned int)(combined >> 32);
		return *this;
	}
};

} // namespace BSResource

namespace BSTextureArray {

class PagerType;
namespace MasterTexture {

struct IDToVirtualEntry {
	BSResource::ID ID;
	unsigned int uiVirtualIndex;
};

} // namespace MasterTexture
} // namespace BSTextureArray

namespace BSBTreeFile {

template <class TEntry, class TKey, int PageSize>
struct PGFSEDL {
	enum { MAX_ENTRIES = (PageSize - 4) / sizeof(TEntry) };
	enum { MIN_ENTRIES = MAX_ENTRIES / 2 };
	enum { PAD_BYTES = PageSize - 4 - MAX_ENTRIES * sizeof(TEntry) };

	struct LeafNode {
		TEntry Entries[MAX_ENTRIES];
		char Padding[PAD_BYTES];
		unsigned int uiCountAndFlags;

		unsigned int GetCount() const {
			return uiCountAndFlags & 0x7fffffffU;
		}
		void SetLeafCount(unsigned int auiCount) {
			uiCountAndFlags = auiCount | 0x80000000U;
		}
	};

	static bool TryRemoveAt(LeafNode* apLeaf, TEntry& arPrev, unsigned int auiPos, unsigned int& arUnderflow) {
		bool bRemoved = false;
		unsigned int uiCount = apLeaf->GetCount();
		if (auiPos < uiCount) {
			unsigned int uiNewCount = uiCount - 1;
			TEntry* pEntry = &apLeaf->Entries[auiPos];
			arPrev = *pEntry;
			unsigned int uiShift = uiNewCount - auiPos;
			if (uiShift) {
				unsigned int uiBytes = uiShift * (unsigned int)sizeof(TEntry);
				memmove_s(pEntry, uiBytes, pEntry + 1, uiBytes);
			}
			apLeaf->SetLeafCount(uiNewCount);
			arUnderflow = (uiNewCount < MIN_ENTRIES) ? 1 : 0;
			bRemoved = true;
		}
		return bRemoved;
	}
};

template <class TPager, class TPage, int MaxDepth>
class BPTree : public TPage {
public:
	typedef typename TPage::LeafNode LeafNode;

	union PagePtr {
		LeafNode* pLeaf;
		unsigned __int64 uiRaw;
	};

	struct Cursor {
		struct PageEntry {
			PagePtr Ptr;
			unsigned __int64 uiIndex;
		};
		PageEntry PageA[MaxDepth];
		unsigned int uiPosA[MaxDepth];
		unsigned int uiDepth;
	};

private:
	TPager* pFPol;
	PagePtr pRoot;
	unsigned __int64 uiRootPageIndex;
	unsigned int uiActive;
	unsigned int uiDepth;

	bool CursorUnderflow(Cursor& arCursor, LeafNode* apLeaf, unsigned int auiLevel);

public:
	bool CursorRemoveAt(Cursor& arCursor, typename BSTextureArray::MasterTexture::IDToVirtualEntry& arPrev);
};

template <class TPager, class TPage, int MaxDepth>
bool BPTree<TPager, TPage, MaxDepth>::CursorRemoveAt(Cursor& arCursor, typename BSTextureArray::MasterTexture::IDToVirtualEntry& arPrev) {
	bool bRemoved = false;
	if (arCursor.uiDepth == uiDepth) {
		unsigned int uiLevel = arCursor.uiDepth - 1;
		unsigned int uiUnderflow = 0;
		unsigned int uiPos = arCursor.uiPosA[uiLevel];
		PagePtr pPage = arCursor.PageA[uiLevel].Ptr;
		bRemoved = TPage::TryRemoveAt(pPage.pLeaf, arPrev, uiPos, uiUnderflow);
		if (bRemoved == true) {
			--uiActive;
			if (uiUnderflow) {
				if (uiLevel > 0) {
					bRemoved = CursorUnderflow(arCursor, pPage.pLeaf, uiLevel - 1);
				} else if (pPage.pLeaf->GetCount() == 0) {
					pRoot.pLeaf->SetLeafCount(0);
					uiDepth = 1;
				}
			}
		}
	}
	return bRemoved;
}

template bool BPTree<BSTextureArray::PagerType, PGFSEDL<BSTextureArray::MasterTexture::IDToVirtualEntry, BSResource::ID, 2048>, 7>::CursorRemoveAt(
	BPTree<BSTextureArray::PagerType, PGFSEDL<BSTextureArray::MasterTexture::IDToVirtualEntry, BSResource::ID, 2048>, 7>::Cursor&,
	BSTextureArray::MasterTexture::IDToVirtualEntry&);

} // namespace BSBTreeFile
}   // namespace ns_BSBTreeFile_BPTree_CursorRemoveAt_MasterTexture

// @f4 0x141ceb280  bssystem/BSTBTreeFile.h:1296
namespace ns_BSBTreeFile_BPTree_CursorTrySiblingOverflow_MasterTextureDB {
namespace BSTextureArray {
class PagerType;
struct MasterTexture;
struct Info { uint8_t data[16]; };
struct MasterTextureDB {
    struct Entry {
        Info Key;
        MasterTexture* pValue;
    };
};
}

namespace BSBTreeFile {
template<class Key, unsigned PageSize>
struct PageBasics {
    enum { maxKeys = (PageSize - 32) / (sizeof(Key) + sizeof(void*)) };
    struct InteriorNode {
        Key KeyA[maxKeys];
        void* ChildA[maxKeys + 1];
        uint8_t reserved[PageSize - maxKeys * sizeof(Key) - (maxKeys + 1) * sizeof(void*) - sizeof(unsigned)];
        unsigned uiCount;
    };
};

template<class Entry, class Key, unsigned PageSize>
struct PGFSEDL : PageBasics<Key, PageSize> {
    typedef typename PageBasics<Key, PageSize>::InteriorNode InteriorNode;
    typedef Entry EntryType;
    struct LeafNode { Entry EntryA[(PageSize - 32) / sizeof(Entry)]; };
    static bool BalancedInsert(LeafNode* __restrict left, LeafNode* __restrict right,
                               LeafNode* __restrict leaf, Entry const& entry, unsigned pos,
                               InteriorNode* __restrict parent, unsigned childPos, unsigned& dirtyMask);
};

template<class Pager, class Policy, unsigned MaxDepth>
class BPTree : public Policy {
    typedef typename Policy::InteriorNode InteriorNode;
    typedef typename Policy::LeafNode LeafNode;
    struct Cursor {
        struct PageEntry { InteriorNode* pPage; uint64_t uiPageIndex; };
        PageEntry PageA[MaxDepth];
        unsigned uiPosA[MaxDepth];
        unsigned uiDepth;
    };
    struct LeafPage {
        LeafNode* pPage;
        LeafPage() : pPage(nullptr) {}

        bool Read(void* page) {
            pPage = static_cast<LeafNode*>(page);
            return true;
        }
    };
    bool CursorTrySiblingOverflow(Cursor const&, LeafNode*, typename Policy::EntryType const&,
                                  unsigned, unsigned) const;
};

typedef PGFSEDL<BSTextureArray::MasterTextureDB::Entry, BSTextureArray::Info, 2048> TexturePolicy;

// src: PC_PDB_2019 0x141ceb280
template<>
bool BPTree<BSTextureArray::PagerType, TexturePolicy, 7>::CursorTrySiblingOverflow(
    Cursor const& arCursor, LeafNode* apLeaf, BSTextureArray::MasterTextureDB::Entry const& arEntry,
    unsigned auiLeafPos, unsigned auiParentIndex) const
{
    // Q14: Preserve the construction order of the sibling page handles.
    LeafPage left;
    InteriorNode* parent = arCursor.PageA[auiParentIndex].pPage;
    LeafPage right;
    unsigned pos = arCursor.uiPosA[auiParentIndex];
    unsigned siblings = pos != 0 ? left.Read(parent->ChildA[pos - 1]) : false;
    siblings += pos + 1 <= parent->uiCount ? right.Read(parent->ChildA[pos + 1]) : false;
    if (siblings) {
        unsigned uidirtyMask;
        return BalancedInsert(left.pPage, right.pPage, apLeaf, arEntry, auiLeafPos, parent, pos, uidirtyMask);
    }
    return false;
}
}
}   // namespace ns_BSBTreeFile_BPTree_CursorTrySiblingOverflow_MasterTextureDB

// @f4 0x141ceb330  bssystem/BSTBTreeFile.h:1296
namespace ns_BSBTreeFile_BPTree_CursorTrySiblingOverflow_MasterTexture {
namespace BSResource
{
    struct ID
    {
        uint32_t uiFile;
        uint32_t uiExt;
        uint32_t uiDir;
    };
}

namespace BSTextureArray
{
    class PagerType;
    namespace MasterTexture
    {
        struct IDToVirtualEntry;
    }
}

namespace BSBTreeFile
{
    template <class TKey, unsigned int PAGE_SIZE>
    struct PageBasics
    {
        struct InteriorNode
        {
            TKey KeyA[100];
            void* ChildA[101];
            uint32_t uiReserved[9];
            uint32_t uiKeyCount;
        };
    };

    template <class TEntry, class TKey, unsigned int PAGE_SIZE>
    struct PGFSEDL
    {
        typedef typename PageBasics<TKey, PAGE_SIZE>::InteriorNode InteriorNode;

        struct LeafNode;

        static bool BalancedInsert(
            LeafNode* __restrict apLeft,
            LeafNode* __restrict apRight,
            LeafNode* __restrict apLeaf,
            const TEntry& arEntry,
            unsigned int auiLeafPos,
            InteriorNode* __restrict apParent,
            unsigned int auiParentPos,
            unsigned int& aruiDirtyMask);
    };

    template <class TPager, class TPageLayout, unsigned int MAX_DEPTH>
    class BPTree : public TPageLayout
    {
    public:
        typedef typename TPageLayout::LeafNode LeafNode;
        typedef typename TPageLayout::InteriorNode InteriorNode;

        struct PagePtr
        {
            PagePtr() : pPage(0) {}
            PagePtr(void* apPage) : pPage(apPage) {}
            void* pPage;
        };

        struct Cursor
        {
            struct PageEntry
            {
                InteriorNode* pPage;
                uint64_t uiPageIndex;
            };

            PageEntry PageA[MAX_DEPTH];
            unsigned int uiPosA[MAX_DEPTH];
            unsigned int uiDepth;
        };

    private:
        bool CursorTrySiblingOverflow(
            const Cursor& arCursor,
            LeafNode* apLeaf,
            const BSTextureArray::MasterTexture::IDToVirtualEntry& arEntry,
            unsigned int auiLeafPos,
            unsigned int auiParentIndex) const;

        TPager* pFPol;
        PagePtr pRoot;
        uint64_t uiRootPageIndex;
        unsigned int uiActive;
        unsigned int uiDepth;
    };
}

// src: PC_PDB_2019 0x141ceb330
template <>
bool BSBTreeFile::BPTree<
    BSTextureArray::PagerType,
    BSBTreeFile::PGFSEDL<BSTextureArray::MasterTexture::IDToVirtualEntry, BSResource::ID, 2048>,
    7>::CursorTrySiblingOverflow(
    const Cursor& arCursor,
    LeafNode* apLeaf,
    const BSTextureArray::MasterTexture::IDToVirtualEntry& arEntry,
    unsigned int auiLeafPos,
    unsigned int auiParentIndex) const
{
    InteriorNode* pParent = arCursor.PageA[auiParentIndex].pPage;
    PagePtr kLeft;
    PagePtr kRight;
    unsigned int uiParentPos = arCursor.uiPosA[auiParentIndex];

    unsigned int uiSiblings = (uiParentPos != 0)
        ? (kLeft.pPage = pParent->ChildA[uiParentPos - 1], true)
        : false;
    uiSiblings += (uiParentPos + 1 <= pParent->uiKeyCount)
        ? (kRight.pPage = pParent->ChildA[uiParentPos + 1], true)
        : false;
    if (uiSiblings != 0)
    {
        unsigned int uidirtyMask;
        return BalancedInsert(
            static_cast<LeafNode*>(kLeft.pPage),
            static_cast<LeafNode*>(kRight.pPage),
            apLeaf,
            arEntry,
            auiLeafPos,
            pParent,
            uiParentPos,
            uidirtyMask);
    }

    return false;
}
}   // namespace ns_BSBTreeFile_BPTree_CursorTrySiblingOverflow_MasterTexture

// @f4 0x141ceb3e0  bssystem/BSTBTreeFile.h:1426
namespace ns_BSBTreeFile_BPTree_CursorUnderflow_MasterTextureDB {
namespace BSTextureArray {
struct Info {
    unsigned int uiWidth;
    unsigned int uiHeight;
    unsigned int uiFormat;
    unsigned int uiUserKey;
};
namespace MasterTextureDB {
struct Entry {
    Info Key;
    void* pValue;
};
}
}

namespace BSBTreeFile {
class MemoryPager {
public:
    void DeallocatePage(void* apPage);
};

template <class TKey, unsigned int uiPageSize>
struct PageBasics {
    enum {
        kPageSize = uiPageSize,
        kKeyCount = (uiPageSize - 32) / (sizeof(TKey) + sizeof(unsigned __int64))
    };
    struct InteriorNode {
        TKey KeyA[kKeyCount];
        unsigned __int64 uiPageIndexA[kKeyCount + 1];
    };
    static unsigned int* QFlagsAddr(void* apPage)
    {
        return reinterpret_cast<unsigned int*>(reinterpret_cast<unsigned char*>(apPage) + uiPageSize -
                                               sizeof(unsigned int));
    }
    static const unsigned int* QFlagsAddr(const void* apPage)
    {
        return reinterpret_cast<const unsigned int*>(reinterpret_cast<const unsigned char*>(apPage) +
                                                     uiPageSize - sizeof(unsigned int));
    }
    static unsigned int QActiveCount(const InteriorNode* apNode) { return *QFlagsAddr(apNode); }
    static void SetActiveCount(InteriorNode* apNode, unsigned int auiCount) { *QFlagsAddr(apNode) = auiCount; }
    static InteriorNode* Underflow(InteriorNode* __restrict apLeft, InteriorNode* __restrict apRight, InteriorNode* __restrict apNode,
                                   unsigned int auiPos, InteriorNode* __restrict apParent,
                                   unsigned int auiParentPos, unsigned int& aruiDirtyMask);
    static void ShiftLeft(InteriorNode* apNode, unsigned int auiStart, unsigned int auiEnd);
};

template <class TEntry, class TKey, unsigned int uiPageSize>
struct PGFSEDL : public PageBasics<TKey, uiPageSize> {
    typedef PageBasics<TKey, uiPageSize> TPageBasics;
    struct LeafNode {
        TEntry EntryA[(uiPageSize - 32) / sizeof(TEntry)];
    };
    static LeafNode* Underflow(LeafNode* __restrict apLeft, LeafNode* __restrict apRight, LeafNode* __restrict apNode,
                               typename TPageBasics::InteriorNode* __restrict apParent, unsigned int auiPos,
                               unsigned int& aruiDirtyMask);
};

template <class TFPol, class TPolicy, int iMaxDepth>
class BPTree : public TPolicy {
public:
    class PagePtr {
    public:
        PagePtr() : pV(0) {}
        PagePtr(void* apPage) : pV(apPage) {}
        PagePtr(typename TPolicy::LeafNode* apLeafNode) : pLN(apLeafNode) {}
        PagePtr(typename TPolicy::TPageBasics::InteriorNode* apInteriorNode) : pIN(apInteriorNode) {}
        ~PagePtr() {}
        operator typename TPolicy::TPageBasics::InteriorNode*() const { return pIN; }
        operator const typename TPolicy::TPageBasics::InteriorNode*() const { return pIN; }
        operator typename TPolicy::LeafNode*() const { return pLN; }
        operator const typename TPolicy::LeafNode*() const { return pLN; }
        operator void*() const { return pV; }
        operator const void*() const { return pV; }
        operator bool() const { return pV != 0; }
        bool operator!() const { return pV == 0; }
        const PagePtr& operator=(void* apPage) { pV = apPage; return *this; }
        const PagePtr& operator=(typename TPolicy::LeafNode* apLeafNode) { pLN = apLeafNode; return *this; }
        const PagePtr& operator=(typename TPolicy::TPageBasics::InteriorNode* apInteriorNode)
        {
            pIN = apInteriorNode;
            return *this;
        }
        bool operator==(const typename TPolicy::LeafNode* apLeafNode) const { return pLN == apLeafNode; }
        bool operator==(const typename TPolicy::TPageBasics::InteriorNode* apInteriorNode) const
        {
            return pIN == apInteriorNode;
        }
        bool operator==(const void* apPage) const { return pV == apPage; }
        bool operator==(const PagePtr& arPagePtr) const { return pV == arPagePtr.pV; }
        union {
            typename TPolicy::TPageBasics::InteriorNode* pIN;
            typename TPolicy::LeafNode* pLN;
            void* pV;
        };
    };

    struct Cursor {
        struct PageEntry {
            PagePtr pPage;
            union {
                unsigned __int64 uiPageIndex;
                struct {
                    unsigned int uiLow;
                    unsigned int uiHigh;
                };
            };
        };
        PageEntry PageA[iMaxDepth];
        unsigned int uiPosA[iMaxDepth];
        unsigned int uiDepth;
    };

private:
    bool GetLeftSibling(PagePtr& arpSibling, const typename TPolicy::TPageBasics::InteriorNode* apParent,
                        unsigned int auiPos) const
    {
        if (auiPos != 0) {
            arpSibling = reinterpret_cast<void*>(apParent->uiPageIndexA[auiPos - 1]);
            return true;
        }
        return false;
    }
    bool GetRightSibling(PagePtr& arpSibling, const typename TPolicy::TPageBasics::InteriorNode* apParent,
                         unsigned int auiPos) const
    {
        if (auiPos + 1 <= TPolicy::TPageBasics::QActiveCount(apParent)) {
            arpSibling = reinterpret_cast<void*>(apParent->uiPageIndexA[auiPos + 1]);
            return true;
        }
        return false;
    }
    unsigned int GetSiblings(PagePtr& arpLeft, PagePtr& arpRight,
                             const typename TPolicy::TPageBasics::InteriorNode* apParent,
                             unsigned int auiPos) const
    {
        return GetLeftSibling(arpLeft, apParent, auiPos) + GetRightSibling(arpRight, apParent, auiPos);
    }

    bool CursorUnderflow(Cursor& arCursor, typename TPolicy::LeafNode* apLeaf, unsigned int auiParentIndex);

public:
    TFPol* pFPol;
    PagePtr pRoot;
    unsigned __int64 uiRootPageIndex;
    unsigned int uiActive;
    unsigned int uiDepth;
};

// src: PC_PDB_2019 0x141ceb3e0
template <class TFPol, class TPolicy, int iMaxDepth>
bool BPTree<TFPol, TPolicy, iMaxDepth>::CursorUnderflow(Cursor& arCursor, typename TPolicy::LeafNode* apLeaf,
                                                       unsigned int auiParentIndex)
{
    typedef typename TPolicy::TPageBasics TPageBasics;
    typedef typename TPageBasics::InteriorNode InteriorNode;

    PagePtr apNode = apLeaf;
    InteriorNode* apParent = arCursor.PageA[auiParentIndex].pPage;
    unsigned int uiChildPos;
    unsigned int uiPos = arCursor.uiPosA[auiParentIndex];
    PagePtr pleft;
    PagePtr pright;
    unsigned int uiSiblings = uiPos != 0 ? (pleft = reinterpret_cast<void*>(apParent->uiPageIndexA[uiPos - 1]), true) : false;
    uiSiblings += uiPos + 1 <= TPageBasics::QActiveCount(apParent)
                      ? (pright = reinterpret_cast<void*>(apParent->uiPageIndexA[uiPos + 1]), true)
                      : false;
    if (uiSiblings != 0) {
        unsigned int uidirtyMask;
        PagePtr pPage = TPolicy::Underflow(pleft, pright, apLeaf, apParent, uiPos, uidirtyMask);
        unsigned int uiParentPos = uiPos;
        unsigned int uiLevel = auiParentIndex + 1;
        unsigned int bDone = 0;

        do {
            if (!pPage)
                return true;

            uiChildPos = uiParentPos;
            if (pPage == apNode) {
                arCursor.PageA[uiLevel].pPage = (void*)0;
                arCursor.PageA[uiLevel].uiPageIndex = 0;
                arCursor.uiPosA[uiLevel] = 0xFFFFFFFF;
            } else if (pPage == pright) {
                uiChildPos = uiParentPos + 1;
            }

            pFPol->DeallocatePage(pPage);
            pleft = PagePtr();
            pright = PagePtr();
            apNode = apParent;

            if (auiParentIndex != 0) {
                if (TPageBasics::QActiveCount(apParent) > 42) {
                    unsigned int uiCount = TPageBasics::QActiveCount(apParent) - 1;
                    TPageBasics::ShiftLeft(apParent, uiChildPos - 1, uiCount);
                    TPageBasics::SetActiveCount(apParent, uiCount);
                    return true;
                }
                --auiParentIndex;
                uiParentPos = arCursor.uiPosA[auiParentIndex];
                apParent = arCursor.PageA[auiParentIndex].pPage;
                uiSiblings = uiParentPos != 0 ? (pleft = reinterpret_cast<void*>(apParent->uiPageIndexA[uiParentPos - 1]), true) : false;
                uiSiblings += uiParentPos + 1 <= TPageBasics::QActiveCount(apParent)
                                  ? (pright = reinterpret_cast<void*>(apParent->uiPageIndexA[uiParentPos + 1]), true)
                                  : false;
                if (uiSiblings != 0)
                    pPage = TPageBasics::Underflow(pleft, pright, static_cast<InteriorNode*>(apNode), uiChildPos,
                                                   apParent, uiParentPos, uidirtyMask);
                --uiLevel;
            } else {
                unsigned int uiCount = TPageBasics::QActiveCount(apParent);
                if (uiCount > 1) {
                    TPageBasics::ShiftLeft(apParent, uiChildPos - 1, uiCount - 1);
                    TPageBasics::SetActiveCount(apParent, uiCount - 1);
                } else {
                    PagePtr pnewRoot = reinterpret_cast<void*>(apParent->uiPageIndexA[0]);
                    memcpy_s(pRoot, 2048, pnewRoot, 2048);
                    pFPol->DeallocatePage(pnewRoot);
                    // Keep the null sibling available across the cursor shift (L0339).
                    pright = PagePtr();
                    bDone = 1;
                    unsigned int i = uiDepth - 1;
                    while (i > 1) {
                        unsigned int prev = i - 1;
                        arCursor.uiPosA[prev] = arCursor.uiPosA[i];
                        arCursor.PageA[prev].pPage = arCursor.PageA[i].pPage;
                        arCursor.PageA[prev].uiPageIndex = arCursor.PageA[i].uiPageIndex;
                        i = prev;
                    }
                    uiLevel = uiDepth - 1;
                    arCursor.PageA[uiLevel].pPage = (void*)0;
                    // L0236: clear both halves so VC2012 can share the zero before combining stores.
                    arCursor.PageA[uiLevel].uiLow = 0;
                    arCursor.PageA[uiLevel].uiHigh = 0;
                    arCursor.uiPosA[uiLevel] = 0xFFFFFFFF;
                    uiDepth = uiLevel;
                }
                pPage = pright;
            }
        } while (!bDone);
        return true;
    }
    return false;
}
}

namespace BSTextureArray {
class PagerType : public BSBTreeFile::MemoryPager {};
}

template class BSBTreeFile::BPTree<BSTextureArray::PagerType,
                                   BSBTreeFile::PGFSEDL<BSTextureArray::MasterTextureDB::Entry,
                                                        BSTextureArray::Info, 2048>,
                                   7>;
}   // namespace ns_BSBTreeFile_BPTree_CursorUnderflow_MasterTextureDB

// @f4 0x141ceb6e0  bssystem/BSTBTreeFile.h:1426
namespace ns_BSBTreeFile_BPTree_CursorUnderflow_MasterTexture {
namespace BSResource {
struct ID {
    unsigned int uiRaw;
    unsigned int unk04;
    unsigned int unk08;
};
}

namespace BSTextureArray {
namespace MasterTexture {
struct IDToVirtualEntry {
    BSResource::ID ID;
    void* pVirtualEntry;
};
}
}

namespace BSBTreeFile {
class MemoryPager {
public:
    void DeallocatePage(void* apPage);
};

template <class TKey, unsigned int uiPageSize>
struct PageBasics {
    enum {
        kPageSize = uiPageSize,
        kKeyCount = (uiPageSize - 32) / (sizeof(TKey) + sizeof(unsigned __int64))
    };
    struct InteriorNode {
        TKey KeyA[kKeyCount];
        unsigned __int64 uiPageIndexA[kKeyCount + 1];
    };
    static unsigned int* QFlagsAddr(void* apPage)
    {
        return reinterpret_cast<unsigned int*>(reinterpret_cast<unsigned char*>(apPage) + uiPageSize -
                                               sizeof(unsigned int));
    }
    static const unsigned int* QFlagsAddr(const void* apPage)
    {
        return reinterpret_cast<const unsigned int*>(reinterpret_cast<const unsigned char*>(apPage) +
                                                     uiPageSize - sizeof(unsigned int));
    }
    static unsigned int QActiveCount(const InteriorNode* apNode) { return *QFlagsAddr(apNode); }
    static void SetActiveCount(InteriorNode* apNode, unsigned int auiCount) { *QFlagsAddr(apNode) = auiCount; }
    static InteriorNode* Underflow(InteriorNode* __restrict apLeft, InteriorNode* __restrict apRight, InteriorNode* __restrict apNode,
                                   unsigned int auiPos, InteriorNode* __restrict apParent,
                                   unsigned int auiParentPos, unsigned int& aruiDirtyMask);
    static void ShiftLeft(InteriorNode* apNode, unsigned int auiStart, unsigned int auiEnd);
};

template <class TEntry, class TKey, unsigned int uiPageSize>
struct PGFSEDL : public PageBasics<TKey, uiPageSize> {
    typedef PageBasics<TKey, uiPageSize> TPageBasics;
    struct LeafNode {
        TEntry EntryA[(uiPageSize - 32) / sizeof(TEntry)];
    };
    static LeafNode* Underflow(LeafNode* __restrict apLeft, LeafNode* __restrict apRight, LeafNode* __restrict apNode,
                               typename TPageBasics::InteriorNode* __restrict apParent, unsigned int auiPos,
                               unsigned int& aruiDirtyMask);
};

template <class TFPol, class TPolicy, int iMaxDepth>
class BPTree : public TPolicy {
public:
    class PagePtr {
    public:
        PagePtr() : pV(0) {}
        PagePtr(void* apPage) : pV(apPage) {}
        PagePtr(typename TPolicy::LeafNode* apLeafNode) : pLN(apLeafNode) {}
        PagePtr(typename TPolicy::TPageBasics::InteriorNode* apInteriorNode) : pIN(apInteriorNode) {}
        ~PagePtr() {}
        operator typename TPolicy::TPageBasics::InteriorNode*() const { return pIN; }
        operator const typename TPolicy::TPageBasics::InteriorNode*() const { return pIN; }
        operator typename TPolicy::LeafNode*() const { return pLN; }
        operator const typename TPolicy::LeafNode*() const { return pLN; }
        operator void*() const { return pV; }
        operator const void*() const { return pV; }
        operator bool() const { return pV != 0; }
        bool operator!() const { return pV == 0; }
        const PagePtr& operator=(void* apPage) { pV = apPage; return *this; }
        const PagePtr& operator=(typename TPolicy::LeafNode* apLeafNode) { pLN = apLeafNode; return *this; }
        const PagePtr& operator=(typename TPolicy::TPageBasics::InteriorNode* apInteriorNode)
        {
            pIN = apInteriorNode;
            return *this;
        }
        bool operator==(const typename TPolicy::LeafNode* apLeafNode) const { return pLN == apLeafNode; }
        bool operator==(const typename TPolicy::TPageBasics::InteriorNode* apInteriorNode) const
        {
            return pIN == apInteriorNode;
        }
        bool operator==(const void* apPage) const { return pV == apPage; }
        bool operator==(const PagePtr& arPagePtr) const { return pV == arPagePtr.pV; }
        union {
            typename TPolicy::TPageBasics::InteriorNode* pIN;
            typename TPolicy::LeafNode* pLN;
            void* pV;
        };
    };

    struct Cursor {
        struct PageEntry {
            PagePtr pPage;
            union {
                unsigned __int64 uiPageIndex;
                struct {
                    unsigned int uiLow;
                    unsigned int uiHigh;
                };
            };
        };
        PageEntry PageA[iMaxDepth];
        unsigned int uiPosA[iMaxDepth];
        unsigned int uiDepth;
    };

private:
    bool GetLeftSibling(PagePtr& arpSibling, const typename TPolicy::TPageBasics::InteriorNode* apParent,
                        unsigned int auiPos) const
    {
        if (auiPos != 0) {
            arpSibling = reinterpret_cast<void*>(apParent->uiPageIndexA[auiPos - 1]);
            return true;
        }
        return false;
    }
    bool GetRightSibling(PagePtr& arpSibling, const typename TPolicy::TPageBasics::InteriorNode* apParent,
                         unsigned int auiPos) const
    {
        if (auiPos + 1 <= TPolicy::TPageBasics::QActiveCount(apParent)) {
            arpSibling = reinterpret_cast<void*>(apParent->uiPageIndexA[auiPos + 1]);
            return true;
        }
        return false;
    }
    unsigned int GetSiblings(PagePtr& arpLeft, PagePtr& arpRight,
                             const typename TPolicy::TPageBasics::InteriorNode* apParent,
                             unsigned int auiPos) const
    {
        return GetLeftSibling(arpLeft, apParent, auiPos) + GetRightSibling(arpRight, apParent, auiPos);
    }

    bool CursorUnderflow(Cursor& arCursor, typename TPolicy::LeafNode* apLeaf, unsigned int auiParentIndex);

public:
    TFPol* pFPol;
    PagePtr pRoot;
    unsigned __int64 uiRootPageIndex;
    unsigned int uiActive;
    unsigned int uiDepth;
};

// src: PC_PDB_2019 0x141ceb6e0
template <class TFPol, class TPolicy, int iMaxDepth>
bool BPTree<TFPol, TPolicy, iMaxDepth>::CursorUnderflow(Cursor& arCursor, typename TPolicy::LeafNode* apLeaf,
                                                       unsigned int auiParentIndex)
{
    typedef typename TPolicy::TPageBasics TPageBasics;
    typedef typename TPageBasics::InteriorNode InteriorNode;

    PagePtr apNode = apLeaf;
    InteriorNode* apParent = arCursor.PageA[auiParentIndex].pPage;
    unsigned int uiChildPos;
    unsigned int uiPos = arCursor.uiPosA[auiParentIndex];
    PagePtr pleft;
    PagePtr pright;
    unsigned int uiSiblings = uiPos != 0 ? (pleft = reinterpret_cast<void*>(apParent->uiPageIndexA[uiPos - 1]), true) : false;
    uiSiblings += uiPos + 1 <= TPageBasics::QActiveCount(apParent)
                      ? (pright = reinterpret_cast<void*>(apParent->uiPageIndexA[uiPos + 1]), true)
                      : false;
    if (uiSiblings != 0) {
        unsigned int uidirtyMask;
        PagePtr pPage = TPolicy::Underflow(pleft, pright, apLeaf, apParent, uiPos, uidirtyMask);
        unsigned int uiParentPos = uiPos;
        unsigned int uiLevel = auiParentIndex + 1;
        unsigned int bDone = 0;

        do {
            if (!pPage)
                return true;

            uiChildPos = uiParentPos;
            if (pPage == apNode) {
                arCursor.PageA[uiLevel].pPage = (void*)0;
                arCursor.PageA[uiLevel].uiPageIndex = 0;
                arCursor.uiPosA[uiLevel] = 0xFFFFFFFF;
            } else if (pPage == pright) {
                uiChildPos = uiParentPos + 1;
            }

            pFPol->DeallocatePage(pPage);
            pleft = PagePtr();
            pright = PagePtr();
            apNode = apParent;

            if (auiParentIndex != 0) {
                if (TPageBasics::QActiveCount(apParent) > 50) {
                    unsigned int uiCount = TPageBasics::QActiveCount(apParent) - 1;
                    TPageBasics::ShiftLeft(apParent, uiChildPos - 1, uiCount);
                    TPageBasics::SetActiveCount(apParent, uiCount);
                    return true;
                }
                --auiParentIndex;
                uiParentPos = arCursor.uiPosA[auiParentIndex];
                apParent = arCursor.PageA[auiParentIndex].pPage;
                uiSiblings = uiParentPos != 0 ? (pleft = reinterpret_cast<void*>(apParent->uiPageIndexA[uiParentPos - 1]), true) : false;
                uiSiblings += uiParentPos + 1 <= TPageBasics::QActiveCount(apParent)
                                  ? (pright = reinterpret_cast<void*>(apParent->uiPageIndexA[uiParentPos + 1]), true)
                                  : false;
                if (uiSiblings != 0)
                    pPage = TPageBasics::Underflow(pleft, pright, apNode, uiChildPos,
                                                   apParent, uiParentPos, uidirtyMask);
                --uiLevel;
            } else {
                unsigned int uiCount = TPageBasics::QActiveCount(apParent);
                if (uiCount > 1) {
                    TPageBasics::ShiftLeft(apParent, uiChildPos - 1, uiCount - 1);
                    TPageBasics::SetActiveCount(apParent, uiCount - 1);
                } else {
                    PagePtr pnewRoot = reinterpret_cast<void*>(apParent->uiPageIndexA[0]);
                    memcpy_s(pRoot, 2048, pnewRoot, 2048);
                    pFPol->DeallocatePage(pnewRoot);
                    // Keep the null sibling available across the cursor shift (L0339).
                    pright = PagePtr();
                    bDone = 1;
                    unsigned int i = uiDepth - 1;
                    while (i > 1) {
                        unsigned int prev = i - 1;
                        arCursor.uiPosA[prev] = arCursor.uiPosA[i];
                        arCursor.PageA[prev].pPage = arCursor.PageA[i].pPage;
                        arCursor.PageA[prev].uiPageIndex = arCursor.PageA[i].uiPageIndex;
                        i = prev;
                    }
                    uiLevel = uiDepth - 1;
                    arCursor.PageA[uiLevel].pPage = (void*)0;
                    // L0236: clear both halves so VC2012 can share the zero before combining stores.
                    arCursor.PageA[uiLevel].uiLow = 0;
                    arCursor.PageA[uiLevel].uiHigh = 0;
                    arCursor.uiPosA[uiLevel] = 0xFFFFFFFF;
                    uiDepth = uiLevel;
                }
                pPage = pright;
            }
        } while (!bDone);
        return true;
    }
    return false;
}
}

namespace BSTextureArray {
class PagerType : public BSBTreeFile::MemoryPager {};
}

template class BSBTreeFile::BPTree<BSTextureArray::PagerType,
                                   BSBTreeFile::PGFSEDL<BSTextureArray::MasterTexture::IDToVirtualEntry,
                                                        BSResource::ID, 2048>,
                                   7>;
}   // namespace ns_BSBTreeFile_BPTree_CursorUnderflow_MasterTexture

// @f4 0x141ceb9e0  bsmain/BSTextureArray.cpp:228
namespace ns_BSTextureArray_MasterTexture_DeallocateEntry {
extern "C" uint8_t BSGraphics_gRenderer;

struct Slot {
    uint64_t f00;
    uint64_t f08;
    uint64_t f10;
    int32_t f18;
    uint32_t f1c;
};

struct PhysicalEntry {
    PhysicalEntry* next;
    PhysicalEntry* prev;
    uint32_t unk10;
    uint32_t idx;
    uint64_t unk18;
};

struct MasterTexture {
    uint8_t unk0[0x38];
    void* f38;
    uint8_t unk40[0x128 - 0x40];
    Slot* slots;
    uint8_t unk130[0x170 - 0x130];
    PhysicalEntry* base;
    PhysicalEntry* head;
    uint8_t unk180[0x19c - 0x180];
    int32_t count;
    void DeallocateEntry(PhysicalEntry* node);
};

void BSGraphics_Renderer_RemoveTextureArraySlice(void* g, void* f38, uint16_t idx);

void MasterTexture::DeallocateEntry(PhysicalEntry* apEntry) {
    Slot* s = &slots[apEntry->idx];
    s->f10 = 0;
    s->f18 = 0x7FFFFFFF;
    PhysicalEntry* head = this->head;
    if (head) {
        apEntry->prev = head;
        apEntry->next = this->head->next;
        this->head->next->prev = apEntry;
        this->head->next = apEntry;
        this->head = apEntry;
    } else {
        apEntry->prev = apEntry;
        apEntry->next = apEntry;
        this->head = apEntry;
    }
    apEntry->idx = (uint32_t)-1;
    if (f38) {
        BSGraphics_Renderer_RemoveTextureArraySlice(&BSGraphics_gRenderer, f38, (uint16_t)(apEntry - base));
    }
    --count;
}
}   // namespace ns_BSTextureArray_MasterTexture_DeallocateEntry

// @f4 0x141cebad0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_BSTextureArray {
struct NiRefObject
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long m_uiRefCount;
};

void BSTArray_DestructItems_BSTextureArray(NiRefObject*** apThis, unsigned int aiStartIndex, unsigned int aiCount)
{
	NiRefObject** ppEntry = *apThis + aiStartIndex;
	for (unsigned int i = 0; i < aiCount; ++i)
	{
		NiRefObject* pObject = ppEntry[i];
		if (pObject && !_InterlockedDecrement(&pObject->m_uiRefCount))
			pObject->DeleteThis();
	}
}
}   // namespace ns_BSTArray_DestructItems_BSTextureArray

// @f4 0x141cebcc0  bsmain/BSTextureArray.cpp:323
namespace ns_BSTextureArray_MasterTexture_GetFromLRU {
// src: PC_PDB_2019 0x141cebcc0

namespace BSTextureArray {

class MasterTexture {
public:
    struct PhysicalEntry {
        PhysicalEntry* pLeft;
        PhysicalEntry* pRight;
        unsigned int uiPinCount;
        unsigned int uiVirtualIndex;
        volatile unsigned int uiReadComplete;
    };

    struct VirtualToPhysicalEntry {
        void* pUnknown0;
        void* pUnknown8;
        PhysicalEntry* pPhysical;
        unsigned int uiPriority;
        unsigned int uiUnused1C;
    };

    PhysicalEntry* GetFromLRU(unsigned int auiPriority);

    char _pad0[0x128];
    VirtualToPhysicalEntry* VirtualToPhysicalA;
    char _pad1[0x50];
    PhysicalEntry* pLRU;
};

} // namespace BSTextureArray

BSTextureArray::MasterTexture::PhysicalEntry* BSTextureArray::MasterTexture::GetFromLRU(unsigned int auiPriority)
{
    PhysicalEntry* pCurrent = pLRU;
    PhysicalEntry* pBest = 0;
    unsigned int uiBestPriority = 0;
    unsigned int uiPriority = VirtualToPhysicalA[pCurrent->uiVirtualIndex].uiPriority & 0x7FFFFFFFu;

    do {
        if (pCurrent->uiReadComplete &&
            uiPriority > auiPriority &&
            (!pBest || uiPriority > uiBestPriority)) {
            pBest = pCurrent;
            uiBestPriority = uiPriority;
        }
        pCurrent = pCurrent->pRight;
        uiPriority = VirtualToPhysicalA[pCurrent->uiVirtualIndex].uiPriority & 0x7FFFFFFFu;
    } while (pCurrent != pLRU);

    if (pBest) {
        PhysicalEntry* pRight = pBest->pRight;
        if (pRight) {
            if (pRight == pBest) {
                pLRU = 0;
            } else {
                if (pLRU == pBest)
                    pLRU = pRight;
                pRight->pLeft = pBest->pLeft;
                pBest->pLeft->pRight = pRight;
            }
            pBest->pRight = 0;
            pBest->pLeft = 0;
        }
        VirtualToPhysicalA[pBest->uiVirtualIndex].pPhysical = 0;
    }
    return pBest;
}
}   // namespace ns_BSTextureArray_MasterTexture_GetFromLRU

// @f4 0x141cebfc0  bsmain/BSTextureArray.cpp:691
namespace ns_BSTextureArray_MasterTexture_GetPhysicalIndexes {
// src: reasoned name unknown; kept as the placeholder.

void BSReadWriteLock_LockForRead(void* lock);
void BSReadWriteLock_UnlockRead(void* lock);


// Scoped lock: acquires on construction, releases on destruction when held.
struct LockGuard {
    BSReadWriteLock* lock;
    explicit LockGuard(BSReadWriteLock* l) : lock(l) { BSReadWriteLock_LockForRead(lock); }
    ~LockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
};

struct Physical {
    uint8_t unk00[0x20];
};

struct VirtualEntry {
    uint8_t unk00[0x10];
    Physical* physical;
    uint8_t unk18[0x8];
};

struct MasterTexture {
    uint8_t unk00[0x128];
    VirtualEntry* entries;
    uint8_t unk130[0x170 - 0x130];
    Physical* physicalBase;
    uint8_t unk178[0x190 - 0x178];
    BSReadWriteLock lock;

    void BSTextureArray_MasterTexture_GetPhysicalIndexes(uint32_t* out, uint32_t stride, const uint32_t* handles, uint32_t count);
};

// Translates virtual handles into physical slot indices, writing 0 for invalid or unmapped handles.
void MasterTexture::BSTextureArray_MasterTexture_GetPhysicalIndexes(uint32_t* apIndexDest, uint32_t auiDestStride, const uint32_t* apIndexArray, uint32_t auiCount)
{
    LockGuard guard(&lock);
    for (uint32_t i = 0; i < auiCount; ++i) {
        uint32_t handle = *apIndexArray;
        Physical* physical;
        if (handle != 0xFFFFFFFF && (physical = entries[handle].physical) != 0) {
            *apIndexDest = (uint16_t)(physical - physicalBase);
        } else {
            *apIndexDest = 0;
        }
        apIndexDest = (uint32_t*)((char*)apIndexDest + auiDestStride);
        ++apIndexArray;
    }
}
}   // namespace ns_BSTextureArray_MasterTexture_GetPhysicalIndexes

// @f4 0x141cec150  bsmain/BSTextureArray.cpp:354
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSTextureArray_MasterTexture_GetVirtualIndex {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// Names and layouts: PC_PDB_2019 (BSTextureArray::MasterTexture, BSResource::ID and the B+ tree of virtual indices).
namespace BSResource
{
    struct FileID
    {
        // the file and extension hashes are one 64-bit key
        FileID& operator=(const FileID& arRhs)
        {
            const uint64_t uiKey = (static_cast<uint64_t>(arRhs.uiExt) << 32) | arRhs.uiFile;
            uiFile = static_cast<uint32_t>(uiKey);
            uiExt = static_cast<uint32_t>(uiKey >> 32);
            return *this;
        }

        uint32_t uiFile;
        uint32_t uiExt;
    };

    struct ID : FileID
    {
        ID() { uiFile = 0; uiExt = 0; uiDir = 0; }
        ID(const ID& arRhs)
        {
            uiFile = arRhs.uiFile;
            uiExt = arRhs.uiExt;
            uiDir = arRhs.uiDir;
        }
        ID& operator=(const ID& arRhs)
        {
            uiDir = arRhs.uiDir;
            FileID::operator=(arRhs);
            return *this;
        }

        uint32_t uiDir;
    };
}

namespace BSTextureStreamer
{
    bool RequestPrefetch(const BSResource::ID& arID, uint32_t auiMinLOD, uint32_t auiPriority);
}

// the renderer's frame counter
extern uint32_t BSGraphics_gState_uiFrameID;

namespace BSBTreeFile
{
    class MemoryPager
    {
    public:
        bool AllocatePage(void*& page, uint64_t& index);
        uint32_t uiPageSize;
    };
}

namespace BSTextureArray
{
    class PagerType : public BSBTreeFile::MemoryPager
    {
    };
}


namespace BSBTreeFile
{
// The final word of each 2048-byte page holds its active count and leaf flag.
template<class Key, unsigned int PageSize>
struct PageBasics
{
    struct InteriorNode
    {
        uint32_t QActiveCount() const { return uiFlags; }

        template<class PagePtr> bool GetLeft(uint32_t auiPos, PagePtr& arLeft) const
        {
            return auiPos ? (arLeft.pV = reinterpret_cast<void*>(uiPageIndexA[auiPos - 1]), true) : false;
        }

        template<class PagePtr> bool GetRight(uint32_t auiPos, PagePtr& arRight) const
        {
            return auiPos + 1 <= QActiveCount() ? (arRight.pV = reinterpret_cast<void*>(uiPageIndexA[auiPos + 1]), true) : false;
        }

        Key KeyA[100];
        uint64_t uiPageIndexA[101];
        uint64_t unk7D8, unk7E0, unk7E8, unk7F0;
        uint32_t unk7F8, uiFlags;
    };

};

template<class EntryType, class Key, unsigned int PageSize>
struct PGFSEDL
{
    typedef EntryType Value;
    typedef typename PageBasics<Key, PageSize>::InteriorNode InteriorNode;
    struct LeafNode
    {
        uint32_t QActiveCount() const { return uiFlags & 0x7fffffff; }
        void SetActiveCount(uint32_t auiCount) { uiFlags = auiCount | 0x80000000; }

        EntryType EntryA[126];
        uint64_t unk7E0, unk7E8, unk7F0;
        uint32_t unk7F8, uiFlags;
    };

    static bool BalancedInsert(LeafNode* __restrict left, LeafNode* __restrict right, LeafNode* __restrict node,
                               const Value& entry, uint32_t pos, InteriorNode* __restrict parent,
                               uint32_t parentPos, uint32_t& dirtyFlags);
    static void InsertSplit(LeafNode* __restrict left, LeafNode* __restrict right, const Value& entry,
                            uint32_t pos, Key& key);
};

template<class Pager, class Pages, unsigned int Depth>
class BPTree
{
public:
    typedef typename Pages::Value IDToVirtualEntry;
    typedef typename Pages::LeafNode LeafNode;
    typedef typename Pages::InteriorNode InteriorNode;
    struct PagePtr
    {
        PagePtr() : pV(0) {}

        union
        {
            InteriorNode* pIN;
            LeafNode* pLN;
            void* pV;
        };
    };

    struct Cursor
    {
        struct PageEntry
        {
            PagePtr pPage;
            uint64_t uiPageIndex;
        };

        PageEntry PageA[Depth];
        uint32_t uiPosA[Depth];
        uint32_t uiDepth;
    };


    Pager* pFPol;
    PagePtr pRoot;
    uint64_t uiRootPageIndex;
    uint32_t uiActive;
    uint32_t uiDepth;

    bool CursorGoto(Cursor& cursor, const BSResource::ID& id) const;

private:
    bool CursorInsertSplitNonRoot(Cursor& cursor, LeafNode* page, const IDToVirtualEntry& entry,
                                  uint32_t pos, uint32_t parentPos);
    void NewRoot(const BSResource::ID& key, uint64_t pageIndex);

public:
    bool GetVirtualIndex(const Cursor& arCursor, uint32_t& aruiVirtualIndex) const
    {
        if (arCursor.uiDepth == uiDepth)
        {
            const uint32_t uiLevel = uiDepth - 1;
            const LeafNode* pPage = arCursor.PageA[uiLevel].pPage.pLN;
            const uint32_t uiPos = arCursor.uiPosA[uiLevel];
            const bool bFound = uiPos < pPage->QActiveCount();
            if (bFound)
                aruiVirtualIndex = pPage->EntryA[uiPos].uiVirtualIndex;
            return bFound;
        }
        return false;
    }

    __forceinline bool BalancedInsert(const Cursor& arCursor, uint32_t auiParentLevel, LeafNode* apPage, const IDToVirtualEntry& arEntry,
                        uint32_t auiPos) const
    {
        PagePtr Left;
        PagePtr Right;
        InteriorNode* pParent = arCursor.PageA[auiParentLevel].pPage.pIN;
        const uint32_t uiParentPos = arCursor.uiPosA[auiParentLevel];
        bool bInserted = false;
        const uint32_t uiSiblings = pParent->GetLeft(uiParentPos, Left);
        const uint32_t bHasRight = pParent->GetRight(uiParentPos, Right);
        if (uiSiblings + bHasRight)
        {
            uint32_t uiDirtyFlags;
            bInserted = Pages::BalancedInsert(Left.pLN, Right.pLN, apPage, arEntry, auiPos, pParent, uiParentPos, uiDirtyFlags);
        }
        return bInserted;
    }

    __forceinline bool CursorInsertNonRoot(Cursor& arCursor, LeafNode* apPage, const IDToVirtualEntry& arEntry, uint32_t auiPos,
                                           uint32_t auiLevel)
    {
        const uint32_t uiParentLevel = auiLevel - 1;
        bool bInserted = BalancedInsert(arCursor, uiParentLevel, apPage, arEntry, auiPos);
        if (!bInserted)
            bInserted = CursorInsertSplitNonRoot(arCursor, apPage, arEntry, auiPos, uiParentLevel);
        return bInserted;
    }

    __forceinline void CursorInsert(Cursor& arCursor, const BSResource::ID& arID, uint32_t auiVirtualIndex)
    {
        const IDToVirtualEntry Entry(arID, auiVirtualIndex);
        const BSResource::ID ID(arID);
        if (arCursor.uiDepth != uiDepth)
            return;

        const uint32_t uiLevel = arCursor.uiDepth - 1;
        const uint32_t uiPos = arCursor.uiPosA[uiLevel];
        PagePtr pPage = arCursor.PageA[uiLevel].pPage;
        const uint32_t uiCount = pPage.pLN->QActiveCount();
        bool bInserted = false;
        if (uiCount < 126)
        {
            const uint32_t uiMove = uiCount - uiPos;
            if (uiMove)
            {
                IDToVirtualEntry* pSlot = &pPage.pLN->EntryA[uiPos];
                const uint32_t uiBytes = uiMove * static_cast<uint32_t>(sizeof(IDToVirtualEntry));
                memmove_s(pSlot + 1, uiBytes, pSlot, uiBytes);
            }
            if (&pPage.pLN->EntryA[uiPos])
            {
                if (IDToVirtualEntry* pEntry = &pPage.pLN->EntryA[uiPos])
                    new (pEntry) IDToVirtualEntry(ID, auiVirtualIndex);
            }
            pPage.pLN->SetActiveCount(uiCount + 1);
            bInserted = true;
        }
        else if (uiLevel)
        {
            bInserted = CursorInsertNonRoot(arCursor, pPage.pLN, Entry, uiPos, uiLevel);
        }
        else
        {
            BSResource::ID NewKey;
            uint64_t uiNewPageIndex = 0;
            void* pNewPage = 0;
            if (pFPol->AllocatePage(pNewPage, uiNewPageIndex))
            {
                Pages::InsertSplit(static_cast<LeafNode*>(pNewPage), pPage.pLN, Entry, uiPos, NewKey);
                NewRoot(NewKey, uiNewPageIndex);
                bInserted = true;
            }
        }
        if (bInserted)
            ++uiActive;
    }
};

}
template <class T>
struct VirtualArray : BSTArrayHeapAllocator, BSTArrayBase
{
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(QBuffer())[auiIndex]; }

    void RemoveLast() { --size; }

    uint32_t AddUninitialized()
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> Functor(this);
        return BSTArrayBase::AddUninitialized(Functor, QAllocSize(), sizeof(T));
    }

    uint32_t Add(const T& arItem)
    {
        const uint32_t uiIndex = AddUninitialized();
        new (&(*this)[uiIndex]) T(arItem);
        return uiIndex;
    }
};

namespace BSTextureArray
{
    struct Info
    {
        uint32_t uiWidth;
        uint32_t uiHeight;
        uint32_t uiFormat;
        uint32_t uiUserKey;
    };

    // stand-in for NiTexture (its NiObject part is the vtable and the reference count)
    class NiTextureBase
    {
    public:
        virtual ~NiTextureBase();

        uint32_t m_uiRefCount;
        const char* m_kName;
        uint32_t uiFlags;
        NiTextureBase* m_pkPrev;
        NiTextureBase* m_pkNext;
        void* spStream;
        void* pRendererTexture;
        uint8_t DesiredDegradeLevel;
        uint8_t SavedDegradeLevel;
        bool m_bIsDDX : 1;
        bool m_bIsSRGB : 1;
    };

    class Texture : public NiTextureBase
    {
    public:
        float* pfLODLevel;
        void* pLODLevelsBuffer;
        bool bDirty;
    };

    class MasterTexture : public Texture
    {
    public:
        struct IDToVirtualEntry
        {
            IDToVirtualEntry(const BSResource::ID& arID, uint32_t auiVirtualIndex) : ID(arID), uiVirtualIndex(auiVirtualIndex) {}

            BSResource::ID ID;
            uint32_t uiVirtualIndex;
        };

        typedef BSBTreeFile::PGFSEDL<IDToVirtualEntry, BSResource::ID, 2048> PageLayout;
        typedef BSBTreeFile::BPTree<PagerType, PageLayout, 7> Tree;
        typedef Tree::Cursor TreeCursor;

        struct PhysicalEntry;

        struct VirtualToPhysicalEntry
        {
            VirtualToPhysicalEntry(const BSResource::ID& arID)
                : ID(arID), uiRefCount(0), pEntry(0), uiPriority(0x7fffffff), uiLastPrefetchFrame(0) {}

            BSResource::ID ID;
            uint32_t uiRefCount;
            PhysicalEntry* pEntry;
            uint32_t uiPriority;
            uint32_t uiLastPrefetchFrame;
        };

    private:
        uint32_t GetVirtualIndex(const BSResource::ID& arID, bool abPrefetch) throw();

        TreeCursor Cursor;
        Info CreationInfo;
        PagerType Pg;
        Tree IDToVirtualTree;
        VirtualArray<VirtualToPhysicalEntry> VirtualToPhysicalA;
        VirtualArray<uint32_t> VirtualPriorizedA;
        VirtualArray<uint32_t> VirtualAvailableA;
        PhysicalEntry* PhysicalEntryA;
        PhysicalEntry* pFree;
        PhysicalEntry* pLRU;
        MasterTexture* pNext;
        BSReadWriteLock Lock;
        uint32_t uiTotalEntry;
        uint32_t uiUsedSlices;
        bool bMappingPending;
    };
}

static_assert(sizeof(BSTextureArray::MasterTexture) == 424, "Master texture size");

// src: PC_PDB_2019 0x141cec150
uint32_t BSTextureArray::MasterTexture::GetVirtualIndex(const BSResource::ID& arID, bool abPrefetch) throw()
{
    uint32_t uiVirtualIndex;
    if (!IDToVirtualTree.CursorGoto(Cursor, arID) || !IDToVirtualTree.GetVirtualIndex(Cursor, uiVirtualIndex))
    {
        VirtualArray<uint32_t>& rAvailable = VirtualAvailableA;
        if (rAvailable.size)
        {
            uiVirtualIndex = rAvailable[rAvailable.size - 1];
            VirtualAvailableA.RemoveLast();
            VirtualToPhysicalA[uiVirtualIndex].ID = arID;
            VirtualToPhysicalA[uiVirtualIndex].uiRefCount = 0;
            VirtualToPhysicalA[uiVirtualIndex].pEntry = 0;
            VirtualToPhysicalA[uiVirtualIndex].uiPriority = 0x7fffffff;
            VirtualToPhysicalA[uiVirtualIndex].uiLastPrefetchFrame = 0;
        }
        else
        {
            uiVirtualIndex = VirtualToPhysicalA.Add(VirtualToPhysicalEntry(arID));
        }
        IDToVirtualTree.CursorInsert(Cursor, arID, uiVirtualIndex);
        if (abPrefetch)
        {
            VirtualToPhysicalA[uiVirtualIndex].uiLastPrefetchFrame = BSGraphics_gState_uiFrameID;
            BSTextureStreamer::RequestPrefetch(arID, 0, 2);
        }
    }
    ++VirtualToPhysicalA[uiVirtualIndex].uiRefCount;
    return uiVirtualIndex;
}
}   // namespace ns_BSTextureArray_MasterTexture_GetVirtualIndex
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x141cec5d0  bscore/bstsingleton.h:184
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTextureArray[];
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureArray;
void* BSTextureArray_MasterTextureDB_ctor(void*);

void BSTSingletonSDM_InitSDM_BSTextureArray()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTextureArray == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BSTextureArray = BSTextureArray_MasterTextureDB_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTextureArray);
    }
}

// @f4 0x141cec600  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_BSTextureArray {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTextureArray[];
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureArray;
void* BSTextureArray_MasterTextureDB_ctor(void*);

void BSTSingletonSDMBase_InitSDM_BSTextureArray()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTextureArray == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BSTextureArray = BSTextureArray_MasterTextureDB_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTextureArray);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BSTextureArray

// @f4 0x141cec6b0  bsmain/BSTextureArray.cpp:446
namespace ns_BSTextureArray_MasterTexture_Initialize {
// src: PC_PDB_2019 0x141cec6b0
//
// Carves the master texture's physical entries out of the engine heap and threads them onto the
// circular free list.

extern "C" char MemoryManager_Instance_cbuffer;
extern "C" unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager
{
protected:
	static void UpdateInitState(char* pBuffer, unsigned int* puiFence);

public:
	void* Allocate(unsigned __int64 size, unsigned int align, bool zeroed);

	// Carves a block for one engine array out of the shared heap.
	static void* AllocateBlock(unsigned __int64 size)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		return ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(size, 0, false);
	}
};

class BSTextureArray
{
public:
	class MasterTexture
	{
	public:
		class PhysicalEntry
		{
		public:
			PhysicalEntry* pPrev;		// 0x00
			PhysicalEntry* pNext;		// 0x08
			unsigned int uiField10;		// 0x10
			unsigned int iField14;		// 0x14
			unsigned char m_pad[8];		// 0x18

			static void* operator new[](size_t size)
			{
				return MemoryManager::AllocateBlock(size);
			}

			static void operator delete[](void* pMem)
			{
			}
		};

	private:
		void Initialize();

		unsigned char m_pad0[0x170];		// 0x000
		PhysicalEntry* PhysicalEntryA;		// 0x170
		PhysicalEntry* pFree;				// 0x178
		unsigned char m_pad1[0x18];			// 0x180
		unsigned int uiTotalEntry;			// 0x198
	};
};

void BSTextureArray::MasterTexture::Initialize()
{
	PhysicalEntry* pFirst = new PhysicalEntry[uiTotalEntry];
	PhysicalEntryA = pFirst;
	pFirst->pNext = pFirst;
	pFirst->pPrev = pFirst;
	pFree = pFirst;
	pFirst->iField14 = 0xFFFFFFFFu;

	PhysicalEntry* pEntry = pFirst + 1;
	for (unsigned int i = 1; i < uiTotalEntry; ++i, ++pEntry)
	{
		pEntry->uiField10 = 0;
		pEntry->pNext = pFree;
		pEntry->pPrev = pFree->pPrev;
		pFree->pPrev->pNext = pEntry;
		pFree->pPrev = pEntry;
		pEntry->iField14 = 0xFFFFFFFFu;
	}
}
}   // namespace ns_BSTextureArray_MasterTexture_Initialize

// @f4 0x141cec810  bssystem/BSTBTreeFile.h:1857
namespace ns_BSBTreeFile_PGFSEDL_InsertSplit_MasterTextureDB {
namespace BSTextureArray {
struct Info {
  unsigned int uiWidth;
  unsigned int uiHeight;
  unsigned int uiFormat;
  unsigned int uiMipCount;
};
namespace MasterTextureDB {
struct Entry {
  Info kInfo;
  unsigned __int64 uiValue;
  Entry(const Entry &arEntry) : kInfo(arEntry.kInfo), uiValue(arEntry.uiValue) {}
};
}
}

namespace BSBTreeFile {
template <class Key, int PAGE_SIZE> struct PageBasics {};

template <class Entry, class Key, int PAGE_SIZE> struct PGFSEDL : public PageBasics<Key, PAGE_SIZE> {
  enum { MAX_ENTRIES = 84, HALF_ENTRIES = 42, LEAF_FLAG = 0x80000000 };
  static const unsigned int ENTRY_SIZE = sizeof(Entry);
  struct LeafNode {
    Entry kEntries[MAX_ENTRIES];
    char cPad[0x1c];
    unsigned int uiCount;
  };
  static void InsertSplit(LeafNode *__restrict apDest, LeafNode *__restrict apSrc, const Entry &arEntry,
                          unsigned int auiPos, Key &arKeySplit);
};
}

// src: PC_PDB_2019 0x141cec810
template <>
void BSBTreeFile::PGFSEDL<BSTextureArray::MasterTextureDB::Entry, BSTextureArray::Info, 2048>::InsertSplit(
    LeafNode *__restrict apDest, LeafNode *__restrict apSrc, const BSTextureArray::MasterTextureDB::Entry &arEntry,
    unsigned int auiPos, BSTextureArray::Info &arKeySplit) {
  typedef BSTextureArray::MasterTextureDB::Entry Entry;
  if (auiPos < HALF_ENTRIES) {
    memcpy_s(apDest->kEntries, sizeof(Entry) * HALF_ENTRIES, &apSrc->kEntries[HALF_ENTRIES],
             sizeof(Entry) * HALF_ENTRIES);
    unsigned int uiMove = HALF_ENTRIES - auiPos;
    if (uiMove != 0)
      memmove_s(&apSrc->kEntries[auiPos] + 1, uiMove * ENTRY_SIZE, &apSrc->kEntries[auiPos], uiMove * ENTRY_SIZE);
    new (&apSrc->kEntries[auiPos]) Entry(arEntry);
    apSrc->uiCount = LEAF_FLAG | (HALF_ENTRIES + 1);
    apDest->uiCount = LEAF_FLAG | HALF_ENTRIES;
    arKeySplit = apSrc->kEntries[HALF_ENTRIES].kInfo;
  } else {
    auiPos -= HALF_ENTRIES;
    if (auiPos != 0)
      memcpy_s(apDest->kEntries, auiPos * ENTRY_SIZE, &apSrc->kEntries[HALF_ENTRIES], auiPos * ENTRY_SIZE);
    new (&apDest->kEntries[auiPos]) Entry(arEntry);
    unsigned int uiMove = HALF_ENTRIES - auiPos;
    if (uiMove != 0)
      memcpy_s(&apDest->kEntries[auiPos + 1], uiMove * ENTRY_SIZE, &apSrc->kEntries[auiPos + HALF_ENTRIES],
               uiMove * ENTRY_SIZE);
    apSrc->uiCount = LEAF_FLAG | HALF_ENTRIES;
    apDest->uiCount = LEAF_FLAG | (HALF_ENTRIES + 1);
    arKeySplit = apSrc->kEntries[HALF_ENTRIES - 1].kInfo;
  }
}
}   // namespace ns_BSBTreeFile_PGFSEDL_InsertSplit_MasterTextureDB

// @f4 0x141cec9c0  bssystem/BSTBTreeFile.h:1857
namespace ns_BSBTreeFile_PGFSEDL_InsertSplit_MasterTexture {
namespace BSResource {
struct FileID {
    uint32_t uiFile, uiExt;
    FileID(const FileID& other) : uiFile(other.uiFile), uiExt(other.uiExt) {}
    uint64_t GetFileID() const { return (uint64_t(uiExt) << 32) | uiFile; }
    void SetFileID(uint64_t value) { uiFile = uint32_t(value); uiExt = uint32_t(value >> 32); }
};
struct ID : FileID {
    uint32_t uiDir;
    void Set(const ID& id) { uiDir = id.uiDir; SetFileID(id.GetFileID()); }
};
}

namespace BSTextureArray { namespace MasterTexture {
struct IDToVirtualEntry {
    BSResource::ID id;
    unsigned uiVirtualIndex;
};
} }

namespace BSBTreeFile {
template<class Entry, class Key, unsigned PageBytes>
struct PGFSEDL {
    enum { Half = (PageBytes - sizeof(uint32_t)) / sizeof(Entry) / 2 };
    struct LeafNode {
        Entry EntryA[2 * Half];
        void SetCount(unsigned count) {
            reinterpret_cast<uint32_t*>(this)[PageBytes / sizeof(uint32_t) - 1] = 0x80000000u | count;
        }
    };
    static void CopyEntries(Entry* dest, const Entry* src, unsigned count) {
        if (count) {
            unsigned bytes = count * unsigned(sizeof(Entry));
            memcpy_s(dest, bytes, src, bytes);
        }
    }
    static void InsertSplit(LeafNode* __restrict dest, LeafNode* __restrict src, const Entry& entry, unsigned pos, Key& split);
};

typedef BSTextureArray::MasterTexture::IDToVirtualEntry VirtualEntry;
// src: PC_PDB_2019 0x141cec9c0
template<>
void PGFSEDL<VirtualEntry, BSResource::ID, 2048>::InsertSplit(LeafNode* __restrict apDest, LeafNode* __restrict apSrc, const VirtualEntry& arEntry, unsigned auiPos, BSResource::ID& arKeySplit)
{
    if (auiPos < Half) {
        CopyEntries(apDest->EntryA, apSrc->EntryA + Half, Half);
        const unsigned count = Half - auiPos;
        if (count) {
            size_t bytes = count * unsigned(sizeof(VirtualEntry));
            VirtualEntry* first = apSrc->EntryA + auiPos;
            memmove_s(first + 1, bytes, first, bytes);
        }
        new (apSrc->EntryA + auiPos) VirtualEntry(arEntry);
        apSrc->SetCount(Half + 1);
        apDest->SetCount(Half);
        arKeySplit.Set(apSrc->EntryA[Half].id);
    } else {
        auiPos -= Half;
        CopyEntries(apDest->EntryA, apSrc->EntryA + Half, auiPos);
        new (apDest->EntryA + auiPos) VirtualEntry(arEntry);
        const unsigned count = Half - auiPos;
        if (count) {
            size_t bytes = count * unsigned(sizeof(VirtualEntry));
            const VirtualEntry* first = apSrc->EntryA + (auiPos + Half);
            memcpy_s(apDest->EntryA + (auiPos + 1), bytes, first, bytes);
        }
        apSrc->SetCount(Half);
        apDest->SetCount(Half + 1);
        arKeySplit.Set(apSrc->EntryA[Half - 1].id);
    }
}
}
}   // namespace ns_BSBTreeFile_PGFSEDL_InsertSplit_MasterTexture

// @f4 0x141cecb40  bssystem/BSTBTreeFile.h:422
namespace ns_BSBTreeFile_PageBasics_BSResource_ID_2048_InsertSplit {
namespace BSResource {
struct FileID {
  unsigned int file;
  unsigned int ext;
  FileID() {}
  FileID(const FileID &a) : file(a.file), ext(a.ext) {}
  unsigned __int64 Key() const { return ((unsigned __int64)ext << 32) | file; }
  FileID &operator=(const FileID &a) {
    unsigned __int64 uiKey = a.Key();
    file = (unsigned int)uiKey;
    ext = (unsigned int)(uiKey >> 32);
    return *this;
  }
};
struct ID : public FileID {
  unsigned int dir;
  ID &operator=(const ID &a) {
    dir = a.dir;
    FileID::operator=(a);
    return *this;
  }
};
}

namespace BSBTreeFile {
template <class Key, unsigned int PAGE_SIZE> struct PageBasics {
  enum { MAX_KEYS = 100, HALF_KEYS = 50 };
  struct InteriorNode {
    Key kKeys[MAX_KEYS];
    unsigned __int64 uiChildren[MAX_KEYS + 1];
    char cPad[0x24];
    unsigned int uiCount;
  };
  static void ShiftRight(InteriorNode *apNode, unsigned int auiStart, unsigned int auiEnd);
  static void MoveToNode(InteriorNode *__restrict apDest, unsigned int auiDestPos, InteriorNode *__restrict apSrc,
                         unsigned int auiSourcePos, unsigned int auiCount);
  static void InsertSplit(InteriorNode *__restrict apDest, InteriorNode *__restrict apSrc, Key &arKeySplit,
                          unsigned __int64 auiPageIndex, unsigned int auiPos);
};
}

// src: PC_PDB_2019 0x141cecb40
template <>
void BSBTreeFile::PageBasics<BSResource::ID, 2048>::InsertSplit(InteriorNode *__restrict apDest,
                                                                InteriorNode *__restrict apSrc,
                                                                BSResource::ID &arKeySplit,
                                                                unsigned __int64 auiPageIndex, unsigned int auiPos) {
  unsigned __int64 uiFirstChild = auiPageIndex;
  if (auiPos < HALF_KEYS) {
    BSResource::ID kKey = arKeySplit;
    uiFirstChild = apSrc->uiChildren[HALF_KEYS];
    arKeySplit = apSrc->kKeys[HALF_KEYS - 1];
    memcpy_s(apDest->kKeys, sizeof(BSResource::ID) * HALF_KEYS, &apSrc->kKeys[HALF_KEYS], sizeof(BSResource::ID) * HALF_KEYS);
    memcpy_s(&apDest->uiChildren[1], sizeof(unsigned __int64) * HALF_KEYS, &apSrc->uiChildren[HALF_KEYS + 1],
             sizeof(unsigned __int64) * HALF_KEYS);
    ShiftRight(apSrc, auiPos, HALF_KEYS - 1);
    new (&apSrc->kKeys[auiPos]) BSResource::ID(kKey);
    apSrc->uiChildren[auiPos + 1] = auiPageIndex;
  } else {
    unsigned int uiStart = 0;
    auiPos -= HALF_KEYS;
    if (auiPos != 0) {
      BSResource::ID kKey = arKeySplit;
      unsigned int uiCount = auiPos - 1;
      uiFirstChild = apSrc->uiChildren[HALF_KEYS + 1];
      arKeySplit = apSrc->kKeys[HALF_KEYS];
      MoveToNode(apDest, 0, apSrc, HALF_KEYS + 1, uiCount);
      new (&apDest->kKeys[uiCount]) BSResource::ID(kKey);
      apDest->uiChildren[uiCount + 1] = auiPageIndex;
      uiStart = auiPos;
    }
    if (uiStart < HALF_KEYS)
      MoveToNode(apDest, uiStart, apSrc, uiStart + HALF_KEYS, HALF_KEYS - uiStart);
  }
  apDest->uiCount = HALF_KEYS;
  apDest->uiChildren[0] = uiFirstChild;
  apSrc->uiCount = HALF_KEYS;
}
}   // namespace ns_BSBTreeFile_PageBasics_BSResource_ID_2048_InsertSplit

// @f4 0x141cecd10  bssystem/BSTBTreeFile.h:422
namespace ns_BSBTreeFile_PageBasics_BSTextureArray_Info_2048_InsertSplit {
// src: PC_PDB_2019 0x141cecd10

namespace BSResource {

struct FileID {
    uint32_t uiFile;
    uint32_t uiExt;

    __forceinline uint64_t GetValue64() const {
        return (static_cast<uint64_t>(uiExt) << 32) | uiFile;
    }
    __forceinline void SetValue64(uint64_t aVal) {
        uiFile = static_cast<uint32_t>(aVal);
        uiExt = static_cast<uint32_t>(aVal >> 32);
    }
    __forceinline FileID& operator=(const FileID& arOther) {
        SetValue64(arOther.GetValue64());
        return *this;
    }
    __forceinline bool operator==(const FileID& arOther) const {
        return GetValue64() == arOther.GetValue64();
    }
    __forceinline bool operator<(const FileID& arOther) const {
        return GetValue64() < arOther.GetValue64();
    }
    __forceinline bool operator>(const FileID& arOther) const {
        return GetValue64() > arOther.GetValue64();
    }
};

struct ID : FileID {
    uint32_t uiDir;

    __forceinline ID& operator=(const ID& arOther) {
        uiDir = arOther.uiDir;
        FileID::operator=(arOther);
        return *this;
    }
    __forceinline bool operator==(const ID& arOther) const {
        return (uiDir == arOther.uiDir) & FileID::operator==(arOther);
    }
    __forceinline bool operator<(const ID& arOther) const {
        return (uiDir < arOther.uiDir) | ((uiDir == arOther.uiDir) & FileID::operator<(arOther));
    }
    __forceinline bool operator>(const ID& arOther) const {
        return (uiDir > arOther.uiDir) | ((uiDir == arOther.uiDir) & FileID::operator>(arOther));
    }
};

class Stream {
public:
    virtual ~Stream();
    uint32_t pad08;
    long uiRefCount;

    __forceinline void DecRef() {
        long expected = uiRefCount;
        long oldVal;
        long newVal;
        do {
            oldVal = expected;
            newVal = oldVal - 0x1000;
            expected = _InterlockedCompareExchange(&uiRefCount, newVal, oldVal);
        } while (expected != oldVal);
        if ((newVal & 0xfffff000) == 0) {
            delete this;
        }
    }
};

namespace Archive2 {
namespace Index {
class Pager;
struct EntryHeader {
    BSResource::ID NameID;
    uint8_t DataFileIndex;
    uint8_t ChunkCount;
    uint16_t ChunkOffsetOrType;
};
class Entry : public EntryHeader {
public:
    char Buffer[16];
    void* StringName;

    Entry(const Entry& arOther);
    ~Entry();
    Entry& operator=(const Entry& arOther);
    __forceinline const BSResource::ID& GetKey() const { return NameID; }
};
}
}

} // namespace BSResource

namespace BGSCombinedCellGeometryDB {
class CDXInfoKey {
public:
    uint64_t HighBits;
    uint64_t LowBits;

    __forceinline const CDXInfoKey& GetKey() const { return *this; }
    __forceinline bool operator==(const CDXInfoKey& o) const {
        return HighBits == o.HighBits && LowBits == o.LowBits;
    }
    __forceinline bool operator<(const CDXInfoKey& o) const {
        return HighBits < o.HighBits || (HighBits == o.HighBits && LowBits < o.LowBits);
    }
    __forceinline bool operator>(const CDXInfoKey& o) const {
        return HighBits > o.HighBits || (HighBits == o.HighBits && LowBits > o.LowBits);
    }
};
namespace CDX { class Pager; }
} // namespace BGSCombinedCellGeometryDB

namespace BSTextureArray {
class PagerType;
class MasterTexture;

struct Info {
    uint32_t uiWidth;
    uint32_t uiHeight;
    uint32_t uiFormat;
    uint32_t uiUserKey;

    __forceinline uint64_t Low64() const {
        return (static_cast<uint64_t>(uiHeight) << 32) | uiWidth;
    }
    __forceinline uint64_t High64() const {
        return (static_cast<uint64_t>(uiUserKey) << 32) | uiFormat;
    }
    __forceinline bool operator==(const Info& o) const {
        return Low64() == o.Low64() && High64() == o.High64();
    }
    __forceinline bool operator<(const Info& o) const {
        return Low64() <= o.Low64() && (Low64() != o.Low64() || High64() < o.High64());
    }
    __forceinline bool operator>(const Info& o) const {
        return o < *this;
    }
};

namespace MasterTextureDB {
struct Entry {
    Info Key;
    MasterTexture* pValue;

    __forceinline const Info& GetKey() const { return Key; }
};
}

class MasterTexture {
public:
    struct IDToVirtualEntry {
        BSResource::ID ID;
        uint32_t uiVirtualIndex;

        __forceinline const BSResource::ID& GetKey() const { return ID; }
    };
};

} // namespace BSTextureArray

namespace BSGraphics {
struct TextureHeader {
    uint64_t ui64;
};
}

namespace BSTextureStreamer {
class Pager;
struct TextureDescHeader {
    BSResource::ID ID;
    uint8_t ucDataFileIndex;
    uint8_t ucChunkCount;
    uint16_t usChunkOffset;
};
struct ChunkDesc {
    uint64_t uiDataFileOffset;
    uint32_t uiSize;
    uint32_t uiUncompressedSize;
    uint16_t usMipFirst;
    uint16_t usMipLast;
    uint32_t uiPadding;
};
template <class Hdr>
struct NativeDesc : TextureDescHeader {
    Hdr Info;
    ChunkDesc ChunkA[4];
    BSFixedString StreamName;

    NativeDesc(const NativeDesc& arOther);
    const NativeDesc& operator=(const NativeDesc& arOther);

    __forceinline const BSResource::ID& GetKey() const { return ID; }
};
}

namespace BSStaticTriShapeDB {
namespace Index {
class Pager;
struct Entry {
    BSResource::ID NameID;
    uint32_t BaseOffset;
    BSResource::Stream* Stream;
    uint64_t VertexDesc;
    uint32_t VertexCount;
    uint32_t IndexCount;

    Entry(const Entry& arOther);
    __forceinline ~Entry() {
        if (Stream) {
            Stream->DecRef();
        }
    }
    __forceinline const BSResource::ID& GetKey() const { return NameID; }
};
}
}

namespace BSBTreeFile {

template <class Pager, class NodePolicy, uint32_t MAX_DEPTH>
class BPTree {
public:
    struct NOOPFunctor {
        template <class T>
        __forceinline void operator()(T&) {}
    };
};

template <class Key, uint32_t PAGE_SIZE>
struct PageBasics {
    static const uint32_t FooterOffset = PAGE_SIZE - sizeof(uint32_t);
    static const uint32_t MaxInteriorKeys = ((PAGE_SIZE - 12U) / (sizeof(Key) + sizeof(uint64_t))) & ~1U;
    static const uint32_t HalfInteriorKeys = MaxInteriorKeys / 2;

    struct InteriorNode {
        Key KeyA[MaxInteriorKeys];
        uint64_t uiPageIndexA[MaxInteriorKeys + 1];
    };

    static __forceinline uint32_t GetInteriorCount(const InteriorNode* apNode) {
        return *reinterpret_cast<const uint32_t*>(reinterpret_cast<const char*>(apNode) + FooterOffset);
    }
    static __forceinline void SetInteriorCount(InteriorNode* apNode, uint32_t auiCount) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<char*>(apNode) + FooterOffset) = auiCount;
    }
    static __forceinline uint32_t GetLeafCount(const void* apPage) {
        return *reinterpret_cast<const uint32_t*>(static_cast<const char*>(apPage) + FooterOffset) & 0x7fffffffU;
    }
    static __forceinline void SetLeafCount(void* apPage, uint32_t auiCount) {
        *reinterpret_cast<uint32_t*>(static_cast<char*>(apPage) + FooterOffset) = auiCount | 0x80000000U;
    }

    static void MoveToNode(InteriorNode* __restrict apDest, uint32_t auiDestPos, InteriorNode* __restrict apSrc, uint32_t auiSourcePos, uint32_t auiCount);
    static void ShiftRight(InteriorNode* apNode, uint32_t auiStart, uint32_t auiEnd);
    static void ShiftLeft(InteriorNode* apNode, uint32_t auiStart, uint32_t auiEnd);
    static void MoveLeft(InteriorNode* apNode, uint32_t auiDest, uint32_t auiStart, uint32_t auiCount);
    static void MoveRight(InteriorNode* apNode, uint32_t auiStart, uint32_t auiDest, uint32_t auiCount);
    static bool TryInsertAt(InteriorNode* apNode, const Key& arKey, uint64_t auiPageIndex, uint32_t auiPos);
    static uint32_t QPosForKey(const InteriorNode* apNode, const Key& arKey);
    static void InsertSplit(InteriorNode* __restrict apDest, InteriorNode* __restrict apSrc, Key& arKeySplit, uint64_t auiPageIndex, uint32_t auiPos);
};

template <class Entry, class Key, uint32_t PAGE_SIZE>
struct PGFSEDL : PageBasics<Key, PAGE_SIZE> {
    static const uint32_t MaxLeafEntries = ((PAGE_SIZE - sizeof(uint32_t)) / sizeof(Entry)) & ~1U;
    static const uint32_t HalfEntries = MaxLeafEntries / 2;

    struct LeafNode {
        Entry EntryA[MaxLeafEntries];
    };

private:
    static inline void MoveToNode(LeafNode* __restrict apDest, uint32_t auiDestPos, LeafNode* __restrict apSrc, uint32_t auiSrcPos, uint32_t auiCount) {
        if (auiCount != 0) {
            Entry* pDest = apDest->EntryA + auiDestPos;
            Entry* pSrc = apSrc->EntryA + auiSrcPos;
            size_t bytes = uint32_t(auiCount * uint32_t(sizeof(Entry)));
            memcpy_s(pDest, bytes, pSrc, bytes);
        }
    }
    static __forceinline void ShiftRight(LeafNode* apNode, uint32_t auiStart, uint32_t auiEnd) {
        auiEnd -= auiStart;
        if (auiEnd != 0) {
            Entry* p = apNode->EntryA + auiStart;
            size_t bytes = uint32_t(auiEnd * uint32_t(sizeof(Entry)));
            memmove_s(p + 1, bytes, p, bytes);
        }
    }
    static __forceinline void ShiftLeft(LeafNode* apNode, uint32_t auiStart, uint32_t auiEnd) {
        auiEnd -= auiStart;
        if (auiEnd != 0) {
            Entry* p = apNode->EntryA + auiStart;
            size_t bytes = uint32_t(auiEnd * uint32_t(sizeof(Entry)));
            memmove_s(p, bytes, p + 1, bytes);
        }
    }

public:
    template <class Functor>
    static void ClearEach(LeafNode* apNode, Functor& arFunctor);
    static bool TryRemoveAt(LeafNode* __restrict apNode, Entry& arPrev, uint32_t auiPos, uint32_t& aruiUnderflow);
    static bool Search(const LeafNode* apNode, const Key& arKey, uint32_t& aruiPos);
};

} // namespace BSBTreeFile

namespace BSBTreeFile {
template <>
void PageBasics<BSTextureArray::Info, 2048>::InsertSplit(InteriorNode* __restrict apDest, InteriorNode* __restrict apSrc, BSTextureArray::Info& arKeySplit, uint64_t auiPageIndex, uint32_t auiPos) {
    uint64_t rightZeroPage = auiPageIndex;
    if (auiPos < HalfInteriorKeys) {
        BSTextureArray::Info insertKey(arKeySplit);
        rightZeroPage = apSrc->uiPageIndexA[HalfInteriorKeys];
        arKeySplit = apSrc->KeyA[HalfInteriorKeys - 1];
        uint32_t keyBytes = HalfInteriorKeys * uint32_t(sizeof(BSTextureArray::Info));
        memcpy_s(apDest->KeyA, keyBytes, apSrc->KeyA + HalfInteriorKeys, keyBytes);
        uint32_t idxBytes = HalfInteriorKeys * uint32_t(sizeof(uint64_t));
        memcpy_s(&apDest->uiPageIndexA[1], idxBytes, &apSrc->uiPageIndexA[HalfInteriorKeys + 1], idxBytes);
        ShiftRight(apSrc, auiPos, HalfInteriorKeys - 1);
        new (apSrc->KeyA + auiPos) BSTextureArray::Info(insertKey);
        apSrc->uiPageIndexA[auiPos + 1] = auiPageIndex;
    } else {
        uint32_t destOffset = 0;
        auiPos -= HalfInteriorKeys;
        if (auiPos != 0) {
            BSTextureArray::Info insertKey(arKeySplit);
            rightZeroPage = apSrc->uiPageIndexA[HalfInteriorKeys + 1];
            arKeySplit = apSrc->KeyA[HalfInteriorKeys];
            uint32_t insPos = auiPos - 1;
            MoveToNode(apDest, 0, apSrc, HalfInteriorKeys + 1, insPos);
            new (apDest->KeyA + insPos) BSTextureArray::Info(insertKey);
            apDest->uiPageIndexA[insPos + 1] = auiPageIndex;
            destOffset = auiPos;
        }
        if (destOffset < HalfInteriorKeys) {
            MoveToNode(apDest, destOffset, apSrc, HalfInteriorKeys + destOffset, HalfInteriorKeys - destOffset);
        }
    }
    SetInteriorCount(apDest, HalfInteriorKeys);
    apDest->uiPageIndexA[0] = rightZeroPage;
    SetInteriorCount(apSrc, HalfInteriorKeys);
}
}
}   // namespace ns_BSBTreeFile_PageBasics_BSTextureArray_Info_2048_InsertSplit

// @f4 0x141cecef0  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSTextureArray {
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureArray;
void BSTextureArray_MasterTextureDB_dtor(void*);

void BSTSingletonSDM_KillSDM_BSTextureArray()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTextureArray != 0)
    {
        BSTextureArray_MasterTextureDB_dtor(BSTSingletonSDMBase_pinstanceS_BSTextureArray);
        BSTSingletonSDMBase_pinstanceS_BSTextureArray = 0;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSTextureArray

// @f4 0x141cecf20  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_BSTextureArray {
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureArray;
void BSTextureArray_MasterTextureDB_dtor(void*);

void BSTSingletonSDMBase_KillSDM_BSTextureArray()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTextureArray != 0)
    {
        BSTextureArray_MasterTextureDB_dtor(BSTSingletonSDMBase_pinstanceS_BSTextureArray);
        BSTSingletonSDMBase_pinstanceS_BSTextureArray = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BSTextureArray

// @f4 0x141cecfd0  bssystem/BSTBTreeFile.h:324
namespace ns_BSBTreeFile_PageBasics_BSResource_ID_2048_MoveLeft {
struct ID {
    uint32_t a;
    uint32_t b;
    uint32_t c;
};

struct SlotTable {
    void BSBTreeFile_PageBasics_BSResource_ID_2048_MoveLeft(uint32_t to, uint32_t from, uint32_t count);

    ID infos[100];
    uint64_t unk4b0;
    uint64_t values[100];
};

// Moves count slots from 'from' to 'to'.
void SlotTable::BSBTreeFile_PageBasics_BSResource_ID_2048_MoveLeft(uint32_t auiDest, uint32_t auiStart, uint32_t auiCount) {
    if (auiStart == auiDest) {
        return;
    }
    if (auiCount) {
        uint32_t infoBytes = auiCount * 12;
        uint32_t valueBytes = auiCount * 8;
        memmove_s(&infos[auiDest], infoBytes, &infos[auiStart], infoBytes);
        memmove_s(&values[auiDest], valueBytes, &values[auiStart], valueBytes);
    }
}
}   // namespace ns_BSBTreeFile_PageBasics_BSResource_ID_2048_MoveLeft

// @f4 0x141ced060  bssystem/BSTBTreeFile.h:324
// Moves a run of 16-byte entries and their parallel 8-byte values.  src: reasoned name
void BSBTreeFile_PageBasics_BSTextureArray_Info_2048_MoveLeft(void* self, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    if (srcIndex == destIndex)
        return;
    if (count == 0)
        return;

    uint32_t size16 = count * 16;
    uint32_t size8 = count * 8;

    memmove_s((char*)self + (size_t)destIndex * 16, size16,
              (char*)self + (size_t)srcIndex * 16, size16);
    memmove_s((char*)self + 0x548 + (size_t)destIndex * 8, size8,
              (char*)self + 0x548 + (size_t)srcIndex * 8, size8);
}

// @f4 0x141ced180  bssystem/BSTBTreeFile.h:345
namespace ns_BSBTreeFile_PageBasics_BSResource_ID_2048_MoveRight {
extern "C" __declspec(dllimport) errno_t __stdcall memmove_s(void* destination, size_t numberOfElements, const void* source, size_t count);

namespace BSResource {
struct ID {
    uint8_t data[12];
};
}

struct BSBTreeFilePageBasicsID2048 {
    struct InteriorNode {
        BSResource::ID KeyA[100];
        uint64_t uiPageIndexA[101];

        static void MoveRight(InteriorNode* apNode, unsigned int auiStart, unsigned int auiDest, unsigned int auiCount);
    };
};

// src: PC_PDB_2019 0x141ced180
void BSBTreeFilePageBasicsID2048::InteriorNode::MoveRight(InteriorNode* apNode, unsigned int auiStart, unsigned int auiDest, unsigned int auiCount)
{
    if (auiDest == auiStart)
        return;

    if (auiCount) {
        unsigned int keyBytes = auiCount * sizeof(BSResource::ID);
        unsigned int pageBytes = auiCount * sizeof(uint64_t);
        memmove_s((uint8_t*)apNode + auiDest * sizeof(BSResource::ID), keyBytes, (uint8_t*)apNode + auiStart * sizeof(BSResource::ID), keyBytes);
        memmove_s((uint8_t*)apNode + 1208 + auiDest * sizeof(uint64_t), pageBytes, (uint8_t*)apNode + 1208 + auiStart * sizeof(uint64_t), pageBytes);
    }
}
}   // namespace ns_BSBTreeFile_PageBasics_BSResource_ID_2048_MoveRight

// @f4 0x141ced210  bssystem/BSTBTreeFile.h:345
namespace ns_BSBTreeFile_PageBasics_BSTextureArray_Info_2048_MoveRight {
struct Info
{
    const char* key;
    void* value;
};

struct SettingTable
{
    Info settings[84];
    uint32_t count;
    uint32_t capacity;
    uint64_t metadata[84];

    void BSBTreeFile_PageBasics_BSTextureArray_Info_2048_MoveRight(uint32_t sourceIndex, uint32_t destinationIndex, uint32_t count);
};

void SettingTable::BSBTreeFile_PageBasics_BSTextureArray_Info_2048_MoveRight(uint32_t auiStart, uint32_t auiDest,
    uint32_t auiCount)
{
    if (auiDest != auiStart)
    {
        if (auiCount)
        {
            const uint32_t settingBytes = auiCount * sizeof(Info);
            const uint32_t metadataBytes = auiCount * sizeof(uint64_t);
            memmove_s(&settings[auiDest], settingBytes, &settings[auiStart], settingBytes);
            memmove_s(&metadata[auiDest], metadataBytes, &metadata[auiStart], metadataBytes);
        }
    }
}
}   // namespace ns_BSBTreeFile_PageBasics_BSTextureArray_Info_2048_MoveRight

// @f4 0x141ced2f0  bssystem/BSTBTreeFile.h:2088
namespace ns_BSBTreeFile_PGFSEDL_MoveToNode_BSTextureArray {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* dest, size_t destSize, const void* src, size_t count);

extern "C" void BSBTreeFile_PGFSEDL_MoveToNode_BSTextureArray(void* apDest, uint32_t auiDestPos, const void* apSrc, uint32_t auiSrcPos, uint32_t auiCount)
{
    if (auiCount == 0) {
        return;
    }
    uint32_t bytes = auiCount << 4;
    memcpy_s(static_cast<uint8_t*>(apDest) + (static_cast<uint64_t>(auiDestPos) << 4), bytes,
             static_cast<const uint8_t*>(apSrc) + (static_cast<uint64_t>(auiSrcPos) << 4), bytes);
}
}   // namespace ns_BSBTreeFile_PGFSEDL_MoveToNode_BSTextureArray

// @f4 0x141ced340  bssystem/BSTBTreeFile.h:304
namespace ns_BSBTreeFile_PageBasics_BSResource_ID_2048_MoveToNode {
// src: PC_PDB_2019 0x141ced340

namespace BSResource {

struct FileID {
    uint32_t uiFile;
    uint32_t uiExt;

    __forceinline uint64_t GetValue64() const {
        return (static_cast<uint64_t>(uiExt) << 32) | uiFile;
    }
    __forceinline void SetValue64(uint64_t aVal) {
        uiFile = static_cast<uint32_t>(aVal);
        uiExt = static_cast<uint32_t>(aVal >> 32);
    }
    __forceinline FileID& operator=(const FileID& arOther) {
        SetValue64(arOther.GetValue64());
        return *this;
    }
    __forceinline bool operator==(const FileID& arOther) const {
        return GetValue64() == arOther.GetValue64();
    }
    __forceinline bool operator<(const FileID& arOther) const {
        return GetValue64() < arOther.GetValue64();
    }
    __forceinline bool operator>(const FileID& arOther) const {
        return GetValue64() > arOther.GetValue64();
    }
};

struct ID : FileID {
    uint32_t uiDir;

    __forceinline ID& operator=(const ID& arOther) {
        uiDir = arOther.uiDir;
        FileID::operator=(arOther);
        return *this;
    }
    __forceinline bool operator==(const ID& arOther) const {
        return (uiDir == arOther.uiDir) & FileID::operator==(arOther);
    }
    __forceinline bool operator<(const ID& arOther) const {
        return (uiDir < arOther.uiDir) | ((uiDir == arOther.uiDir) & FileID::operator<(arOther));
    }
    __forceinline bool operator>(const ID& arOther) const {
        return (uiDir > arOther.uiDir) | ((uiDir == arOther.uiDir) & FileID::operator>(arOther));
    }
};

class Stream {
public:
    virtual ~Stream();
    uint32_t pad08;
    long uiRefCount;

    __forceinline void DecRef() {
        long expected = uiRefCount;
        long oldVal;
        long newVal;
        do {
            oldVal = expected;
            newVal = oldVal - 0x1000;
            expected = _InterlockedCompareExchange(&uiRefCount, newVal, oldVal);
        } while (expected != oldVal);
        if ((newVal & 0xfffff000) == 0) {
            delete this;
        }
    }
};

namespace Archive2 {
namespace Index {
class Pager;
struct EntryHeader {
    BSResource::ID NameID;
    uint8_t DataFileIndex;
    uint8_t ChunkCount;
    uint16_t ChunkOffsetOrType;
};
class Entry : public EntryHeader {
public:
    char Buffer[16];
    void* StringName;

    Entry(const Entry& arOther);
    ~Entry();
    Entry& operator=(const Entry& arOther);
    __forceinline const BSResource::ID& GetKey() const { return NameID; }
};
}
}

} // namespace BSResource

namespace BGSCombinedCellGeometryDB {
class CDXInfoKey {
public:
    uint64_t HighBits;
    uint64_t LowBits;

    __forceinline const CDXInfoKey& GetKey() const { return *this; }
    __forceinline bool operator==(const CDXInfoKey& o) const {
        return HighBits == o.HighBits && LowBits == o.LowBits;
    }
    __forceinline bool operator<(const CDXInfoKey& o) const {
        return HighBits < o.HighBits || (HighBits == o.HighBits && LowBits < o.LowBits);
    }
    __forceinline bool operator>(const CDXInfoKey& o) const {
        return HighBits > o.HighBits || (HighBits == o.HighBits && LowBits > o.LowBits);
    }
};
namespace CDX { class Pager; }
} // namespace BGSCombinedCellGeometryDB

namespace BSTextureArray {
class PagerType;
class MasterTexture;

struct Info {
    uint32_t uiWidth;
    uint32_t uiHeight;
    uint32_t uiFormat;
    uint32_t uiUserKey;

    __forceinline uint64_t Low64() const {
        return (static_cast<uint64_t>(uiHeight) << 32) | uiWidth;
    }
    __forceinline uint64_t High64() const {
        return (static_cast<uint64_t>(uiUserKey) << 32) | uiFormat;
    }
    __forceinline bool operator==(const Info& o) const {
        return Low64() == o.Low64() && High64() == o.High64();
    }
    __forceinline bool operator<(const Info& o) const {
        return Low64() <= o.Low64() && (Low64() != o.Low64() || High64() < o.High64());
    }
    __forceinline bool operator>(const Info& o) const {
        return o < *this;
    }
};

namespace MasterTextureDB {
struct Entry {
    Info Key;
    MasterTexture* pValue;

    __forceinline const Info& GetKey() const { return Key; }
};
}

class MasterTexture {
public:
    struct IDToVirtualEntry {
        BSResource::ID ID;
        uint32_t uiVirtualIndex;

        __forceinline const BSResource::ID& GetKey() const { return ID; }
    };
};

} // namespace BSTextureArray

namespace BSGraphics {
struct TextureHeader {
    uint64_t ui64;
};
}

namespace BSTextureStreamer {
class Pager;
struct TextureDescHeader {
    BSResource::ID ID;
    uint8_t ucDataFileIndex;
    uint8_t ucChunkCount;
    uint16_t usChunkOffset;
};
struct ChunkDesc {
    uint64_t uiDataFileOffset;
    uint32_t uiSize;
    uint32_t uiUncompressedSize;
    uint16_t usMipFirst;
    uint16_t usMipLast;
    uint32_t uiPadding;
};
template <class Hdr>
struct NativeDesc : TextureDescHeader {
    Hdr Info;
    ChunkDesc ChunkA[4];
    BSFixedString StreamName;

    NativeDesc(const NativeDesc& arOther);
    const NativeDesc& operator=(const NativeDesc& arOther);

    __forceinline const BSResource::ID& GetKey() const { return ID; }
};
}

namespace BSStaticTriShapeDB {
namespace Index {
class Pager;
struct Entry {
    BSResource::ID NameID;
    uint32_t BaseOffset;
    BSResource::Stream* Stream;
    uint64_t VertexDesc;
    uint32_t VertexCount;
    uint32_t IndexCount;

    Entry(const Entry& arOther);
    __forceinline ~Entry() {
        if (Stream) {
            Stream->DecRef();
        }
    }
    __forceinline const BSResource::ID& GetKey() const { return NameID; }
};
}
}

namespace BSBTreeFile {

template <class Pager, class NodePolicy, uint32_t MAX_DEPTH>
class BPTree {
public:
    struct NOOPFunctor {
        template <class T>
        __forceinline void operator()(T&) {}
    };
};

template <class Key, uint32_t PAGE_SIZE>
struct PageBasics {
    static const uint32_t FooterOffset = PAGE_SIZE - sizeof(uint32_t);
    static const uint32_t MaxInteriorKeys = ((PAGE_SIZE - 12U) / (sizeof(Key) + sizeof(uint64_t))) & ~1U;
    static const uint32_t HalfInteriorKeys = MaxInteriorKeys / 2;

    struct InteriorNode {
        Key KeyA[MaxInteriorKeys];
        uint64_t uiPageIndexA[MaxInteriorKeys + 1];
    };

    static __forceinline uint32_t GetInteriorCount(const InteriorNode* apNode) {
        return *reinterpret_cast<const uint32_t*>(reinterpret_cast<const char*>(apNode) + FooterOffset);
    }
    static __forceinline void SetInteriorCount(InteriorNode* apNode, uint32_t auiCount) {
        *(reinterpret_cast<char*>(apNode) + FooterOffset) = auiCount;
    }
    static __forceinline uint32_t GetLeafCount(const void* apPage) {
        return *reinterpret_cast<const uint32_t*>(static_cast<const char*>(apPage) + FooterOffset) & 0x7fffffffU;
    }
    static __forceinline void SetLeafCount(void* apPage, uint32_t auiCount) {
        *(static_cast<char*>(apPage) + FooterOffset) = auiCount | 0x80000000U;
    }

    static void MoveToNode(InteriorNode* __restrict apDest, uint32_t auiDestPos, InteriorNode* __restrict apSrc, uint32_t auiSourcePos, uint32_t auiCount);
    static void ShiftRight(InteriorNode* apNode, uint32_t auiStart, uint32_t auiEnd);
    static void ShiftLeft(InteriorNode* apNode, uint32_t auiStart, uint32_t auiEnd);
    static void MoveLeft(InteriorNode* apNode, uint32_t auiDest, uint32_t auiStart, uint32_t auiCount);
    static void MoveRight(InteriorNode* apNode, uint32_t auiStart, uint32_t auiDest, uint32_t auiCount);
    static bool TryInsertAt(InteriorNode* apNode, const Key& arKey, uint64_t auiPageIndex, uint32_t auiPos);
    static uint32_t QPosForKey(const InteriorNode* apNode, const Key& arKey);
    static void InsertSplit(InteriorNode* __restrict apDest, InteriorNode* __restrict apSrc, Key& arKeySplit, uint64_t auiPageIndex, uint32_t auiPos);
};

template <class Entry, class Key, uint32_t PAGE_SIZE>
struct PGFSEDL : PageBasics<Key, PAGE_SIZE> {
    static const uint32_t MaxLeafEntries = ((PAGE_SIZE - sizeof(uint32_t)) / sizeof(Entry)) & ~1U;
    static const uint32_t HalfEntries = MaxLeafEntries / 2;

    struct LeafNode {
        Entry EntryA[MaxLeafEntries];
    };

private:
    static inline void MoveToNode(LeafNode* __restrict apDest, uint32_t auiDestPos, LeafNode* __restrict apSrc, uint32_t auiSrcPos, uint32_t auiCount) {
        if (auiCount != 0) {
            Entry* pDest = apDest->EntryA + auiDestPos;
            Entry* pSrc = apSrc->EntryA + auiSrcPos;
            size_t bytes = uint32_t(auiCount * uint32_t(sizeof(Entry)));
            memcpy_s(pDest, bytes, pSrc, bytes);
        }
    }
    static __forceinline void ShiftRight(LeafNode* apNode, uint32_t auiStart, uint32_t auiEnd) {
        auiEnd -= auiStart;
        if (auiEnd != 0) {
            Entry* p = apNode->EntryA + auiStart;
            size_t bytes = uint32_t(auiEnd * uint32_t(sizeof(Entry)));
            memmove_s(p + 1, bytes, p, bytes);
        }
    }
    static __forceinline void ShiftLeft(LeafNode* apNode, uint32_t auiStart, uint32_t auiEnd) {
        auiEnd -= auiStart;
        if (auiEnd != 0) {
            Entry* p = apNode->EntryA + auiStart;
            size_t bytes = uint32_t(auiEnd * uint32_t(sizeof(Entry)));
            memmove_s(p, bytes, p + 1, bytes);
        }
    }

public:
    template <class Functor>
    static void ClearEach(LeafNode* apNode, Functor& arFunctor);
    static bool TryRemoveAt(LeafNode* __restrict apNode, Entry& arPrev, uint32_t auiPos, uint32_t& aruiUnderflow);
    static bool Search(const LeafNode* apNode, const Key& arKey, uint32_t& aruiPos);
};

} // namespace BSBTreeFile

namespace BSBTreeFile {
template <>
void PageBasics<BSResource::ID, 2048>::MoveToNode(InteriorNode* __restrict apDest, uint32_t auiDestPos, InteriorNode* __restrict apSrc, uint32_t auiSourcePos, uint32_t auiCount) {
    if (auiCount != 0) {
        uint32_t keyBytes = auiCount * uint32_t(sizeof(BSResource::ID));
        uint32_t idxBytes = auiCount * uint32_t(sizeof(uint64_t));
        memcpy_s(apDest->KeyA + auiDestPos, keyBytes, apSrc->KeyA + auiSourcePos, keyBytes);
        memcpy_s(&apDest->uiPageIndexA[1] + auiDestPos, idxBytes, &apSrc->uiPageIndexA[1] + auiSourcePos, idxBytes);
    }
}
}
}   // namespace ns_BSBTreeFile_PageBasics_BSResource_ID_2048_MoveToNode

// @f4 0x141ced3e0  bssystem/BSTBTreeFile.h:304
namespace ns_BSBTreeFile_PageBasics_BSTextureArray_Info_2048_MoveToNode {
struct Info {
    uint64_t first;
    uint64_t second;
};

struct SlotTable {
    void BSBTreeFile_PageBasics_BSTextureArray_Info_2048_MoveToNode(uint32_t index, const SlotTable* source, uint32_t sourceIndex, uint32_t count);

    Info wide[84];
    uint64_t unk540;
    uint64_t narrow[84];
};

// Copies count entries of both arrays from source.
void SlotTable::BSBTreeFile_PageBasics_BSTextureArray_Info_2048_MoveToNode(uint32_t auiDestPos, const SlotTable* apSrc, uint32_t auiSourcePos, uint32_t auiCount) {
    if (auiCount) {
        uint32_t wideBytes = auiCount * sizeof(Info);
        uint32_t narrowBytes = auiCount * sizeof(uint64_t);
        memcpy_s(wide + auiDestPos, wideBytes, apSrc->wide + auiSourcePos, wideBytes);
        memcpy_s(narrow + auiDestPos, narrowBytes, apSrc->narrow + auiSourcePos, narrowBytes);
    }
}
}   // namespace ns_BSBTreeFile_PageBasics_BSTextureArray_Info_2048_MoveToNode

// @f4 0x141ced480  bssystem/BSTBTreeFile.h:1619
namespace ns_BSBTreeFile_BPTree_NewPage_MasterTextureDB {
uint64_t BSBTreeFile_MemoryPager_AllocatePage(uint64_t, uint64_t);

uint64_t BSBTreeFile_BPTree_NewPage_MasterTextureDB(uint64_t self, uint64_t arResult)
{
    uint64_t outputValue1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self);
    outputValue1 = 0;
    const uint64_t callResult1 = BSBTreeFile_MemoryPager_AllocatePage(value1, reinterpret_cast<uintptr_t>(&outputValue1));
    const uint64_t value4 = outputValue1;
    *reinterpret_cast<uint64_t*>(arResult) = value4;
    return callResult1;
}
}   // namespace ns_BSBTreeFile_BPTree_NewPage_MasterTextureDB

// @f4 0x141ced4b0  bssystem/BSTBTreeFile.h:1619
namespace ns_BSBTreeFile_BPTree_NewPage_MasterTexture {
uint64_t BSBTreeFile_MemoryPager_AllocatePage(uint64_t, uint64_t);

uint64_t BSBTreeFile_BPTree_NewPage_MasterTexture(uint64_t self, uint64_t arResult)
{
    uint64_t outputValue1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self);
    outputValue1 = 0;
    const uint64_t callResult1 = BSBTreeFile_MemoryPager_AllocatePage(value1, reinterpret_cast<uintptr_t>(&outputValue1));
    const uint64_t value4 = outputValue1;
    *reinterpret_cast<uint64_t*>(arResult) = value4;
    return callResult1;
}
}   // namespace ns_BSBTreeFile_BPTree_NewPage_MasterTexture

// @f4 0x141ced4e0  bssystem/BSTBTreeFile.h:1633
namespace ns_BSBTreeFile_BPTree_NewRoot_MasterTextureDB {
struct Object;
struct Local20;
struct Local8;
struct Info;
struct Type4_8;

struct Object
{
	unsigned __int64 u0;
	Type4_8* p8;
	char pad10[0xc];
	unsigned int u1c;
};

struct Local20
{
	unsigned __int64 u0;
};

struct Local8
{
	unsigned __int64 u0;
};

struct Info
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
};

struct Type4_8
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
	char pad10[0x530];
	unsigned __int64 u540;
	unsigned __int64 u548;
	char pad550[0x2ac];
	unsigned int u7fc;
};

unsigned char BSBTreeFile_MemoryPager_AllocatePage(unsigned __int64, void*, void*);
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void*, size_t, const void*, size_t);

void BSBTreeFile_BPTree_NewRoot_MasterTextureDB(Object* apThis, Info* arKey, unsigned __int64 auiRight)
{
	Local8 kLocal8;
	Local20 uinewPage;
	unsigned __int64 v0 = apThis->u0;
	uinewPage.u0 = 0;
	kLocal8.u0 = 0;
	unsigned char allocatePage = BSBTreeFile_MemoryPager_AllocatePage(v0, &kLocal8, &uinewPage);
	if ((unsigned char)allocatePage)
	{
	memcpy_s((void*)kLocal8.u0, 0x800, apThis->p8, 0x800);
	Type4_8* v1 = apThis->p8;
	unsigned __int64 v2 = uinewPage.u0;
	if (v1)
	{
	v1->u0 = arKey->u0;
	v1->u4 = arKey->u4;
	v1->u8 = arKey->u8;
	unsigned int v3 = arKey->uc;
	v1->uc = v3;
	}
	v1->u540 = v2;
	v1->u548 = auiRight;
	v1->u7fc = 1;
	++apThis->u1c;
	}
}
}   // namespace ns_BSBTreeFile_BPTree_NewRoot_MasterTextureDB

// @f4 0x141ced590  bssystem/BSTBTreeFile.h:1633
namespace ns_BSBTreeFile_BPTree_NewRoot_MasterTexture {
struct Object;
struct Local20;
struct Local8;
struct ID;
struct Type4_8;

struct Object
{
	unsigned __int64 u0;
	Type4_8* p8;
	char pad10[0xc];
	unsigned int u1c;
};

struct Local20
{
	unsigned __int64 u0;
};

struct Local8
{
	unsigned __int64 u0;
};

struct ID
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
};

struct Type4_8
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	char pad0c[0x4a4];
	unsigned __int64 u4b0;
	unsigned __int64 u4b8;
	char pad4c0[0x33c];
	unsigned int u7fc;
};

unsigned char BSBTreeFile_MemoryPager_AllocatePage(unsigned __int64, void*, void*);
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void*, size_t, const void*, size_t);

void BSBTreeFile_BPTree_NewRoot_MasterTexture(Object* apThis, ID* arKey, unsigned __int64 auiRight)
{
	Local8 kLocal8;
	Local20 uinewPage;
	unsigned __int64 v0 = apThis->u0;
	uinewPage.u0 = 0;
	kLocal8.u0 = 0;
	unsigned char allocatePage = BSBTreeFile_MemoryPager_AllocatePage(v0, &kLocal8, &uinewPage);
	if ((unsigned char)allocatePage)
	{
	memcpy_s((void*)kLocal8.u0, 0x800, apThis->p8, 0x800);
	Type4_8* v1 = apThis->p8;
	unsigned __int64 v2 = uinewPage.u0;
	if (v1)
	{
	v1->u0 = arKey->u0;
	v1->u4 = arKey->u4;
	unsigned int v3 = arKey->u8;
	v1->u8 = v3;
	}
	v1->u4b0 = v2;
	v1->u4b8 = auiRight;
	v1->u7fc = 1;
	++apThis->u1c;
	}
}
}   // namespace ns_BSBTreeFile_BPTree_NewRoot_MasterTexture

// @f4 0x141ced630  bsmain/BSTextureArray.cpp:631
namespace ns_BSTextureArray_MasterTexture_PrefetchVirtualTextureIndex {
// One record of the master-texture table: the last field holds the frame in
// which the texture was used.  src: reasoned name
struct MasterTextureEntry {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint32_t lastFrame;  // +0x1c
};

// Stand-in for BSTextureArray::MasterTexture.  src: RTTI and vtable slot 45.
struct MasterTexture {
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    MasterTextureEntry* entries;  // +0x128
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    BSSpinLock lock;  // +0x190

    void PrefetchVirtualTextureIndex(uint32_t index, uint32_t value);
};

extern uint32_t BSGraphics_gState_uiFrameID;
extern void BSReadWriteLock_LockForRead(BSSpinLock* lock);
extern void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
extern void BSTextureStreamer_RequestPrefetch(MasterTextureEntry* entry, uint32_t zero, uint32_t value);

void MasterTexture::PrefetchVirtualTextureIndex(uint32_t auiIndex, uint32_t auiPriority)
{
    if (auiIndex == 0xFFFFFFFFu)
        return;
    BSSpinLock* lock = &this->lock;
    BSReadWriteLock_LockForRead(lock);
    uint32_t previous = this->entries[auiIndex].lastFrame;
    if ((uint32_t)(BSGraphics_gState_uiFrameID - previous) > 4) {
        this->entries[auiIndex].lastFrame = BSGraphics_gState_uiFrameID;
        BSTextureStreamer_RequestPrefetch(&this->entries[auiIndex], 0, auiPriority);
    }
    if (lock)
        BSReadWriteLock_UnlockRead(lock);
}
}   // namespace ns_BSTextureArray_MasterTexture_PrefetchVirtualTextureIndex

// @f4 0x141ced8b0  bssystem/BSTBTreeFile.h:362
namespace ns_BSBTreeFile_PageBasics_BSResource_ID_2048_QPosForKey {
namespace BSResource
{
struct FileID
{
    uint32_t uiFile;
    uint32_t uiExt;

    uint64_t QKey() const { return ((uint64_t)uiExt << 32) | uiFile; }
};

struct ID : FileID
{
    uint32_t uiDir;

    bool operator==(const ID& arID) const
    {
        bool bDirEqual = uiDir == arID.uiDir;
        bool bFileEqual = QKey() == arID.QKey();
        return bDirEqual & bFileEqual;
    }
    bool operator<(const ID& arID) const
    {
        bool bDirEqual = uiDir == arID.uiDir;
        bool bFileLess = QKey() < arID.QKey();
        bool bDirLess = uiDir < arID.uiDir;
        return (bFileLess & bDirEqual) | bDirLess;
    }
};
}

namespace BSBTreeFile
{
template <class K, int PageSize>
struct PageBasics
{
    struct InteriorNode
    {
        K KeyA[(PageSize - 8 - 8) / (sizeof(K) + 8)];
        unsigned __int64 uiPageIndexA[(PageSize - 8 - 8) / (sizeof(K) + 8) + 1];
    };

    // Page trailer: the entry count is the last dword of the page.
    static unsigned int Count(const InteriorNode* apNode)
    {
        return *(const unsigned int*)((const char*)apNode + PageSize - sizeof(unsigned int));
    }

    static unsigned int QPosForKey(const InteriorNode* apNode, const K& arKey);
};

// src: PC_PDB_2019 0x141ced8b0
template <>
unsigned int PageBasics<BSResource::ID, 2048>::QPosForKey(const InteriorNode* apNode, const BSResource::ID& arKey)
{
    unsigned int uiLow = 0;
    unsigned int uiHigh = Count(apNode);
    while (uiLow < uiHigh)
    {
        unsigned int uiMid = (uiLow + uiHigh) >> 1;
        const BSResource::ID& rKey = apNode->KeyA[uiMid];
        if (arKey == rKey)
        {
            uiHigh = uiMid;
            break;
        }
        if (arKey < rKey)
            uiHigh = uiMid;
        else
            uiLow = uiMid + 1;
    }
    return uiHigh;
}
}
}   // namespace ns_BSBTreeFile_PageBasics_BSResource_ID_2048_QPosForKey

// @f4 0x141ced970  bssystem/BSTBTreeFile.h:362
namespace ns_BSBTreeFile_PageBasics_BSTextureArray_Info_2048_QPosForKey {
namespace BSTextureArray
{
    struct Info
    {
        unsigned __int64 QSizeKey() const { return (static_cast<unsigned __int64>(uiHeight) << 32) | uiWidth; }
        unsigned __int64 QFormatKey() const { return (static_cast<unsigned __int64>(uiUserKey) << 32) | uiFormat; }

        bool operator==(const Info& arInfo) const
        {
            return QSizeKey() == arInfo.QSizeKey() && QFormatKey() == arInfo.QFormatKey();
        }
        bool operator<(const Info& arInfo) const
        {
            unsigned __int64 lhs = QSizeKey();
            unsigned __int64 rhs = arInfo.QSizeKey();
            if (lhs > rhs)
                return false;
            if (lhs != rhs)
                return true;
            return QFormatKey() < arInfo.QFormatKey();
        }

        unsigned int uiWidth;
        unsigned int uiHeight;
        unsigned int uiFormat;
        unsigned int uiUserKey;
    };
}

namespace BSBTreeFile
{
    template <class Key, unsigned int PageSize>
    struct PageBasics
    {
        enum
        {
            kMaxKeys = (PageSize - 2 * sizeof(unsigned __int64)) / (sizeof(Key) + sizeof(unsigned __int64))
        };

        struct InteriorNode
        {
            Key KeyA[kMaxKeys];
            unsigned __int64 uiPageIndexA[kMaxKeys + 1];
        };

        struct InteriorPage
        {
            InteriorNode node;
            unsigned __int64 metadataWord0;
            unsigned __int64 metadataWord1;
            unsigned int metadataWord2;
            unsigned int keyCount;
        };

        static unsigned int QPosForKey(const InteriorNode* apNode, const Key& arKey);
    };

    // src: PC_PDB_2019 0x141ced970
    template <>
    unsigned int PageBasics<BSTextureArray::Info, 2048>::QPosForKey(const InteriorNode* apNode, const BSTextureArray::Info& arKey)
    {
        unsigned int uiLow = 0;
        unsigned int uiHigh = reinterpret_cast<const InteriorPage*>(apNode)->keyCount;
        while (uiLow < uiHigh)
        {
            unsigned int uiMid = (uiLow + uiHigh) >> 1;
            if (arKey == apNode->KeyA[uiMid])
            {
                uiHigh = uiMid;
                break;
            }
            if (arKey < apNode->KeyA[uiMid])
                uiHigh = uiMid;
            else
                uiLow = uiMid + 1;
        }
        return uiHigh;
    }
}
}   // namespace ns_BSBTreeFile_PageBasics_BSTextureArray_Info_2048_QPosForKey

// @f4 0x141cedcf0  bssystem/BSTBTreeFile.h:621
namespace ns_BSBTreeFile_PageBasics_BSResource_ID_2048_RemoveAt {
struct SlotTable
{
    uint8_t unknown000[0x7fc];
    uint32_t unknown7fc;

    void Remove(unsigned int, unsigned int);
};

void BSBTreeFile_PageBasics_BSResource_ID_2048_RemoveAt(SlotTable* apNode, unsigned int auiPos)
{
    unsigned int count = apNode->unknown7fc;
    --count;
    --auiPos;
    apNode->Remove(auiPos, count);
    apNode->unknown7fc = count;
}
}   // namespace ns_BSBTreeFile_PageBasics_BSResource_ID_2048_RemoveAt

// @f4 0x141cedd20  bssystem/BSTBTreeFile.h:621
namespace ns_BSBTreeFile_PageBasics_BSTextureArray_Info_2048_RemoveAt {
struct InteriorNode  // src: PDB 1.10.155
{
    unsigned char m_pad[0x7fc];
    unsigned int uiHeight;
};

// BSBTreeFile::PageBasics<BSTextureArray::Info,2048>::ShiftLeft  // src: PDB 1.10.155
void BSBTreeFile_PageBasics_BSTextureArray_Info_2048_ShiftLeft(InteriorNode* apNode, unsigned int auiPos, unsigned int auiCount);

// BSBTreeFile::PageBasics<BSTextureArray::Info,2048>::RemoveAt  // src: PDB 1.10.155
void BSBTreeFile_PageBasics_BSTextureArray_Info_2048_RemoveAt(InteriorNode* apNode, unsigned int auiPos)
{
    unsigned int newHeight = apNode->uiHeight - 1;
    BSBTreeFile_PageBasics_BSTextureArray_Info_2048_ShiftLeft(apNode, auiPos - 1, newHeight);
    apNode->uiHeight = newHeight;
}
}   // namespace ns_BSBTreeFile_PageBasics_BSTextureArray_Info_2048_RemoveAt

// @f4 0x141cedd50  bsmain/BSTextureArray.cpp:1030
namespace ns_BSTextureArray_MasterTextureDB_RemoveAt {
// src: PC_PDB_2019 0x141cedd50


class NiTexture : public NiRefObject {
public:
    BSFixedString m_kName;
    unsigned int uiFlags;
    NiTexture* m_pkPrev;
    NiTexture* m_pkNext;
    void* spStream;
    void* pRendererTexture;
    unsigned char DesiredDegradeLevel;
    unsigned char SavedDegradeLevel;
    bool m_bIsDDX;
};

namespace BSResource {
struct ID;
}

namespace BSTextureArray {

struct Info {
    uint32_t uiWidth;
    uint32_t uiHeight;
    uint32_t uiFormat;
    uint32_t uiUserKey;
};

class MasterTexture;
class PagerType {
public:
    uint32_t uiPageSize;
};

} // namespace BSTextureArray

namespace BSBTreeFile {

template <class EntryT, class KeyT, int PageSize>
struct PGFSEDL {
    typedef EntryT Entry;
    typedef KeyT Key;
    struct LeafNode { Entry EntryA[84]; };
};

template <class PagerT, class PageT, int MaxDepth>
class BPTree {
public:
    typedef typename PageT::Entry Entry;
    typedef typename PageT::Key Key;

    struct PagePtr { typename PageT::LeafNode* pLN; };

    struct Cursor {
        struct PageEntry {
            PagePtr pPage;
            uint64_t uiPageIndex;
        };
        PageEntry PageA[MaxDepth];
        uint32_t uiPosA[MaxDepth];
        uint32_t uiDepth;
    };

    bool CursorGoto(Cursor& cursor, const Key& key) const throw();
    bool CursorGetAt(const Cursor& cursor, Entry& entry) const throw();
    bool CursorRemoveAt(Cursor& cursor, Entry& entry) throw();

    PagerT* pFPol;
    PagePtr pRoot;
    uint64_t uiRootPageIndex;
    uint32_t uiActive;
    uint32_t uiDepth;
};

} // namespace BSBTreeFile

namespace BSTextureArray {

class Texture : public NiTexture {
public:
    float* pfLODLevel;
    void* pLODLevelsBuffer;
    bool bDirty;
};

class MasterTexture : public Texture {
public:
    struct IDToVirtualEntry;
    struct VirtualToPhysicalEntry;
    struct PhysicalEntry;
    typedef BSBTreeFile::BPTree<PagerType,
        BSBTreeFile::PGFSEDL<IDToVirtualEntry, BSResource::ID, 2048>, 7> VirtualTree;

    VirtualTree::Cursor Cursor;
    Info CreationInfo;
    PagerType Pg;
    VirtualTree IDToVirtualTree;
    BSTArray<VirtualToPhysicalEntry, BSTArrayHeapAllocator> VirtualToPhysicalA;
    BSTArray<unsigned int, BSTArrayHeapAllocator> VirtualPriorizedA;
    BSTArray<unsigned int, BSTArrayHeapAllocator> VirtualAvailableA;
    PhysicalEntry* PhysicalEntryA;
    PhysicalEntry* pFree;
    PhysicalEntry* pLRU;
    MasterTexture* pNext;
    BSReadWriteLock Lock;
    uint32_t uiTotalEntry;
    uint32_t uiUsedSlices;
    bool bMappingPending;
};

class MasterTextureDB : public BSTSingletonSDM<MasterTextureDB, BSTSingletonSDMOpStaticBuffer> {
public:
    struct Entry {
        Info Key;
        MasterTexture* pValue;
    };

    typedef BSBTreeFile::BPTree<
        PagerType,
        BSBTreeFile::PGFSEDL<Entry, Info, 2048>,
        7> TreeType;

    void RemoveAt(const Info& arInfo, MasterTexture* apTexture);

    TreeType::Cursor Cursor;
    Entry LocalEntry;
    PagerType Pg;
    TreeType Tr;
    BSTArray<NiPointer<MasterTexture>, BSTArrayHeapAllocator> PermanentMasterA;
    BSTArray<MasterTexture*, BSTArrayHeapAllocator> PendingMappingsA;
    BSSpinLock Lock;
    uint32_t uiTotalTextures;
};

void MasterTextureDB::RemoveAt(const Info& arInfo, MasterTexture* apTexture) {
    BSAutoLock<BSSpinLock> autoLock(Lock);
    TreeType& tree = Tr;
    TreeType::Cursor& cursor = Cursor;
    if (!tree.CursorGoto(cursor, arInfo) || !tree.CursorGetAt(cursor, LocalEntry)) {
        return;
    }
    MasterTexture** link = &LocalEntry.pValue;
    MasterTexture* texture = *link;
    bool removed = false;
    while (texture && !removed) {
        if (texture == apTexture) {
            *link = texture->pNext;
            removed = true;
        } else {
            link = &texture->pNext;
        }
        texture = *link;
    }
    if (removed) {
        --uiTotalTextures;
        if (LocalEntry.pValue) {
            if (cursor.uiDepth == tree.uiDepth) {
                const uint32_t leafLevel = cursor.uiDepth - 1;
                const uint32_t position = cursor.uiPosA[leafLevel];
                const TreeType::PagePtr page = cursor.PageA[leafLevel].pPage;
                const Entry& source = LocalEntry;
                page.pLN->EntryA[position].Key = source.Key;
                page.pLN->EntryA[position].pValue = source.pValue;
            }
        } else {
            tree.CursorRemoveAt(cursor, LocalEntry);
        }
    }
}

} // namespace BSTextureArray
}   // namespace ns_BSTextureArray_MasterTextureDB_RemoveAt

// @f4 0x141cedeb0  bsmain/BSTextureArray.cpp:869
namespace ns_BSTextureArray_MasterTexture_RemoveDataFromTexture {
// src: PC_PDB_2019 0x141cedeb0



template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t aIndex) { return static_cast<T*>(data)[aIndex]; }
    const T& operator[](uint32_t aIndex) const { return static_cast<const T*>(data)[aIndex]; }
};

namespace BSTextureArray {

class Texture {
public:
    virtual ~Texture();
    char m_textureData[0x58];
};

class MasterTexture : public Texture {
public:
    struct VirtualToPhysicalEntry {
        uint32_t m_idFile;
        char m_idExt[4];
        uint32_t m_idDir;
        uint32_t uiRefCount;
        uint32_t m_flags;
        uint32_t m_priority;
        uint32_t m_slice;
        uint32_t m_reserved;
    };

    struct PhysicalEntry {
        PhysicalEntry* pPrev;
        PhysicalEntry* pNext;
        uint32_t uiRefCount;
        uint32_t uiVirtualIndex;
        volatile unsigned int uiLoadState;
        uint32_t m_reserved;
    };

    virtual void RemoveDataFromTexture(unsigned int auiIndex) throw();

private:
    void DeallocateEntry(PhysicalEntry* apEntry) throw();
    void RecycleVirtual(unsigned int auiVirtualIndex) throw();

    char Cursor[0x90];
    char CreationInfo[0x10];
    char Pg[8];
    char IDToVirtualTree[0x20];
    BSTArray<VirtualToPhysicalEntry, BSTArrayHeapAllocator> VirtualToPhysicalA;
    BSTArray<unsigned int, BSTArrayHeapAllocator> VirtualPriorizedA;
    BSTArray<unsigned int, BSTArrayHeapAllocator> VirtualAvailableA;
    PhysicalEntry* PhysicalEntryA;
    PhysicalEntry* pFree;
    PhysicalEntry* pLRU;
    MasterTexture* pNext;
    BSReadWriteLock Lock;
    unsigned int uiTotalEntry;
    unsigned int uiUsedSlices;
    bool bMappingPending;
};

void MasterTexture::RemoveDataFromTexture(unsigned int auiIndex) throw() {
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> autoLock(Lock);
    if (auiIndex != (unsigned int)-1) {
        PhysicalEntry* entry = &PhysicalEntryA[auiIndex];
        uint32_t virtualIndex = entry->uiVirtualIndex;
        uint32_t virtRefCount = --VirtualToPhysicalA[virtualIndex].uiRefCount;
        if (--entry->uiRefCount == 0) {
            if (entry->uiLoadState && virtRefCount == 0) {
                RecycleVirtual(virtualIndex);
                DeallocateEntry(entry);
            } else {
                if (pLRU) {
                    entry->pNext = pLRU;
                    entry->pPrev = pLRU->pPrev;
                    pLRU->pPrev->pNext = entry;
                    pLRU->pPrev = entry;
                } else {
                    entry->pNext = entry;
                    entry->pPrev = entry;
                }
                pLRU = entry;
            }
        }
    }
}

} // namespace BSTextureArray
}   // namespace ns_BSTextureArray_MasterTexture_RemoveDataFromTexture

// @f4 0x141cedfe0  bssystem/BSTBTreeFile.h:1770
namespace ns_BSBTreeFile_PGFSEDL_Search_MasterTextureDB {
// A 128-bit key stored as four 32-bit words, compared as two 64-bit halves.
struct Info
{
    uint32_t data[4];

    uint64_t High() const { return ((uint64_t)data[1] << 32) | data[0]; }
    uint64_t Low() const { return ((uint64_t)data[3] << 32) | data[2]; }

    bool operator>(const Info& other) const
    {
        if (High() < other.High())
            return false;
        if (High() != other.High())
            return true;
        return Low() > other.Low();
    }
    bool operator==(const Info& other) const { return High() == other.High() && Low() == other.Low(); }
};

struct Entry
{
    Info key;                       // 0x00
    void* value;                             // 0x10
};

// A small sorted map stored inline; the top bit of the count word is a flag.
struct SortedMap
{
    Entry entries[85];             // 0x000
    char pad7f8[4];
    uint32_t count : 31;                     // 0x7fc
    uint32_t flag : 1;

    bool BSBTreeFile_PGFSEDL_Search_MasterTextureDB(const Info& key, uint32_t* index);
};

// Binary search: stores the lower-bound index and returns whether the key is present.
bool SortedMap::BSBTreeFile_PGFSEDL_Search_MasterTextureDB(const Info& arKey, uint32_t* aruiPos)
{
    uint32_t size = count;
    uint32_t low = 0;
    uint32_t high = size;
    while (low < high)
    {
        uint32_t middle = (low + high) >> 1;
        if (arKey > entries[middle].key)
            low = middle + 1;
        else
            high = middle;
    }
    *aruiPos = high;
    return high < size && entries[high].key == arKey;
}
}   // namespace ns_BSBTreeFile_PGFSEDL_Search_MasterTextureDB

// @f4 0x141cee100  bssystem/BSTBTreeFile.h:1770
namespace ns_BSBTreeFile_PGFSEDL_Search_MasterTexture {
// src: PC_PDB_2019 0x141cee100

namespace BSResource {

struct FileID {
    uint32_t uiFile;
    uint32_t uiExt;

    __forceinline uint64_t GetValue64() const {
        return (static_cast<uint64_t>(uiExt) << 32) | uiFile;
    }
    __forceinline void SetValue64(uint64_t aVal) {
        uiFile = static_cast<uint32_t>(aVal);
        uiExt = static_cast<uint32_t>(aVal >> 32);
    }
    __forceinline FileID& operator=(const FileID& arOther) {
        SetValue64(arOther.GetValue64());
        return *this;
    }
    __forceinline bool operator==(const FileID& arOther) const {
        return GetValue64() == arOther.GetValue64();
    }
    __forceinline bool operator<(const FileID& arOther) const {
        return GetValue64() < arOther.GetValue64();
    }
    __forceinline bool operator>(const FileID& arOther) const {
        return GetValue64() > arOther.GetValue64();
    }
};

struct ID : FileID {
    uint32_t uiDir;

    __forceinline ID& operator=(const ID& arOther) {
        uiDir = arOther.uiDir;
        FileID::operator=(arOther);
        return *this;
    }
    __forceinline bool operator==(const ID& arOther) const {
        return (uiDir == arOther.uiDir) & FileID::operator==(arOther);
    }
    __forceinline bool operator<(const ID& arOther) const {
        return (uiDir < arOther.uiDir) | ((uiDir == arOther.uiDir) & FileID::operator<(arOther));
    }
    __forceinline bool operator>(const ID& arOther) const {
        return (uiDir > arOther.uiDir) | ((uiDir == arOther.uiDir) & FileID::operator>(arOther));
    }
};

class Stream {
public:
    virtual ~Stream();
    uint32_t pad08;
    long uiRefCount;

    __forceinline void DecRef() {
        long expected = uiRefCount;
        long oldVal;
        long newVal;
        do {
            oldVal = expected;
            newVal = oldVal - 0x1000;
            expected = _InterlockedCompareExchange(&uiRefCount, newVal, oldVal);
        } while (expected != oldVal);
        if ((newVal & 0xfffff000) == 0) {
            delete this;
        }
    }
};

namespace Archive2 {
namespace Index {
class Pager;
struct EntryHeader {
    BSResource::ID NameID;
    uint8_t DataFileIndex;
    uint8_t ChunkCount;
    uint16_t ChunkOffsetOrType;
};
class Entry : public EntryHeader {
public:
    char Buffer[16];
    void* StringName;

    Entry(const Entry& arOther);
    ~Entry();
    Entry& operator=(const Entry& arOther);
    __forceinline const BSResource::ID& GetKey() const { return NameID; }
};
}
}

} // namespace BSResource

namespace BGSCombinedCellGeometryDB {
class CDXInfoKey {
public:
    uint64_t HighBits;
    uint64_t LowBits;

    __forceinline const CDXInfoKey& GetKey() const { return *this; }
    __forceinline bool operator==(const CDXInfoKey& o) const {
        return HighBits == o.HighBits && LowBits == o.LowBits;
    }
    __forceinline bool operator<(const CDXInfoKey& o) const {
        return HighBits < o.HighBits || (HighBits == o.HighBits && LowBits < o.LowBits);
    }
    __forceinline bool operator>(const CDXInfoKey& o) const {
        return HighBits > o.HighBits || (HighBits == o.HighBits && LowBits > o.LowBits);
    }
};
namespace CDX { class Pager; }
} // namespace BGSCombinedCellGeometryDB

namespace BSTextureArray {
class PagerType;
class MasterTexture;

struct Info {
    uint32_t uiWidth;
    uint32_t uiHeight;
    uint32_t uiFormat;
    uint32_t uiUserKey;

    __forceinline uint64_t Low64() const {
        return (static_cast<uint64_t>(uiHeight) << 32) | uiWidth;
    }
    __forceinline uint64_t High64() const {
        return (static_cast<uint64_t>(uiUserKey) << 32) | uiFormat;
    }
    __forceinline bool operator==(const Info& o) const {
        return Low64() == o.Low64() && High64() == o.High64();
    }
    __forceinline bool operator<(const Info& o) const {
        return Low64() <= o.Low64() && (Low64() != o.Low64() || High64() < o.High64());
    }
    __forceinline bool operator>(const Info& o) const {
        return o < *this;
    }
};

namespace MasterTextureDB {
struct Entry {
    Info Key;
    MasterTexture* pValue;

    __forceinline const Info& GetKey() const { return Key; }
};
}

class MasterTexture {
public:
    struct IDToVirtualEntry {
        BSResource::ID ID;
        uint32_t uiVirtualIndex;

        __forceinline const BSResource::ID& GetKey() const { return ID; }
    };
};

} // namespace BSTextureArray

namespace BSGraphics {
struct TextureHeader {
    uint64_t ui64;
};
}

namespace BSTextureStreamer {
class Pager;
struct TextureDescHeader {
    BSResource::ID ID;
    uint8_t ucDataFileIndex;
    uint8_t ucChunkCount;
    uint16_t usChunkOffset;
};
struct ChunkDesc {
    uint64_t uiDataFileOffset;
    uint32_t uiSize;
    uint32_t uiUncompressedSize;
    uint16_t usMipFirst;
    uint16_t usMipLast;
    uint32_t uiPadding;
};
template <class Hdr>
struct NativeDesc : TextureDescHeader {
    Hdr Info;
    ChunkDesc ChunkA[4];
    BSFixedString StreamName;

    NativeDesc(const NativeDesc& arOther);
    const NativeDesc& operator=(const NativeDesc& arOther);

    __forceinline const BSResource::ID& GetKey() const { return ID; }
};
}

namespace BSStaticTriShapeDB {
namespace Index {
class Pager;
struct Entry {
    BSResource::ID NameID;
    uint32_t BaseOffset;
    BSResource::Stream* Stream;
    uint64_t VertexDesc;
    uint32_t VertexCount;
    uint32_t IndexCount;

    Entry(const Entry& arOther);
    __forceinline ~Entry() {
        if (Stream) {
            Stream->DecRef();
        }
    }
    __forceinline const BSResource::ID& GetKey() const { return NameID; }
};
}
}

namespace BSBTreeFile {

template <class Pager, class NodePolicy, uint32_t MAX_DEPTH>
class BPTree {
public:
    struct NOOPFunctor {
        template <class T>
        __forceinline void operator()(T&) {}
    };
};

template <class Key, uint32_t PAGE_SIZE>
struct PageBasics {
    static const uint32_t FooterOffset = PAGE_SIZE - sizeof(uint32_t);
    static const uint32_t MaxInteriorKeys = ((PAGE_SIZE - 12U) / (sizeof(Key) + sizeof(uint64_t))) & ~1U;
    static const uint32_t HalfInteriorKeys = MaxInteriorKeys / 2;

    struct InteriorNode {
        Key KeyA[MaxInteriorKeys];
        uint64_t uiPageIndexA[MaxInteriorKeys + 1];
    };

    static __forceinline uint32_t GetInteriorCount(const InteriorNode* apNode) {
        return *reinterpret_cast<const uint32_t*>(reinterpret_cast<const char*>(apNode) + FooterOffset);
    }
    static __forceinline void SetInteriorCount(InteriorNode* apNode, uint32_t auiCount) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<char*>(apNode) + FooterOffset) = auiCount;
    }
    static __forceinline uint32_t GetLeafCount(const void* apPage) {
        return *reinterpret_cast<const uint32_t*>(static_cast<const char*>(apPage) + FooterOffset) & 0x7fffffffU;
    }
    static __forceinline void SetLeafCount(void* apPage, uint32_t auiCount) {
        *reinterpret_cast<uint32_t*>(static_cast<char*>(apPage) + FooterOffset) = auiCount | 0x80000000U;
    }

    static void MoveToNode(InteriorNode* __restrict apDest, uint32_t auiDestPos, InteriorNode* __restrict apSrc, uint32_t auiSourcePos, uint32_t auiCount);
    static void ShiftRight(InteriorNode* apNode, uint32_t auiStart, uint32_t auiEnd);
    static void ShiftLeft(InteriorNode* apNode, uint32_t auiStart, uint32_t auiEnd);
    static void MoveLeft(InteriorNode* apNode, uint32_t auiDest, uint32_t auiStart, uint32_t auiCount);
    static void MoveRight(InteriorNode* apNode, uint32_t auiStart, uint32_t auiDest, uint32_t auiCount);
    static bool TryInsertAt(InteriorNode* apNode, const Key& arKey, uint64_t auiPageIndex, uint32_t auiPos);
    static uint32_t QPosForKey(const InteriorNode* apNode, const Key& arKey);
    static void InsertSplit(InteriorNode* __restrict apDest, InteriorNode* __restrict apSrc, Key& arKeySplit, uint64_t auiPageIndex, uint32_t auiPos);
};

template <class Entry, class Key, uint32_t PAGE_SIZE>
struct PGFSEDL : PageBasics<Key, PAGE_SIZE> {
    static const uint32_t MaxLeafEntries = ((PAGE_SIZE - sizeof(uint32_t)) / sizeof(Entry)) & ~1U;
    static const uint32_t HalfEntries = MaxLeafEntries / 2;

    struct LeafNode {
        Entry EntryA[MaxLeafEntries];
    };

private:
    static inline void MoveToNode(LeafNode* __restrict apDest, uint32_t auiDestPos, LeafNode* __restrict apSrc, uint32_t auiSrcPos, uint32_t auiCount) {
        if (auiCount != 0) {
            Entry* pDest = apDest->EntryA + auiDestPos;
            Entry* pSrc = apSrc->EntryA + auiSrcPos;
            size_t bytes = uint32_t(auiCount * uint32_t(sizeof(Entry)));
            memcpy_s(pDest, bytes, pSrc, bytes);
        }
    }
    static __forceinline void ShiftRight(LeafNode* apNode, uint32_t auiStart, uint32_t auiEnd) {
        auiEnd -= auiStart;
        if (auiEnd != 0) {
            Entry* p = apNode->EntryA + auiStart;
            size_t bytes = uint32_t(auiEnd * uint32_t(sizeof(Entry)));
            memmove_s(p + 1, bytes, p, bytes);
        }
    }
    static __forceinline void ShiftLeft(LeafNode* apNode, uint32_t auiStart, uint32_t auiEnd) {
        auiEnd -= auiStart;
        if (auiEnd != 0) {
            Entry* p = apNode->EntryA + auiStart;
            size_t bytes = uint32_t(auiEnd * uint32_t(sizeof(Entry)));
            memmove_s(p, bytes, p + 1, bytes);
        }
    }

public:
    template <class Functor>
    static void ClearEach(LeafNode* apNode, Functor& arFunctor);
    static bool TryRemoveAt(LeafNode* __restrict apNode, Entry& arPrev, uint32_t auiPos, uint32_t& aruiUnderflow);
    static bool Search(const LeafNode* apNode, const Key& arKey, uint32_t& aruiPos);
};

} // namespace BSBTreeFile

namespace BSBTreeFile {
template <>
bool PGFSEDL<BSTextureArray::MasterTexture::IDToVirtualEntry, BSResource::ID, 2048>::Search(const LeafNode* apNode, const BSResource::ID& arKey, uint32_t& aruiPos) {
    uint32_t count = GetLeafCount(apNode);
    uint32_t low = 0;
    uint32_t high = count;
    while (low < high) {
        uint32_t mid = (low + high) >> 1;
        if (!(arKey > apNode->EntryA[mid].GetKey())) {
            high = mid;
        } else {
            low = mid + 1;
        }
    }
    aruiPos = high;
    return high < count && apNode->EntryA[high].GetKey() == arKey;
}
}
}   // namespace ns_BSBTreeFile_PGFSEDL_Search_MasterTexture

// @f4 0x141cee240  bssystem/BSTBTreeFile.h:393
namespace ns_BSBTreeFile_PageBasics_BSResource_ID_2048_SetAt {
struct Entry
{
    uint32_t unknown000;
    uint32_t unknown004;
    uint32_t unknown008;
};

struct Data
{
    Entry unknown000[100];
    uint64_t unknown4b0[1];
};

void BSBTreeFile_PageBasics_BSResource_ID_2048_SetAt(Data* apNode, const Entry* arKey, uint64_t auiPageIndex, uint32_t auiPos)
{
    Entry* entry = apNode->unknown000 + auiPos;
    if (entry != nullptr)
    {
        *entry = *arKey;
    }
    apNode->unknown4b0[auiPos + 1] = auiPageIndex;
}
}   // namespace ns_BSBTreeFile_PageBasics_BSResource_ID_2048_SetAt

// @f4 0x141cee2e0  bscore/BSTArray.inl:380
namespace ns_BSTArray_BSResource_ID_BSTArrayHeapAllocator_SetSize {
extern "C" {
bool __fastcall BSTArrayHeapAllocator_Allocate(void* alloc, uint32_t newCap, uint32_t elemSize);
bool __fastcall BSTArrayHeapAllocator_Reallocate(void* alloc, uint32_t newCap, uint32_t oldSize, uint32_t a4, uint32_t a5, uint32_t elemSize);
}

struct Elem {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    Elem() : a(0), b(0), c(0) {}
};

struct Arr : public BSTArrayHeapAllocator {
    uint32_t uiSize;

    __forceinline void ConstructRange(uint32_t start, uint32_t count) {
        Elem* p = reinterpret_cast<Elem*>(data) + start;
        for (uint32_t i = 0; i < count; ++i) {
            new (p) Elem();
            ++p;
        }
    }

    bool SetSize(uint32_t auiNewSize);
};

// Resizes the BSTArray to auiNewSize elements, growing storage and default-initializing new entries.
// src: PC_PDB_2019 0x141cee2e0
bool Arr::SetSize(uint32_t aiNewSize) {
    bool bResult = true;
    if (aiNewSize == 0) {
        if (data) {
            uiSize = 0;
        }
    } else if (aiNewSize == uiSize) {
        bResult = true;
    } else {
        if (aiNewSize > capacity) {
            if (capacity == 0) {
                bResult = BSTArrayHeapAllocator_Allocate(this, aiNewSize, sizeof(Elem));
            } else {
                bResult = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, uiSize, 0, 0, sizeof(Elem));
            }
            if (bResult) {
                ConstructRange(uiSize, aiNewSize - uiSize);
            }
        } else if (aiNewSize >= uiSize) {
            ConstructRange(uiSize, aiNewSize - uiSize);
        }
    }
    if (bResult) {
        uiSize = aiNewSize;
    }
    return bResult;
}
}   // namespace ns_BSTArray_BSResource_ID_BSTArrayHeapAllocator_SetSize

// @f4 0x141cee430  bssystem/BSTBTreeFile.h:285
namespace ns_BSBTreeFile_PageBasics_BSResource_ID_2048_ShiftLeft {
struct SlotKey {
    uint32_t id;
    uint32_t type;
    uint32_t flags;
};

struct SlotTable {
    SlotKey keys[100];
    uint32_t count;
    uint32_t capacity;
    void* values[100];

    void Remove(uint32_t index, uint32_t end);
};

// src: reasoned name (shifts both parallel arrays down over the slot at index)
void SlotTable::Remove(uint32_t auiStart, uint32_t auiEnd)
{
    uint32_t moveCount = auiEnd - auiStart;
    if (moveCount) {
        uint32_t keyBytes = moveCount * sizeof(SlotKey);
        uint32_t valueBytes = moveCount * sizeof(void*);
        memmove_s(keys + auiStart, keyBytes, keys + auiStart + 1, keyBytes);
        memmove_s(values + auiStart, valueBytes, values + auiStart + 1, valueBytes);
    }
}
}   // namespace ns_BSBTreeFile_PageBasics_BSResource_ID_2048_ShiftLeft

// @f4 0x141cee4b0  bssystem/BSTBTreeFile.h:285
namespace ns_BSBTreeFile_PageBasics_BSTextureArray_Info_2048_ShiftLeft {
namespace BSTextureArray {
struct Info {
    uint64_t unk00;
    uint64_t unk08;
};
}

namespace BSBTreeFile {

template <class T, unsigned int N>
struct PageBasics {
    struct InteriorNode {
        T KeyA[84];
        uint64_t uiPageIndexA[85];
    };

    static void ShiftLeft(InteriorNode* apNode, unsigned int auiStart, unsigned int auiEnd);
};

}

// src: PC_PDB_2019 0x141cee4b0
void BSBTreeFile::PageBasics<BSTextureArray::Info, 2048>::ShiftLeft(InteriorNode* apNode, unsigned int auiStart, unsigned int auiEnd)
{
    unsigned int uiCount = auiEnd - auiStart;
    if (uiCount) {
        unsigned int uiKeyBytes = uiCount * sizeof(BSTextureArray::Info);
        unsigned int uiIndexBytes = uiCount * sizeof(uint64_t);
        memmove_s(apNode->KeyA + auiStart, uiKeyBytes, apNode->KeyA + auiStart + 1, uiKeyBytes);
        memmove_s(apNode->uiPageIndexA + auiStart + 1, uiIndexBytes, apNode->uiPageIndexA + auiStart + 2, uiIndexBytes);
    }
}
}   // namespace ns_BSBTreeFile_PageBasics_BSTextureArray_Info_2048_ShiftLeft

// @f4 0x141cee590  bssystem/BSTBTreeFile.h:269
namespace ns_BSBTreeFile_PageBasics_BSResource_ID_2048_ShiftRight {
extern "C" {
extern void* imp_memmove_s;
}

struct BSBTreeFilePageBasicsID2048Key {
    uint32_t data[3];
};

struct BSBTreeFilePageBasicsID2048InteriorNode {
    BSBTreeFilePageBasicsID2048Key KeyA[100];
    uint8_t pad4bc[0x4b8 - 0x4b0];
    uint64_t uiPageIndexA[101];
};

namespace BSResource {
struct ID;
}

namespace BSBTreeFile {

template <typename T, unsigned int N>
struct PageBasics;

template <>
struct PageBasics<BSResource::ID, 2048> {
    struct InteriorNode;

    static void ShiftRight(InteriorNode* apNode, unsigned int auiStart, unsigned int auiEnd);
};

struct PageBasics<BSResource::ID, 2048>::InteriorNode : BSBTreeFilePageBasicsID2048InteriorNode {
};

// src: PC_PDB_2019 0x141cee590
void PageBasics<BSResource::ID, 2048>::ShiftRight(InteriorNode* apNode, unsigned int auiStart, unsigned int auiEnd)
{
    unsigned int moveCount = auiEnd - auiStart;
    if (moveCount) {
        unsigned int keyBytes = moveCount * sizeof(BSBTreeFilePageBasicsID2048Key);
        unsigned int pageBytes = moveCount * sizeof(uint64_t);
        ((void* (__cdecl*)(void*, size_t, const void*, size_t))imp_memmove_s)(apNode->KeyA + auiStart + 1, keyBytes, apNode->KeyA + auiStart, keyBytes);
        ((void* (__cdecl*)(void*, size_t, const void*, size_t))imp_memmove_s)(apNode->uiPageIndexA + auiStart + 1, pageBytes, apNode->uiPageIndexA + auiStart, pageBytes);
    }
}

}
}   // namespace ns_BSBTreeFile_PageBasics_BSResource_ID_2048_ShiftRight

// @f4 0x141cee610  bssystem/BSTBTreeFile.h:269
namespace ns_BSBTreeFile_PageBasics_BSTextureArray_Info_2048_ShiftRight {
// src: PC_PDB_2019 0x141cee610
// BSBTreeFile::PageBasics<BSTextureArray::Info,2048>::ShiftRight

// A texture-array info key occupies one 16-byte slot of the interior node.
struct TextureInfo {
    uint64_t key;
    uint64_t value;
};

// Interior nodes keep two parallel arrays: 16-byte keys at offset 0 and
// 8-byte page indices further along, with a count field between them.
struct InteriorNode {
    TextureInfo KeyA[84];
    uint64_t uiCount;
    uint64_t uiPageIndexA[85];
};

void BSBTreeFile_PageBasics_BSTextureArray_Info_2048_ShiftRight(InteriorNode* apNode, unsigned int auiStart, unsigned int auiEnd)
{
    unsigned int count = auiEnd - auiStart;
    if (!count)
        return;

    unsigned int keyBytes = count * (unsigned int)sizeof(TextureInfo);
    unsigned int pageBytes = count * (unsigned int)sizeof(uint64_t);

    // Move both key and page-index runs one slot to the right.
    memmove_s(apNode->KeyA + auiStart + 1, keyBytes, apNode->KeyA + auiStart, keyBytes);
    memmove_s(apNode->uiPageIndexA + auiStart + 1, pageBytes, apNode->uiPageIndexA + auiStart, pageBytes);
}
}   // namespace ns_BSBTreeFile_PageBasics_BSTextureArray_Info_2048_ShiftRight

// @f4 0x141cee690  bssystem/BSTBTreeFile.h:1837
namespace ns_BSBTreeFile_PGFSEDL_TryInsertAt_MasterTextureDB {
namespace BSTextureArray
{
	struct Info
	{
		Info(const Info& arInfo) : uiData0(arInfo.uiData0), uiData1(arInfo.uiData1), uiData2(arInfo.uiData2), uiData3(arInfo.uiData3) {}

		uint32_t uiData0;
		uint32_t uiData1;
		uint32_t uiData2;
		uint32_t uiData3;
	};

	class MasterTexture;

	struct MasterTextureDB
	{
		struct Entry
		{
			Info Key;
			MasterTexture* pValue;
		};
	};
}

namespace BSBTreeFile
{
	// Moves a run of entries within a page.
	template <class T> inline void MoveEntries(T* apDest, T* apSource, uint32_t auiCount)
	{
		if (auiCount)
		{
			const uint32_t uiBytes = auiCount * (uint32_t)sizeof(T);
			memmove_s(apDest, uiBytes, apSource, uiBytes);
		}
	}

	// Every page ends with a word holding the entry count, with the top bit marking a leaf.
	template <class Key, unsigned int PAGE_SIZE> class PageBasics
	{
	public:
		enum
		{
			LEAF_FLAG = 0x80000000
		};

		static uint32_t& PageWord(void* apPage) { return *(uint32_t*)((char*)apPage + PAGE_SIZE - sizeof(uint32_t)); }
	};

	template <class Entry, class Key, unsigned int PAGE_SIZE> class PGFSEDL : public PageBasics<Key, PAGE_SIZE>
	{
	public:
		enum
		{
			LEAF_CAPACITY = (PAGE_SIZE - 0x20) / sizeof(Entry)
		};

		struct LeafNode
		{
			Entry EntryA[LEAF_CAPACITY];
		};

		static bool TryInsertAt(LeafNode* apNode, const Entry& arEntry, unsigned int auiPos);
	};

	// src: PC_PDB_2019 0x141cee690
	template <class Entry, class Key, unsigned int PAGE_SIZE>
	bool PGFSEDL<Entry, Key, PAGE_SIZE>::TryInsertAt(LeafNode* apNode, const Entry& arEntry, unsigned int auiPos)
	{
		const uint32_t uiCount = PageWord(apNode) & ~LEAF_FLAG;
		if (uiCount < LEAF_CAPACITY)
		{
			MoveEntries(&apNode->EntryA[auiPos] + 1, &apNode->EntryA[auiPos], uiCount - auiPos);
			new (&apNode->EntryA[auiPos]) Entry(arEntry);
			PageWord(apNode) = (uiCount + 1) | LEAF_FLAG;
			return true;
		}
		return false;
	}

	template bool PGFSEDL<BSTextureArray::MasterTextureDB::Entry, BSTextureArray::Info, 2048>::TryInsertAt(
		PGFSEDL<BSTextureArray::MasterTextureDB::Entry, BSTextureArray::Info, 2048>::LeafNode* apNode,
		const BSTextureArray::MasterTextureDB::Entry& arEntry, unsigned int auiPos);
}
}   // namespace ns_BSBTreeFile_PGFSEDL_TryInsertAt_MasterTextureDB

// @f4 0x141cee740  bssystem/BSTBTreeFile.h:1837
namespace ns_BSBTreeFile_PGFSEDL_TryInsertAt_MasterTexture {
extern "C" int (__cdecl* imp_memmove_s)(void* dest, size_t destSize, const void* src, size_t count);

struct Cls {
    uint8_t unk00[0x7fc];
    uint32_t unk7fc;
};

struct IDToVirtualEntry {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    uint32_t d;
};

extern "C" bool BSBTreeFile_PGFSEDL_TryInsertAt_BSTextureArray(Cls* apNode, const IDToVirtualEntry* arEntry, uint32_t auiPos)
{
    uint32_t ebx = apNode->unk7fc;
    ebx &= 0x7FFFFFFFU;
    if (ebx < 0x7e) {
        uint32_t eax = ebx - auiPos;
        if (eax != 0) {
            uint32_t edx = eax << 4;
            uint64_t r8 = static_cast<uint64_t>(auiPos) << 4;
            uint8_t* base = reinterpret_cast<uint8_t*>(apNode) + r8;
            imp_memmove_s(base + 0x10, edx, base, edx);
        }
        IDToVirtualEntry* dst = reinterpret_cast<IDToVirtualEntry*>(reinterpret_cast<uint8_t*>(apNode) + (static_cast<uint64_t>(auiPos) << 4));
        if (dst != nullptr) {
            dst->a = arEntry->a;
            dst->b = arEntry->b;
            dst->c = arEntry->c;
            dst->d = arEntry->d;
        }
        apNode->unk7fc = (ebx + 1) | 0x80000000U;
        return true;
    }
    return false;
}
}   // namespace ns_BSBTreeFile_PGFSEDL_TryInsertAt_MasterTexture

// @f4 0x141cee7e0  bssystem/BSTBTreeFile.h:403
struct PathPoints {
    bool BSBTreeFile_PageBasics_BSResource_ID_2048_TryInsertAt(const NiPoint3& point, void* object, uint32_t index);
    void BSBTreeFile_PageBasics_BSResource_ID_2048_ShiftRight(uint32_t index, uint32_t count);

    NiPoint3 points[100];
    void* objects[100];
    uint8_t unk7d0[0x2c];
    uint32_t count;
};

// Inserts a point and its object at the index while there is room.
bool PathPoints::BSBTreeFile_PageBasics_BSResource_ID_2048_TryInsertAt(const NiPoint3& point, void* object, uint32_t index) {
    uint32_t current = count;
    bool hasRoom = current < 100;
    if (hasRoom) {
        BSBTreeFile_PageBasics_BSResource_ID_2048_ShiftRight(index, current);
        new (&points[index]) NiPoint3(point);
        objects[index + 1] = object;
        count = current + 1;
    }
    return hasRoom;
}

// @f4 0x141cee880  bssystem/BSTBTreeFile.h:403
namespace ns_BSBTreeFile_PageBasics_BSTextureArray_Info_2048_TryInsertAt {
// src: PC_PDB_2019 0x141cee880

namespace BSResource {

struct FileID {
    uint32_t uiFile;
    uint32_t uiExt;

    __forceinline uint64_t GetValue64() const {
        return (static_cast<uint64_t>(uiExt) << 32) | uiFile;
    }
    __forceinline void SetValue64(uint64_t aVal) {
        uiFile = static_cast<uint32_t>(aVal);
        uiExt = static_cast<uint32_t>(aVal >> 32);
    }
    __forceinline FileID& operator=(const FileID& arOther) {
        SetValue64(arOther.GetValue64());
        return *this;
    }
    __forceinline bool operator==(const FileID& arOther) const {
        return GetValue64() == arOther.GetValue64();
    }
    __forceinline bool operator<(const FileID& arOther) const {
        return GetValue64() < arOther.GetValue64();
    }
    __forceinline bool operator>(const FileID& arOther) const {
        return GetValue64() > arOther.GetValue64();
    }
};

struct ID : FileID {
    uint32_t uiDir;

    __forceinline ID& operator=(const ID& arOther) {
        uiDir = arOther.uiDir;
        FileID::operator=(arOther);
        return *this;
    }
    __forceinline bool operator==(const ID& arOther) const {
        return (uiDir == arOther.uiDir) & FileID::operator==(arOther);
    }
    __forceinline bool operator<(const ID& arOther) const {
        return (uiDir < arOther.uiDir) | ((uiDir == arOther.uiDir) & FileID::operator<(arOther));
    }
    __forceinline bool operator>(const ID& arOther) const {
        return (uiDir > arOther.uiDir) | ((uiDir == arOther.uiDir) & FileID::operator>(arOther));
    }
};

class Stream {
public:
    virtual ~Stream();
    uint32_t pad08;
    long uiRefCount;

    __forceinline void DecRef() {
        long expected = uiRefCount;
        long oldVal;
        long newVal;
        do {
            oldVal = expected;
            newVal = oldVal - 0x1000;
            expected = _InterlockedCompareExchange(&uiRefCount, newVal, oldVal);
        } while (expected != oldVal);
        if ((newVal & 0xfffff000) == 0) {
            delete this;
        }
    }
};

namespace Archive2 {
namespace Index {
class Pager;
struct EntryHeader {
    BSResource::ID NameID;
    uint8_t DataFileIndex;
    uint8_t ChunkCount;
    uint16_t ChunkOffsetOrType;
};
class Entry : public EntryHeader {
public:
    char Buffer[16];
    void* StringName;

    Entry(const Entry& arOther);
    ~Entry();
    Entry& operator=(const Entry& arOther);
    __forceinline const BSResource::ID& GetKey() const { return NameID; }
};
}
}

} // namespace BSResource

namespace BGSCombinedCellGeometryDB {
class CDXInfoKey {
public:
    uint64_t HighBits;
    uint64_t LowBits;

    __forceinline const CDXInfoKey& GetKey() const { return *this; }
    __forceinline bool operator==(const CDXInfoKey& o) const {
        return HighBits == o.HighBits && LowBits == o.LowBits;
    }
    __forceinline bool operator<(const CDXInfoKey& o) const {
        return HighBits < o.HighBits || (HighBits == o.HighBits && LowBits < o.LowBits);
    }
    __forceinline bool operator>(const CDXInfoKey& o) const {
        return HighBits > o.HighBits || (HighBits == o.HighBits && LowBits > o.LowBits);
    }
};
namespace CDX { class Pager; }
} // namespace BGSCombinedCellGeometryDB

namespace BSTextureArray {
class PagerType;
class MasterTexture;

struct Info {
    uint32_t uiWidth;
    uint32_t uiHeight;
    uint32_t uiFormat;
    uint32_t uiUserKey;

    __forceinline uint64_t Low64() const {
        return (static_cast<uint64_t>(uiHeight) << 32) | uiWidth;
    }
    __forceinline uint64_t High64() const {
        return (static_cast<uint64_t>(uiUserKey) << 32) | uiFormat;
    }
    __forceinline bool operator==(const Info& o) const {
        return Low64() == o.Low64() && High64() == o.High64();
    }
    __forceinline bool operator<(const Info& o) const {
        return Low64() <= o.Low64() && (Low64() != o.Low64() || High64() < o.High64());
    }
    __forceinline bool operator>(const Info& o) const {
        return o < *this;
    }
};

namespace MasterTextureDB {
struct Entry {
    Info Key;
    MasterTexture* pValue;

    __forceinline const Info& GetKey() const { return Key; }
};
}

class MasterTexture {
public:
    struct IDToVirtualEntry {
        BSResource::ID ID;
        uint32_t uiVirtualIndex;

        __forceinline const BSResource::ID& GetKey() const { return ID; }
    };
};

} // namespace BSTextureArray

namespace BSGraphics {
struct TextureHeader {
    uint64_t ui64;
};
}

namespace BSTextureStreamer {
class Pager;
struct TextureDescHeader {
    BSResource::ID ID;
    uint8_t ucDataFileIndex;
    uint8_t ucChunkCount;
    uint16_t usChunkOffset;
};
struct ChunkDesc {
    uint64_t uiDataFileOffset;
    uint32_t uiSize;
    uint32_t uiUncompressedSize;
    uint16_t usMipFirst;
    uint16_t usMipLast;
    uint32_t uiPadding;
};
template <class Hdr>
struct NativeDesc : TextureDescHeader {
    Hdr Info;
    ChunkDesc ChunkA[4];
    BSFixedString StreamName;

    NativeDesc(const NativeDesc& arOther);
    const NativeDesc& operator=(const NativeDesc& arOther);

    __forceinline const BSResource::ID& GetKey() const { return ID; }
};
}

namespace BSStaticTriShapeDB {
namespace Index {
class Pager;
struct Entry {
    BSResource::ID NameID;
    uint32_t BaseOffset;
    BSResource::Stream* Stream;
    uint64_t VertexDesc;
    uint32_t VertexCount;
    uint32_t IndexCount;

    Entry(const Entry& arOther);
    __forceinline ~Entry() {
        if (Stream) {
            Stream->DecRef();
        }
    }
    __forceinline const BSResource::ID& GetKey() const { return NameID; }
};
}
}

namespace BSBTreeFile {

template <class Pager, class NodePolicy, uint32_t MAX_DEPTH>
class BPTree {
public:
    struct NOOPFunctor {
        template <class T>
        __forceinline void operator()(T&) {}
    };
};

template <class Key, uint32_t PAGE_SIZE>
struct PageBasics {
    static const uint32_t FooterOffset = PAGE_SIZE - sizeof(uint32_t);
    static const uint32_t MaxInteriorKeys = ((PAGE_SIZE - 12U) / (sizeof(Key) + sizeof(uint64_t))) & ~1U;
    static const uint32_t HalfInteriorKeys = MaxInteriorKeys / 2;

    struct InteriorNode {
        Key KeyA[MaxInteriorKeys];
        uint64_t uiPageIndexA[MaxInteriorKeys + 1];
    };

    static __forceinline uint32_t GetInteriorCount(const InteriorNode* apNode) {
        return *reinterpret_cast<const uint32_t*>(reinterpret_cast<const char*>(apNode) + FooterOffset);
    }
    static __forceinline void SetInteriorCount(InteriorNode* apNode, uint32_t auiCount) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<char*>(apNode) + FooterOffset) = auiCount;
    }
    static __forceinline uint32_t GetLeafCount(const void* apPage) {
        return *reinterpret_cast<const uint32_t*>(static_cast<const char*>(apPage) + FooterOffset) & 0x7fffffffU;
    }
    static __forceinline void SetLeafCount(void* apPage, uint32_t auiCount) {
        *reinterpret_cast<uint32_t*>(static_cast<char*>(apPage) + FooterOffset) = auiCount | 0x80000000U;
    }

    static void MoveToNode(InteriorNode* __restrict apDest, uint32_t auiDestPos, InteriorNode* __restrict apSrc, uint32_t auiSourcePos, uint32_t auiCount);
    static void ShiftRight(InteriorNode* apNode, uint32_t auiStart, uint32_t auiEnd);
    static void ShiftLeft(InteriorNode* apNode, uint32_t auiStart, uint32_t auiEnd);
    static void MoveLeft(InteriorNode* apNode, uint32_t auiDest, uint32_t auiStart, uint32_t auiCount);
    static void MoveRight(InteriorNode* apNode, uint32_t auiStart, uint32_t auiDest, uint32_t auiCount);
    static bool TryInsertAt(InteriorNode* apNode, const Key& arKey, uint64_t auiPageIndex, uint32_t auiPos);
    static uint32_t QPosForKey(const InteriorNode* apNode, const Key& arKey);
    static void InsertSplit(InteriorNode* __restrict apDest, InteriorNode* __restrict apSrc, Key& arKeySplit, uint64_t auiPageIndex, uint32_t auiPos);
};

template <class Entry, class Key, uint32_t PAGE_SIZE>
struct PGFSEDL : PageBasics<Key, PAGE_SIZE> {
    static const uint32_t MaxLeafEntries = ((PAGE_SIZE - sizeof(uint32_t)) / sizeof(Entry)) & ~1U;
    static const uint32_t HalfEntries = MaxLeafEntries / 2;

    struct LeafNode {
        Entry EntryA[MaxLeafEntries];
    };

private:
    static inline void MoveToNode(LeafNode* __restrict apDest, uint32_t auiDestPos, LeafNode* __restrict apSrc, uint32_t auiSrcPos, uint32_t auiCount) {
        if (auiCount != 0) {
            Entry* pDest = apDest->EntryA + auiDestPos;
            Entry* pSrc = apSrc->EntryA + auiSrcPos;
            size_t bytes = uint32_t(auiCount * uint32_t(sizeof(Entry)));
            memcpy_s(pDest, bytes, pSrc, bytes);
        }
    }
    static __forceinline void ShiftRight(LeafNode* apNode, uint32_t auiStart, uint32_t auiEnd) {
        auiEnd -= auiStart;
        if (auiEnd != 0) {
            Entry* p = apNode->EntryA + auiStart;
            size_t bytes = uint32_t(auiEnd * uint32_t(sizeof(Entry)));
            memmove_s(p + 1, bytes, p, bytes);
        }
    }
    static __forceinline void ShiftLeft(LeafNode* apNode, uint32_t auiStart, uint32_t auiEnd) {
        auiEnd -= auiStart;
        if (auiEnd != 0) {
            Entry* p = apNode->EntryA + auiStart;
            size_t bytes = uint32_t(auiEnd * uint32_t(sizeof(Entry)));
            memmove_s(p, bytes, p + 1, bytes);
        }
    }

public:
    template <class Functor>
    static void ClearEach(LeafNode* apNode, Functor& arFunctor);
    static bool TryRemoveAt(LeafNode* __restrict apNode, Entry& arPrev, uint32_t auiPos, uint32_t& aruiUnderflow);
    static bool Search(const LeafNode* apNode, const Key& arKey, uint32_t& aruiPos);
};

} // namespace BSBTreeFile

namespace BSBTreeFile {
template <>
bool PageBasics<BSTextureArray::Info, 2048>::TryInsertAt(InteriorNode* apNode, const BSTextureArray::Info& arKey, uint64_t auiPageIndex, uint32_t auiPos) {
    uint32_t count = GetInteriorCount(apNode);
    bool ok = count < MaxInteriorKeys;
    if (ok) {
        ShiftRight(apNode, auiPos, count);
        new (apNode->KeyA + auiPos) BSTextureArray::Info(arKey);
        apNode->uiPageIndexA[auiPos + 1] = auiPageIndex;
        SetInteriorCount(apNode, count + 1);
    }
    return ok;
}
}
}   // namespace ns_BSBTreeFile_PageBasics_BSTextureArray_Info_2048_TryInsertAt

// @f4 0x141cee920  bssystem/BSTBTreeFile.h:470
namespace ns_BSBTreeFile_PageBasics_BSResource_ID_2048_TryOverflowLeft {
struct ID {
  unsigned file;
  unsigned extension;
  unsigned directory;
  ID(const ID &k)
      : file(k.file), extension(k.extension), directory(k.directory) {}
  void copyFrom(const ID &source) {
    memcpy_s(this, sizeof(*this), &source, sizeof(source));
  }
};

struct ArchiveIndexPage100 {
  ID keys[100];
  ArchiveIndexPage100 *children[101];
  unsigned char reserved[36];
  unsigned count;
  void construct(unsigned index, const ID &key,
                 ArchiveIndexPage100 *child) {
    new (keys + index) ID(key);
    children[index + 1] = child;
  }
};
typedef ArchiveIndexPage100 TreePage;

extern void BSBTreeFile_PageBasics_BSResource_ID_2048_MoveLeft(TreePage *, unsigned destination, unsigned source,
                          unsigned count);
extern void BSBTreeFile_PageBasics_BSResource_ID_2048_MoveToNode(TreePage *, unsigned destination, const TreePage *,
                          unsigned source, unsigned count);

// Redistribute a full right page across its left sibling and the parent
// separator.
bool BSBTreeFile_PageBasics_BSResource_ID_2048_TryOverflowLeft(TreePage *apLeft, TreePage *apNode, const ID &arKey,
                   TreePage *auiPageIndex, unsigned auiPos, TreePage *apParent,
                   unsigned auiParentPos) {
  const unsigned leftCount = apLeft->count;
  bool fits = leftCount < 100;
  if (fits) {
    unsigned retained = (100 + leftCount) / 2;
    unsigned moved = 100 - retained;
    unsigned pivot = moved - 1;
    ID &separator = (apParent->keys + auiParentPos)[-1];
    apLeft->keys[leftCount].copyFrom(separator);
    apLeft->children[leftCount + 1] = apNode->children[0];
    if (pivot < auiPos) {
      BSBTreeFile_PageBasics_BSResource_ID_2048_MoveToNode(apLeft, leftCount + 1, apNode, 0, pivot);
      separator.copyFrom(apNode->keys[pivot]);
      apNode->children[0] = apNode->children[pivot + 1];
      BSBTreeFile_PageBasics_BSResource_ID_2048_MoveLeft(apNode, 0, moved, auiPos - moved);
      apNode->construct(auiPos - moved, arKey, auiPageIndex);
      BSBTreeFile_PageBasics_BSResource_ID_2048_MoveLeft(apNode, (auiPos - moved) + 1, auiPos, 100 - auiPos);
      apNode->count = retained + 1;
      apLeft->count = leftCount + moved;
    } else if (pivot == auiPos) {
      new ((apParent->keys + auiParentPos) - 1) ID(arKey);
      apNode->children[0] = auiPageIndex;
      BSBTreeFile_PageBasics_BSResource_ID_2048_MoveToNode(apLeft, leftCount + 1, apNode, 0, pivot);
      BSBTreeFile_PageBasics_BSResource_ID_2048_MoveLeft(apNode, 0, pivot, 100 - pivot);
      apNode->count = retained + 1;
      apLeft->count = leftCount + moved;
    } else {
      separator.copyFrom(apNode->keys[pivot]);
      apNode->children[0] = apNode->children[pivot + 1];
      unsigned position = leftCount + 1;
      BSBTreeFile_PageBasics_BSResource_ID_2048_MoveToNode(apLeft, position, apNode, 0, auiPos);
      position += auiPos;
      apLeft->construct(position, arKey, auiPageIndex);
      BSBTreeFile_PageBasics_BSResource_ID_2048_MoveToNode(apLeft, position + 1, apNode, auiPos, pivot - auiPos);
      BSBTreeFile_PageBasics_BSResource_ID_2048_MoveLeft(apNode, 0, moved, retained);
      apNode->count = retained;
      apLeft->count = leftCount + moved + 1;
    }
  }
  return fits;
}
}   // namespace ns_BSBTreeFile_PageBasics_BSResource_ID_2048_TryOverflowLeft

// @f4 0x141ceec00  bssystem/BSTBTreeFile.h:470
namespace ns_BSBTreeFile_PageBasics_BSTextureArray_Info_2048_TryOverflowLeft {
struct Info {
  unsigned uiWidth;
  unsigned uiHeight;
  unsigned uiFormat;
  unsigned uiUserKey;
  void copyFrom(const Info &source) {
    memcpy_s(this, sizeof(*this), &source, sizeof(source));
  }
};

struct ArchiveIndexPage84 {
  Info keys[84];
  ArchiveIndexPage84 *children[85];
  unsigned char reserved[20];
  unsigned count;
};
typedef ArchiveIndexPage84 TreePage;

extern void BSBTreeFile_PageBasics_BSTextureArray_Info_2048_MoveLeft(TreePage *, unsigned destination, unsigned source,
                          unsigned count);
extern void BSBTreeFile_PageBasics_BSTextureArray_Info_2048_MoveToNode(TreePage *, unsigned destination, const TreePage *,
                          unsigned source, unsigned count);

// Redistribute a full right page across its left sibling and the parent
// separator.
bool BSBTreeFile_PageBasics_BSTextureArray_Info_2048_TryOverflowLeft(TreePage *apLeft, TreePage *apNode, const Info &arKey,
                   TreePage *auiPageIndex, unsigned auiPos, TreePage *apParent,
                   unsigned auiParentPos) {
  const unsigned leftCount = apLeft->count;
  bool fits = leftCount < 84;
  if (fits) {
    unsigned retained = (84 + leftCount) / 2;
    unsigned moved = 84 - retained;
    unsigned pivot = moved - 1;
    Info &separator = (apParent->keys + auiParentPos)[-1];
    apLeft->keys[leftCount].copyFrom(separator);
    apLeft->children[leftCount + 1] = apNode->children[0];
    if (pivot < auiPos) {
      BSBTreeFile_PageBasics_BSTextureArray_Info_2048_MoveToNode(apLeft, leftCount + 1, apNode, 0, pivot);
      separator.copyFrom(apNode->keys[pivot]);
      apNode->children[0] = apNode->children[pivot + 1];
      BSBTreeFile_PageBasics_BSTextureArray_Info_2048_MoveLeft(apNode, 0, moved, (auiPos - moved));
      new (apNode->keys + (auiPos - moved)) Info(arKey);
      apNode->children[(auiPos - moved) + 1] = auiPageIndex;
      BSBTreeFile_PageBasics_BSTextureArray_Info_2048_MoveLeft(apNode, (auiPos - moved) + 1, auiPos, 84 - auiPos);
      apNode->count = retained + 1;
      apLeft->count = leftCount + moved;
    } else if (pivot == auiPos) {
      new (&separator) Info(arKey);
      apNode->children[0] = auiPageIndex;
      BSBTreeFile_PageBasics_BSTextureArray_Info_2048_MoveToNode(apLeft, leftCount + 1, apNode, 0, pivot);
      BSBTreeFile_PageBasics_BSTextureArray_Info_2048_MoveLeft(apNode, 0, pivot, 84 - pivot);
      apNode->count = retained + 1;
      apLeft->count = leftCount + moved;
    } else {
      separator.copyFrom(apNode->keys[pivot]);
      apNode->children[0] = apNode->children[pivot + 1];
      unsigned position = leftCount + 1;
      BSBTreeFile_PageBasics_BSTextureArray_Info_2048_MoveToNode(apLeft, position, apNode, 0, auiPos);
      position += auiPos;
      new (apLeft->keys + position) Info(arKey);
      apLeft->children[position + 1] = auiPageIndex;
      BSBTreeFile_PageBasics_BSTextureArray_Info_2048_MoveToNode(apLeft, position + 1, apNode, auiPos, pivot - auiPos);
      BSBTreeFile_PageBasics_BSTextureArray_Info_2048_MoveLeft(apNode, 0, moved, retained);
      apNode->count = retained;
      apLeft->count = leftCount + moved + 1;
    }
  }
  return fits;
}
}   // namespace ns_BSBTreeFile_PageBasics_BSTextureArray_Info_2048_TryOverflowLeft

// @f4 0x141ceeed0  bssystem/BSTBTreeFile.h:551
namespace ns_BSBTreeFile_PageBasics_BSResource_ID_2048_TryOverflowRight {
extern int (*imp_memcpy_s)(void* dst, size_t dstSize, const void* src, size_t count);

namespace BSResource
{
struct FileID
{
    FileID(const FileID& arID) : uiFile(arID.uiFile), uiExt(arID.uiExt) {}

    unsigned int uiFile;
    unsigned int uiExt;
};

struct ID : public FileID
{
    unsigned int uiDir;

    ID(const ID& arKey) : FileID(arKey), uiDir(arKey.uiDir) {}
    ID& operator=(const ID& arKey)
    {
        imp_memcpy_s(this, sizeof(*this), &arKey, sizeof(arKey));
        return *this;
    }
};
}

namespace BSBTreeFile
{
template <class K, int PageSize>
struct PageBasics
{
    struct InteriorNode
    {
        K KeyA[100];
        unsigned __int64 uiPageIndexA[101];
    };

    // Page trailer: the entry count is the last dword of the page.
    static unsigned int& Count(InteriorNode* apNode)
    {
        return *(unsigned int*)((char*)apNode + PageSize - sizeof(unsigned int));
    }

    static void MoveRight(InteriorNode* apNode, unsigned int auiFrom, unsigned int auiTo, unsigned int auiCount);
    static void MoveToNode(InteriorNode* __restrict apDest, unsigned int auiDestPos, InteriorNode* __restrict apSrc, unsigned int auiSourcePos, unsigned int auiCount);
    static void ShiftRight(InteriorNode* apNode, unsigned int auiPos, unsigned int auiEnd);
    static bool TryOverflowRight(InteriorNode* __restrict apRight, InteriorNode* __restrict apNode, const K& arKey, unsigned __int64 auiPageIndex, unsigned int auiPos, InteriorNode* __restrict apParent, unsigned int auiParentPos);
};

// src: PC_PDB_2019 0x141ceeed0
template <>
bool PageBasics<BSResource::ID, 2048>::TryOverflowRight(InteriorNode* __restrict apRight, InteriorNode* __restrict apNode, const BSResource::ID& arKey, unsigned __int64 auiPageIndex, unsigned int auiPos, InteriorNode* __restrict apParent, unsigned int auiParentPos)
{
    typedef BSResource::ID Key;
    const unsigned int uiMaxKeys = 100;
    unsigned int uiRightCount = Count(apRight);
    bool bRoom = uiRightCount < uiMaxKeys;
    if (bRoom)
    {
        unsigned int uiMiddle = (uiRightCount + uiMaxKeys) / 2;
        unsigned int uiShift = uiMaxKeys - uiMiddle;
        unsigned int uiKeep = uiMiddle + 1;
        MoveRight(apRight, 0, uiShift, uiRightCount);
        apRight->uiPageIndexA[uiShift] = apRight->uiPageIndexA[0];

        (apRight->KeyA + uiShift)[-1] = apParent->KeyA[auiParentPos];
        if (auiPos < uiKeep)
        {
            MoveToNode(apRight, 0, apNode, uiKeep, uiShift - 1);
            apRight->uiPageIndexA[0] = apNode->uiPageIndexA[uiKeep];
            apParent->KeyA[auiParentPos] = apNode->KeyA[uiMiddle];
            ShiftRight(apNode, auiPos, uiMiddle);
            new (apNode->KeyA + auiPos) Key(arKey);
            apNode->uiPageIndexA[auiPos + 1] = auiPageIndex;
        }
        else if (uiKeep == auiPos)
        {
            new (apParent->KeyA + auiParentPos) Key(arKey);
            MoveToNode(apRight, 0, apNode, uiKeep, uiShift - 1);
            apRight->uiPageIndexA[0] = auiPageIndex;
        }
        else
        {
            unsigned int uiSlot = auiPos - uiKeep - 1;
            apParent->KeyA[auiParentPos] = apNode->KeyA[uiKeep];
            apRight->uiPageIndexA[0] = apNode->uiPageIndexA[uiKeep + 1];
            MoveToNode(apRight, 0, apNode, uiKeep + 1, uiSlot);
            new (apRight->KeyA + uiSlot) Key(arKey);
            apRight->uiPageIndexA[uiSlot + 1] = auiPageIndex;
            MoveToNode(apRight, uiSlot + 1, apNode, auiPos, uiMaxKeys - auiPos);
        }
        Count(apNode) = uiMiddle + 1;
        Count(apRight) = uiShift + uiRightCount;
    }
    return bRoom;
}
}
}   // namespace ns_BSBTreeFile_PageBasics_BSResource_ID_2048_TryOverflowRight

// @f4 0x141cef130  bssystem/BSTBTreeFile.h:551
namespace ns_BSBTreeFile_PageBasics_BSTextureArray_Info_2048_TryOverflowRight {
struct Info {
  unsigned file;
  unsigned extension;
  unsigned directory;
  unsigned entry;
  Info(const Info &key)
      : file(key.file), extension(key.extension), directory(key.directory), entry(key.entry) {}
  void copyFrom(const Info &source) {
    memcpy_s(this, sizeof(*this), &source, sizeof(source));
  }
};

struct ArchiveTreePage {
  Info keys[84];
  ArchiveTreePage *children[85];
  unsigned char reserved[20];
  unsigned count;
};
typedef ArchiveTreePage TreePage;

extern void BSBTreeFile_PageBasics_BSTextureArray_Info_2048_MoveToNode(TreePage *, unsigned dest, const TreePage *,
                          unsigned first, unsigned count);
extern void BSBTreeFile_PageBasics_BSTextureArray_Info_2048_MoveRight(TreePage *, unsigned first, unsigned dest,
                          unsigned count);
extern void BSBTreeFile_PageBasics_BSTextureArray_Info_2048_ShiftRight(TreePage *, unsigned first, unsigned last);


bool BSBTreeFile_PageBasics_BSTextureArray_Info_2048_TryOverflowRight(TreePage * __restrict apRight, TreePage *apNode, const Info &arKey,
                   TreePage *auiPageIndex, unsigned auiPos, TreePage *apParent,
                   unsigned auiParentPos) {
  const unsigned capacity = 84;
  unsigned oldCount = apRight->count;
  bool room = oldCount < capacity;
  if (room) {
    unsigned middle = (oldCount + capacity) / 2;
    unsigned transfer = capacity - middle;
    unsigned retained = middle + 1;
    BSBTreeFile_PageBasics_BSTextureArray_Info_2048_MoveRight(apRight, 0, transfer, oldCount);
    apRight->children[transfer] = apRight->children[0];
    (apRight->keys + transfer)[-1].copyFrom(apParent->keys[auiParentPos]);
    if (auiPos < retained) {
      BSBTreeFile_PageBasics_BSTextureArray_Info_2048_MoveToNode(apRight, 0, apNode, retained, transfer - 1);
      apRight->children[0] = apNode->children[retained];
      (apParent->keys + auiParentPos)->copyFrom(apNode->keys[middle]);
      BSBTreeFile_PageBasics_BSTextureArray_Info_2048_ShiftRight(apNode, auiPos, middle);
      new (apNode->keys + auiPos) Info(arKey);
      apNode->children[auiPos + 1] = auiPageIndex;
    } else if (retained == auiPos) {
      new (apParent->keys + auiParentPos) Info(arKey);
      BSBTreeFile_PageBasics_BSTextureArray_Info_2048_MoveToNode(apRight, 0, apNode, retained, transfer - 1);
      apRight->children[0] = auiPageIndex;
    } else {
      unsigned slot = auiPos - retained - 1;
      (apParent->keys + auiParentPos)->copyFrom(apNode->keys[retained]);
      apRight->children[0] = apNode->children[retained + 1];
      BSBTreeFile_PageBasics_BSTextureArray_Info_2048_MoveToNode(apRight, 0, apNode, retained + 1, slot);
      new (apRight->keys + slot) Info(arKey);
      apRight->children[slot + 1] = auiPageIndex;
      BSBTreeFile_PageBasics_BSTextureArray_Info_2048_MoveToNode(apRight, slot + 1, apNode, auiPos, capacity - auiPos);
    }
    apNode->count = retained;
    apRight->count = oldCount + transfer;
  }
  return room;
}
}   // namespace ns_BSBTreeFile_PageBasics_BSTextureArray_Info_2048_TryOverflowRight

// @f4 0x141cef390  bssystem/BSTBTreeFile.h:1990
bool BSBTreeFile_PGFSEDL_TryRemoveAt(uint8_t *apNode,uint8_t *arPrev,uint32_t auiPos,uint32_t *aruiUnderflow)
{
    uint32_t v1;
    uint8_t *_Dst;
    uint32_t v2;
    struct { uint64_t v; } w_v3;

    if (auiPos < (*(uint32_t *)(apNode + 0x7fc) & 0x7fffffff)) {
        v1 = (*(uint32_t *)(apNode + 0x7fc) & 0x7fffffff) - 1;
        w_v3.v = (uint64_t)auiPos;
        *(uint32_t *)arPrev = *(uint32_t *)(apNode + w_v3.v * 0x18);
        _Dst = apNode + w_v3.v * 0x18;
        *(uint32_t *)(arPrev + 4) = *(uint32_t *)(apNode + w_v3.v * 0x18 + 4);
        *(uint32_t *)(arPrev + 8) = *(uint32_t *)(_Dst + 8);
        *(uint32_t *)(arPrev + 0xc) = *(uint32_t *)(_Dst + 0xc);
        *(uint64_t *)(arPrev + 0x10) = *(uint64_t *)(_Dst + 0x10);
        if (v1 - auiPos != 0) {
            v2 = (v1 - auiPos) * 0x18;
            memmove_s(_Dst,(uint64_t)v2,_Dst + 0x18,(uint64_t)v2);
        }
        *(uint32_t *)(apNode + 0x7fc) = v1 | 0x80000000;
        *aruiUnderflow = (uint32_t)(v1 < 0x2a);
        return true;
    }
    return false;
}

// @f4 0x141cef440  bssystem/BSTBTreeFile.h:1990
namespace ns_BSBTreeFile_PGFSEDL_TryRemoveAt_MasterTexture {
namespace BSResource
{
// src: PC_PDB_2019 BSResource::FileID
struct FileID
{
    unsigned int uiFile;
    unsigned int uiExt;
    unsigned __int64 value() const { return uiFile | (static_cast<unsigned __int64>(uiExt) << 32); }
    void setValue(unsigned __int64 v) { uiFile = static_cast<unsigned int>(v); uiExt = static_cast<unsigned int>(v >> 32); }
};
// src: PC_PDB_2019 BSResource::ID
struct ID : FileID
{
    unsigned int uiDir;
    ID& operator=(const ID& other)
    {
        uiDir = other.uiDir;
        setValue(other.value());
        return *this;
    }
};
}
class BSTextureArray
{
public:
    class MasterTexture
    {
    public:
        struct IDToVirtualEntry
        {
            BSResource::ID ID;
            unsigned int uiVirtualIndex;
        };
    };
};
namespace BSBTreeFile
{
template<class Entry, class Key, int PageSize>
struct PGFSEDL
{
    struct LeafNode
    {
        Entry EntryA[126];
        char m_pageTail[28];
        unsigned int m_count : 31;
        unsigned int m_dirty : 1;
    };
    static bool TryRemoveAt(LeafNode* __restrict apNode, Entry& arPrev, unsigned int auiPos, unsigned int& aruiUnderflow);
};
// src: PC_PDB_2019 0x141cef440
template<>
bool PGFSEDL<BSTextureArray::MasterTexture::IDToVirtualEntry, BSResource::ID, 2048>::TryRemoveAt(LeafNode* __restrict apNode, BSTextureArray::MasterTexture::IDToVirtualEntry& arPrev, unsigned int auiPos, unsigned int& aruiUnderflow)
{
    const unsigned int count = apNode->m_count;
    if (auiPos < count)
    {
        const unsigned int remaining = count - 1;
        BSTextureArray::MasterTexture::IDToVirtualEntry* entry = &apNode->EntryA[auiPos];
        arPrev = *entry;
        const unsigned int tail = remaining - auiPos;
        if (tail)
            {
            const unsigned int bytes = tail * sizeof(arPrev);
            memmove_s(entry, bytes, entry + 1, bytes);
        }
        apNode->m_count = remaining;
        apNode->m_dirty = 1;
        aruiUnderflow = remaining < 63;
        return true;
    }
    return false;
}
}
}   // namespace ns_BSBTreeFile_PGFSEDL_TryRemoveAt_MasterTexture

// @f4 0x141cef5b0  bssystem/BSTBTreeFile.h:2015
namespace ns_BSBTreeFile_PGFSEDL_Underflow_MasterTextureDB {
struct LeafKey {
    unsigned words[4];
};

struct LeafRecord {
    LeafKey key;
    unsigned __int64 value;
};

struct LeafPage {
    enum { capacity = 84 };
    LeafRecord records[capacity];
    unsigned char reserved[28];
    unsigned countAndType;

    unsigned count() const { return countAndType & 0x7fffffff; }
    void setCount(unsigned n) { countAndType = 0x80000000u | n; }

    void copy(unsigned dest, const LeafPage* source, unsigned first, unsigned n) {
        if (n) {
            unsigned bytes = n * static_cast<unsigned>(sizeof(LeafRecord));
            memcpy_s(records + dest, bytes, source->records + first, bytes);
        }
    }

    void shift(unsigned dest, unsigned first, unsigned n) {
        if (n) {
            unsigned bytes = n * static_cast<unsigned>(sizeof(LeafRecord));
            memmove_s(records + dest, bytes, records + first, bytes);
        }
    }
};

enum ChangedSibling { Unchanged, Left, Right };

LeafPage* BSBTreeFile_PGFSEDL_Underflow(LeafPage* apLeft, LeafPage* apRight, LeafPage* apNode,
                        LeafKey* apParent, unsigned auiParentPos, ChangedSibling& aruiDirtyMask)
{
    const unsigned leftCount = apLeft ? apLeft->count() : 0;
    const unsigned rightCount = apRight ? apRight->count() : 0;
    const unsigned leafCount = apNode->count();
    LeafPage* released = 0;
    if (rightCount > LeafPage::capacity / 2) {
        apParent[auiParentPos] = apRight->records[0].key;
        apNode->copy(leafCount, apRight, 0, 1);
        const unsigned remaining = rightCount - 1;
        apRight->shift(0, 1, remaining);
        apRight->setCount(remaining);
        apNode->setCount(leafCount + 1);
        aruiDirtyMask = Right;
    } else if (leftCount > LeafPage::capacity / 2) {
        const unsigned remaining = leftCount - 1;
        apNode->shift(1, 0, leafCount);
        apNode->copy(0, apLeft, remaining, 1);
        apLeft->setCount(remaining);
        apNode->setCount(leafCount + 1);
        apParent[auiParentPos - 1] = apLeft->records[remaining - 1].key;
        aruiDirtyMask = Left;
    } else if (rightCount) {
        apNode->copy(leafCount, apRight, 0, rightCount);
        apNode->setCount(leafCount + rightCount);
        released = apRight;
    } else if (leftCount) {
        apLeft->copy(leftCount, apNode, 0, leafCount);
        apLeft->setCount(leftCount + leafCount);
        aruiDirtyMask = Left;
        released = apNode;
    }
    return released;
}
}   // namespace ns_BSBTreeFile_PGFSEDL_Underflow_MasterTextureDB

// @f4 0x141cef7e0  bssystem/BSTBTreeFile.h:2015
namespace ns_BSBTreeFile_PGFSEDL_Underflow_MasterTexture {
namespace BSResource {
struct FileID {
    uint32_t uiFile;
    uint32_t uiExt;
};

struct ID : public FileID {
    ID& operator=(const ID& arID) {
        uiDir = arID.uiDir;
        const uint64_t uiKey = (static_cast<uint64_t>(arID.uiExt) << 32) | arID.uiFile;
        uiFile = static_cast<uint32_t>(uiKey);
        uiExt = static_cast<uint32_t>(uiKey >> 32);
        return *this;
    }

    uint32_t uiDir;
};
}  // namespace BSResource

namespace BSTextureArray {
class MasterTexture {
public:
    struct IDToVirtualEntry {
        BSResource::ID ID;             // 0x00
        uint32_t uiVirtualIndex;       // 0x0c
    };
};
}  // namespace BSTextureArray

namespace BSBTreeFile {

template <class Key, uint32_t PAGE_SIZE>
struct PageBasics {
    // An interior page: the separating keys, then the child pages, then the key count.
    struct InteriorNode {
        Key KeyA[(PAGE_SIZE - 16) / (sizeof(Key) + 8)];
        uint64_t ChildA[(PAGE_SIZE - 16) / (sizeof(Key) + 8) + 1];
        uint32_t uiReserved;
        uint32_t uiFlags;
    };
};

template <class Entry, class Key, uint32_t PAGE_SIZE>
struct PGFSEDL : public PageBasics<Key, PAGE_SIZE> {
    typedef typename PageBasics<Key, PAGE_SIZE>::InteriorNode InteriorNode;
    typedef Entry EntryType;

    enum {
        MAX_ENTRIES = (PAGE_SIZE - 4) / sizeof(Entry),
        MIN_ENTRIES = MAX_ENTRIES / 2
    };

    // A leaf page: the entries, then the entry count with the leaf bit on top.
    struct LeafNode {
        uint32_t GetCount() const { return uiFlags & 0x7FFFFFFF; }
        void SetCount(uint32_t auiCount) { uiFlags = auiCount | 0x80000000; }

        Entry EntryA[MAX_ENTRIES];
        uint8_t Pad[PAGE_SIZE - 4 - MAX_ENTRIES * sizeof(Entry)];
        uint32_t uiFlags;
    };

    static LeafNode* Underflow(LeafNode* __restrict apLeft, LeafNode* __restrict apRight, LeafNode* __restrict apNode,
                               InteriorNode* __restrict apParent, uint32_t auiPos, uint32_t& aruiRemoved);

private:
    static void MoveToNode(LeafNode* __restrict apDest, uint32_t auiDestPos, LeafNode* __restrict apSource, uint32_t auiSourcePos,
                           uint32_t auiCount) {
        if (auiCount) {
            const uint32_t uiSize = auiCount * sizeof(Entry);
            memcpy_s(&apDest->EntryA[auiDestPos], uiSize, &apSource->EntryA[auiSourcePos], uiSize);
        }
    }
};

}  // namespace BSBTreeFile

typedef BSBTreeFile::PGFSEDL<BSTextureArray::MasterTexture::IDToVirtualEntry, BSResource::ID, 2048> TexturePolicy;

// src: PC_PDB_2019 0x141cef7e0
// Rebalances a leaf that fell below half full: borrow an entry from a sibling with spares, or merge with one and return
// the emptied page.
template <>
TexturePolicy::LeafNode* TexturePolicy::Underflow(LeafNode* __restrict apLeft, LeafNode* __restrict apRight, LeafNode* __restrict apNode,
                                                  InteriorNode* __restrict apParent, uint32_t auiParentPos, uint32_t& aruiDirtyMask) {
    uint32_t uiLeft = apLeft ? apLeft->GetCount() : 0;
    uint32_t uiRight = apRight ? apRight->GetCount() : 0;
    uint32_t uiNode = apNode->GetCount();
    LeafNode* pResult = nullptr;
    if (uiRight > MIN_ENTRIES) {
        apParent->KeyA[auiParentPos] = apRight->EntryA[0].ID;
        MoveToNode(apNode, uiNode, apRight, 0, 1);
        const uint32_t uiRightCount = uiRight - 1;
        if (uiRightCount) {
            const uint32_t uiSize = uiRightCount * sizeof(EntryType);
            memmove_s(&apRight->EntryA[0], uiSize, &apRight->EntryA[1], uiSize);
        }
        apRight->SetCount(uiRightCount);
        apNode->SetCount(uiNode + 1);
        aruiDirtyMask = 2;
    } else if (uiLeft > MIN_ENTRIES) {
        const uint32_t uiLeftCount = uiLeft - 1;
        if (uiNode) {
            const uint32_t uiSize = uiNode * sizeof(EntryType);
            memmove_s(&apNode->EntryA[1], uiSize, &apNode->EntryA[0], uiSize);
        }
        MoveToNode(apNode, 0, apLeft, uiLeftCount, 1);
        apLeft->SetCount(uiLeftCount);
        apNode->SetCount(uiNode + 1);
        apParent->KeyA[auiParentPos - 1] = apLeft->EntryA[uiLeftCount - 1].ID;
        aruiDirtyMask = 1;
    } else if (uiRight) {
        MoveToNode(apNode, uiNode, apRight, 0, uiRight);
        apNode->SetCount(uiNode + uiRight);
        pResult = apRight;
    } else if (uiLeft) {
        MoveToNode(apLeft, uiLeft, apNode, 0, uiNode);
        apLeft->SetCount(uiNode + uiLeft);
        aruiDirtyMask = 1;
        pResult = apNode;
    }
    return pResult;
}
}   // namespace ns_BSBTreeFile_PGFSEDL_Underflow_MasterTexture

// @f4 0x141cefa00  bssystem/BSTBTreeFile.h:643
namespace ns_BSBTreeFile_PageBasics_BSResource_ID_2048_Underflow {
struct TreeKey {
    unsigned file;
    unsigned extension;
    unsigned directory;
    void copyFrom(const TreeKey& source) {
        memcpy_s(this, sizeof(*this), &source, sizeof(source));
    }
};

struct SlotTable {
    TreeKey keys[100];
    SlotTable* children[101];
    unsigned char reserved[36];
    unsigned count;
    void Remove(unsigned first, unsigned last);
};
typedef SlotTable TreePage;

extern void BSBTreeFile_PageBasics_BSResource_ID_2048_ShiftRight(TreePage*, unsigned first, unsigned last);
extern void BSBTreeFile_PageBasics_BSResource_ID_2048_MoveToNode(TreePage*, unsigned dest, const TreePage*, unsigned first, unsigned count);

enum ChangedSibling { NoSibling, LeftSibling, RightSibling };

TreePage* BSBTreeFile_PageBasics_BSResource_ID_2048_Underflow(TreePage* apLeft, TreePage* apRight, TreePage* apNode, unsigned auiDelPos,
                        TreePage* apParent, unsigned auiParentPos, ChangedSibling& aruiDirtyMask)
{
    unsigned leftCount = apLeft ? apLeft->count : 0;
    unsigned rightCount = apRight ? apRight->count : 0;
    unsigned count = apNode->count;
    unsigned index = auiDelPos - 1;
    TreePage* retired = 0;
    if (rightCount > 50) {
        unsigned last = rightCount - 1;
        unsigned tail = count - index - 1;
        if (tail) {
            unsigned keyBytes = tail * unsigned(sizeof(TreeKey));
            unsigned childBytes = tail * unsigned(sizeof(TreePage*));
            memmove_s(apNode->keys + index, keyBytes, apNode->keys + index + 1, keyBytes);
            memmove_s(apNode->children + index + 1, childBytes, apNode->children + index + 2, childBytes);
        }
        (apNode->keys + count)[-1].copyFrom(apParent->keys[auiParentPos]);
        apNode->children[count] = apRight->children[0];
        apParent->keys[auiParentPos].copyFrom(apRight->keys[0]);
        apRight->children[0] = apRight->children[1];
        apRight->Remove(0, last);
        apRight->count = last;
        aruiDirtyMask = RightSibling;
    } else if (leftCount > 50) {
        unsigned last = leftCount - 1;
        unsigned separator = auiParentPos - 1;
        BSBTreeFile_PageBasics_BSResource_ID_2048_ShiftRight(apNode, 0, index);
        apNode->children[1] = apNode->children[0];
        apNode->keys[0].copyFrom(apParent->keys[separator]);
        apNode->children[0] = apLeft->children[leftCount];
        apParent->keys[separator].copyFrom(apLeft->keys[last]);
        apLeft->count = last;
        aruiDirtyMask = LeftSibling;
    } else if (rightCount) {
        apNode->Remove(index, count - 1);
        (apNode->keys + count)[-1].copyFrom(apParent->keys[auiParentPos]);
        apNode->children[count] = apRight->children[0];
        BSBTreeFile_PageBasics_BSResource_ID_2048_MoveToNode(apNode, count, apRight, 0, rightCount);
        apNode->count = count + rightCount;
        retired = apRight;
    } else if (leftCount) {
        unsigned dest = leftCount + 1;
        apLeft->keys[leftCount].copyFrom((apParent->keys + auiParentPos)[-1]);
        apLeft->children[dest] = apNode->children[0];
        BSBTreeFile_PageBasics_BSResource_ID_2048_MoveToNode(apLeft, dest, apNode, 0, index);
        BSBTreeFile_PageBasics_BSResource_ID_2048_MoveToNode(apLeft, dest + index, apNode, auiDelPos, count - auiDelPos);
        apLeft->count = leftCount + count;
        aruiDirtyMask = LeftSibling;
        retired = apNode;
    }
    return retired;
}
}   // namespace ns_BSBTreeFile_PageBasics_BSResource_ID_2048_Underflow

// @f4 0x141cefd20  bssystem/BSTBTreeFile.h:643
namespace ns_BSBTreeFile_PageBasics_BSTextureArray_Info_2048_Underflow {
struct ArchiveKey16 {
    unsigned file;
    unsigned extension;
    unsigned directory;
    unsigned entry;
    void copyFrom(const ArchiveKey16& source) {
        memcpy_s(this, sizeof(*this), &source, sizeof(source));
    }
};

struct ArchiveIndexPage84 {
    ArchiveKey16 keys[84];
    ArchiveIndexPage84* children[85];
    unsigned char reserved[20];
    unsigned count;
};
typedef ArchiveIndexPage84 TreePage;

extern void BSBTreeFile_PageBasics_BSTextureArray_Info_2048_ShiftLeft(TreePage*, unsigned first, unsigned last);
extern void BSBTreeFile_PageBasics_BSTextureArray_Info_2048_ShiftRight(TreePage*, unsigned first, unsigned last);
extern void BSBTreeFile_PageBasics_BSTextureArray_Info_2048_MoveToNode(TreePage*, unsigned dest, const TreePage*, unsigned first, unsigned count);

enum ChangedSibling { NoSibling, LeftSibling, RightSibling };

TreePage* BSBTreeFile_PageBasics_BSTextureArray_Info_2048_Underflow(TreePage* apLeft, TreePage* apRight, TreePage* apNode, unsigned auiDelPos,
                        TreePage* apParent, unsigned auiParentPos, ChangedSibling& aruiDirtyMask)
{
    unsigned leftCount = apLeft ? apLeft->count : 0;
    unsigned rightCount = apRight ? apRight->count : 0;
    unsigned count = apNode->count;
    unsigned index = auiDelPos - 1;
    TreePage* retired = 0;
    if (rightCount > 42) {
        unsigned last = rightCount - 1;
        unsigned tail = count - index - 1;
        if (tail) {
            unsigned keyBytes = tail * unsigned(sizeof(ArchiveKey16));
            unsigned childBytes = tail * unsigned(sizeof(TreePage*));
            memmove_s(apNode->keys + index, keyBytes, apNode->keys + index + 1, keyBytes);
            memmove_s(apNode->children + index + 1, childBytes, apNode->children + index + 2, childBytes);
        }
        (apNode->keys + count)[-1].copyFrom(apParent->keys[auiParentPos]);
        apNode->children[count] = apRight->children[0];
        apParent->keys[auiParentPos].copyFrom(apRight->keys[0]);
        apRight->children[0] = apRight->children[1];
        BSBTreeFile_PageBasics_BSTextureArray_Info_2048_ShiftLeft(apRight, 0, last);
        apRight->count = last;
        aruiDirtyMask = RightSibling;
    } else if (leftCount > 42) {
        unsigned last = leftCount - 1;
        unsigned separator = auiParentPos - 1;
        BSBTreeFile_PageBasics_BSTextureArray_Info_2048_ShiftRight(apNode, 0, index);
        apNode->children[1] = apNode->children[0];
        apNode->keys[0].copyFrom(apParent->keys[separator]);
        apNode->children[0] = apLeft->children[leftCount];
        apParent->keys[separator].copyFrom(apLeft->keys[last]);
        apLeft->count = last;
        aruiDirtyMask = LeftSibling;
    } else if (rightCount) {
        BSBTreeFile_PageBasics_BSTextureArray_Info_2048_ShiftLeft(apNode, index, count - 1);
        (apNode->keys + count)[-1].copyFrom(apParent->keys[auiParentPos]);
        apNode->children[count] = apRight->children[0];
        BSBTreeFile_PageBasics_BSTextureArray_Info_2048_MoveToNode(apNode, count, apRight, 0, rightCount);
        apNode->count = count + rightCount;
        retired = apRight;
    } else if (leftCount) {
        unsigned dest = leftCount + 1;
        apLeft->keys[leftCount].copyFrom((apParent->keys + auiParentPos)[-1]);
        apLeft->children[dest] = apNode->children[0];
        BSBTreeFile_PageBasics_BSTextureArray_Info_2048_MoveToNode(apLeft, dest, apNode, 0, index);
        BSBTreeFile_PageBasics_BSTextureArray_Info_2048_MoveToNode(apLeft, dest + index, apNode, auiDelPos, count - auiDelPos);
        apLeft->count = leftCount + count;
        aruiDirtyMask = LeftSibling;
        retired = apNode;
    }
    return retired;
}
}   // namespace ns_BSBTreeFile_PageBasics_BSTextureArray_Info_2048_Underflow

// @f4 0x141cf0030  bsmain/BSTextureArray.cpp:716
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_BSTextureArray_MasterTexture_UpdateMapping {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
struct TextureNode {
  TextureNode *prev, *next;
  unsigned references, index, state;
};
struct NodeList {
  TextureNode *head;
  TextureNode *pop() {
    TextureNode *n = head;
    if (n) {
      TextureNode *next = n->next;
      if (next == n)
        head = 0;
      else {
        head = next;
        next->prev = n->prev;
        n->prev->next = next;
      }
      n->references = 0;
      n->next = 0;
      n->prev = 0;
      n->state = 1;
    }
    return n;
  }
};
struct TextureSlot {
  char textureInfo[16];
  TextureNode *node;
  unsigned priority, flags;
};
struct TextureIndices : BSTArrayHeapAllocator, BSTArrayBase {
  unsigned &operator[](unsigned i) { return static_cast<unsigned *>(QBuffer())[i]; }
};
struct SlotArray : BSTArrayHeapAllocator, BSTArrayBase {
  TextureSlot &operator[](unsigned i) { return static_cast<TextureSlot *>(QBuffer())[i]; }
};
extern void BSReadWriteLock_LockForWrite(BSReadWriteLock *);
extern void BSReadWriteLock_UnlockWrite(BSReadWriteLock *);
struct WriteGuard {
  BSReadWriteLock *ptr;
  WriteGuard(BSReadWriteLock &mutex) : ptr(&mutex) { BSReadWriteLock_LockForWrite(ptr); }
  void unlock() {
    if (ptr)
      BSReadWriteLock_UnlockWrite(ptr);
  }
};
struct BSTextureArray {
  struct MasterTexture;
};
typedef BSTextureArray::MasterTexture MasterTexture;
struct TextureOrder {
  MasterTexture *owner;
};
extern unsigned ArrayPartitionRecursive_lambda_b179ea54(TextureIndices *, const TextureOrder &, unsigned,
                              unsigned);
extern void ArrayQuickSortRecursive_lambda_b179ea54(TextureIndices *, const TextureOrder &, unsigned,
                          unsigned);
extern void BSTextureArray_MasterTexture_AddDataToPhysicalEntry(MasterTexture *, TextureSlot *, TextureNode *);
extern TextureNode *BSTextureArray_MasterTexture_GetFromLRU(MasterTexture *, unsigned);
struct BSTextureArray::MasterTexture {
  struct Methods {
    void *preceding[45];
    void (*discard)(MasterTexture *, unsigned, unsigned);
  } *methods;
  char renderer[0x120];
  SlotArray slots;
  TextureIndices pending;
  char poolState[0x20];
  NodeList freeList;
  TextureNode *active;
  char listState[8];
  BSReadWriteLock lock;
  unsigned maxNodes, allocations;
  bool dirty;
  void UpdateMapping();
  static void sortRange(TextureIndices &list, const TextureOrder &order,
                        unsigned first, unsigned last) {
    if (first < last) {
      unsigned mid = ArrayPartitionRecursive_lambda_b179ea54(&list, order, first, last);
      if (mid > first)
        ArrayQuickSortRecursive_lambda_b179ea54(&list, order, first, mid - 1);
      if (mid < list.size - 1)
        ArrayQuickSortRecursive_lambda_b179ea54(&list, order, mid + 1, last);
    }
  }
  void unlink(TextureNode *n) {
    TextureNode *next = n->next;
    if (!next)
      return;
    if (next == n)
      active = 0;
    else {
      if (active == n)
        active = next;
      next->prev = n->prev;
      n->prev->next = next;
    }
    n->next = 0;
    n->prev = 0;
  }
  TextureNode *takeFree() {
    TextureNode *n = freeList.pop();
    if (n)
      ++allocations;
    return n;
  }
  void attach(unsigned index, TextureNode *n) {
    n->index = index;
    n->references = 0;
    n->state = 0;
    slots[index].node = n;
    BSTextureArray_MasterTexture_AddDataToPhysicalEntry(this, &slots[index], n);
  }
  void append(TextureNode *n) {
    if (active) {
      n->next = active;
      n->prev = active->prev;
      active->prev->next = n;
      active->prev = n;
    } else {
      n->next = n;
      n->prev = n;
      active = n;
    }
  }
};

// src: PC_PDB_2019 0x141cf0030
void MasterTexture::UpdateMapping() {
  WriteGuard guard(lock);
  if (pending.size) {
    TextureIndices &list = pending;
    TextureOrder order = {this};
    if (list.size > 1)
      sortRange(list, order, 0, list.size - 1);
    unsigned total = pending.size;
    unsigned i = 0;
    bool exhausted = false;
    while (!exhausted && i < total) {
      unsigned index = list[i];
      TextureNode *n = slots[index].node;
      if (n)
        unlink(n);
      else if ((n = takeFree()) != 0)
        attach(index, n);
      else
        exhausted = true;
      ++i;
    }
    for (; i < total && active; ++i) {
      unsigned index = list[i];
      TextureNode *n = slots[index].node;
      if (n)
        unlink(n);
      else if ((n = BSTextureArray_MasterTexture_GetFromLRU(this, slots[index].priority &
                                               0x7fffffff)) != 0)
        attach(index, n);
    }
    while (total) {
      unsigned index = list[--total];
      TextureSlot &slot = slots[index];
      if (slot.node) {
        if (!slot.node->references) {
          unlink(slot.node);
          append(slot.node);
        }
      } else
        methods->discard(this, index, 2);
      slot.priority = 0x7fffffff;
    }
    if (list.data)
      list.size = 0;
  }
  dirty = false;
  guard.unlock();
}
}   // namespace ns_BSTextureArray_MasterTexture_UpdateMapping
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x141cf04d0  bsmain/BSTextureArray.cpp:651
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSTextureArray_MasterTexture_UpdateVirtualPriority {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS


// holds a write lock for a scope
class BSAutoWriteLock
{
public:
    explicit BSAutoWriteLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock()
    {
        if (pLock)
            pLock->UnlockWrite();
    }

    BSReadWriteLock* pLock;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(QBuffer())[auiIndex]; }

    void Add(const T& arItem)
    {
        uint32_t uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), QAllocSize(), sizeof(T));
        if (uiIndex != (uint32_t)-1)
        {
            T* pItem = static_cast<T*>(QBuffer()) + uiIndex;
            if (pItem)
                new (pItem) T(arItem);
        }
    }
};

namespace BSBTreeFile
{
    // a B+ tree over pages (layout only)
    template <class Pager, class PageType, uint32_t Order>
    class BPTree
    {
    public:
        // a position in the tree (layout only)
        struct Cursor
        {
            uint64_t uiPage00, uiPage08, uiPage10, uiPage18, uiPage20, uiPage28, uiPage30;
            uint64_t uiPage38, uiPage40, uiPage48, uiPage58, uiPage60, uiPage68, uiPage70;
            uint32_t uiPos70, uiPos74, uiPos78, uiPos7c, uiPos80, uiPos84, uiPos88;
            uint32_t uiDepth;
        };

        Pager* pFPol;               // +0x00
        void* pRoot;                // +0x08
        uint64_t uiRootPageIndex;   // +0x10
        uint32_t uiActive;          // +0x18
        uint32_t uiDepth;           // +0x1c
    };

    template <class Entry, class Key, uint32_t PageSize>
    struct PGFSEDL;
}

namespace BSResource
{
    struct ID;
}

namespace BSTextureArray
{
    struct Info
    {
        uint32_t uiWidth;       // +0x00
        uint32_t uiHeight;      // +0x04
        uint32_t uiFormat;      // +0x08
        uint32_t uiUserKey;     // +0x0c
    };

    // pages the tree in and out (layout only)
    class PagerType
    {
    public:
        void* pFile;
    };

    // a texture of the array (layout only)
    class Texture
    {
    public:
        virtual ~Texture();

        uint64_t uiUnk08;
        uint64_t uiUnk10;
        uint64_t uiUnk18;
        uint64_t uiUnk20;
        uint64_t uiUnk28;
        uint64_t uiUnk30;
        uint64_t uiUnk38;
        uint64_t uiUnk40;
        uint64_t uiUnk48;
        uint64_t uiUnk50;
        uint64_t uiUnk58;
    };

    class MasterTexture;

    class MasterTextureDB
    {
    public:
        void AddToPendingMappings(MasterTexture* apTexture);
    };

    class MasterTexture : public Texture
    {
    public:
        struct IDToVirtualEntry;

        // where one virtual texture lives (layout only)
        struct VirtualToPhysicalEntry
        {
            uint64_t uiUnk00;
            uint64_t uiUnk08;
            uint64_t uiUnk10;
            uint32_t uiPriority;    // +0x18 (high bit: queued)
            uint32_t uiUnk1C;
        };

        struct PhysicalEntry;

        virtual void UpdateVirtualPriority(uint32_t auiPriority, const uint32_t* apIndexArray, uint32_t auiCount);

        typedef BSBTreeFile::BPTree<PagerType, BSBTreeFile::PGFSEDL<IDToVirtualEntry, BSResource::ID, 2048>, 7> IDToVirtualTreeType;

        IDToVirtualTreeType::Cursor Cursor;                                         // +0x60
        Info CreationInfo;                                                          // +0xf0
        PagerType Pg;                                                               // +0x100
        IDToVirtualTreeType IDToVirtualTree;                                        // +0x108
        BSTArray<VirtualToPhysicalEntry, BSTArrayHeapAllocator> VirtualToPhysicalA; // +0x128
        BSTArray<uint32_t, BSTArrayHeapAllocator> VirtualPriorizedA;                // +0x140
        BSTArray<uint32_t, BSTArrayHeapAllocator> VirtualAvailableA;                // +0x158
        PhysicalEntry* PhysicalEntryA;                                              // +0x170
        PhysicalEntry* pFree;                                                       // +0x178
        PhysicalEntry* pLRU;                                                        // +0x180
        MasterTexture* pNext;                                                       // +0x188
        BSReadWriteLock Lock;                                                       // +0x190
        uint32_t uiTotalEntry;                                                      // +0x198
        uint32_t uiUsedSlices;                                                      // +0x19c
        bool bMappingPending;                                                       // +0x1a0
    };
}

// the texture database singleton (MasterTextureDB::pinstanceS)
extern BSTextureArray::MasterTextureDB* BSTSingletonSDMBase_pinstanceS_BSTextureArray;

// src: PC_PDB_2019 0x141cf04d0
void BSTextureArray::MasterTexture::UpdateVirtualPriority(uint32_t auiPriority, const uint32_t* apIndexArray, uint32_t auiCount) throw()
{
    if (auiCount)
    {
        bool bWasPending;
        {
            BSAutoWriteLock kLock(&Lock);
            for (uint32_t i = 0; i < auiCount; ++i)
            {
                uint32_t uiIndex = apIndexArray[i];
                VirtualToPhysicalEntry& rEntry = VirtualToPhysicalA[uiIndex];
                if ((rEntry.uiPriority & 0x7fffffff) > auiPriority)
                {
                    if (!(rEntry.uiPriority & 0x80000000))
                        VirtualPriorizedA.Add(uiIndex);
                    rEntry.uiPriority = auiPriority | 0x80000000;
                }
            }
            bWasPending = bMappingPending;
            bMappingPending = true;
        }
        if (!bWasPending)
            BSTSingletonSDMBase_pinstanceS_BSTextureArray->AddToPendingMappings(this);
    }
}
}   // namespace ns_BSTextureArray_MasterTexture_UpdateVirtualPriority
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x142af5470  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTextureArray {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTextureArray();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSTextureArray()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTextureArray);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTextureArray

// @f4 0x142bfeab0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTextureArray {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTextureArray()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTextureArray
