// Functions of game/ai/NonMorphFaceManagement in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSSpinLock.h"
#include <new>
#include <string.h>
#include "BSFixedString.h"
#include "BSTArray.h"
#include <intrin.h>
#include "NiRefObject.h"
#include "shared/BSTIteratorBase.h"
#include "BSTArray_inst.h"
#include "shared/BSTArrayIterator.h"
#include "types/LipSynchAnim.h"
#include "types/BSAnimationGraphManager.h"

// @f4 0x1409c4890  game/ai/NonMorphFaceManagement.cpp:65
namespace ns_RetrieveInternalHandle_uint {
extern char MemoryManager_Instance_cbuffer[];        // cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;  // uiinitFence

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void* Allocate(size_t size, unsigned int alignment, bool aligned);

protected:
    static void UpdateInitState(char* buffer, unsigned int* fence);
};

namespace BSStringPool { struct Entry; }


namespace
{
    struct NMFM_InternalInstanceData
    {
        NMFM_InternalInstanceData* next;
        uint64_t uiUnknown08; // meaning unknown
        uint32_t* channelValues;
        BSFixedString* channelNames;
        uint64_t uiUnknown20; // meaning unknown
        int32_t uiUnknown28; // meaning unknown
        uint16_t uiUnknown2C; // meaning unknown
        unsigned int numChannels;

        NMFM_InternalInstanceData()
            : next(0), uiUnknown08(0), uiUnknown20(0), uiUnknown28(-1), uiUnknown2C(0)
        {}

    };
}

extern BSSpinLock ProtectInternalDataLock_2;                   // ProtectInternalDataLock
extern NMFM_InternalInstanceData* pFreeList;   // pFreeList
extern NMFM_InternalInstanceData* pUpdateList;   // pUpdateList

namespace
{
// src: PC_PDB_2019 0x1409c4890
NMFM_InternalInstanceData* RetrieveInternalHandle(unsigned int auiNumChannels)
{
    BSAutoLock<BSSpinLock> guard(ProtectInternalDataLock_2);
    NMFM_InternalInstanceData* entry;
    if (auiNumChannels <= 6 && pFreeList)
    {
        entry = pFreeList;
        pFreeList = entry->next;
        entry->numChannels = auiNumChannels;
        memset(entry->channelValues, 0, auiNumChannels * sizeof(*entry->channelValues));
    }
    else
    {
        MemoryManager& manager = MemoryManager::GetSingleton();
        size_t size = sizeof(*entry) + auiNumChannels * (sizeof(uint32_t) + sizeof(BSFixedString));
        entry = new (manager.Allocate(size, 0, false)) NMFM_InternalInstanceData;
        if (entry)
        {
            entry->numChannels = auiNumChannels;
            entry->channelValues = reinterpret_cast<uint32_t*>(entry + 1);
            memset(entry->channelValues, 0, auiNumChannels * sizeof(*entry->channelValues));
            entry->channelNames = reinterpret_cast<BSFixedString*>(entry->channelValues + entry->numChannels);
            for (unsigned int i = 0; i < entry->numChannels; ++i)
                new (entry->channelNames + i) BSFixedString;
        }
    }
    entry->next = pUpdateList;
    pUpdateList = entry;
    return entry;
}
}
}   // namespace ns_RetrieveInternalHandle_uint

// @f4 0x1409c4b90  game/ai/NonMorphFaceManagement.cpp:119
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace ns_InitializeInternalHandleData {

#define BSFIXEDSTRING_SPECIAL_MEMBERS

class BSSoundHandle
{
public:
    BSSoundHandle() : iSoundID(0xffffffff), bAssumeSuccess(false), eState(0) {}

    unsigned int iSoundID;
    bool bAssumeSuccess;
    unsigned char eState;
};

template <class T> struct BSTSmartPointerIntrusiveRefCount;

template <class T, template <class> class Policy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer();
    T* pPtr;
};
namespace LipSynchAnimDB
{
    struct DBTraits;
}

namespace BSResource
{
    template <class T>
    class EntryDB;

    template <class T, class TDB>
    struct EntryDBTraits
    {
        struct CArgs;
    };

    template <class T, class TArgs>
    class Entry;

    template <class TEntry, class TEntryDB>
    class RHandleType
    {
    public:
        RHandleType() : pEntry(0) {}
        RHandleType(TEntry* apEntry) : pEntry(apEntry) {}
        ~RHandleType();

        TEntry* pEntry;
    };
}

typedef BSResource::Entry<LipSynchAnim*, BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits> >::CArgs> LipEntry;
typedef BSResource::RHandleType<LipEntry, BSResource::EntryDB<LipSynchAnimDB::DBTraits> > LipHandle;

namespace
{
    struct NMFM_InternalInstanceData
    {
        NMFM_InternalInstanceData(unsigned int auiNumChannels)
            : pNext(0), spGraphManager(), pChannelData(0), pChannelNames(0), hAnim(), hSound(), uiNumChannels(auiNumChannels)
        {
            pChannelData = reinterpret_cast<float*>(this + 1);
            memset(pChannelData, 0, uiNumChannels * sizeof(float));
            pChannelNames = reinterpret_cast<BSFixedString*>(pChannelData + uiNumChannels);
            for (unsigned int i = 0; i < uiNumChannels; ++i)
                new (&pChannelNames[i]) BSFixedString();
        }
        ~NMFM_InternalInstanceData();

        NMFM_InternalInstanceData* pNext;
        BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> spGraphManager;
        float* pChannelData;
        BSFixedString* pChannelNames;
        LipHandle hAnim;
        BSSoundHandle hSound;
        unsigned int uiNumChannels;
        float fLipTime;
    };
}

extern NMFM_InternalInstanceData* pFreeList;
extern unsigned char InternalStore[32][128];

namespace
{

    void InitializeInternalHandleData()
    {
        for (unsigned int i = 0; i < 32; ++i)
        {
            NMFM_InternalInstanceData* pData = new (InternalStore[i]) NMFM_InternalInstanceData(6);
            memset(pData->pChannelData, 0, pData->uiNumChannels * sizeof(float));
            if (i < 31)
                pData->pNext = reinterpret_cast<NMFM_InternalInstanceData*>(InternalStore[i + 1]);
        }
        pFreeList = reinterpret_cast<NMFM_InternalInstanceData*>(InternalStore);
    }
}
}   // namespace ns_InitializeInternalHandleData
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")

// @f4 0x1409c5010  bsanimation/BSAnimationGraphManager.h:193
namespace ns_BSAnimationGraphManager_ForEachSubGraphManager_EachGraphMgrFunctor {
// BSAnimationGraphManager::ForEachSubGraphManager<EachGraphMgrFunctor> (0x1409c5010): sets a float graph variable on every
// sub graph manager, under the dependent manager lock.


extern __declspec(thread) uint32_t etMemContextS;

// Files the allocations of its scope under a memory context and restores the previous one at scope exit.
class MemoryContextScope
{
public:
    explicit MemoryContextScope(uint32_t auiContext) : uiPreviousContext(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPreviousContext; }

private:
    uint32_t uiPreviousContext;
};

namespace AnimationSystemUtils
{
template <class T>
struct SetGraphVariableFunctor
{
    const void* pName;
    T tValue;
};
}

template <class T>
struct BSTSmartPointerIntrusiveRefCount;

class BSAnimationGraphManager;

// A reference to an object that counts its own references.
template <class T, template <class> class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    explicit BSTSmartPointer(T* apPtr) : pPtr(apPtr)
    {
        if (pPtr)
            pPtr->IncRef();
    }
    ~BSTSmartPointer()
    {
        if (pPtr)
            Release(pPtr);
    }
    static void Release(T* apPtr)
    {
        if (!_InterlockedDecrement(&apPtr->iRefCount))
            apPtr->DeleteThis(1);
    }

    T* pPtr;
};


class BSAnimationGraphManager
{
public:
    // A sub manager reference whose low bit is a flag.
    class DependentManagerSmartPtr : public BSTSmartPointer<BSAnimationGraphManager>
    {
    public:
        DependentManagerSmartPtr(const DependentManagerSmartPtr& arOther)
            : BSTSmartPointer<BSAnimationGraphManager>(arOther.QManager())
        {
            uiBits() = arOther.uiBits();
        }
        ~DependentManagerSmartPtr() { pPtr = QManager(); }

        BSAnimationGraphManager* QManager() const
        {
            return reinterpret_cast<BSAnimationGraphManager*>(reinterpret_cast<const uintptr_t&>(pPtr) & ~(uintptr_t)1);
        }
        uintptr_t& uiBits() { return reinterpret_cast<uintptr_t&>(pPtr); }
        const uintptr_t& uiBits() const { return reinterpret_cast<const uintptr_t&>(pPtr); }
    };

    class SubManagerArray : public BSTArrayHeapAllocator, public BSTArrayBase
    {
    public:
        typedef BSTArrayIterator<DependentManagerSmartPtr> iterator;
        iterator begin() { return iterator(size == 0 ? 0 : (DependentManagerSmartPtr*)data); }
        iterator end() { return iterator(size == 0 ? 0 : (DependentManagerSmartPtr*)data + size); }
    };

    virtual void DeleteThis(unsigned int auiFlags);   // slot 0
    void IncRef() { _InterlockedIncrement(&iRefCount); }

    template <class T>
    void ForEachAnimationGraph(T& arFunctor);

    template <class F>
    void ForEachSubGraphManager(F& arFunctor);

    volatile long iRefCount;                    // 0x08
    char cPad0C[0x58 - 0x0C];
    SubManagerArray spSubManagersA;             // 0x58
    char cPad70[0xC8 - 0x70];
    BSSpinLock slUpdateLock;                    // 0xC8
    BSSpinLock slDependentManagerLock;          // 0xD0
    unsigned int uiActiveGraph;                 // 0xD8
    unsigned int uiGenerateDepth;               // 0xDC
};

namespace
{
    // Hands each sub graph manager the float variable to set.
    struct EachGraphMgrFunctor
    {
        void operator()(BSAnimationGraphManager& arManager)
        {
            arManager.ForEachAnimationGraph<AnimationSystemUtils::SetGraphVariableFunctor<float> >(*pFunctor);
        }

        AnimationSystemUtils::SetGraphVariableFunctor<float>* pFunctor;
    };
}

struct Holder : BSTIteratorBase
{
    explicit Holder(BSAnimationGraphManager::DependentManagerSmartPtr* a) : p(a) {}
    BSAnimationGraphManager::DependentManagerSmartPtr* p;
};

// src: PC_PDB_2019 0x1409c5010
template <>
void BSAnimationGraphManager::ForEachSubGraphManager<EachGraphMgrFunctor>(EachGraphMgrFunctor& arFunctor)
{
    MemoryContextScope kContext(0x73);
    BSAutoLock<BSSpinLock> kLock(slDependentManagerLock);
    for (SubManagerArray::iterator it = spSubManagersA.begin(), itEnd = spSubManagersA.end(); it != itEnd; ++it)
    {
        DependentManagerSmartPtr curr(*it);
        Holder h(&curr);
        if (curr.QManager())
            arFunctor(*curr.QManager());
    }
}
}   // namespace ns_BSAnimationGraphManager_ForEachSubGraphManager_EachGraphMgrFunctor
