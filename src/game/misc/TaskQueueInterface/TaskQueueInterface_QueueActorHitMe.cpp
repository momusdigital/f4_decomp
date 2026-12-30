#include "f4_common.h"
#include "Setting.h"
#include "BSSpinLock.h"
#include <string.h>
#include "shared/BGSObjectInstance.h"
#include "shared/BGSObjectInstanceT.h"

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

extern char MemoryManager_Instance_cbuffer[];          // cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;    // uiinitFence

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
    void* Allocate(size_t uiSize, unsigned int uiAlignment, bool bAligned);

protected:
    static void UpdateInitState(char* pBuffer, unsigned int* pFence);
};

// The game's global new: its heap, no failure check (same body as the game's own copy at 0x1400030d0).
inline void* __cdecl operator new(size_t uiSize)
{
    return MemoryManager::GetSingleton().Allocate(uiSize, 0, false);
}

// The memory contexts the game files allocations under; their names are not known here.
enum MEM_CONTEXT
{
};

// Files the thread's allocations under one memory context while it lives.  src: PC_PDB_2019 0x1400078e0 (constructor)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(etMemContextS))
    {
        etMemContextS = eContext;
    }
    ~AutoMemContext() { etMemContextS = eOldContext; }

    MEM_CONTEXT eOldContext;
};

class Actor;
class HandleManager;

template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int iHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

extern BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;   // the invalid handle

class TESFile;
struct TESFileContainer { TESFile** pFiles; };

class TESForm
{
public:
    virtual ~TESForm();

    TESFileContainer SourceFiles;     // 0x08
    unsigned int iFormFlags;          // 0x10
    unsigned int iFormID;             // 0x14
    unsigned short sInGameFormFlags;  // 0x18
    unsigned char cFormType;          // 0x1A
};

class NiRefObject
{
public:
    virtual ~NiRefObject();

    long uiRefCount;   // 0x08
};

class BSHandleRefObject : public NiRefObject
{
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

class Actor : public TESObjectREFR
{
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T> CreateHandle(T* apObject);

    // No handle for an object that is not handle-counted (same body as the game's copy at 0x1400234e0).
    static BSPointerHandle<T> GetHandle(T* apObject)
    {
        if (apObject && !(apObject->uiRefCount & 0x3ff))
            return BSUntypedPointerHandle_21_5_hNull;
        return CreateHandle(apObject);
    }
};

class TESForm;
class TESObjectWEAP;
class TBO_InstanceData;
class BGSAttackData;
class SpellItem;
class VATSCommand;
class TESAmmo;

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

template <class T>
class BSTSmartPointer
{
public:
    T* pPtr;
};



// Field meanings are not known here; it holds 16-byte aligned vectors, so it is 16-byte aligned.
struct __declspec(align(16)) DamageImpactData
{
    uint64_t uiUnknown00;   // meaning unknown
    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
    uint64_t uiUnknown30;   // meaning unknown
    uint64_t uiUnknown38;   // meaning unknown
};

class HitData
{
public:
    HitData(const HitData& arOther);

    DamageImpactData ImpactData;                  // +0x00
    BSPointerHandle<Actor> hAggressor;            // +0x40
    BSPointerHandle<Actor> hTarget;               // +0x44
    BSPointerHandle<TESObjectREFR> hSourceRef;    // +0x48
    NiPointer<BGSAttackData> spAttackData;        // +0x50
    BGSObjectInstanceT<TESObjectWEAP> Weapon;     // +0x58
    SpellItem* pCriticalEffect;                   // +0x68
    SpellItem* pHitEffect;                        // +0x70
    BSTSmartPointer<VATSCommand> spVATSCommand;   // +0x78
    const TESAmmo* pAmmo;                         // +0x80
    void* pDamageTypesA;                          // +0x88 BSTArray of form/value pairs, not declared here
    float fHealthDamage;                          // +0x90
    float fTotalDamage;                           // +0x94
    float fPhysicalDamage;                        // +0x98
    float fTargetedLimbDamage;                    // +0x9C
    float fPercentBlocked;                        // +0xA0
    float fResistedPhysicalDamage;                // +0xA4
    float fResistedTypedDamage;                   // +0xA8
    int eStagger;                                 // +0xAC STAGGER_MAGNITUDE
    float fSneakAttackBonus;                      // +0xB0
    float fBonusHealthDamageMult;                 // +0xB4
    float fPushBack;                              // +0xB8
    float fReflectedDamage;                       // +0xBC
    float fCriticalDamageMult;                    // +0xC0
    uint32_t uiFlags;                             // +0xC4
    uint32_t EquipIndex;                          // +0xC8 BGSEquipIndex
    uint32_t uiMaterial;                          // +0xCC
    int eDamageLimb;                              // +0xD0 BGSBodyPartDefs::LIMB_ENUM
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
    void QueueActorHitMe(Actor* __restrict apTarget, HitData const& arHitData);
    static void TaskUnpackFunc(const BSPackedTask& arTask);

    BSPackedTaskQueue* pQueue;
    BSPackedTaskQueue* pSecondaryQueue;
    BSPackedTaskQueue* pActiveQueue;
};

// src: PC_PDB_2019 0x140d58e50
void TaskQueueInterface::QueueActorHitMe(Actor* __restrict apTarget, HitData const& arHitData)
{
    AutoMemContext context(static_cast<MEM_CONTEXT>(113), false, 0, 0);
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.uiType = 14;
    task.kArgs[0].uiValue = BSPointerHandleManagerInterface<Actor, HandleManager>::GetHandle(apTarget).iHandle;
    task.kArgs[1].pValue = new HitData(arHitData);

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
