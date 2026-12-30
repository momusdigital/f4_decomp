// Functions of game/misc/TaskQueueInterface in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <string.h>
#include "TESForm.h"
#include "types/BGSLocation.h"

// @f4 0x140d59480  game/misc/TaskQueueInterface.cpp:562
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

class NiPoint3 {
public:
    NiPoint3(const NiPoint3& arSrc) : x(arSrc.x), y(arSrc.y), z(arSrc.z) {}
    float x;
    float y;
    float z;
};

class TESObjectREFR;
class Actor;

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle {
public:
    uint32_t iHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
};

class AIProcess {
public:
    float GetDeathForce() const;
    const NiPoint3& GetDeathForceDirection() const;
};

class TESObjectREFR {
public:
    virtual ~TESObjectREFR();

    BSPointerHandle<TESObjectREFR> GetHandle();

    uint64_t uiUnknown8;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
    uint64_t uiUnknown30;   // meaning unknown
    uint64_t uiUnknown38;   // meaning unknown
    uint64_t uiUnknown40;   // meaning unknown
    uint64_t uiUnknown48;   // meaning unknown
    uint64_t uiUnknown50;   // meaning unknown
    uint64_t uiUnknown58;   // meaning unknown
    uint64_t uiUnknown60;   // meaning unknown
    uint64_t uiUnknown68;   // meaning unknown
    uint64_t uiUnknown70;   // meaning unknown
    uint64_t uiUnknown78;   // meaning unknown
    uint64_t uiUnknown80;   // meaning unknown
    uint64_t uiUnknown88;   // meaning unknown
    uint64_t uiUnknown90;   // meaning unknown
    uint64_t uiUnknown98;   // meaning unknown
    uint64_t uiUnknownA0;   // meaning unknown
    uint64_t uiUnknownA8;   // meaning unknown
    uint64_t uiUnknownB0;   // meaning unknown
    uint64_t uiUnknownB8;   // meaning unknown
    uint64_t uiUnknownC0;   // meaning unknown
    uint64_t uiUnknownC8;   // meaning unknown
    uint64_t uiUnknownD0;   // meaning unknown
    uint64_t uiUnknownD8;   // meaning unknown
    uint64_t uiUnknownE0;   // meaning unknown
    uint64_t uiUnknownE8;   // meaning unknown
    uint64_t uiUnknownF0;   // meaning unknown
    uint64_t uiUnknownF8;   // meaning unknown
    uint64_t uiUnknown100;   // meaning unknown
    uint64_t uiUnknown108;   // meaning unknown
};

class Actor : public TESObjectREFR {
public:
    bool GetKillQueued() const;
    void SetKillQueued(bool abQueued);

    uint64_t uiUnknown110;   // meaning unknown
    uint64_t uiUnknown118;   // meaning unknown
    uint64_t uiUnknown120;   // meaning unknown
    uint64_t uiUnknown128;   // meaning unknown
    uint64_t uiUnknown130;   // meaning unknown
    uint64_t uiUnknown138;   // meaning unknown
    uint64_t uiUnknown140;   // meaning unknown
    uint64_t uiUnknown148;   // meaning unknown
    uint64_t uiUnknown150;   // meaning unknown
    uint64_t uiUnknown158;   // meaning unknown
    uint64_t uiUnknown160;   // meaning unknown
    uint64_t uiUnknown168;   // meaning unknown
    uint64_t uiUnknown170;   // meaning unknown
    uint64_t uiUnknown178;   // meaning unknown
    uint64_t uiUnknown180;   // meaning unknown
    uint64_t uiUnknown188;   // meaning unknown
    uint64_t uiUnknown190;   // meaning unknown
    uint64_t uiUnknown198;   // meaning unknown
    uint64_t uiUnknown1A0;   // meaning unknown
    uint64_t uiUnknown1A8;   // meaning unknown
    uint64_t uiUnknown1B0;   // meaning unknown
    uint64_t uiUnknown1B8;   // meaning unknown
    uint64_t uiUnknown1C0;   // meaning unknown
    uint64_t uiUnknown1C8;   // meaning unknown
    uint64_t uiUnknown1D0;   // meaning unknown
    uint64_t uiUnknown1D8;   // meaning unknown
    uint64_t uiUnknown1E0;   // meaning unknown
    uint64_t uiUnknown1E8;   // meaning unknown
    uint64_t uiUnknown1F0;   // meaning unknown
    uint64_t uiUnknown1F8;   // meaning unknown
    uint64_t uiUnknown200;   // meaning unknown
    uint64_t uiUnknown208;   // meaning unknown
    uint64_t uiUnknown210;   // meaning unknown
    uint64_t uiUnknown218;   // meaning unknown
    uint64_t uiUnknown220;   // meaning unknown
    uint64_t uiUnknown228;   // meaning unknown
    uint64_t uiUnknown230;   // meaning unknown
    uint64_t uiUnknown238;   // meaning unknown
    uint64_t uiUnknown240;   // meaning unknown
    uint64_t uiUnknown248;   // meaning unknown
    uint64_t uiUnknown250;   // meaning unknown
    uint64_t uiUnknown258;   // meaning unknown
    uint64_t uiUnknown260;   // meaning unknown
    uint64_t uiUnknown268;   // meaning unknown
    uint64_t uiUnknown270;   // meaning unknown
    uint64_t uiUnknown278;   // meaning unknown
    uint64_t uiUnknown280;   // meaning unknown
    uint64_t uiUnknown288;   // meaning unknown
    uint64_t uiUnknown290;   // meaning unknown
    uint64_t uiUnknown298;   // meaning unknown
    uint64_t uiUnknown2A0;   // meaning unknown
    uint64_t uiUnknown2A8;   // meaning unknown
    uint64_t uiUnknown2B0;   // meaning unknown
    uint64_t uiUnknown2B8;   // meaning unknown
    uint64_t uiUnknown2C0;   // meaning unknown
    uint64_t uiUnknown2C8;   // meaning unknown
    uint32_t m_uFlags;                 // +0x2D0 NiTFlags<unsigned int,Actor>
    float fUpdateTargetTimer;          // +0x2D4
    NiPoint3 EditorLocCoord;           // +0x2D8
    NiPoint3 EditorLocRot;             // +0x2E4
    TESForm* pEditorLocForm;           // +0x2F0
    BGSLocation* pEditorLocation;      // +0x2F8
    AIProcess* pCurrentProcess;   // +0x300
};

struct DISMEMBER_DATA {
    int iLimb;
    int iCause;
    BSPointerHandle<Actor> hKiller;
};

// One packed argument slot: every argument takes 8 bytes (guessed layout).
union BSPackedTaskArg {
    uint32_t uiValue;
    float fValue;
    bool bValue;
    void* pValue;
};

struct BSPackedTask {
    uint32_t uiType;
    BSPackedTaskArg kArgs[15];
};

class BSPackedTaskQueue {
public:
    virtual ~BSPackedTaskQueue();
    virtual bool Push(const BSPackedTask& arTask);
};

extern bool TaskQueueInterface_bActive;          // queueing enabled (meaning guessed)
extern uint32_t TaskQueueInterface_ThreadID;      // main thread id (meaning guessed)
extern BSSpinLock ActiveQueueLock;    // TaskQueueInterface ActiveQueueLock

class TaskQueueInterface {
public:
    void QueueActorKill(Actor* __restrict apActor, float afDamage, DISMEMBER_DATA* apDismemberData, bool abSendEvent, bool abRagdollInstant);
    static void TaskUnpackFunc(const BSPackedTask& arTask);

    BSPackedTaskQueue* pQueue;
    BSPackedTaskQueue* pSecondaryQueue;
    BSPackedTaskQueue* pActiveQueue;
};

// src: PC_PDB_2019 0x140d59480
void TaskQueueInterface::QueueActorKill(Actor* __restrict apActor, float afDamage, DISMEMBER_DATA* apDismemberData, bool abSendEvent, bool abRagdollInstant)
{
    if (apActor && !apActor->GetKillQueued()) {
        BSPackedTask task;
        memset(&task, 0, sizeof(task));
        task.uiType = 8;
        task.kArgs[0].uiValue = apActor->GetHandle().iHandle;
        task.kArgs[1].fValue = afDamage;
        task.kArgs[2].pValue = apDismemberData;
        float fForce = apActor->pCurrentProcess ? apActor->pCurrentProcess->GetDeathForce() : 1.0f;
        task.kArgs[3].fValue = fForce;
        if (fForce != 1.0f) {
            NiPoint3 kDirection = apActor->pCurrentProcess->GetDeathForceDirection();
            task.kArgs[4].fValue = kDirection.x;
            task.kArgs[5].fValue = kDirection.y;
            task.kArgs[6].fValue = kDirection.z;
        }
        task.kArgs[7].bValue = abSendEvent;
        task.kArgs[8].bValue = abRagdollInstant;
        apActor->SetKillQueued(true);

        bool bQueued = false;
        if (TaskQueueInterface_bActive) {
            uint32_t uiMainThread = TaskQueueInterface_ThreadID;
            if (uiMainThread != GetCurrentThreadId()) {
                ActiveQueueLock.Lock();
                bQueued = pActiveQueue->Push(task);
                ActiveQueueLock.Unlock();
            }
        }
        if (!bQueued)
            TaskUnpackFunc(task);
    }
}
