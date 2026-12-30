#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiMatrix3.h"
#include "TESObjectREFR.h"
#include "Actor.h"
#include "NiPoint3.h"
#include "MemoryManager.h"
#include "BSPointerHandle.h"
#include <math.h>
#include <new>
#include "BSFixedString.h"
#include "shared/HandleManager.h"
#include "types/TaskQueueInterface.h"
#include "enums/UI_MESSAGE_TYPE.h"

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;

class TESWorldSpace;
class TESObjectCELL;
class TESDataHandler;


class ExtraDataList {
public:
    volatile long refCount;
};

template <class T> class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    T* m_pObject;
};

struct HandleEntry {
    uint32_t iHandleEntryBits;
    uint32_t pad04;
    TESObjectREFR* pObject;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointer);
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointer)
{
    uint32_t iBits = arHandle.iBits;
    if (iBits != 0) {
        uint32_t iIndex = iBits & 0x1fffff;
        HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        T* pObj = rEntry.pObject;
        if (pObj != 0)
            pObj->IncRefCount();
        T* pOld = arSmartPointer.m_pObject;
        arSmartPointer.m_pObject = pObj;
        if (pOld != 0)
            pOld->DecRefCount();
        if (!(rEntry.iHandleEntryBits & 0x4000000) ||
            (rEntry.iHandleEntryBits & 0x3e00000) != (iBits & 0x3e00000) ||
            (arSmartPointer.m_pObject && (arSmartPointer.m_pObject->iFormID >> 11) != iIndex)) {
            arHandle.iBits = 0;
            T* pClear = arSmartPointer.m_pObject;
            arSmartPointer.m_pObject = 0;
            if (pClear != 0)
                pClear->DecRefCount();
        }
    } else {
        T* pOld = arSmartPointer.m_pObject;
        arSmartPointer.m_pObject = 0;
        if (pOld != 0)
            pOld->DecRefCount();
    }
    return arSmartPointer.m_pObject != 0;
}

struct Record;
void ClearEmbeddedList(Record* list);

struct ExtraDataPtr {
    ExtraDataPtr() : p(0) {}
    ~ExtraDataPtr() {
        ExtraDataList* e = p;
        if (e && _InterlockedDecrement(&e->refCount) == 0) {
            ClearEmbeddedList(reinterpret_cast<Record*>(e));
            MemoryManager::Instance().Deallocate(e, false);
        }
    }
    ExtraDataList* p;
};

struct NEW_REFR_DATA {
    NEW_REFR_DATA(TESWorldSpace* world, TESObjectCELL* cell, const NiPoint3& loc, float dirZ, void* obj)
        : location(loc), direction(0.0f, 0.0f, dirZ), pObject(obj), pCell(cell), pWorld(world), pReference(0), pPrimitive(0), pAdditional(0),
        pFilter(0), pModExtra(0), maxLevel(0), forcePersist(false), clearStillLoading(true), initScripts(true),
        initiallyDisabled(false) {}
    virtual void HandlePre3D(TESObjectREFR*) {}
    NiPoint3 location;
    NiPoint3 direction;
    void* pObject;
    TESObjectCELL* pCell;
    TESWorldSpace* pWorld;
    TESObjectREFR* pReference;
    void* pPrimitive;
    void* pAdditional;
    ExtraDataPtr pExtra;
    void* pFilter;
    void* pModExtra;
    uint16_t maxLevel;
    bool forcePersist;
    bool clearStillLoading;
    bool initScripts;
    bool initiallyDisabled;
};

namespace WorkbenchMenuBase {
    struct InitParams {
        InitParams();
        uint32_t hWorkbench;
        uint32_t pad04[3];
        TESObjectREFR* pRef;
        uint64_t pad18;
        bool bRobot;
    };
}

extern TESObjectREFR* pPlayer_2;
extern TaskQueueInterface* TaskQueueInterface_pInstance;
extern void* RobotModMenuBaseBot_pForm;
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(RefHandle* handle, NiPointer<TESObjectREFR>& ptr);
class TESDataHandler {
public:
    RefHandle CreateReferenceAtLocation(NEW_REFR_DATA& data);
};
void TESObjectREFR_SetOrientation(TESObjectREFR* ref, const NiMatrix3& matrix);
TESWorldSpace* TESObjectREFR_GetWorldSpace(TESObjectREFR* ref);
const BSFixedString& InterfaceStrings_QRobotModMenu();
void TaskQueueInterface_QueueActorSetPosition(TaskQueueInterface* queue, Actor* actor, TESObjectCELL* cell, const NiPoint3& pos, float angle, bool a, bool b);
void Actor_RestoreFullHealthAndConditions(Actor* actor);
void Actor_SetEssentialDown(Actor* actor, bool value);
void NiMatrix3_FromEulerAnglesXYZ(NiMatrix3* matrix, float x, float y, float z);
void BSUIMessageData_SendUIPtrMessage(const BSFixedString& name, int type, void* data);

class PlayerCharacter {
public:
    virtual void s000();
    virtual void s001();
    virtual void s002();
    virtual void s003();
    virtual void s004();
    virtual void s005();
    virtual void s006();
    virtual void s007();
    virtual void s008();
    virtual void s009();
    virtual void s010();
    virtual void s011();
    virtual void s012();
    virtual void s013();
    virtual void s014();
    virtual void s015();
    virtual void s016();
    virtual void s017();
    virtual void s018();
    virtual void s019();
    virtual void s020();
    virtual void s021();
    virtual void s022();
    virtual void s023();
    virtual void s024();
    virtual void s025();
    virtual void s026();
    virtual void s027();
    virtual void s028();
    virtual void s029();
    virtual void s030();
    virtual void s031();
    virtual void s032();
    virtual void s033();
    virtual void s034();
    virtual void s035();
    virtual void s036();
    virtual void s037();
    virtual void s038();
    virtual void s039();
    virtual void s040();
    virtual void s041();
    virtual void s042();
    virtual void s043();
    virtual void s044();
    virtual void s045();
    virtual void s046();
    virtual void s047();
    virtual void s048();
    virtual void s049();
    virtual void s050();
    virtual void s051();
    virtual void s052();
    virtual void s053();
    virtual void s054();
    virtual void s055();
    virtual void s056();
    virtual void s057();
    virtual void s058();
    virtual void s059();
    virtual void s060();
    virtual void s061();
    virtual void s062();
    virtual void s063();
    virtual void s064();
    virtual void s065();
    virtual void s066();
    virtual void s067();
    virtual void s068();
    virtual void s069();
    virtual void s070();
    virtual void s071();
    virtual void s072();
    virtual void s073();
    virtual void s074();
    virtual void s075();
    virtual void s076();
    virtual void s077();
    virtual void s078();
    virtual void s079();
    virtual void s080();
    virtual void s081();
    virtual void s082();
    virtual void s083();
    virtual void s084();
    virtual void s085();
    virtual void s086();
    virtual void s087();
    virtual void s088();
    virtual void s089();
    virtual void s090();
    virtual void s091();
    virtual void s092();
    virtual void s093();
    virtual void s094();
    virtual void s095();
    virtual void s096();
    virtual void s097();
    virtual void s098();
    virtual void s099();
    virtual void s100();
    virtual void s101();
    virtual void s102();
    virtual void s103();
    virtual void s104();
    virtual void s105();
    virtual void s106();
    virtual void s107();
    virtual void s108();
    virtual void s109();
    virtual void s110();
    virtual void s111();
    virtual void s112();
    virtual void s113();
    virtual void s114();
    virtual void s115();
    virtual void s116();
    virtual void s117();
    virtual void s118();
    virtual void s119();
    virtual void s120();
    virtual void s121();
    virtual void s122();
    virtual void s123();
    virtual void s124();
    virtual void s125();
    virtual void s126();
    virtual void s127();
    virtual void s128();
    virtual void s129();
    virtual void s130();
    virtual void s131();
    virtual void s132();
    virtual void s133();
    virtual void s134();
    virtual void s135();
    virtual void s136();
    virtual void s137();
    virtual void s138();
    virtual void s139();
    virtual void s140();
    virtual void s141();
    virtual void s142();
    virtual void s143();
    virtual void s144();
    virtual void s145();
    virtual void s146();
    virtual void s147();
    virtual void s148();
    virtual void s149();
    virtual void s150();
    virtual void s151();
    virtual void s152();
    virtual void s153();
    virtual void s154();
    virtual void s155();
    virtual void s156();
    virtual void s157();
    virtual void s158();
    virtual void s159();
    virtual void s160();
    virtual void s161();
    virtual void s162();
    virtual void s163();
    virtual void s164();
    virtual void s165();
    virtual void s166();
    virtual void s167();
    virtual void s168();
    virtual void s169();
    virtual void s170();
    virtual void s171();
    virtual void s172();
    virtual void s173();
    virtual void s174();
    virtual void s175();
    virtual void s176();
    virtual void s177();
    virtual void s178();
    virtual void s179();
    virtual void s180();
    virtual void s181();
    virtual void s182();
    virtual void s183();
    virtual void s184();
    virtual void s185();
    virtual void s186();
    virtual void s187();
    virtual void s188();
    virtual void s189();
    virtual void s190();
    virtual void s191();
    virtual void s192();
    virtual void s193();
    virtual void s194();
    virtual void s195();
    virtual void s196();
    virtual void s197();
    virtual void s198();
    virtual void s199();
    virtual void s200();
    virtual void s201();
    virtual void s202();
    virtual void s203();
    virtual void s204();
    virtual void s205();
    virtual void s206();
    virtual void s207();
    virtual void s208();
    virtual void s209();
    virtual void s210();
    virtual void s211();
    virtual void s212();
    virtual void s213();
    virtual void s214();
    virtual void s215();
    virtual void s216();
    virtual void s217();
    virtual void s218();
    virtual void s219();
    virtual void s220();
    virtual void s221();
    virtual void s222();
    virtual void s223();
    virtual void s224();
    virtual void s225();
    virtual void s226();
    virtual void s227();
    virtual void s228();
    virtual void s229();
    virtual void s230();
    virtual void s231();
    virtual void s232();
    virtual void s233();
    virtual void s234();
    virtual void s235();
    virtual void s236();
    virtual void s237();
    virtual void s238();
    virtual void s239();
    virtual void s240();
    virtual void s241();
    virtual void s242();
    virtual void s243();
    virtual void s244();
    virtual void s245();
    virtual void s246();
    virtual void s247();
    virtual void s248();
    virtual void InitiateGetUpPackage();
};

struct RobotSelectionCallback {
    virtual void operator()(char acButtonPressed);
    uint8_t pad08[0x8];
    Actor** robots;
    uint32_t robotCapacity;
    uint32_t pad1c;
    uint32_t robotCount;
    uint32_t pad24;
    RefHandle hWorkbench;
};

// src: PC_PDB_2019 0x1412c43a0
void RobotSelectionCallback::operator()(char acButtonPressed)
{
    int button = acButtonPressed;
    if (button != robotCount + 1) {
        NiPointer<Actor> hrobot;
        NiPointer<TESObjectREFR> spworkbenchRef;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hWorkbench, spworkbenchRef);
        struct PlayWrap { TESObjectREFR* p; } pw = { pPlayer_2 };
        const NiPoint3& sprobotTemp = spworkbenchRef.m_pObject ? spworkbenchRef.m_pObject->data.Location : pw.p->data.Location;

        float angle = pw.p->data.Angle.z + 3.14159274f;
        if (angle > 3.14159274f)
            angle = fmodf(angle - -3.14159274f, 6.28318548f) - 3.14159274f;
        else if (!(angle >= -3.14159274f))
            angle = fmodf(angle - -3.14159274f, 6.28318548f) + 3.14159274f;

        bool robotRefData = true;
        if ((unsigned int)button < robotCount) {
            Actor* robot = robots[(unsigned int)button];
            if (robot) {
                hrobot.m_pObject = robot;
                robot->IncRefCount();
            }
            Actor_RestoreFullHealthAndConditions(hrobot.m_pObject);
            if (hrobot.m_pObject->nLifeState == 7)
                Actor_SetEssentialDown(hrobot.m_pObject, false);
        } else if (button == robotCount) {
            void* robotBase = RobotModMenuBaseBot_pForm;
            if (robotBase) {
                NEW_REFR_DATA robotData(TESObjectREFR_GetWorldSpace(pw.p), pw.p->pParentCell, sprobotTemp, angle, robotBase);
                RefHandle hrobotTemp;
                hrobotTemp = BSTSingletonSDMBase_pinstanceS_TESDataHandler->CreateReferenceAtLocation(robotData);
                NiPointer<TESObjectREFR> sprobotTemp2;
                BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hrobotTemp, sprobotTemp2);
                Actor* created = sprobotTemp2.m_pObject->cFormType == 0x41 ? (Actor*)sprobotTemp2.m_pObject : 0;
                if (created) {
                    created->IncRefCount();
                    hrobot.m_pObject = created;
                }
                robotRefData = false;
            }
        }

        Actor* hrobotRef = hrobot.m_pObject;
        if (hrobotRef) {
            TaskQueueInterface_QueueActorSetPosition(TaskQueueInterface_pInstance, hrobotRef, hrobotRef->pParentCell, sprobotTemp, angle, false, true);
            NiMatrix3 rotMat = { { { 1.0f, 0.0f, 0.0f, 0.0f }, { 0.0f, 1.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 1.0f, 0.0f } } };
            NiMatrix3_FromEulerAnglesXYZ(&rotMat, 0.0f, 0.0f, angle);
            TESObjectREFR_SetOrientation(hrobotRef, rotMat);
            void* mem = MemoryManager::Instance().Allocate(0x28, 0, false);
            WorkbenchMenuBase::InitParams* params = mem ? new (mem) WorkbenchMenuBase::InitParams() : 0;
            params->hWorkbench = hWorkbench.iBits;
            TESObjectREFR* old = (&params->pRef)[0];
            if (old != hrobotRef) {
                hrobotRef->IncRefCount();
                (&params->pRef)[0] = hrobotRef;
                if (old)
                    old->DecRefCount();
            }
            params->bRobot = robotRefData;
            BSUIMessageData_SendUIPtrMessage(InterfaceStrings_QRobotModMenu(), UIMT_SHOW, params);
        }

    } else {
        reinterpret_cast<PlayerCharacter*>(pPlayer_2)->InitiateGetUpPackage();
    }
}
