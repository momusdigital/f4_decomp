// src: PC_PDB_2019 0x141b96700
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSReadWriteLock.h"
#include "NiRefObject.h"
#include "MemoryManager.h"
#include "NiPointer.h"
#include "shared/BSTArrayIteratorBase.h"

inline void* operator new(size_t, void* p) { return p; }
inline void operator delete(void*, void*) {}

class NiCloningProcess;

class NiExtraData : public NiRefObject {
public:
    virtual void GetRTTI();
    virtual void unk18();
    virtual void unk20();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual NiExtraData* Clone(NiCloningProcess& arCloning);
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void KeepForExport();
    virtual void KeepForExporterOnly();
    virtual bool CanClone();
};



struct ExtraArray : BSTArray<NiPointer<NiExtraData>, BSTArrayHeapAllocator> {
    struct iterator : public BSTArrayIteratorBase {
        NiPointer<NiExtraData>* ptr;
        iterator(NiPointer<NiExtraData>* p) : ptr(p) {}
        bool operator!=(const iterator& rhs) const { return ptr != rhs.ptr; }
        iterator& operator++() { ++ptr; return *this; }
        NiPointer<NiExtraData>& operator*() const { return *ptr; }
    };
    iterator begin() {
        NiPointer<NiExtraData>* first = 0;
        if (size) {
            first = static_cast<NiPointer<NiExtraData>*>(QBuffer());
        }
        return iterator(first);
    }
    iterator end() {
        NiPointer<NiExtraData>* last;
        if (!size) {
            last = 0;
        } else {
            last = static_cast<NiPointer<NiExtraData>*>(QBuffer()) + size;
        }
        return iterator(last);
    }
};

void BSReadWriteLock_LockForRead(BSReadWriteLock* pLock);
void BSReadWriteLock_UnlockRead(BSReadWriteLock* pLock);
struct LockBits { uint32_t uiWriterThread; volatile uint32_t uiLock; };
LockBits* BSReadWriteLock_ctor(BSReadWriteLock* pLock);

class BSAutoReadLock {
public:
    BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) {
        BSReadWriteLock_LockForRead(pLock);
    }
    ~BSAutoReadLock() {
        if (pLock) {
            BSReadWriteLock_UnlockRead(pLock);
        }
    }

    BSReadWriteLock* pLock;
};

class NiExtraDataContainer {
public:
    __forceinline NiExtraDataContainer(unsigned int uiInitialSize) {
        ExtraA.InitialReserve(
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&ExtraA),
            uiInitialSize,
            sizeof(NiPointer<NiExtraData>));
        *BSReadWriteLock_ctor(&Lock);
    }

    NiExtraDataContainer* Clone(NiCloningProcess& arCloning);

    ExtraArray ExtraA;
    BSReadWriteLock Lock;
};

// src: PC_PDB_2019 0x141b96700
NiExtraDataContainer* NiExtraDataContainer::Clone(NiCloningProcess& arCloning) {
    BSAutoReadLock kLock(Lock);

    NiExtraDataContainer* pkClone = 0;
    unsigned int uiCloneable = 0;
    for (auto& rExtra : ExtraA) {
        if (rExtra->CanClone()) {
            uiCloneable++;
        }
    }

    if (uiCloneable) {
        void* pMem = MemoryManager::Instance().Allocate(sizeof(NiExtraDataContainer), 0, false);
        pkClone = pMem ? new (pMem) NiExtraDataContainer(uiCloneable) : 0;

        for (auto& rExtra : ExtraA) {
            if (rExtra && rExtra->CanClone()) {
                NiExtraData* pkCloned = rExtra->Clone(arCloning);
                unsigned int uiIndex = pkClone->ExtraA.AddUninitialized(
                    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&pkClone->ExtraA),
                    pkClone->ExtraA.QAllocSize(),
                    sizeof(NiPointer<NiExtraData>));
                if (uiIndex != static_cast<unsigned int>(-1)) {
                    NiPointer<NiExtraData>* pSlot =
                        static_cast<NiPointer<NiExtraData>*>(pkClone->ExtraA.QBuffer()) + uiIndex;
                    new (pSlot) NiPointer<NiExtraData>(pkCloned);
                }
            }
        }
    }

    return pkClone;
}
