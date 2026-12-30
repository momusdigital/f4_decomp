#include "f4_common.h"
#include "MemoryManager.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "BSReadWriteLock.h"
#include <intrin.h>
#include <new>
#include "shared/BSTMessageQueue.h"
#include "shared/BSTObjectArenaHeapAlloc.h"
#include "BSTArray_inst.h"

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PC_PDB_2019 0x14067a840 (function name, parameter and local names)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, virtual slots and
// layouts of the stand-in types; untouched ranges are gaps named by their offset; template parameter names are ours)

class TESNPC;
class NiAVObject;
class BSFaceGenPendingHeadData;
class BSFaceGenNiNode;
struct BSIntrusiveRefCounted;

// src: PDB 1.10.155 (singleton base chain, the size, 0x1)
template <class T, class U>
struct BSTSDMTraits
{
};

template <class T>
struct BSTSingletonSDMOpStaticBuffer
{
};

template <class T>
struct BSTSingletonSDMBase
{
};

template <class T, template <class> class U>
struct BSTSingletonSDM : public BSTSingletonSDMBase<BSTSDMTraits<T, U<T> > >
{
};

// src: PDB 1.10.155 (member, the constructors, the destructor, IncRef and DecRef)
struct BSIntrusiveRefCounted
{
    BSIntrusiveRefCounted();
    BSIntrusiveRefCounted(const BSIntrusiveRefCounted& arRhs);

    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (class template, Acquire and Release with their parameters)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr) const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(apPtr))->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(apPtr))->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (class template, the constructors, the destructor, the assignments, GetPtr, the member, the size, 0x8)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& aRhs) : pPtr(aRhs.pPtr) { RefCountPolicy<T>::Acquire(aRhs.pPtr); }
    BSTSmartPointer(T* apRhs) : pPtr(apRhs) { RefCountPolicy<T>::Acquire(apRhs); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    const BSTSmartPointer& operator=(T* apRhs)
    {
        T* pOldPtr = pPtr;
        if (apRhs != pOldPtr)
        {
            pPtr = apRhs;
            RefCountPolicy<T>::Acquire(apRhs);
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    const BSTSmartPointer& operator=(const BSTSmartPointer& aRhs)
    {
        if (aRhs.pPtr != pPtr)
        {
            T* pOldPtr = pPtr;
            pPtr = RefCountPolicy<T>::Acquire(aRhs.pPtr);
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    T* GetPtr() const { return pPtr; }

    T* pPtr;
};

// src: PDB 1.10.155 (class template, the constructors, the destructor, the copy assignment, the member, the size, 0x8)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject) m_pObject->IncRefCount();
    }
    NiPointer(const NiPointer& arPtr) : m_pObject(arPtr.m_pObject)
    {
        T* pObject = arPtr.m_pObject;
        if (pObject) pObject->IncRefCount();
        m_pObject = pObject;
    }
    ~NiPointer()
    {
        T* pObject = m_pObject;
        if (pObject) pObject->DecRefCount();
    }

    NiPointer& operator=(const NiPointer& arPtr)
    {
        if (arPtr.m_pObject != m_pObject)
        {
            arPtr.m_pObject->IncRefCount();
            T* pOldObject = m_pObject;
            m_pObject = arPtr.m_pObject;
            if (pOldObject) pOldObject->DecRefCount();
        }
        return *this;
    }

    T* m_pObject;
};

// src: PDB 1.10.155 (the bases, virtual slot 1 DeleteThis, the size, 0x10, gaps named by their offset)
// src: PDB 1.10.155 (base, virtual slot 1, the size, 0x28, gaps named by their offset)
class NiObjectNET : public NiObject
{
public:
    unsigned char unknown010[0x18];
};

// src: PDB 1.10.155 (base, the size, 0x120, gaps named by their offset)
class NiAVObject : public NiObjectNET
{
public:
    unsigned char unknown028[0xf8];
};

enum BS_TASK_STATE;
enum IO_TASK_PRIORITY;

// src: PDB 1.10.155 (the destructor, the constructors, virtual slots 0 to 9, static members, IncRefCount and
// DecRefCount, the member iRefCount at its offset, the size, 0x40, gaps named by their offset)
class IOTask
{
public:
    IOTask(IO_TASK_PRIORITY aePriority, bool abPausable);

    virtual ~IOTask();
    virtual bool GetDescription(char* apDescription, unsigned int aiSize) const;
    virtual void Run();
    virtual void Finish() = 0;
    virtual void Cancel(BS_TASK_STATE aeState, void* apData);
    virtual bool Process();
    virtual void PostProcess();
    virtual void Requeue(IO_TASK_PRIORITY aeNewPriority);
    virtual void GenerateKey();
    virtual bool TryCompleteTask();

    static const int MAX_REF_COUNT;
    static int iTotalIOTaskCount;
    static int iStaticCounter;
    static int iStaticOffset;

    void IncRefCount()
    {
        _InterlockedIncrement(reinterpret_cast<long*>(&iRefCount));
    }

    void DecRefCount()
    {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&iRefCount)) == 0)
            delete this;
    }

    unsigned char unknown008[0x28];
    int iRefCount;   // 30 (in the PDB)
    unsigned char unknown034[0xc];
};

// src: PDB 1.10.155 (base, the destructor, the constructors, the overrides, the size, 0x60, gaps named by their offset)
class QueuedFile : public IOTask
{
public:
    QueuedFile(IO_TASK_PRIORITY aePriority, QueuedFile* apParent, bool abPausable);

    virtual ~QueuedFile();
    virtual void Finish();
    virtual void Cancel(BS_TASK_STATE aeState, void* apData);
    virtual void Requeue(IO_TASK_PRIORITY aeNewPriority);
    virtual void DoOnQueueMe();
    virtual void DoOnChildrenFinished();
    virtual void DoOnTaskFinished();

    unsigned char unknown040[0x20];
};

// src: PDB 1.10.155 (bases, the overrides, SetCustomizationPending with its parameter, the members used at their
// offsets, the size, 0x88, gaps named by their offset)
class BSFaceGenPendingHeadData : public QueuedFile
{
public:
    virtual bool GetDescription(char* apDescription, unsigned int aiSize) const;
    virtual void PostProcess();
    virtual bool TryCompleteTask();
    virtual void DoOnQueueMe();
    virtual void DoOnChildrenFinished();
    virtual void DoOnTaskFinished();

    void SetCustomizationPending(bool abPending) { bCustomizationPending = abPending; }

protected:
    unsigned char unknown060[0x23];
    bool bCustomizationPending;   // 83
    unsigned char unknown084[0x4];
};

namespace BSFaceGenUtils
{
    // src: PDB 1.10.155 (base, the constructor, the size, 0x238, gaps named by their offset)
    class FaceGenData : public BSIntrusiveRefCounted
    {
    public:
        FaceGenData();
        ~FaceGenData();

        unsigned char unknown004[0x234];
    };
}


// src: PDB 1.10.155 (base, virtual slots 0 to 4, the members at their offsets, the size, 0x3100, gaps named by their offset)
template <class T, int I0>
class BSTCommonStaticMessageQueue : public BSTMessageQueue<T>
{
public:
    virtual ~BSTCommonStaticMessageQueue();
    virtual bool Push(const T& arData);
    virtual bool TryPush(const T& arData);
    virtual bool Pop(T& arData);
    virtual bool TryPop(T& arData);

    unsigned char unknown008[0x78];
    char QueueBuffer[12288];   // 80
    void* pLLQueue;            // 3080
    unsigned char unknown3088[0x78];
};


class BSFaceGenManager;
class NiCamera;


// src: PDB 1.10.155 (the members at their offsets, the size, 0x40, gaps named by their offset)
class BSFaceGenModelMap
{
public:
    unsigned char unknown000[0x30];
    BSReadWriteLock Lock;          // 30
    bool bHasFaceGenData;          // 38
    unsigned char unknown039[0x7];
};

// src: PDB 1.10.155 (class template, base, the members at their offsets, Reserve, the size, 0x38)
template <class T, class TAlloc, int I0>
class BSTObjectArena : protected TAlloc
{
    friend class BSFaceGenManager;

public:
    struct Page;

private:
    void* Reserve();

public:
    Page* pHead;          // 00
    Page** ppTail;        // 08
    Page* pCurr;          // 10
    Page* pAvail;         // 18
    char* pCurrAddPos;    // 20
    char* pCurrHeadPos;   // 28
    unsigned int Size;    // 30
    unsigned char unknown034[0x4];
};

// src: PDB 1.10.155 (the constructor, members at their offsets, the size, 0x4)
class BSSafeSleep
{
public:
    BSSafeSleep() : uiCounter(0) {}

    void Sleep()
    {
        if (uiCounter < 10000)
        {
            ++uiCounter;
            ::Sleep(0);
        }
        else
        {
            ::Sleep(1);
        }
    }

    unsigned int uiCounter;
};

// src: PDB 1.10.155 (Lock and Unlock): a private stand-in because the shared header declares only the lock word
class BSNonReentrantSpinLock
{
public:
    void Lock()
    {
        BSSafeSleep sleeper;
        while (_InterlockedCompareExchange(reinterpret_cast<long*>(&uiLock), 1, 0) != 0)
        {
            sleeper.Sleep();
        }
        _mm_mfence();
    }

    void Unlock()
    {
        _mm_mfence();
        _InterlockedExchange(reinterpret_cast<long*>(&uiLock), 0);
    }

    unsigned int uiLock;
};

// src: PDB 1.10.155 (base, the nested struct PendingCustomizationData, members at their offsets, static members, the size, 0x3500)
class BSFaceGenManager : public BSTSingletonSDM<BSFaceGenManager, BSTSingletonSDMOpStaticBuffer>
{
public:
    // src: PDB 1.10.155 (enumeration BSFaceGenManager::PendingTextureState, the enumerators)
    enum PendingTextureState
    {
        PTS_IDLE = 0,
        PTS_LOADING = 1,
        PTS_RENDERED = 2,
        PTS_LOADING_PRESET = 3
    };

    // src: PDB 1.10.155 (the constructors, the destructor, the copy assignment, members at their offsets, the size, 0x38)
    struct PendingCustomizationData
    {
        PendingCustomizationData();
        PendingCustomizationData(TESNPC* apNPC, NiAVObject* apGeom, bool abUpdateBodyTint, bool abInitialize, bool abBlocking,
                                 BSFaceGenPendingHeadData* apPendingHeadData, void (*apOnFinish)(void*), void* apOnFinishData,
                                 const BSTSmartPointer<BSFaceGenUtils::FaceGenData, BSTSmartPointerIntrusiveRefCount>& aspFaceGenData)
            : pNPC(apNPC), spGeom(apGeom), spPendingHeadData(apPendingHeadData), pOnFinish(apOnFinish), pOnFinishData(apOnFinishData),
              bUpdateBodyTint(abUpdateBodyTint), bInitialize(abInitialize), bBlocking(abBlocking), spFaceGenData(aspFaceGenData)
        {
        }
        PendingCustomizationData(const PendingCustomizationData& arRhs)
            : pNPC(arRhs.pNPC), spGeom(arRhs.spGeom), spPendingHeadData(arRhs.spPendingHeadData), pOnFinish(arRhs.pOnFinish),
              pOnFinishData(arRhs.pOnFinishData), bUpdateBodyTint(arRhs.bUpdateBodyTint), bInitialize(arRhs.bInitialize),
              bBlocking(arRhs.bBlocking), spFaceGenData(arRhs.spFaceGenData)
        {
        }
        ~PendingCustomizationData() {}

        const PendingCustomizationData& operator=(const PendingCustomizationData& arRhs);

        TESNPC* pNPC;                                                                               // 00
        NiPointer<NiAVObject> spGeom;                                                               // 08
        NiPointer<BSFaceGenPendingHeadData> spPendingHeadData;                                      // 10
        void (*pOnFinish)(void*);                                                                   // 18
        void* pOnFinishData;                                                                        // 20
        bool bUpdateBodyTint;                                                                       // 28
        bool bInitialize;                                                                           // 29
        bool bBlocking;                                                                             // 2a
        unsigned char unknown02b[0x5];
        BSTSmartPointer<BSFaceGenUtils::FaceGenData, BSTSmartPointerIntrusiveRefCount> spFaceGenData;   // 30
    };

    unsigned char unknown000[0x1];
    bool bCustomFaceGenerationDisabled;   // 01
    unsigned char unknown002[0x2];
    unsigned int uiNumActorsToMorph;      // 04
    BSNonReentrantSpinLock PendingCustomizationOverflowLock;   // 08
    unsigned char unknown00c[0x74];
    BSTCommonStaticMessageQueue<PendingCustomizationData, 128> PendingCustomizationQueue;   // 80
    BSTObjectArena<PendingCustomizationData, BSTObjectArenaHeapAlloc, 128> PendingCustomizationOverflowA;   // 3180
    PendingCustomizationData CurrentPendingCustomization;   // 31b8
    PendingCustomizationData NextPendingCustomization;      // 31f0
    BSSpinLock PendingCustomizationTextureUpdateLock;       // 3228
    void* pCustomizationBuffer;                             // 3230
    BSFaceGenUtils::FaceGenData OwnCustomizationData;       // 3238
    TESNPC* pCachedNPC;                                 // 3470
    BSTSmartPointer<BSFaceGenUtils::FaceGenData, BSTSmartPointerIntrusiveRefCount> spCachedFaceGenData;   // 3478
    BSTArray<TESNPC*, BSTArrayHeapAllocator> CachedNPCsA;   // 3480
    unsigned int uiCurrentPresetPreloading;                 // 3498
    unsigned int uiPresetPreloadingPivot;                   // 349c
    PendingTextureState ePendingState;                      // 34a0
    bool bEmotions;                                         // 34a4
    unsigned char unknown34a5[0x3];
    NiCamera* pWorldCamera;                                 // 34a8
    BSFaceGenModelMap ModelMap;                             // 34b0
    bool bUseProceduralEyeBlinking;                         // 34f0
    unsigned char unknown34f1[0x3];
    int iCycleCtrlID;                                       // 34f4
    bool bPlayerIsGeneratingTextures;                       // 34f8
    unsigned char unknown34f9[0x7];

private:
    void QueueCustomizationTexturesForNPC(TESNPC* apNPC, NiAVObject* ap3D, bool abUpdateBodyTint, bool abInitialize,
                                          BSFaceGenPendingHeadData* apPendingHeadData, void (*apOnQueued)(void*),
                                          void (*apOnFinish)(void*), void* apData,
                                          const BSTSmartPointer<BSFaceGenUtils::FaceGenData, BSTSmartPointerIntrusiveRefCount>& aspFaceGenData);
};

// BSFaceGenManager::bForceCustomizationIsBlocking (src: PDB 1.10.155), a thread-local static read directly through its placeholder.
extern __declspec(thread) bool BSFaceGenManager_bForceCustomizationIsBlocking;

// src: PC_PDB_2019 0x14067a840
void BSFaceGenManager::QueueCustomizationTexturesForNPC(TESNPC* apNPC, NiAVObject* ap3D, bool abUpdateBodyTint, bool abInitialize,
                                                        BSFaceGenPendingHeadData* apPendingHeadData, void (*apOnQueued)(void*),
                                                        void (*apOnFinish)(void*), void* apData,
                                                        const BSTSmartPointer<BSFaceGenUtils::FaceGenData, BSTSmartPointerIntrusiveRefCount>& aspFaceGenData)
{
    if (apPendingHeadData)
        apPendingHeadData->SetCustomizationPending(true);

    if (apOnQueued)
        apOnQueued(apData);

    BSTSmartPointer<BSFaceGenUtils::FaceGenData, BSTSmartPointerIntrusiveRefCount> spFaceGenData = aspFaceGenData;
    if (!spFaceGenData.GetPtr())
        spFaceGenData = pCachedNPC == apNPC ? spCachedFaceGenData.GetPtr() : &OwnCustomizationData;

    PendingCustomizationData data(apNPC, ap3D, abUpdateBodyTint, abInitialize, BSFaceGenManager_bForceCustomizationIsBlocking, apPendingHeadData, apOnFinish, apData,
                                  spFaceGenData);

    if (BSFaceGenManager_bForceCustomizationIsBlocking || !PendingCustomizationQueue.Push(data))
    {
        BSAutoLock<BSNonReentrantSpinLock> autoLock(PendingCustomizationOverflowLock);
        PendingCustomizationData* pOverflowData =
            static_cast<PendingCustomizationData*>(PendingCustomizationOverflowA.Reserve());
        if (pOverflowData)
            new (pOverflowData) PendingCustomizationData(data);
    }
}
