// Functions of shared/havok/FOIslandActivationListener in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "shared/hknpThreadSafetyCheck.h"
#include "NiAVObject.h"
#include "BSHandleRefObject.h"
#include "NiPointer.h"
#include "hknpCollisionTypes.h"
#include "NiRefObject.h"
#include "types/ExtraDataList.h"
#include "types/hknpBodyIdBaseDiscriminant.h"
#include "types/hknpEventHandlerInput.h"
#include "types/hknpEvent.h"
#include "shared/hkSignal.h"

// @f4 0x140631f80  shared/havok/FOIslandActivationListener.cpp:271
namespace ns_FOIslandActivationListener_onBodyActivationEvent {
struct hknpBody {
    unsigned char pad0[0x40];
    unsigned char m_flags;
    unsigned char pad41[3];
    unsigned int m_collisionControl;
    unsigned char pad48[0x90 - 0x48];
};

struct hknpBodyId { int m_value; int value() const { return m_value; } };
struct hknpWorld {
    unsigned char pad0[0x20];
    hknpBody* m_bodies;
    unsigned char pad28[0x690 - 0x28];
    hknpThreadSafetyCheck m_safetyCheck;
    inline const hknpBody& getBody(hknpBodyId id);
};

struct hknpEventHandlerInput {
    hknpWorld* m_world;
};

struct hknpEvent {
    unsigned char pad0[8];
    hknpBodyId m_bodyId;
    bool m_activate;
};


class bhkNPCollisionObject {
public:
    static bhkNPCollisionObject* Getbhk(const hknpBody& body);
    unsigned char pad0[0x10];
    NiAVObject* m_sceneObject;
};


class TESObjectREFR;



class TESObjectREFR {
public:
    static TESObjectREFR* FindReferenceFor3D(NiAVObject* apObject);
    unsigned char pad0[0x20];
    BSHandleRefObject m_handle;
    unsigned char pad30[0x100 - 0x30];
    ExtraDataList* m_extraList;

    void DecRefCount() { m_handle.DecRefCount(); }
};

void hknpThreadSafetyCheck_acquireReadAccess(hknpThreadSafetyCheck*);
void hknpThreadSafetyCheck_releaseReadAccess(hknpThreadSafetyCheck*);
bhkNPCollisionObject* bhkNPCollisionObject_Getbhk_hknpBody(const hknpBody&);
TESObjectREFR* TESObjectREFR_FindReferenceFor3D(NiAVObject*);
void ExtraDataList_GetAttachRef(ExtraDataList*, NiPointer<TESObjectREFR>&);
void FOIslandActivationListener_ReferenceActivated(TESObjectREFR&, bool);
void FOIslandActivationListener_ReferenceDeactivated(TESObjectREFR*, const hknpBody&);
struct ReadGuard { hknpThreadSafetyCheck* c; ReadGuard(hknpThreadSafetyCheck* p) : c(p) { hknpThreadSafetyCheck_acquireReadAccess(c); } ~ReadGuard() { hknpThreadSafetyCheck_releaseReadAccess(c); } };
inline const hknpBody& hknpWorld::getBody(hknpBodyId id) { ReadGuard g(&m_safetyCheck); return m_bodies[id.value()]; }
inline const hknpBody& getBody2(hknpWorld* w, int id) { hknpThreadSafetyCheck_acquireReadAccess(&w->m_safetyCheck); const hknpBody& b = w->m_bodies[id]; hknpThreadSafetyCheck_releaseReadAccess(&w->m_safetyCheck); return b; }
namespace FOIslandActivationListener {
    void ReferenceActivated(TESObjectREFR& arRef, bool abActivate);
    void ReferenceDeactivated(TESObjectREFR* apRef, const hknpBody& arBody);
    void onBodyActivationEvent(const hknpEventHandlerInput& arInput, const hknpEvent& arEventIn);
}

// src: PC_PDB_2019 0x140631f80
void FOIslandActivationListener::onBodyActivationEvent(const hknpEventHandlerInput& arInput, const hknpEvent& arEventIn) {
    const hknpBody& body = arInput.m_world->getBody(arEventIn.m_bodyId);

    if ((body.m_collisionControl & 0x7f) == 0x1e || (body.m_flags & 0x10) != 0) {
        return;
    }

    bhkNPCollisionObject* pCol = bhkNPCollisionObject_Getbhk_hknpBody(body);
    TESObjectREFR* pRef = pCol ? TESObjectREFR_FindReferenceFor3D(pCol->m_sceneObject) : 0;
    NiPointer<TESObjectREFR> spattach;
    if (pRef) {
        ExtraDataList_GetAttachRef(pRef->m_extraList, spattach);
        if (spattach) {
            pRef = spattach;
        }
    }

    if (arEventIn.m_activate) {
        if (pRef) {
            FOIslandActivationListener_ReferenceActivated(*pRef, true);
        }
    } else {
        FOIslandActivationListener_ReferenceDeactivated(pRef, body);
    }
}
}   // namespace ns_FOIslandActivationListener_onBodyActivationEvent

// @f4 0x140632180  shared/havok/FOIslandActivationListener.cpp:257
namespace ns_FOIslandActivationListener_RemoveFromWorld {
class hknpWorld;


template <class Arg1, class Arg2>
class hkSignal2 : public hkSignal
{
public:
    void unsubscribe(void (*function)(Arg1, Arg2))
    {
        unsubscribeInternal(nullptr, &function, sizeof(function));
    }
};

struct hknpEventSignal : hkSignal2<const hknpEventHandlerInput&, const hknpEvent&> {};

struct hknpEventType
{
    enum Enum { BODY_ACTIVATION = 0xb };
};

struct hknpWorldSignals
{
    hkUint8 m_worldSignals[0x28];
    hkSignal2<hknpWorld*, hknpBodyId> m_bodyAdded;
    hkSignal2<hknpWorld*, hknpBodyId> m_bodyRemoved;
};

class hknpWorld : public hkReferencedObject
{
public:
    hknpEventSignal& getEventSignal(hknpEventType::Enum eventType);
    hknpWorldSignals& accessSignals() { return m_signals; }

private:
    hkUint8 m_worldState[0x4b0 - sizeof(hkReferencedObject)];
    hknpWorldSignals m_signals;
};

class hknpBSWorld : public hknpWorld {};

class bhkWorld
{
public:
    hknpBSWorld* GetWorldNP() const { return spWorldNP; }

private:
    uint8_t worldState[0x60];
    hkRefPtr<hknpBSWorld> spWorldNP;
};

extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;
extern "C" void hknpBSWorld_markForWrite(hknpBSWorld* world);
extern "C" void hknpBSWorld_unmarkForWrite(hknpBSWorld* world);
extern "C" void hknpBSWorld_unmarkForRead(hknpBSWorld* world);

class bhkWorldLock
{
public:
    explicit bhkWorldLock(hknpBSWorld* world) : m_world(world), m_mode(kWrite)
    {
        if (!bhkAutoWorldMark_UseEmptyMarks) {
            if (m_world) {
                hknpBSWorld_markForWrite(m_world);
            }
        } else {
            m_world = nullptr;
            m_mode = kNone;
        }
    }

    ~bhkWorldLock()
    {
        if (m_world) {
            if (m_mode == kRead) {
                hknpBSWorld_unmarkForRead(m_world);
            } else {
                hknpBSWorld_unmarkForWrite(m_world);
            }
        }
    }

private:
    enum Mode { kRead, kWrite, kNone };
    hknpBSWorld* m_world;
    Mode m_mode;
};

namespace FOIslandActivationListener
{
void onBodyActivationEvent(const hknpEventHandlerInput& input, const hknpEvent& event);
void onBodyAddedSignal(hknpWorld* world, hknpBodyId bodyId);
void onBodyRemovedSignal(hknpWorld* world, hknpBodyId bodyId);

// src: PC_PDB_2019 0x140632180
void RemoveFromWorld(bhkWorld* apWorld)
{
    if (apWorld) {
        hknpBSWorld* worldNP = apWorld->GetWorldNP();
        if (worldNP) {
            const bhkWorldLock lock(worldNP);
            worldNP->getEventSignal(hknpEventType::BODY_ACTIVATION).unsubscribe(onBodyActivationEvent);
            worldNP->accessSignals().m_bodyAdded.unsubscribe(onBodyAddedSignal);
            worldNP->accessSignals().m_bodyRemoved.unsubscribe(onBodyRemovedSignal);
        }
    }
}
} // namespace FOIslandActivationListener
}   // namespace ns_FOIslandActivationListener_RemoveFromWorld

// @f4 0x140632320  shared/havok/FOIslandActivationListener.cpp:303
namespace ns_FOIslandActivationListener_onBodyAddedSignal {

class hknpBody
{
public:
    enum Flags { IS_STATIC = 1, IS_KEYFRAMED = 4, IS_ACTIVE = 8 };

    hkUint32 getFlags() const { return m_flags; }
    hkUint32 getCollisionFilterInfo() const { return m_collisionFilterInfo; }

private:
    hkTransformf m_transform;
    hkUint32 m_flags;
    hkUint32 m_collisionFilterInfo;
    hkUint8 m_remainingState[0x90 - 0x48];
};

class hknpBodyManager
{
public:
    const hknpBody& getBody(hknpBodyId id) const { return m_bodies[id.value()]; }

private:
    hkUint8 m_bodySlots[0x10];
    hkArray<hknpBody> m_bodies;
    hkUint8 m_remainingState[0xa8];
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();

    class ScopedReadAccess
    {
    public:
        explicit ScopedReadAccess(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireReadAccess(); }
        ~ScopedReadAccess() { m_check.releaseReadAccess(); }

    private:
        hknpThreadSafetyCheck& m_check;
    };
};

class hknpWorld : public hkReferencedObject
{
public:
    const hknpBody& getBody(hknpBodyId id) const
    {
        const hknpThreadSafetyCheck::ScopedReadAccess access(m_threadSafetyCheck);
        return m_bodyManager.getBody(id);
    }

private:
    hknpBodyManager m_bodyManager;
    hkUint8 m_stateBeforeThreadSafetyCheck[0x690 - sizeof(hkReferencedObject) - sizeof(hknpBodyManager)];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
};

struct hknpMotionPropertiesId
{
    enum Preset { STATIC, DYNAMIC, KEYFRAMED };
};

class bhkNPCollisionObject
{
public:
    static bhkNPCollisionObject* Getbhk(const hknpBody& body);
    void SetMotionType(hknpMotionPropertiesId::Preset preset) const;
    NiAVObject* GetTarget() const { return target; }

private:
    hkUint8 collisionObjectState[0x10];
    NiAVObject* target;
};



class ExtraDataList;
class Actor;
class TESFileArray;
class TESForm
{
public:
    virtual ~TESForm();
    enum FormType { kActorCharacter = 0x41 };
    unsigned char GetFormType() const { return formType; }

private:
    TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
    uint8_t formState[5];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    static TESObjectREFR* FindReferenceFor3D(NiAVObject* object);
    const ExtraDataList* GetExtraDataList() const { return extraDataList; }
    Actor* AsActor();

private:
    uint8_t referenceState[0x100 - sizeof(TESForm) - sizeof(BSHandleRefObject)];
    ExtraDataList* extraDataList;
};

class Actor : public TESObjectREFR {};

inline Actor* TESObjectREFR::AsActor()
{
    return GetFormType() == kActorCharacter ? static_cast<Actor*>(this) : nullptr;
}

template <class T>
class NiPointer
{
public:
    NiPointer() : pointer(nullptr) {}
    explicit NiPointer(T* value) : pointer(value)
    {
        if (pointer) {
            pointer->IncRefCount();
        }
    }
    ~NiPointer()
    {
        if (pointer) {
            pointer->DecRefCount();
        }
    }
    T* get() const { return pointer; }
    T* operator->() const { return pointer; }

private:
    T* pointer;
};

class ExtraDataList
{
public:
    void GetAttachRef(NiPointer<TESObjectREFR>& reference) const;
};

namespace FOIslandActivationListener
{
void ReferenceActivated(TESObjectREFR& reference, bool active);

// src: PC_PDB_2019 0x140632320
void onBodyAddedSignal(hknpWorld* apWorld, hknpBodyId aBodyId)
{
    const hknpBody& body = apWorld->getBody(aBodyId);
    bhkNPCollisionObject* collisionObject = bhkNPCollisionObject::Getbhk(body);
    TESObjectREFR* reference = collisionObject ? TESObjectREFR::FindReferenceFor3D(collisionObject->GetTarget()) : nullptr;
    if (body.getFlags() & hknpBody::IS_ACTIVE) {
        if (!(body.getFlags() & (hknpBody::IS_STATIC | hknpBody::IS_KEYFRAMED))) {
            if (reference) {
                NiPointer<TESObjectREFR> spattach;
                reference->GetExtraDataList()->GetAttachRef(spattach);
                if (spattach.get()) {
                    reference = spattach.get();
                }
                ReferenceActivated(*reference, true);
            }
        } else {
            const hkUint32 layerMask = 0x7f;
            const hkUint32 largeDebrisLayer = 0x14;
            if ((body.getCollisionFilterInfo() & layerMask) == largeDebrisLayer) {
                bhkNPCollisionObject* trackedObject = bhkNPCollisionObject::Getbhk(body);
                if (trackedObject && trackedObject->GetTarget()) {
                    const NiPointer<TESObjectREFR> trackedReference(TESObjectREFR::FindReferenceFor3D(trackedObject->GetTarget()));
                    if (trackedReference.get() && !trackedReference->AsActor()) {
                        trackedObject->SetMotionType(hknpMotionPropertiesId::KEYFRAMED);
                    }
                }
            }
        }
    }
}
} // namespace FOIslandActivationListener
}   // namespace ns_FOIslandActivationListener_onBodyAddedSignal

// @f4 0x140632450  shared/havok/FOIslandActivationListener.cpp:346
namespace ns_FOIslandActivationListener_onBodyRemovedSignal {
struct hknpBodyIdBaseDiscriminant;

class hknpBody
{
public:
    hkUint32 isActive() const { return m_flags & IS_ACTIVE; }

private:
    enum Flags { IS_ACTIVE = 8 };
    hkTransformf m_transform;
    hkUint32 m_flags;
    hkUint8 m_remainingState[0x90 - 0x44];
};

class hknpBodyManager
{
public:
    const hknpBody& getBody(hknpBodyId id) const { return m_bodies[id.value()]; }

private:
    hkUint8 m_bodySlots[0x10];
    hkArray<hknpBody> m_bodies;
    hkUint8 m_remainingState[0xa8];
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();

    class ScopedReadAccess
    {
    public:
        explicit ScopedReadAccess(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireReadAccess(); }
        ~ScopedReadAccess() { m_check.releaseReadAccess(); }

    private:
        hknpThreadSafetyCheck& m_check;
    };
};

class hknpWorld : public hkReferencedObject
{
public:
    const hknpBody& getBody(const hknpBodyId& id) const
    {
        const hknpThreadSafetyCheck::ScopedReadAccess access(m_threadSafetyCheck);
        return m_bodyManager.getBody(id);
    }

private:
    hknpBodyManager m_bodyManager;
    hkUint8 m_stateBeforeThreadSafetyCheck[0x690 - sizeof(hkReferencedObject) - sizeof(hknpBodyManager)];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
};

class bhkNPCollisionObject
{
public:
    static bhkNPCollisionObject* Getbhk(const hknpBody& body);
    NiAVObject* GetTarget() const { return target; }

private:
    hkUint8 collisionObjectState[0x10];
    NiAVObject* target;
};


class ExtraDataList;
class TESObjectREFR
{
public:
    static TESObjectREFR* FindReferenceFor3D(NiAVObject* object);
    BSHandleRefObject& GetHandleRefObject() { return handleRefObject; }
    const ExtraDataList* GetExtraDataList() const { return extraDataList; }

private:
    hkUint8 formState[0x20];
    BSHandleRefObject handleRefObject;
    hkUint8 referenceState[0x100 - 0x20 - sizeof(BSHandleRefObject)];
    ExtraDataList* extraDataList;
};

template <class T>
class NiPointer
{
public:
    NiPointer() : pointer(nullptr) {}
    ~NiPointer()
    {
        if (pointer) {
            pointer->GetHandleRefObject().DecRefCount();
        }
    }
    T* get() const { return pointer; }

private:
    T* pointer;
};

class ExtraDataList
{
public:
    void GetAttachRef(NiPointer<TESObjectREFR>& reference) const;
};

namespace FOIslandActivationListener
{
void ReferenceDeactivated(TESObjectREFR* reference, const hknpBody& body);

// src: PC_PDB_2019 0x140632450
void onBodyRemovedSignal(hknpWorld* world, hknpBodyId aBodyId)
{
    const hknpBody& body = world->getBody(aBodyId);
    if (body.isActive()) {
        bhkNPCollisionObject* collisionObject = bhkNPCollisionObject::Getbhk(body);
        TESObjectREFR* reference = collisionObject ? TESObjectREFR::FindReferenceFor3D(collisionObject->GetTarget()) : nullptr;
        NiPointer<TESObjectREFR> attachRef;
        if (reference) {
            reference->GetExtraDataList()->GetAttachRef(attachRef);
            if (attachRef.get()) {
                reference = attachRef.get();
            }
        }
        ReferenceDeactivated(reference, body);
    }
}
} // namespace FOIslandActivationListener
}   // namespace ns_FOIslandActivationListener_onBodyRemovedSignal
