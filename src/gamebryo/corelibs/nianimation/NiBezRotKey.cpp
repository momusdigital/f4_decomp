// Functions of gamebryo/corelibs/nianimation/NiBezRotKey in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "shared/NiAnimationKey.h"

// @f4 0x141c4c5f0  gamebryo/corelibs/nianimation/NiBezRotKey.cpp:20
extern uint8_t bRegistered_NiBezRotKey;
extern unsigned char NiBezRotKey_CreateFromStream[];
extern uint64_t NiAnimationKey_ms_loaders_14;
extern unsigned char NiBezRotKey_SaveToStream_address[];
extern uint8_t NiAnimationKey_ms_keysizes_14;
extern uint64_t NiAnimationKey_ms_saves_14;
extern unsigned char NiBezRotKey_Copy_address[];
extern uint64_t NiAnimationKey_ms_curves_14;
extern uint64_t NiAnimationKey_ms_copies_14;
extern unsigned char NiBezRotKey_CreateArray[];
extern uint64_t NiAnimationKey_ms_interpd1s_14;
extern uint64_t NiAnimationKey_ms_arrays_14;
extern unsigned char NiBezRotKey_DeleteArray_address[];
extern uint64_t NiAnimationKey_ms_interpd2s_14;
extern uint64_t NiAnimationKey_ms_deletes_14;
extern unsigned char NiBezRotKey_Interpolate_address[];
extern uint64_t NiAnimationKey_ms_interps_14;
extern unsigned char NiBezRotKey_Equal_address[];
extern uint64_t NiAnimationKey_ms_equals_14;
extern unsigned char NiBezRotKey_FillDerivedVals_address[];
extern uint64_t NiAnimationKey_ms_fillderived_14;
extern unsigned char NiBezRotKey_Insert_address[];
extern uint64_t NiAnimationKey_ms_inserts_14;

uint32_t NiBezRotKey_RegisterLoader()
{
    const uint8_t value1 = bRegistered_NiBezRotKey;
    if (!(value1 == 0)) {
        return 0;
    }
    bRegistered_NiBezRotKey = 1;
    NiAnimationKey_ms_loaders_14 = reinterpret_cast<uintptr_t>(NiBezRotKey_CreateFromStream);
    NiAnimationKey_ms_keysizes_14 = 0x24;
    NiAnimationKey_ms_saves_14 = reinterpret_cast<uintptr_t>(NiBezRotKey_SaveToStream_address);
    NiAnimationKey_ms_curves_14 = static_cast<uint64_t>(0);
    NiAnimationKey_ms_copies_14 = reinterpret_cast<uintptr_t>(NiBezRotKey_Copy_address);
    NiAnimationKey_ms_interpd1s_14 = static_cast<uint64_t>(0);
    NiAnimationKey_ms_arrays_14 = reinterpret_cast<uintptr_t>(NiBezRotKey_CreateArray);
    NiAnimationKey_ms_interpd2s_14 = static_cast<uint64_t>(0);
    NiAnimationKey_ms_deletes_14 = reinterpret_cast<uintptr_t>(NiBezRotKey_DeleteArray_address);
    NiAnimationKey_ms_interps_14 = reinterpret_cast<uintptr_t>(NiBezRotKey_Interpolate_address);
    NiAnimationKey_ms_equals_14 = reinterpret_cast<uintptr_t>(NiBezRotKey_Equal_address);
    NiAnimationKey_ms_fillderived_14 = reinterpret_cast<uintptr_t>(NiBezRotKey_FillDerivedVals_address);
    NiAnimationKey_ms_inserts_14 = reinterpret_cast<uintptr_t>(NiBezRotKey_Insert_address);
    return static_cast<uint32_t>(static_cast<uint64_t>(0) + 0x1);
}

// @f4 0x141c4c6b0  gamebryo/corelibs/nianimation/NiBezRotKey.cpp:25
void NiBezRotKey_Interpolate(); void NiBezRotKey_Equal(); void NiBezRotKey_FillDerivedVals(); void NiBezRotKey_Insert();
extern void* NiAnimationKey_ms_interps[6][6]; extern void* NiAnimationKey_ms_curves[6][6]; extern void* NiAnimationKey_ms_equals[6][6]; extern void* NiAnimationKey_ms_interpd1s[6][6]; extern void* NiAnimationKey_ms_fillderived[6][6]; extern void* NiAnimationKey_ms_interpd2s[6][6]; extern void* NiAnimationKey_ms_inserts[6][6];
void RegisterHandlerTable(int i, int j) { NiAnimationKey_ms_interps[i][j] = (void*)&NiBezRotKey_Interpolate; NiAnimationKey_ms_curves[i][j] = 0; NiAnimationKey_ms_equals[i][j] = (void*)&NiBezRotKey_Equal; NiAnimationKey_ms_interpd1s[i][j] = 0; NiAnimationKey_ms_fillderived[i][j] = (void*)&NiBezRotKey_FillDerivedVals; NiAnimationKey_ms_interpd2s[i][j] = 0; NiAnimationKey_ms_inserts[i][j] = (void*)&NiBezRotKey_Insert; }

// @f4 0x141c4c840  gamebryo/corelibs/nianimation/NiBezRotKey.cpp:170
struct Entry36
{
    uint8_t unk00[0x24];
};

void NiRotKey_SaveBinary(void* target, Entry36* entry);

void NiBezRotKey_SaveToStream(void* target, Entry36* entries, uint32_t count)
{
    if (count == 0)
        return;

    uint64_t remaining = count;
    Entry36* current = entries;
    do
    {
        NiRotKey_SaveBinary(target, current);
        current = (Entry36*)((uint8_t*)current + 0x24);
        --remaining;
    } while (remaining != 0);
}

// @f4 0x141c4c8a0  gamebryo/corelibs/nianimation/NiBezRotKey.cpp:49
// Same code as 0x1402a2c30 (matched). Original name unknown.
struct LocalS { uint32_t f0,f1,f2,f3,f4,f5,f6,f7,f8; };
void NiBezRotKey_Copy(LocalS* self, LocalS* src)
{
    self->f0 = src->f0; self->f1 = src->f1; self->f2 = src->f2;
    self->f3 = src->f3; self->f4 = src->f4; self->f5 = src->f5;
    self->f6 = src->f6; self->f7 = src->f7; self->f8 = src->f8;
}

// @f4 0x141c4c9b0  gamebryo/corelibs/nianimation/NiBezRotKey.cpp:64
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void NiBezRotKey_DeleteArray(void* apArg1)
{
    if (apArg1 != 0)
    {
        void* rbx = reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) - 4);
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, rbx, 0);
    }
}

// @f4 0x141c4cc50  gamebryo/corelibs/nianimation/NiBezRotKey.cpp:71
namespace ns_NiBezRotKey_Interpolate {
struct Arg2;
struct Arg1;

struct Member4_Arg2
{
	char data[0x10];
};

struct Member14_Arg2
{
	char data[0x8];
};

struct Arg2
{
	char pad00[0x4];
	Member4_Arg2 k4;
	Member14_Arg2 k14;
};

struct Member4_Arg1
{
	char data[0x10];
};

struct Member14_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0x4];
	Member4_Arg1 k4;
	Member14_Arg1 k14;
};

void NiQuaternion_Squad(unsigned __int64, float, void*, void*, void*, void*);

void NiBezRotKey_Interpolate(float fTime, Arg1* pKey0, Arg2* pKey1, unsigned __int64 pResult)
{
	NiQuaternion_Squad(pResult, fTime, &pKey0->k4, &pKey0->k14, &pKey1->k14, &pKey1->k4);
}
}   // namespace ns_NiBezRotKey_Interpolate

// @f4 0x141c4cd10  gamebryo/corelibs/nianimation/NiBezRotKey.cpp:80
// src: PC_PDB_2019 0x141ba8f50
class NiQuaternion {
public:
    static NiQuaternion Intermediate(const NiQuaternion& q0, const NiQuaternion& q1, const NiQuaternion& q2);  // src: PC_PDB_2019 0x141ba8f50

    float m_fW;
    float m_fX;
    float m_fY;
    float m_fZ;
};


// src: PC_PDB_2019 0x141c2de90
class NiRotKey : public NiAnimationKey {
public:
    NiQuaternion m_quat;

protected:
    static void FillDerivedVals(NiAnimationKey* pkKeys, unsigned int uiNumKeys, unsigned char ucSize);  // src: PC_PDB_2019 0x141c2de90
};

// src: PC_PDB_2019 NiBezRotKey
class NiBezRotKey : public NiRotKey {
public:
    NiQuaternion m_IntQuat;

    void SetIntQuat(const NiQuaternion& kQuat) { m_IntQuat = kQuat; }  // src: PC_PDB_2019 NiBezRotKey

protected:
    static void FillDerivedVals(NiAnimationKey* pkKeys, unsigned int uiNumKeys, unsigned char ucSize);  // src: PC_PDB_2019 0x141c4cd10
};

// src: PC_PDB_2019 0x141c4cd10
void NiBezRotKey::FillDerivedVals(NiAnimationKey* pkKeys, unsigned int uiNumKeys, unsigned char ucSize)
{
    if (uiNumKeys < 2) {
        return;
    }

    NiRotKey::FillDerivedVals(pkKeys, uiNumKeys, ucSize);

    NiBezRotKey* pkBezKeys = static_cast<NiBezRotKey*>(pkKeys);
    pkBezKeys[0].SetIntQuat(NiQuaternion::Intermediate(pkBezKeys[0].m_quat, pkBezKeys[0].m_quat, pkBezKeys[1].m_quat));

    unsigned int uiLast = uiNumKeys - 1;
    for (unsigned int i = 1; i < uiLast; ++i) {
        pkBezKeys[i].SetIntQuat(NiQuaternion::Intermediate(pkBezKeys[i - 1].m_quat, pkBezKeys[i].m_quat, pkBezKeys[i + 1].m_quat));
    }

    pkBezKeys[uiLast].SetIntQuat(NiQuaternion::Intermediate(pkBezKeys[uiNumKeys - 2].m_quat, pkBezKeys[uiLast].m_quat, pkBezKeys[uiLast].m_quat));
}

// @f4 0x141c4ce40  gamebryo/corelibs/nianimation/NiBezRotKey.inl:17
namespace ns_NiBezRotKey_ctor {
void NiQuaternion_ctor(float* object, float first, float second, float third, float fourth);

struct NiBezRotKey
{
    float m_fTime;
    float m_quat_m_fW;
};

NiBezRotKey* NiBezRotKey_ctor(NiBezRotKey* object)
{
    object->m_fTime = -1.0f;
    NiQuaternion_ctor(&object->m_quat_m_fW, 0.0f, 0.0f, 0.0f, 0.0f);
    return object;
}
}   // namespace ns_NiBezRotKey_ctor

// @f4 0x141c4ce70  gamebryo/corelibs/nianimation/NiBezRotKey.cpp:20
namespace ns_NiBezRotKeyautoloader_ctor {
extern uint32_t NiBezRotKeyautoloaderresult;

struct NiBezRotKeyautoloader
{
    NiBezRotKeyautoloader* NiBezRotKeyautoloader_ctor();
    uint32_t          NiBezRotKey_RegisterLoader(); // registers the object
};

// Constructor: registers the object and records its id.
NiBezRotKeyautoloader* NiBezRotKeyautoloader::NiBezRotKeyautoloader_ctor()
{
    NiBezRotKeyautoloaderresult = NiBezRotKey_RegisterLoader();
    return this;
}
}   // namespace ns_NiBezRotKeyautoloader_ctor

// @f4 0x141c4cea0
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* NiBezRotKey_vector_deleting_dtor(void* apArg1, unsigned char apArg2)
{
    if ((apArg2 & 2) != 0)
    {
        if ((apArg2 & 1) != 0)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, (void*)((uintptr_t)apArg1 - 4), 0);
        }
        return (void*)((uintptr_t)apArg1 - 4);
    }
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

// @f4 0x142af1fb0  gamebryo/corelibs/nianimation/NiBezRotKey.cpp:20
extern uint32_t NiBezRotKeyautoloaderresult;
uint32_t NiBezRotKey_RegisterLoader();

void init_theNiBezRotKeyautoloader()
{
    NiBezRotKeyautoloaderresult = NiBezRotKey_RegisterLoader();
}
