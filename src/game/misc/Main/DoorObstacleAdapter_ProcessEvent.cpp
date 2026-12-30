#include "f4_common.h"
#include <intrin.h>
#include "TESObjectREFR.h"
#include "BSTEventSink.h"
#include "Setting.h"
#include "BSTEventSource.h"
#include "NiPointer.h"
#include "types/DoorTeleportData.h"



// What an event sink tells its source after handling an event.
enum BSEventNotifyControl
{
    BSEVENTNOTIFY_CONTINUE = 0,
    BSEVENTNOTIFY_STOP = 1
};

// The form type of a door (the DOOR record).  src: modding community
const unsigned char FORM_ID_DOOR = 32;

// A base object is a form; nothing more of it is needed here.
class TESObject : public TESForm
{
};

class TESBoundObject : public TESObject
{
};


struct TESOpenCloseEvent
{
    NiPointer<TESObjectREFR> pRef;         // 0x0
    NiPointer<TESObjectREFR> pActiveRef;   // 0x8
    bool bOpened;                          // 0x10
};

// Rotation, translation and scale; only the scale has a default.
class NiTransform
{
public:
    NiTransform() : m_fScale(1.0f) {}

    float m_Rotate[3][4];   // 0x0
    NiPoint3 m_Translate;   // 0x30
    float m_fScale;         // 0x3c
};

// Only what releasing a navmesh needs: the virtual destructor and the reference count.
class NavMesh
{
public:
    virtual ~NavMesh();

    unsigned char pad_0008[0x28];
    long uiRefCount;   // 0x30
};

// Reference counting on the object's own counter; the object is deleted when the last reference goes.
template <class T0>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Release(T0* apPtr)
    {
        if (apPtr && _InterlockedDecrement(&apPtr->uiRefCount) == 0)
            delete apPtr;
    }
};

template <class T0, template <class> class T1>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer() { T1<T0>::Release(pPtr); }

    operator bool() const { return pPtr != 0; }

    T0* pPtr;   // 0x0
};

namespace Workshop
{
    bool IsWorkshopItem(const TESObjectREFR& arRef);
    unsigned char GetNavmeshLayer(TESObjectREFR* const apRef);
    void GetEmbeddedNavmesh(TESObjectREFR* apRef, BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount>& arNavmesh);
}

class TaskQueueInterface
{
public:
    void QueueObstacleDoorOpenClose(TESObjectREFR* apRef, bool abOpen);
};

class DynamicNavmesh;
extern DynamicNavmesh* BSTSingletonSDMBase_pinstanceS_DynamicNavmesh;   // the singleton's instance pointer (pinstanceS)

class DynamicNavmesh
{
public:
    static DynamicNavmesh& QInstance() { return *BSTSingletonSDMBase_pinstanceS_DynamicNavmesh; }

    void UpdateNavmeshTransformsForObject(const TESObjectREFR* const apRef, const NiTransform& arTransform, unsigned char aucLayer);
};

DoorTeleportData* TESObjectREFR_GetTeleport(const TESObjectREFR* apRef);                  // TESObjectREFR::GetTeleport
void TESObjectREFR_GetTransform(const TESObjectREFR* apRef, NiTransform& arTransform);     // TESObjectREFR::GetTransform

extern SettingT<INISettingCollection> bCutDoors;
extern TaskQueueInterface* TaskQueueInterface_pInstance;   // the task queue's instance pointer

// Listens for doors opening and closing so navigation can be kept up to date.
class DoorObstacleAdapter : public BSTEventSink<TESOpenCloseEvent>
{
private:
    virtual BSEventNotifyControl ProcessEvent(const TESOpenCloseEvent& arEvt, BSTEventSource<TESOpenCloseEvent>* apSource);
};

// src: PC_PDB_2019 0x140d51730
BSEventNotifyControl DoorObstacleAdapter::ProcessEvent(const TESOpenCloseEvent& arEvt, BSTEventSource<TESOpenCloseEvent>*)
{
    // A door that leads nowhere else becomes an obstacle that opens and closes.
    if (bCutDoors.uValue.b && arEvt.pRef->data.pObjectReference->cFormType == FORM_ID_DOOR && !TESObjectREFR_GetTeleport(arEvt.pRef))
        TaskQueueInterface_pInstance->QueueObstacleDoorOpenClose(arEvt.pRef, arEvt.bOpened);

    // A workshop door carries its own navmesh, which moves with it.
    if (Workshop::IsWorkshopItem(*arEvt.pRef))
    {
        BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount> spnavmesh;
        Workshop::GetEmbeddedNavmesh(arEvt.pRef, spnavmesh);
        if (spnavmesh)
        {
            NiTransform parentXF;
            TESObjectREFR_GetTransform(arEvt.pRef, parentXF);
            DynamicNavmesh::QInstance().UpdateNavmeshTransformsForObject(arEvt.pRef, parentXF, Workshop::GetNavmeshLayer(arEvt.pRef));
        }
    }
    return BSEVENTNOTIFY_CONTINUE;
}
