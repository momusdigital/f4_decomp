// Functions of gamebryo/corelibs/nimain/BSLines in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include <math.h>
#include "BSSpinLock.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "types/BSLines.h"

// @f4 0x1429765f0  gamebryo/corelibs/nimain/BSLines.cpp:52
namespace ns_BSLines_CopyMembers {
uint64_t BSGeometry_CopyMembers();
uint64_t BSGeometry_SetRendererData(uint64_t, uint64_t);
class DispatchInterface1429765f0_47 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual void ReservedSlot20() = 0;
    virtual void ReservedSlot21() = 0;
    virtual uint64_t IncRefLines(uint64_t) = 0;
};
class IRendererResourceManager {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual void ReservedSlot20() = 0;
    virtual void ReservedSlot21() = 0;
    virtual void ReservedSlot22() = 0;
    virtual uint64_t DecRefLines(uint64_t) = 0;
};

extern uint64_t IRendererResourceManager_pInstance;

uint32_t BSLines_CopyMembers(BSLines* self, BSLines* pkDest)
{
    BSGeometry_CopyMembers();
    const uint64_t value211 = reinterpret_cast<uint64_t>(pkDest->pRendererData);
    if (!(value211 == 0)) {
        const uint64_t value331 = IRendererResourceManager_pInstance;
        const uint64_t value401 = *reinterpret_cast<const uint64_t*>(value331);
        reinterpret_cast<IRendererResourceManager*>(value331)->DecRefLines(value211);
    }
    const uint64_t value491 = reinterpret_cast<uint64_t>(self->pRendererData);
    if (!(value491 == 0)) {
        const uint64_t value611 = IRendererResourceManager_pInstance;
        const uint64_t value681 = *reinterpret_cast<const uint64_t*>(value611);
        reinterpret_cast<DispatchInterface1429765f0_47*>(value611)->IncRefLines(value491);
    }
    const uint64_t value771 = reinterpret_cast<uint64_t>(self->pRendererData);
    BSGeometry_SetRendererData(reinterpret_cast<uint64_t>(pkDest), value771);
    const uint16_t value921 = self->usLineCount;
    pkDest->usLineCount = static_cast<uint16_t>(static_cast<uint32_t>(value921));
    const uint16_t value1061 = self->usVertexCount;
    pkDest->usVertexCount = static_cast<uint16_t>(static_cast<uint32_t>(value1061));
    return static_cast<uint32_t>(value1061);
}
}   // namespace ns_BSLines_CopyMembers

// @f4 0x142976680  gamebryo/corelibs/nimain/BSLines.cpp:29
namespace ns_BSLines_ctor_uint64 {
class BSGeometry
{
public:
    virtual ~BSGeometry();

protected:
    BSGeometry(void* apRendererData, unsigned __int64 auiVertexDesc);

public:
    char geometryState[0x150];
    unsigned char ucType;
};

class BSLines : public BSGeometry
{
public:
    BSLines(void* apRendererData, unsigned __int64 auiVertexDesc, unsigned int auiVertexCount, unsigned int auiLineCount);
    virtual ~BSLines();

    unsigned short usLineCount;
    unsigned short usVertexCount;
};

// src: PC_PDB_2019 0x142976680
BSLines::BSLines(void* apRendererData, unsigned __int64 auiVertexDesc, unsigned int auiVertexCount, unsigned int auiLineCount)
    : BSGeometry(apRendererData, auiVertexDesc),
      usLineCount((unsigned short)auiLineCount),
      usVertexCount((unsigned short)auiVertexCount)
{
    ucType = 12;
}
}   // namespace ns_BSLines_ctor_uint64

// @f4 0x1429766d0  gamebryo/corelibs/nimain/BSLines.cpp:36
namespace ns_BSLines_ctor {
// src: RTTI and the vftable ??_7BSLines@@6B@ in the executable identify this as
// the default constructor of BSLines, built on the engine's shared base helper.
class BSLines;

extern "C" void* BSGeometry_ctor(const void* obj);

struct BaseHelper {
    BaseHelper(void* self);
};

// The leading bytes hold the vftable pointer; declared member offsets therefore
// run eight bytes behind their positions in the complete object.
class BSLines : public BaseHelper {
public:
    BSLines();
    virtual void Unk00();

    char pad0[0x150];
    uint8_t state;          // 0x158
    char pad1[7];
    uint32_t count;         // 0x160
};

inline BaseHelper::BaseHelper(void* self)
{
    BSGeometry_ctor(self);
}

BSLines::BSLines() : BaseHelper(this)
{
    state = 0xc;
    memset(&count, 0, sizeof(count));
}
}   // namespace ns_BSLines_ctor

// @f4 0x142976710  gamebryo/corelibs/nimain/BSLines.cpp:41
namespace ns_BSLines_dtor {
extern "C" void* BSLines_vftable;
extern "C" void* IRendererResourceManager_pInstance;
extern "C" void BSGeometry_SetRendererData(void* self, void* ptr);
extern "C" void BSGeometry_dtor(void* self);

extern "C" void BSLines_dtor(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    void* ptr = *reinterpret_cast<void**>(p + 0x148);
    *reinterpret_cast<void**>(p) = &BSLines_vftable;
    if (ptr != nullptr) {
        void* mgr = IRendererResourceManager_pInstance;
        void** vtable = *reinterpret_cast<void***>(mgr);
        typedef void (*FreeFunc)(void*, void*);
        FreeFunc func = reinterpret_cast<FreeFunc>(vtable[0x17]);
        func(mgr, ptr);
        BSGeometry_SetRendererData(self, nullptr);
    }
    BSGeometry_dtor(self);
}
}   // namespace ns_BSLines_dtor

// @f4 0x142976760
namespace ns_BSLines_scalar_deleting_dtor {
struct BSLines;
struct IRendererResourceManager;

struct BSLines
{
    void* m0; // +0x0
    uint8_t pad8[0x140];
    void* pRendererData; // +0x148
};

struct IRendererResourceManager
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void CreateTriShapeRendererData();
    virtual void CreateSubIndexTriShape();
    virtual void IncRefTriShape();
    virtual void DecRefTriShape();
    virtual void vf8();
    virtual void vf9();
    virtual void IncRefDynamicTriShape();
    virtual void DecRefDynamicTriShape();
    virtual void ConvertBSTriShapeToBSDynamicTriShape();
    virtual void ApplyMaterials();
    virtual void SetTriShapeStreamDynamicFlags();
    virtual void CreateParticleShape();
    virtual void IncRefParticleShape();
    virtual void DecRefParticleShape();
    virtual void CreateLineShape();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void IncRefLines();
    virtual void* DecRefLines(void*);
};

extern IRendererResourceManager* IRendererResourceManager_pInstance;
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char BSLines_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, BSLines*, unsigned char);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSGeometry_dtor(BSLines*);
void* BSGeometry_SetRendererData(BSLines*, int);

BSLines* BSLines_scalar_deleting_dtor(BSLines* apArg1, int apArg2)
{
    void* value = apArg1->pRendererData;
    apArg1->m0 = BSLines_vftable;
    if (value != 0)
    {
        IRendererResourceManager_pInstance->DecRefLines(value);
        BSGeometry_SetRendererData(apArg1, 0);
    }
    BSGeometry_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 1);
    }
    return apArg1;
}
}   // namespace ns_BSLines_scalar_deleting_dtor

// @f4 0x1429767f0  gamebryo/corelibs/nimain/BSLines.h:25
namespace ns_BSLines_GetRTTI {
struct NiRTTI;
extern const NiRTTI BSLines_ms_RTTI;

class BSLines {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSLines::GetRTTI() const
{
    return &BSLines_ms_RTTI;
}
}   // namespace ns_BSLines_GetRTTI

// @f4 0x142976800  gamebryo/corelibs/nimain/BSLines.h:37
class BSLines;

BSLines* BSLines_IsLinesGeom(BSLines* self)
{
    return self;
}

// @f4 0x142b51470  gamebryo/corelibs/nimain/BSLines.cpp:21
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSLines_ms_RTTI;
extern TypeInfo BSGeometry_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSLines type by name.  src: STRING "BSLines"
void init_BSLines_ms_RTTI()
{
    NiRTTI_ctor(&BSLines_ms_RTTI, "BSLines", &BSGeometry_ms_RTTI);
}
