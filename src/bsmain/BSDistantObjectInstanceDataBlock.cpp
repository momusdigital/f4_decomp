// Functions of bsmain/BSDistantObjectInstanceDataBlock in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdint.h>
#include "MemoryManager.h"
#include <string.h>
#include <type_traits>
#include "Setting.h"
#include <stdlib.h>
#include "fields/BSDistantObjectInstanceDataBlock.h"
#include "types/NiCloningProcess.h"

// @f4 0x141d025e0  bsmain/BSDistantObjectInstanceDataBlock.cpp:15
namespace ns_BSDistantObjectInstanceDataBlock_ctor_uint {
// src: PC_PDB_2019 0x141d025e0 (declaration types; members are read and written at byte offsets)

extern uint8_t BSDistantObjectInstanceDataBlock_vftable[];
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t MemoryManager_Instance_uiinitFence[];
uint8_t* MemoryManager_Allocate(uint8_t*, uint64_t, uint32_t, bool);
uint8_t* NiObject_ctor(uint8_t*);
void MemoryManager_UpdateInitState(uint8_t*, uint8_t*);

struct Slot32 {
    uint8_t b[32];
    static void* operator new[](size_t sz)
    {
        if (*(uint32_t*)MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sz, 0, false);
    }
};

struct Slot4 {
    uint8_t b[4];
    static void* operator new[](size_t sz)
    {
        if (*(uint32_t*)MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sz, 0, false);
    }
};

uint64_t BSDistantObjectInstanceDataBlock_ctor_uint(uint64_t self, uint32_t auiObject, uint32_t auiInstanceCount)
{
    uint8_t* r0;
    uint8_t* r1;
    NiObject_ctor((uint8_t*)self);
    *(uint32_t*)((uint8_t*)(uint8_t*)self + 0x24) = auiObject;
    *(uint64_t*)((uint8_t*)(uint8_t*)self) = (uint64_t)BSDistantObjectInstanceDataBlock_vftable;
    *(uint32_t*)((uint8_t*)(uint8_t*)self + 0x20) = auiInstanceCount;
    r0 = (uint8_t*)new Slot32[auiInstanceCount];
    *(uint64_t*)((uint8_t*)(uint8_t*)self + 0x10) = (uint64_t)r0;
    r1 = (uint8_t*)new Slot4[auiInstanceCount];
    *(uint64_t*)((uint8_t*)(uint8_t*)self + 0x18) = (uint64_t)r1;
    return self;
}
}   // namespace ns_BSDistantObjectInstanceDataBlock_ctor_uint

// @f4 0x141d026c0  bsmain/BSDistantObjectInstanceDataBlock.cpp:23
namespace ns_BSDistantObjectInstanceDataBlock_ctor {
struct BSDistantObjectInstanceDataBlock
{
	void** pVtable;
	char pad08[0x8];
	unsigned __int64 pData;
	unsigned __int64 pIDs;
	unsigned __int64 u20;
};
extern void* BSDistantObjectInstanceDataBlock_vftable[];
void NiObject_ctor(BSDistantObjectInstanceDataBlock* apThis);

BSDistantObjectInstanceDataBlock* BSDistantObjectInstanceDataBlock_ctor(BSDistantObjectInstanceDataBlock* apThis)
{
	NiObject_ctor(apThis);
	apThis->pVtable = BSDistantObjectInstanceDataBlock_vftable;
	apThis->pData = 0;
	apThis->pIDs = 0;
	apThis->u20 = 0;
	return apThis;
}
}   // namespace ns_BSDistantObjectInstanceDataBlock_ctor

// @f4 0x141d027a0  bsmain/BSDistantObjectInstanceDataBlock.cpp:33
namespace ns_BSDistantObjectInstanceDataBlock_SetInstance {
struct Instance
{
    std::aligned_storage<32, 8>::type payload;
};

struct BSDistantObjectInstanceDataBlock
{
    void* allocator;
    uint32_t m_uiRefCount;
    uint32_t capacity;
    Instance* pData;
    uint32_t* pIDs;

    void BSDistantObjectInstanceDataBlock_SetInstance(uint32_t index, const Instance& record, uint32_t identifier);
};

void BSDistantObjectInstanceDataBlock::BSDistantObjectInstanceDataBlock_SetInstance(uint32_t auiIndex, const Instance& aData, uint32_t auiID)
{
    memcpy_s(&pData[auiIndex], sizeof(Instance), &aData, sizeof(Instance));
    pIDs[auiIndex] = auiID;
}
}   // namespace ns_BSDistantObjectInstanceDataBlock_SetInstance

// @f4 0x141d027f0  bsmain/BSDistantObjectInstanceDataBlock.cpp:86
namespace ns_BSDistantObjectInstanceDataBlock_CreateClone {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

class DistantBlockBase_NiObject_ctor
{
public:
    DistantBlockBase_NiObject_ctor() throw();
    virtual ~DistantBlockBase_NiObject_ctor();

    char pad08[0x10 - 0x8];
};

class BSDistantObjectInstanceDataBlock : public DistantBlockBase_NiObject_ctor
{
public:
    BSDistantObjectInstanceDataBlock() throw() : a(0), b(0), c(0) {}
    virtual ~BSDistantObjectInstanceDataBlock();

    void* a;
    void* b;
    void* c;
};

class Owner
{
public:
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15();
    virtual void Slot16(); virtual void Slot17(); virtual void Slot18(); virtual void Slot19();
    virtual void Slot20(); virtual void Slot21(); virtual void Slot22(); virtual void Slot23();
    virtual void Slot24(); virtual void Slot25();
    virtual BSDistantObjectInstanceDataBlock* BSDistantObjectInstanceDataBlock_CreateClone(void* arg);
};

void BSDistantObjectInstanceDataBlock_CopyMembers(Owner* self, BSDistantObjectInstanceDataBlock* block, void* arg) throw();

BSDistantObjectInstanceDataBlock* Owner::BSDistantObjectInstanceDataBlock_CreateClone(void* kCloning)
{
    ScopedMemoryContext scope(0x3b);
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(0x28, 0, false);
    BSDistantObjectInstanceDataBlock* block = memory ? new (memory) BSDistantObjectInstanceDataBlock() : 0;
    BSDistantObjectInstanceDataBlock_CopyMembers(this, block, kCloning);
    return block;
}
}   // namespace ns_BSDistantObjectInstanceDataBlock_CreateClone

// @f4 0x141d028d0  bsmain/BSDistantObjectInstanceDataBlock.cpp:75
namespace ns_BSDistantObjectInstanceDataBlock_CopyMembers {
// src: PC_PDB_2019 0x141d028d0

extern "C" {
    extern char MemoryManager_Instance_cbuffer[];
    extern unsigned int MemoryManager_Instance_uiinitFence;
}


class NiObject {
public:
    virtual ~NiObject();
    char pad0[8];
    void CopyMembers(NiObject* pkDest, NiCloningProcess& kCloning);
};

class BSDistantObjectInstanceDataBlock : public NiObject {
public:
    void* pData;
    unsigned int* pIDs;
    unsigned int uiInstanceCount;
    unsigned int uiObject;
    void CopyMembers(BSDistantObjectInstanceDataBlock* pkDest, NiCloningProcess& kCloning);
};

class MemoryManager {
public:
    void* Allocate(size_t uiSize, unsigned int uiAlignment, bool bDebug);
    void Deallocate(void* pMemory, bool bAligned);
protected:
    static void UpdateInitState(char*, unsigned int*);
    friend void BSDistantObjectInstanceDataBlock::CopyMembers(
        BSDistantObjectInstanceDataBlock*, NiCloningProcess&);
};

extern "C" void MemoryManager_UpdateInitState(char*, unsigned int*);

struct Instance {
    char pad[0x20];
    static void* operator new[](size_t n)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return ((MemoryManager*)MemoryManager_Instance_cbuffer)->Allocate(n, 0, false);
    }
};

struct InstanceID {
    unsigned int value;
    static void* operator new[](size_t n)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return ((MemoryManager*)MemoryManager_Instance_cbuffer)->Allocate(n, 0, false);
    }
};

void BSDistantObjectInstanceDataBlock::CopyMembers(
    BSDistantObjectInstanceDataBlock* pkDest, NiCloningProcess& kCloning)
{
    NiObject::CopyMembers(pkDest, kCloning);

    void* pData = pkDest->pData;
    if (pData) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager::UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ((MemoryManager*)MemoryManager_Instance_cbuffer)->Deallocate(pData, false);
    }

    pkDest->pData = new Instance[uiInstanceCount];
    pkDest->pIDs = (unsigned int*)new InstanceID[uiInstanceCount];
    pkDest->uiInstanceCount = uiInstanceCount;
    pkDest->uiObject = uiObject;
}
}   // namespace ns_BSDistantObjectInstanceDataBlock_CopyMembers

// @f4 0x141d029f0  bsmain/BSDistantObjectInstanceDataBlock.cpp:48
namespace ns_BSDistantObjectInstanceDataBlock_LoadBinary {
// src: PC_PDB_2019 0x141d029f0 (declaration types; members are read and written at byte offsets)

extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t MemoryManager_Instance_uiinitFence[];
uint8_t* MemoryManager_Allocate(uint8_t*, uint64_t, uint32_t, bool);
void MemoryManager_UpdateInitState(uint8_t*, uint8_t*);
void NiObject_LoadBinary();

struct Slot32 {
    uint8_t b[32];
    static void* operator new[](size_t sz)
    {
        if (*(uint32_t*)MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sz, 0, false);
    }
};

struct Slot4 {
    uint8_t b[4];
    static void* operator new[](size_t sz)
    {
        if (*(uint32_t*)MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sz, 0, false);
    }
};

void BSDistantObjectInstanceDataBlock_LoadBinary(uint8_t* self, uint8_t* kStream)
{
    uint64_t t0;
    uint64_t t1;
    uint64_t r2;
    uint64_t t3;
    uint64_t t4;
    uint64_t r5;
    uint32_t t6;
    uint8_t* r7;
    uint32_t t8;
    uint64_t t9;
    uint64_t t10;
    uint64_t r11;
    uint32_t t12;
    uint8_t* r13;
    uint32_t t14;
    uint64_t t15;
    uint64_t t16;
    uint64_t r17;
    NiObject_LoadBinary();
    t0 = *(uint64_t*)(kStream + 0x398);
    t1 = *(uint64_t*)((uint8_t*)(uint8_t*)t0);
    r2 = ((uint64_t (*)(uint64_t, uint8_t*, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)t1 + 0x28))(t0, (self + 0x24), 4);
    *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x8) = (*(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x8) + r2);
    t3 = *(uint64_t*)(kStream + 0x398);
    t4 = *(uint64_t*)((uint8_t*)(uint8_t*)t3);
    r5 = ((uint64_t (*)(uint64_t, uint8_t*, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)t4 + 0x28))(t3, (self + 0x20), 4);
    *(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x8) = (*(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x8) + r5);
    t6 = ((fields::BSDistantObjectInstanceDataBlock *)self)->uiInstanceCount;
    r7 = (uint8_t*)new Slot32[t6];
    t8 = ((fields::BSDistantObjectInstanceDataBlock *)self)->uiInstanceCount;
    *(uint64_t *)&((fields::BSDistantObjectInstanceDataBlock *)self)->pData = (uint64_t)r7;
    t9 = *(uint64_t*)(kStream + 0x398);
    t10 = *(uint64_t*)((uint8_t*)(uint8_t*)t9);
    r11 = ((uint64_t (*)(uint64_t, uint8_t*, uint64_t))*(uint8_t**)((uint8_t*)(uint8_t*)t10 + 0x28))(t9, r7, ((uint64_t)t8 << (uint8_t)0x5));
    *(uint64_t*)((uint8_t*)(uint8_t*)t9 + 0x8) = (*(uint64_t*)((uint8_t*)(uint8_t*)t9 + 0x8) + r11);
    t12 = ((fields::BSDistantObjectInstanceDataBlock *)self)->uiInstanceCount;
    r13 = (uint8_t*)new Slot4[t12];
    t14 = ((fields::BSDistantObjectInstanceDataBlock *)self)->uiInstanceCount;
    *(uint64_t *)&((fields::BSDistantObjectInstanceDataBlock *)self)->pIDs = (uint64_t)r13;
    t15 = *(uint64_t*)(kStream + 0x398);
    t16 = *(uint64_t*)((uint8_t*)(uint8_t*)t15);
    r17 = ((uint64_t (*)(uint64_t, uint8_t*, uint64_t))*(uint8_t**)((uint8_t*)(uint8_t*)t16 + 0x28))(t15, r13, ((uint64_t)t14 << (uint8_t)0x2));
    *(uint64_t*)((uint8_t*)(uint8_t*)t15 + 0x8) = (*(uint64_t*)((uint8_t*)(uint8_t*)t15 + 0x8) + r17);
}
}   // namespace ns_BSDistantObjectInstanceDataBlock_LoadBinary

// @f4 0x141d02b50  bsmain/BSDistantObjectInstanceDataBlock.cpp:60
void NiObject_LinkObject();

void BSDistantObjectInstanceDataBlock_LinkObject(void)
{
    NiObject_LinkObject();
    return;
}

// @f4 0x141d02b60  bsmain/BSDistantObjectInstanceDataBlock.cpp:65
void NiObject_RegisterStreamables();

void BSDistantObjectInstanceDataBlock_RegisterStreamables(void)
{
    NiObject_RegisterStreamables();
    return;
}

// @f4 0x141d02b70  bsmain/BSDistantObjectInstanceDataBlock.cpp:39
namespace ns_BSDistantObjectInstanceDataBlock_SaveBinary {
struct Instance {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct BSDistantObjectInstanceDataBlock {
    uint64_t unk00;
    uint64_t unk08;
    Instance* pData;
    uint32_t* pIDs;
    uint32_t uiInstanceCount;
    uint32_t uiObject;
};

class NiBinaryStream {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual void DoRead();
    virtual uint64_t DoWrite(const void* buffer, uint32_t size);

    uint64_t m_uiAbsoluteCurrentPos;
};

struct NiStream {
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
    uint64_t unk128;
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
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t m_kGroups_ExtendedBuffer_Core_Buffer;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t m_pkSearchPath;
    uint64_t unk318;
    uint64_t m_kObjects_m_pBase;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t m_kObjectSizes_m_pBase;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t m_kTopObjects_m_pBase;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t m_kFixedStrings_m_pBase;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t m_pkIstr;
    NiBinaryStream* m_pkOstr;
};

static inline void WriteBytes(NiStream* stream, const void* buffer, uint32_t size)
{
    NiBinaryStream* writer = stream->m_pkOstr;
    writer->m_uiAbsoluteCurrentPos += writer->DoWrite(buffer, size);
}

template <typename T>
static inline void WriteArray(NiStream* stream, BSDistantObjectInstanceDataBlock* record, T* data)
{
    NiBinaryStream* writer = stream->m_pkOstr;
    uint64_t count = record->uiInstanceCount;
    writer->m_uiAbsoluteCurrentPos += writer->DoWrite(data, static_cast<uint32_t>(count * sizeof(T)));
}

void NiObject_SaveBinary(BSDistantObjectInstanceDataBlock* record, NiStream* stream);

// src: PC_PDB_2019 0x141d02b70
void BSDistantObjectInstanceDataBlock_SaveBinary(BSDistantObjectInstanceDataBlock* record, NiStream& kStream)
{
    NiObject_SaveBinary(record, &kStream);
    WriteBytes(&kStream, &record->uiObject, 4);
    WriteBytes(&kStream, &record->uiInstanceCount, 4);
    WriteArray(&kStream, record, record->pData);
    WriteArray(&kStream, record, record->pIDs);
}
}   // namespace ns_BSDistantObjectInstanceDataBlock_SaveBinary

// @f4 0x141d02c30  bsmain/BSDistantObjectInstanceDataBlock.cpp:70
void NiObject_IsEqual();

void BSDistantObjectInstanceDataBlock_IsEqual(void)
{
    NiObject_IsEqual();
    return;
}

// @f4 0x141d02d00  bsmain/BSDistantObjectInstanceDataBlock.cpp:85
// Same code as 0x14019c020 (matched). Original name unknown.
void BSDistantObjectInstanceDataBlock_CreateObject();

void CreateNS_BSDistantObjectInstanceDataBlock_Create(void)
{
    BSDistantObjectInstanceDataBlock_CreateObject();
    return;
}

// @f4 0x141d02d10  gamebryo/corelibs/nisystem/nibinaryloadsave.h:36
class DispatchInterface_13 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint64_t) = 0;
};

uint64_t NiBinaryStreamLoad_BSDistantObjectInstanceDataBlock_Instance(uint64_t is, uint64_t apValue, uint64_t auiNumEls)
{
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface_13*>(is)->Invoke(apValue, (static_cast<uint64_t>(static_cast<uint32_t>(auiNumEls)) << 5));
    *reinterpret_cast<uint64_t*>(is + 0x8) = (*reinterpret_cast<const uint64_t*>(is + 0x8) + callResult1);
    return callResult1;
}

// @f4 0x141d02d30  gamebryo/corelibs/nisystem/nibinaryloadsave.h:92
class DispatchInterface_10 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

uint64_t NiBinaryStreamSave_BSDistantObjectInstanceDataBlock_Instance(uint64_t os, uint64_t pValue, uint64_t uiNumEls)
{
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface_10*>(os)->Invoke(pValue, (static_cast<uint32_t>(uiNumEls) << 5));
    *reinterpret_cast<uint64_t*>(os + 0x8) = (*reinterpret_cast<const uint64_t*>(os + 0x8) + callResult1);
    return callResult1;
}

// @f4 0x141d02d50  gamebryo/corelibs/nimain/NiStream.inl:28
class DispatchInterface_1a {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint64_t) = 0;
};

uint64_t NiStreamLoadBinary_BSDistantObjectInstanceDataBlock_Instance(uint64_t kStream, uint64_t pValue, uint64_t uiNumEls)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(kStream + 0x398);
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface_1a*>(value1)->Invoke(pValue, (static_cast<uint64_t>(static_cast<uint32_t>(uiNumEls)) << 5));
    *reinterpret_cast<uint64_t*>(value1 + 0x8) = (*reinterpret_cast<const uint64_t*>(value1 + 0x8) + callResult1);
    return callResult1;
}

// @f4 0x141d02d80  gamebryo/corelibs/nimain/NiStream.inl:55
class DispatchInterface_17 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

uint64_t NiStreamSaveBinary_BSDistantObjectInstanceDataBlock_Instance(uint64_t arStream, uint64_t apValue, uint64_t auiNumEls)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arStream + 0x3a0);
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface_17*>(value1)->Invoke(apValue, (static_cast<uint32_t>(auiNumEls) << 5));
    *reinterpret_cast<uint64_t*>(value1 + 0x8) = (*reinterpret_cast<const uint64_t*>(value1 + 0x8) + callResult1);
    return callResult1;
}

// @f4 0x141d02db0
namespace ns_BSDistantObjectInstanceDataBlock_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSDistantObjectInstanceDataBlock_dtor(void*, int);

void* BSDistantObjectInstanceDataBlock_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSDistantObjectInstanceDataBlock_dtor(apArg1, apArg2);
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
}   // namespace ns_BSDistantObjectInstanceDataBlock_scalar_deleting_dtor

// @f4 0x141d02e10  bsmain/BSDistantObjectInstanceDataBlock.h:48
class NiRTTI;
class BSDistantObjectInstanceDataBlock;
extern const NiRTTI BSDistantObjectInstanceDataBlock_ms_RTTI;

// src: RTTI identifies the receiver of BSDistantObjectInstanceDataBlock_GetRTTI_2. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* BSDistantObjectInstanceDataBlock_GetRTTI(const BSDistantObjectInstanceDataBlock*)
{
    return &BSDistantObjectInstanceDataBlock_ms_RTTI;
}

// @f4 0x142af5a80  bsmain/BSDistantObjectInstanceDataBlock.cpp:84
namespace ns_init_BSDistantObjectInstanceDataBlock_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSDistantObjectInstanceDataBlock_ms_RTTI;
extern TypeInfo NiObject_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSDistantObjectInstanceDataBlock type by name.  src: STRING "BSDistantObjectInstanceDataBlock"
void init_BSDistantObjectInstanceDataBlock_ms_RTTI()
{
    NiRTTI_ctor(&BSDistantObjectInstanceDataBlock_ms_RTTI, "BSDistantObjectInstanceDataBlock", &NiObject_ms_RTTI);
}
}   // namespace ns_init_BSDistantObjectInstanceDataBlock_ms_RTTI
