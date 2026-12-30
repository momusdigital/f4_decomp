// Functions of bshavok/BSPistonController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include <windows.h>
#include <new>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "NiAVObject.h"
#include "fields/BSPistonController.h"
#include "types/NiCloningProcess.h"
#include "types/NiRTTI.h"

// @f4 0x141dce330  bshavok/BSPistonController.cpp:159
namespace ns_BSPistonController_CreateClone {
// src: PC_PDB_2019 0x141dce330

class NiObject;
class BSPistonController;

extern unsigned int MemoryManager_Instance_uiinitFence;
extern "C" __declspec(thread) unsigned int etMemContextS;

class NiObject
{
public:
    virtual ~NiObject();
};

class NiCollisionObject : public NiObject
{
public:
    NiCollisionObject(NiAVObject* pkTarget) throw();
    char pad[0x10];
};

class BSPistonController : public NiCollisionObject
{
public:
    NiAVObject* pUpperMountTarget;      // 0x18
    const void* pUpperMountPoint;       // 0x20
    float fShaftLength;                 // 0x28
    float fPistonLength;                // 0x2c
    bool bEnabled;                      // 0x30
    BSPistonController() throw()
        : NiCollisionObject(0), pUpperMountTarget(0), pUpperMountPoint(0),
          fShaftLength(0.0f), fPistonLength(0.0f), bEnabled(true) {}
    void CopyMembers(BSPistonController* pkDest, NiCloningProcess& arCloneData);
    virtual NiObject* CreateClone(NiCloningProcess& arCloneData);
};

class MemoryManager
{
public:
    void* Allocate(size_t uiSize, unsigned int uiAlign, bool bAlignment);
protected:
    static void UpdateInitState(char* pData, unsigned int* pState);
    friend NiObject* BSPistonController::CreateClone(NiCloningProcess& arCloneData);
};

extern MemoryManager MemoryManager_Instance_cbuffer;

NiObject* BSPistonController::CreateClone(NiCloningProcess& arCloneData)
{
    bool needInit = MemoryManager_Instance_uiinitFence != 2;

    struct Ctx { unsigned int saved; };
    Ctx c;
    c.saved = etMemContextS;
    etMemContextS = 0x74;

    if (needInit)
        MemoryManager::UpdateInitState((char*)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    BSPistonController* pkClone = (BSPistonController*)MemoryManager_Instance_cbuffer.Allocate(0x38, 0, false);
    if (pkClone)
        ::new (pkClone) BSPistonController;
    else
        pkClone = 0;

    CopyMembers(pkClone, arCloneData);
    etMemContextS = c.saved;
    return pkClone;
}
}   // namespace ns_BSPistonController_CreateClone

// @f4 0x141dce410  bshavok/BSPistonController.cpp:173
namespace ns_BSPistonController_CopyMembers {
extern __declspec(thread) int32_t etMemContextS;

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave()
    {
        etMemContextS = previous;
    }
};

namespace BSCRC32
{
    void GenerateCRC(uint32_t& crc, uint64_t value, uint32_t seed);
}

class NiObject;
class NiAVObject;

namespace BSConnectPoint
{
    struct Parent;
}

struct CloneMapEntry
{
    NiObject* key;
    NiObject* value;
    CloneMapEntry* next;
};

struct CloneMap
{
    uint64_t unk00;
    uint32_t unk08;
    uint32_t capacity;       // 0x0c
    uint64_t unk10;
    CloneMapEntry* sentinel; // 0x18
    uint64_t unk20;
    CloneMapEntry* entries;  // 0x28

    bool Find(NiObject* key, NiObject*& outValue) const
    {
        uint32_t crc;
        BSCRC32::GenerateCRC(crc, reinterpret_cast<uint64_t>(key), 0);
        CloneMapEntry* found = 0;
        if (entries)
        {
            CloneMapEntry* entry = &entries[crc & (capacity - 1)];
            if (entry && entry->next != 0)
            {
                do
                {
                    if (entry->key == key)
                    {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        bool ok = (found != 0);
        if (ok)
        {
            outValue = found->value;
        }
        return ok;
    }
};

class NiCloningProcess
{
public:
    CloneMap m_kCloneMap;
};

class NiCollisionObject
{
public:
    void CopyMembers(NiCollisionObject* pDest, NiCloningProcess& arCloneData);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_pkSceneObject;
};

class BSPistonController : public NiCollisionObject
{
public:
    void CopyMembers(BSPistonController* pDest, NiCloningProcess& arCloneData);

    NiAVObject* pUpperMountTarget;            // 0x18
    const BSConnectPoint::Parent* pUpperMountPoint; // 0x20
    float fShaftLength;                       // 0x28
    float fPistonLength;                      // 0x2c
    bool bEnabled;                            // 0x30
};

// src: PC_PDB_2019 0x141dce410
void BSPistonController::CopyMembers(BSPistonController* pDest, NiCloningProcess& arCloneData)
{
    AllocationContextScope scope;
    scope.Enter(0x74);

    NiCollisionObject::CopyMembers(pDest, arCloneData);
    pDest->bEnabled = bEnabled;
    pDest->fShaftLength = fShaftLength;
    pDest->fPistonLength = fPistonLength;
    pDest->pUpperMountPoint = pUpperMountPoint;
    if (pUpperMountTarget)
    {
        NiObject* cloned;
        if (arCloneData.m_kCloneMap.Find(reinterpret_cast<NiObject*>(pUpperMountTarget), cloned))
        {
            pDest->pUpperMountTarget = reinterpret_cast<NiAVObject*>(cloned);
        }
    }

    scope.Leave();
}
}   // namespace ns_BSPistonController_CopyMembers

// @f4 0x141dce510  bshavok/BSPistonController.cpp:37
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x10];
	unsigned __int64 u18;
	unsigned __int64 u20;
	unsigned __int64 u28;
	unsigned char u30;
};

extern void* BSPistonController_vftable[];
void NiCollisionObject_ctor_NiAVObject(Object*, unsigned int);

Object* BSPistonController_ctor(Object* apThis)
{
	NiCollisionObject_ctor_NiAVObject(apThis, 0);
	apThis->u30 = 1;
	apThis->pVtable = BSPistonController_vftable;
	apThis->u18 = 0;
	apThis->u20 = 0;
	apThis->u28 = 0;
	return apThis;
}

// @f4 0x141dcecb0
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiCollisionObject_dtor(void*, int);

void* BSPistonController_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    NiCollisionObject_dtor(apArg1, apArg2);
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

// @f4 0x141dced10  bshavok/BSPistonController.h:69
namespace ns_BSPistonController_GetRTTI {
extern const NiRTTI BSPistonController_ms_RTTI;

class BSPistonController {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSPistonController::GetRTTI() const
{
    return &BSPistonController_ms_RTTI;
}
}   // namespace ns_BSPistonController_GetRTTI

// @f4 0x141dced20  bshavok/BSPistonController.h:81
// movzx eax, byte ptr [rcx + 0x30]. // src: reasoned name

unsigned char BSPistonController_QEnabled(void* self, void* a2)
{
    return *(unsigned char *)&((fields::BSPistonController *)self)->bEnabled;
}

// @f4 0x141dced30  bshavok/BSPistonController.h:84
// movss xmm0, dword ptr [rcx + 0x2c]. // src: reasoned name

float BSPistonController_QPistonLength(void* self, void* a2)
{
    return ((fields::BSPistonController *)self)->fPistonLength;
}

// @f4 0x141dced40  bshavok/BSPistonController.h:83
// movss xmm0, dword ptr [rcx + 0x28]. // src: reasoned name

float BSPistonController_QShaftLength(void* self, void* a2)
{
    return ((fields::BSPistonController *)self)->fShaftLength;
}

// @f4 0x141dced50  bshavok/BSPistonController.h:82
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    unsigned char unk30;
};
void BSPistonController_SetEnabled(UnknownRecord* record, unsigned char value)
{
    record->unk30 = value;
}

// @f4 0x142af9270  bshavok/BSPistonController.cpp:27
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSPistonController_ms_RTTI;
extern TypeInfo NiCollisionObject_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSPistonController type by name.  src: STRING "BSPistonController"
void init_BSPistonController_ms_RTTI()
{
    NiRTTI_ctor(&BSPistonController_ms_RTTI, "BSPistonController", &NiCollisionObject_ms_RTTI);
}
