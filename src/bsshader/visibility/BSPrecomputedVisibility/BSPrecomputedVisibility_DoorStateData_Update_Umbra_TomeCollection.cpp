#include "f4_common.h"

class MemoryManager;
namespace Umbra {
class GateStateVector;
}
namespace BSPrecomputedVisibility { namespace DoorStateData { bool IsDoorIDOpen(unsigned int); }}
namespace BSPrecomputedVisibility { namespace DoorStateData { void ClearData(); }}
void BSPrecomputedVisibility_DoorStateData_Update_Umbra_TomeCollection(uint8_t *a1);
namespace Umbra {
class GateStateVector {
public:
    void setState(int, bool);
};
}
class MemoryManager {
    friend void ::BSPrecomputedVisibility_DoorStateData_Update_Umbra_TomeCollection(uint8_t *a1);
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern char BSPrecomputedVisibility_DoorStateData_bDoorStateChanged;
extern uint32_t BSPrecomputedVisibility_DoorStateData_uiDoorCount;
extern uint8_t * BSPrecomputedVisibility_DoorStateData_pDoors;

uint32_t Umbra_TomeCollection_getGateCount();
uint64_t Umbra_TomeCollection_getGateStateSize(uint8_t *);
uint32_t Umbra_TomeCollection_getGateUserID(uint8_t *, uint32_t);
uint64_t Umbra_GateStateVector_ctor(uint8_t *, uint8_t *, uint64_t, uint64_t);

void BSPrecomputedVisibility_DoorStateData_Update_Umbra_TomeCollection(uint8_t *apUmbraObject)
{
    bool v1;
    uint32_t v2;
    uint32_t gateUserID;
    uint64_t _Var4;
    uint8_t *v5;
    uint8_t *v6;
    char v7;

    v7 = BSPrecomputedVisibility_DoorStateData_bDoorStateChanged;
    v2 = Umbra_TomeCollection_getGateCount();
    if (v2 != BSPrecomputedVisibility_DoorStateData_uiDoorCount) {
        ::BSPrecomputedVisibility::DoorStateData::ClearData();
        BSPrecomputedVisibility_DoorStateData_uiDoorCount = v2;
        v7 = '\x01';
    }
    if (BSPrecomputedVisibility_DoorStateData_uiDoorCount != 0) {
        v2 = 0;
        if (BSPrecomputedVisibility_DoorStateData_pDoors == (uint8_t *)0x0) {
            _Var4 = Umbra_TomeCollection_getGateStateSize(apUmbraObject);
            if (MemoryManager_Instance_uiinitFence != 2) {
                ::MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
            }
            v5 = ((uint8_t *)(((::MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Allocate(_Var4, 0x20, true)));
            if (MemoryManager_Instance_uiinitFence != 2) {
                ::MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
            }
            v6 = ((uint8_t *)(((::MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Allocate(8, 0, false)));
            if (v6 != (uint8_t *)0x0) {
                BSPrecomputedVisibility_DoorStateData_pDoors = (uint8_t *)Umbra_GateStateVector_ctor(v6,v5,_Var4,0);
            }
            else {
                BSPrecomputedVisibility_DoorStateData_pDoors = (uint8_t *)0x0;
            }
        }
        if (v7 != '\0') {
            if (BSPrecomputedVisibility_DoorStateData_uiDoorCount != 0) {
                do {
                    gateUserID = Umbra_TomeCollection_getGateUserID(apUmbraObject,v2);
                    v1 = ::BSPrecomputedVisibility::DoorStateData::IsDoorIDOpen(gateUserID);
                    ((::Umbra::GateStateVector *)(BSPrecomputedVisibility_DoorStateData_pDoors))->setState(v2, v1);
                    v2 = v2 + 1;
                } while (v2 < BSPrecomputedVisibility_DoorStateData_uiDoorCount);
            }
            BSPrecomputedVisibility_DoorStateData_bDoorStateChanged = '\0';
        }
    }
    return;
}
