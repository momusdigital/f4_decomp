// Functions of bshavok/bhkCharacterController in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSReadWriteLock.h"
#include "BSTSingletonSDM.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "hknpCollisionTypes.h"
#include "NiPoint3A.h"

// @f4 0x141da4000  bshavok/bhkCharacterController.cpp:131
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace ns_bhkCharacterControllerShapeManager_GetCapsuleShape {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

extern unsigned long hkMonitorStream_m_instance;
extern const char str_Et[];
class hkMonitorStream {
    struct TimerCommand {
        const char *m_command;
        unsigned m_time0, m_time1;
    };
    char *m_start, *m_end, *m_capacity, *m_capacityMinus16;
  public:
    static hkMonitorStream &getInstance() {
        return *static_cast<hkMonitorStream *>(TlsGetValue(hkMonitorStream_m_instance));
    }
    void timer(const char *label) {
        if (m_end < m_capacityMinus16) {
            TimerCommand *command = reinterpret_cast<TimerCommand *>(m_end);
            command->m_command = label;
            command->m_time0 = static_cast<unsigned>(__rdtsc());
            m_end = reinterpret_cast<char *>(command + 1);
        }
    }
};
extern __declspec(thread) unsigned etMemContextS;
extern const char str_TtbhkCharacterControllerShapeManager_Get_2[], str_TtbhkCharacterControllerShapeManager_Cre[];
extern const float fBS2HkScaleSC_bhkCharacterController;
class MemoryContextTracker {
    unsigned previous;
public:
    MemoryContextTracker(unsigned context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContextTracker() { etMemContextS = previous; }
};
extern void BSReadWriteLock_LockForRead(BSReadWriteLock *);
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock *);
extern void BSReadWriteLock_LockForWrite(BSReadWriteLock *);
extern void BSReadWriteLock_UnlockWrite(BSReadWriteLock *);
class BSReadLockGuard {
    BSReadWriteLock *m_lock;
public:
    BSReadLockGuard(BSReadWriteLock *lock) : m_lock(lock) { BSReadWriteLock_LockForRead(m_lock); }
    ~BSReadLockGuard() { if (m_lock) BSReadWriteLock_UnlockRead(m_lock); }
};
class BSWriteLockGuard {
    BSReadWriteLock *m_lock;
public:
    BSWriteLockGuard(BSReadWriteLock *lock) : m_lock(lock) { BSReadWriteLock_LockForWrite(m_lock); }
    ~BSWriteLockGuard() { if (m_lock) BSReadWriteLock_UnlockWrite(m_lock); }
};
class hknpCapsuleShape : public hkReferencedObject {
public:
    static hknpCapsuleShape *createCapsuleShape(const hkVector4f &, const hkVector4f &, float);
};
class bhkCharacterControllerShapeManager : public BSTSingletonSDM<bhkCharacterControllerShapeManager, BSTSingletonSDMOpStaticBuffer> {
    struct ConvexKey {
        NiPoint3 Top, Bottom;
        float fRadius, fStepHeight;
        bool bShrinkConvex;
    };
    struct CapsuleKey {
        NiPoint3 VertA, VertB;
        float fRadius;
        bool operator==(const CapsuleKey &other) const {
            return VertA == other.VertA && VertB == other.VertB && fRadius == other.fRadius;
        }
    };
    ConvexKey ConvexShapeIndicesA[10];
    hkRefPtr<hknpConvexShape> ConvexShapesA[10];
    unsigned uiCurrentConvexSlot;
    CapsuleKey CapsuleShapeIndicesA[10];
    hkRefPtr<hknpCapsuleShape> CapsuleShapesA[10];
    unsigned uiCurrentCapsuleSlot;
    BSReadWriteLock Lock;
public:
    hknpCapsuleShape *GetCapsuleShape(const NiPoint3 &, const NiPoint3 &, float);
};

// src: PC_PDB_2019 0x141da4000
hknpCapsuleShape *bhkCharacterControllerShapeManager::GetCapsuleShape(const NiPoint3 &arVertA,
        const NiPoint3 &arVertB, float afRadius) {
    MemoryContextTracker context(55);
    hkMonitorStream &stream = hkMonitorStream::getInstance();
    stream.timer(str_TtbhkCharacterControllerShapeManager_Get_2);
    CapsuleKey key = { arVertA, arVertB, afRadius };
    hknpCapsuleShape *shape = 0;
    {
        BSReadLockGuard read(&Lock);
        int found = -1;
        for (int i = 0; i < 10; ++i) {
            if (CapsuleShapeIndicesA[i] == key) { found = i; break; }
        }
        if (found != -1) {
            shape = CapsuleShapesA[found];
            shape->addReference();
        }
    }
    if (!shape) {
        hkMonitorStream &create = hkMonitorStream::getInstance();
        create.timer(str_TtbhkCharacterControllerShapeManager_Cre);
        hkVector4f vertA, vertB;
        vertA(0) = arVertA.x * fBS2HkScaleSC_bhkCharacterController;
        vertA(1) = arVertA.y * fBS2HkScaleSC_bhkCharacterController;
        vertA(2) = arVertA.z * fBS2HkScaleSC_bhkCharacterController;
        vertA(3) = 0.0f;
        vertB(0) = arVertB.x * fBS2HkScaleSC_bhkCharacterController;
        vertB(1) = arVertB.y * fBS2HkScaleSC_bhkCharacterController;
        vertB(2) = arVertB.z * fBS2HkScaleSC_bhkCharacterController;
        vertB(3) = 0.0f;
        shape = hknpCapsuleShape::createCapsuleShape(vertA, vertB, afRadius);
        create.timer(str_Et);
        BSWriteLockGuard write(&Lock);
        CapsuleShapeIndicesA[uiCurrentCapsuleSlot] = key;
        CapsuleShapesA[uiCurrentCapsuleSlot] = shape;
        uiCurrentCapsuleSlot = (uiCurrentCapsuleSlot + 1) % 10;
    }
    stream.timer(str_Et);
    return shape;
}
}   // namespace ns_bhkCharacterControllerShapeManager_GetCapsuleShape
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")

// @f4 0x141da44e0  bshavok/bhkCharacterController.cpp:78
namespace ns_bhkCharacterControllerShapeManager_GetPencilShape {
extern unsigned long hkMonitorStream_m_instance;
extern const char str_Et[];
class hkMonitorStream {
    struct TimerCommand {
        const char *m_command;
        unsigned m_time0, m_time1;
    };
    char *m_start, *m_end, *m_capacity, *m_capacityMinus16;
  public:
    static hkMonitorStream &getInstance() {
        return *static_cast<hkMonitorStream *>(TlsGetValue(hkMonitorStream_m_instance));
    }
    void timer(const char *label) {
        if (m_end < m_capacityMinus16) {
            TimerCommand *command = reinterpret_cast<TimerCommand *>(m_end);
            command->m_command = label;
            command->m_time0 = static_cast<unsigned>(__rdtsc());
            m_end = reinterpret_cast<char *>(command + 1);
        }
    }
};
extern __declspec(thread) unsigned etMemContextS;
extern const char str_TtbhkCharacterControllerShapeManager_Get[];
class MemoryContextTracker {
    unsigned previous;
public:
    MemoryContextTracker(unsigned context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContextTracker() { etMemContextS = previous; }
};
class BSReadLockGuard {
    BSReadWriteLock *m_lock;
public:
    BSReadLockGuard(BSReadWriteLock *lock) : m_lock(lock) { m_lock->LockForRead(); }
    ~BSReadLockGuard() { if (m_lock) m_lock->UnlockRead(); }
};
class BSWriteLockGuard {
    BSReadWriteLock *m_lock;
public:
    BSWriteLockGuard(BSReadWriteLock *lock) : m_lock(lock) { m_lock->LockForWrite(); }
    ~BSWriteLockGuard() { if (m_lock) m_lock->UnlockWrite(); }
};
class bhkCharacterControllerShapeManager {
    struct ConvexKey {
        NiPoint3 Top, Bottom;
        float fRadius, fStepHeight;
        bool bShrinkConvex;
        bool operator==(const ConvexKey &rhs) const {
            return Top == rhs.Top && Bottom == rhs.Bottom && fRadius == rhs.fRadius &&
                fStepHeight == rhs.fStepHeight && bShrinkConvex == rhs.bShrinkConvex;
        }
    };
    char m_singleton;
    ConvexKey ConvexShapeIndicesA[10];
    hkRefPtr<hknpConvexShape> ConvexShapesA[10];
    unsigned uiCurrentConvexSlot;
    char CapsuleShapeIndicesA[280];
    hkRefPtr<hkReferencedObject> CapsuleShapesA[10];
    unsigned uiCurrentCapsuleSlot;
    BSReadWriteLock Lock;
    hknpConvexShape *CreatePencilShape(const NiPoint3A &, const NiPoint3A &, float, float, bool);
public:
    hknpConvexShape *GetPencilShape(const NiPoint3A &, const NiPoint3A &, float, float, bool);
};
// src: PC_PDB_2019 0x141da44e0
hknpConvexShape *bhkCharacterControllerShapeManager::GetPencilShape(const NiPoint3A &arTop,
        const NiPoint3A &arBottom, float afRadius, float afStepHeight, bool abShrinkConvex) {
    MemoryContextTracker context(55);
    hkMonitorStream &stream = hkMonitorStream::getInstance();
    stream.timer(str_TtbhkCharacterControllerShapeManager_Get);
    ConvexKey key = { arTop, arBottom, afRadius, afStepHeight, abShrinkConvex };
    hknpConvexShape *shape = 0;
    {
        BSReadLockGuard read(&Lock);
        int found = -1;
        for (int i=0; i<10; ++i) {
            if (ConvexShapeIndicesA[i] == key) { found = i; break; }
        }
        if (found != -1) {
            shape = ConvexShapesA[found];
            shape->addReference();
        }
    }
    if (!shape) {
        shape = CreatePencilShape(arTop, arBottom, afRadius, afStepHeight, abShrinkConvex);
        BSWriteLockGuard write(&Lock);
        ConvexShapeIndicesA[uiCurrentConvexSlot] = key;
        ConvexShapesA[uiCurrentConvexSlot] = shape;
        uiCurrentConvexSlot = (uiCurrentConvexSlot + 1) % 10;
    }
    stream.timer(str_Et);
    return shape;
}
}   // namespace ns_bhkCharacterControllerShapeManager_GetPencilShape
