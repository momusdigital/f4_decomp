// src: PC_PDB_2019 0x1402b0890
#include "f4_common.h"
#include "Actor.h"
#include "BSNonReentrantSpinLock.h"
#include "BSPointerHandle.h"
#include "BSSpinLock.h"
#include "BSTSingletonSDM.h"
#include "MemoryManager.h"
#include "NiPoint3A.h"
#include "NiTransform.h"
#include <intrin.h>
#include <string.h>
#include "shared/HandleManager.h"

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

class NiAVObject;
class NiNode;
class BSShaderTextureSet;
class ActorValueInfo;
struct FinalizeDismembermentData;

template <class T>
class NiPointer {
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject) {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer() {}
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

namespace BSCRC32 {
    void GenerateCRC(unsigned int& auiCRC, unsigned int auiVal, unsigned int auiInitial);
}

struct FinalizeDismembermentData {
    ~FinalizeDismembermentData();
};

void FinalizeDismembermentForActor(
    const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& ahActor,
    FinalizeDismembermentData* apData);

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(
        const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle,
        NiPointer<T>& arOut);

};

void BipedAnim_RunBiped3DDetach(
    const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& ahActor,
    NiAVObject* apObject,
    bool abUnused);

class TaskQueueInterface;
void TaskQueueInterface_QueueBiped3DDetach(
    TaskQueueInterface* apThis,
    const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& ahActor,
    NiAVObject* apObject,
    bool abUnused);

extern TaskQueueInterface* TaskQueueInterface_pInstance;

template <>
struct BSAutoLockDefaultPolicy<BSNonReentrantSpinLock> {
    static void Lock(BSNonReentrantSpinLock& arLock) {
        struct Spin { unsigned int n; } spin = { 0 };
        while (_InterlockedCompareExchange(reinterpret_cast<long*>(&arLock.uiLock), 1, 0) != 0) {
            if (spin.n < 10000) {
                ++spin.n;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }

    static void Unlock(BSNonReentrantSpinLock& arLock) {
        _mm_mfence();
        _InterlockedExchange(reinterpret_cast<long*>(&arLock.uiLock), 0);
    }
};

struct DISMEMBERMENT_CREATION_DATA {
    NiTransform ReferencePose;                                                 // 0x00
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;             // 0x40
    unsigned char pad_44[0x57];                                                // 0x44
    bool bExplode;                                                             // 0x9b
    bool bBloodyMess;                                                          // 0x9c
    bool bModelSwapDismemberment;                                              // 0x9d
    bool bNoBodyStump;                                                         // 0x9e
    bool bFindFirstValidChildBone;                                             // 0x9f
};

template <class Key, class Value>
struct BSTDefaultScatterTable {
    struct Entry {
        Key key;
        Value value;
        Entry* pNext;
    };

    bool Remove(const Key& arKey, Value* apOutValue) {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, arKey.iBits, 0);
        if (!pEntries) {
            return false;
        }
        Entry* pEntry = &pEntries[uiCRC & (uiSize - 1)];
        if (!pEntry->pNext) {
            return false;
        }
        Entry* pPrev = 0;
        do {
            if (pEntry->key == arKey) {
                Entry* pNext = pEntry->pNext;
                if (apOutValue) {
                    *apOutValue = pEntry->value;
                }
                if (pNext == pSentinel) {
                    if (pPrev) {
                        pPrev->pNext = pSentinel;
                    }
                    pEntry->pNext = 0;
                } else {
                    pEntry->pNext = 0;
                    memcpy_s(pEntry, sizeof(Entry), pNext, sizeof(Entry));
                    pNext->pNext = 0;
                }
                ++uiFreeCount;
                return true;
            }
            pPrev = pEntry;
            pEntry = pEntry->pNext;
        } while (pEntry != pSentinel);
        return false;
    }

    unsigned char pad_00[0x0c];
    unsigned int uiSize;        // 0x0c
    unsigned int uiFreeCount;   // 0x10
    unsigned int pad_14;        // 0x14
    Entry* pSentinel;           // 0x18
    unsigned char pad_20[0x08]; // 0x20
    Entry* pEntries;            // 0x28
};

class BGSDismembermentManager : public BSTSingletonSDM<BGSDismembermentManager, BSTSingletonSDMOpStaticBuffer> {
public:
    struct DismemberStateRing {
        unsigned char pad_00[0x7a00];
        DISMEMBERMENT_CREATION_DATA* pEntries[256]; // 0x7a00 (this + 0x7a80)
        unsigned char pad_8200[0x40];
        volatile uint64_t uiWriteIndex;             // 0x8240 (this + 0x82c0)
        unsigned char pad_8248[0x78];
        uint64_t uiReadIndex;                       // 0x82c0 (this + 0x8340)
        unsigned char pad_82c8[0xb8];
    };

private:
    void FinalizeDismemberment(
        const DISMEMBERMENT_CREATION_DATA& arInput,
        NiPointer<NiNode>& aspLimb,
        NiPointer<NiNode>& aspPrevLimb);

    void MergePreviousSeveredLimbs(
        const DISMEMBERMENT_CREATION_DATA& arInput,
        NiPointer<NiNode>& aspLimb,
        NiPointer<NiNode>& aspPrevLimb,
        Actor* apActor);

    unsigned char pad_00[0x7f];
    DismemberStateRing StateRing;                                                                         // 0x80
    BSNonReentrantSpinLock FinalizeDismembermentMapLock;                                                  // 0x8400
    BSTDefaultScatterTable<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, FinalizeDismembermentData*> FinalizeDismembermentMap; // 0x8408
    NiPoint3A RefPoseBinormal;                                                                            // 0x8440
    NiPoint3A RefPoseTangent;                                                                             // 0x8450
    float fFinalCutOffset;                                                                                // 0x8460
};

void BGSDismembermentManager::FinalizeDismemberment(
    const DISMEMBERMENT_CREATION_DATA& arInput,
    NiPointer<NiNode>& aspLimb,
    NiPointer<NiNode>& aspPrevLimb)
{
    bool bPending = false;
    uint64_t uiIdx = StateRing.uiReadIndex;
    do {
        if (uiIdx == StateRing.uiWriteIndex) {
            break;
        }
        bPending = (StateRing.pEntries[uiIdx & 0xFF]->hActor == arInput.hActor);
        ++uiIdx;
    } while (!bPending);

    FinalizeDismembermentData* pfinalizeData;
    if (!bPending) {
        BSAutoLock<BSNonReentrantSpinLock> lock(FinalizeDismembermentMapLock);
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;
        hRef.iBits = arInput.hActor.iBits;
        if (FinalizeDismembermentMap.Remove(hRef, &pfinalizeData)) {
            BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hCallRef;
            hCallRef.iBits = arInput.hActor.iBits;
            FinalizeDismembermentForActor(hCallRef, pfinalizeData);
            if (pfinalizeData) {
                pfinalizeData->~FinalizeDismembermentData();
                MemoryManager::Instance().Deallocate(pfinalizeData, false);
            }
        }
    }

    if (aspPrevLimb && !arInput.bExplode && !arInput.bModelSwapDismemberment && aspLimb) {
        NiPointer<Actor> spactorhandle;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(arInput.hActor, spactorhandle);
        struct ActorGuard {
            Actor* p;
            explicit ActorGuard(Actor* a) : p(a) {}
            ~ActorGuard() { if (p) p->DecRefCount(); }
        } guard(spactorhandle.m_pObject);
        MergePreviousSeveredLimbs(arInput, aspLimb, aspPrevLimb, guard.p);

        if (guard.p->eModelState != 1) {
            BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hDetachRef;
            hDetachRef.iBits = arInput.hActor.iBits;
            BipedAnim_RunBiped3DDetach(hDetachRef, reinterpret_cast<NiAVObject*>(aspPrevLimb.m_pObject), false);
        } else {
            BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hDetachRef;
            hDetachRef.iBits = arInput.hActor.iBits;
            TaskQueueInterface_QueueBiped3DDetach(TaskQueueInterface_pInstance, hDetachRef, reinterpret_cast<NiAVObject*>(aspPrevLimb.m_pObject), false);
        }
    }
}
