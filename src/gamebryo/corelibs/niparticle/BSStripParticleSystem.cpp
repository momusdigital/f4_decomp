// Functions of gamebryo/corelibs/niparticle/BSStripParticleSystem in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <stdint.h>
#include <new>
#include "types/NiRTTI.h"

// @f4 0x141c629b0  gamebryo/corelibs/niparticle/BSStripParticleSystem.cpp:77
void NiParticleSystem_LoadBinary();

void BSStripParticleSystem_LoadBinary(void)
{
    NiParticleSystem_LoadBinary();
    return;
}

// @f4 0x141c629c0  gamebryo/corelibs/niparticle/BSStripParticleSystem.cpp:82
void NiParticleSystem_LinkObject();

void BSStripParticleSystem_LinkObject(void)
{
    NiParticleSystem_LinkObject();
    return;
}

// @f4 0x141c629d0  gamebryo/corelibs/niparticle/BSStripParticleSystem.cpp:87
void NiParticleSystem_RegisterStreamables();

void BSStripParticleSystem_RegisterStreamables(void)
{
    NiParticleSystem_RegisterStreamables();
    return;
}

// @f4 0x141c629e0  gamebryo/corelibs/niparticle/BSStripParticleSystem.cpp:92
void NiParticleSystem_SaveBinary();

void BSStripParticleSystem_SaveBinary(void)
{
    NiParticleSystem_SaveBinary();
    return;
}

// @f4 0x141c629f0  gamebryo/corelibs/niparticle/BSStripParticleSystem.cpp:97
void NiParticleSystem_IsEqual();

void BSStripParticleSystem_IsEqual(void)
{
    NiParticleSystem_IsEqual();
    return;
}

// @f4 0x141c62ac0  gamebryo/corelibs/niparticle/BSStripParticleSystem.cpp:33
extern "C" {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern const unsigned char BSStripParticleSystem_vftable[];
}

extern "C" void MemoryManager_UpdateInitState(void* aBuffer, void* aState);
extern "C" void* MemoryManager_Allocate(void* aBuffer, unsigned __int64 aSize, unsigned int aAlign, bool aClear);
extern "C" void* BSStripPSysData_ctor_ushort(void* aData, unsigned short aMaxParticles, bool aHasColors,
                              unsigned short aMaxSegments, float aStartCapSize, float aEndCapSize,
                              bool aDoZPrePass);
extern "C" void NiParticleSystem_ctor_NiPSysData(void* aSystem, void* aData, bool aWorldSpace);

// BSStripParticleSystem::BSStripParticleSystem  // src: PDB 1.10.155
void* BSStripParticleSystem__BSStripParticleSystem(void* aThis, unsigned short aMaxParticles, bool aHasColors,
                    unsigned short aMaxSegments, float aStartCapSize, float aEndCapSize,
                    bool aDoZPrePass, bool aWorldSpace)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* data = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xd0, 0, false);
    if (data != nullptr)
        data = BSStripPSysData_ctor_ushort(data, aMaxParticles, aHasColors, aMaxSegments,
                             aStartCapSize, aEndCapSize, aDoZPrePass);

    NiParticleSystem_ctor_NiPSysData(aThis, data, aWorldSpace);
    *(void**)aThis = (void*)&BSStripParticleSystem_vftable;
    return aThis;
}

// @f4 0x141c62b90  gamebryo/corelibs/niparticle/BSStripParticleSystem.cpp:56
void BSGeometry_OnVisible();

void BSStripParticleSystem_OnVisible(void)
{
    BSGeometry_OnVisible();
    return;
}

// @f4 0x141c62ba0  gamebryo/corelibs/niparticle/BSStripParticleSystem.cpp:43
namespace ns_BSStripParticleSystem_ctor {
struct BSStripParticleSystem
{
	void** pVtable;
	char pad08[0x150];
	unsigned char ucType;
};
extern void* BSStripParticleSystem_vftable[];
void NiParticleSystem_ctor(BSStripParticleSystem* apThis);

BSStripParticleSystem* BSStripParticleSystem_ctor(BSStripParticleSystem* apThis)
{
	NiParticleSystem_ctor(apThis);
	apThis->pVtable = BSStripParticleSystem_vftable;
	apThis->ucType = 2;
	return apThis;
}
}   // namespace ns_BSStripParticleSystem_ctor

// @f4 0x141c62bd0  gamebryo/corelibs/niparticle/BSStripParticleSystem.cpp:74
// Same code as 0x14019c020 (matched). Original name unknown.
void BSStripParticleSystem_CreateObject();

void CreateNS_BSStripParticleSystem_Create(void)
{
    BSStripParticleSystem_CreateObject();
    return;
}

// @f4 0x141c62be0
namespace ns_BSStripParticleSystem_dtor {
// BSStripParticleSystem_dtor: runs NiTPointerListBase_RemoveAll_NiPSysModifier on its part at +0x170, then NiParticles_dtor on itself.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00

    void NiTPointerListBase_RemoveAll_NiPSysModifier();
};

struct BSStripParticleSystem {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t m_kName;  // 10
    uint64_t m_spControllers;  // 18
    uint64_t pExtra;  // 20
    uint64_t m_pkParent;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t m_spCollisionObject;  // 100
    uint64_t m_uFlags;  // 108
    uint64_t uiUserData;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t spSkinInstance;  // 140
    uint64_t pRendererData;  // 148
    uint64_t uiVertexDesc;  // 150
    uint64_t unk158;  // 158
    uint64_t m_spModelData;  // 160
    uint64_t unk168;  // 168
    Inner part;  // 170

    void NiParticles_dtor();
    void BSStripParticleSystem_dtor();
};

void BSStripParticleSystem::BSStripParticleSystem_dtor()
{
    part.NiTPointerListBase_RemoveAll_NiPSysModifier();
    NiParticles_dtor();
}
}   // namespace ns_BSStripParticleSystem_dtor

// @f4 0x141c62c10
namespace ns_BSStripParticleSystem_scalar_deleting_dtor {
struct BSStripParticleSystem;

struct BSStripParticleSystem
{
    uint8_t pad0[0x170];
    unsigned char m170; // +0x170
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, unsigned char);
void* MemoryManager_UpdateInitState(void*, void*);
void* NiParticles_dtor(void*);
void* NiTPointerListBase_RemoveAll_NiPSysModifier(void*, int);

void* BSStripParticleSystem_scalar_deleting_dtor(BSStripParticleSystem* apArg1, int apArg2)
{
    NiTPointerListBase_RemoveAll_NiPSysModifier(&apArg1->m170, apArg2);
    NiParticles_dtor(apArg1);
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
}   // namespace ns_BSStripParticleSystem_scalar_deleting_dtor

// @f4 0x141c62c80  gamebryo/corelibs/niparticle/BSStripParticleSystem.h:23
namespace ns_BSStripParticleSystem_GetRTTI {
extern const NiRTTI BSStripParticleSystem_ms_RTTI;

class BSStripParticleSystem {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSStripParticleSystem::GetRTTI() const
{
    return &BSStripParticleSystem_ms_RTTI;
}
}   // namespace ns_BSStripParticleSystem_GetRTTI

// @f4 0x142af2790  gamebryo/corelibs/niparticle/BSStripParticleSystem.cpp:13
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSStripParticleSystem_ms_RTTI;
extern TypeInfo NiParticleSystem_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSStripParticleSystem type by name.  src: STRING "BSStripParticleSystem"
void init_BSStripParticleSystem_ms_RTTI()
{
    NiRTTI_ctor(&BSStripParticleSystem_ms_RTTI, "BSStripParticleSystem", &NiParticleSystem_ms_RTTI);
}
