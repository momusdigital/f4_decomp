// Functions of bshavok/bhkCharacterRigidBody in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include "NiObject.h"
#include "NiRefObject.h"
#include "Setting.h"
#include <type_traits>
#include "hknpCollisionTypes.h"
#include "types/hkStepInfo.h"
#include "types/hknpCharacterRigidBodyListener.h"
#include "types/hknpEventHandlerInput.h"
#include "types/hknpEvent.h"

// @f4 0x141e1d260  bshavok/bhkCharacterRigidBody.cpp:89
namespace ns_hknpBSCharacterRigidBody_dtor {
// Private types: not yet in the shared headers.
class hknpBSWorld;

void hknpBSWorld_markForWrite(hknpBSWorld* world);
void hknpBSWorld_unmarkForWrite(hknpBSWorld* world);
void hknpBSWorld_unmarkForRead(hknpBSWorld* world);

extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

class bhkWorldWriteLock {
public:
    enum LockType {
        LOCK_READ,
        LOCK_WRITE,
        LOCK_NONE
    };

    bhkWorldWriteLock(hknpBSWorld* world) : m_world(world), m_type(LOCK_WRITE)
    {
        if (!bhkAutoWorldMark_UseEmptyMarks) {
            hknpBSWorld_markForWrite(m_world);
        } else {
            m_world = 0;
            m_type = LOCK_NONE;
        }
    }

    ~bhkWorldWriteLock()
    {
        if (m_world) {
            if (m_type == LOCK_READ) {
                hknpBSWorld_unmarkForRead(m_world);
            } else {
                hknpBSWorld_unmarkForWrite(m_world);
            }
        }
    }

    hknpBSWorld* m_world;
    LockType m_type;
};

class hknpBSWorld : public hkReferencedObject {
};

class hknpCharacterRigidBody : public hkReferencedObject {
public:
    struct ContactPointInfo {
        hkUint8 m_storage[0x40];
    };

    virtual ~hknpCharacterRigidBody();

    hkUint32 m_bodyId;
    hkUint8 m_pad14[0xc];
    hknpBSWorld* m_world;
    hkUint8 m_pad28[0x58];
};

class hknpBSCharacterRigidBody : public hknpCharacterRigidBody {
public:
    virtual ~hknpBSCharacterRigidBody();
    void removeWorldSubscriptions();

    hkArray<ContactPointInfo> StairContactA;
    hkArray<ContactPointInfo> DynamicBodyContactA;
    void* m_userData;
    bool m_subscribedToWorld;
    void* pDeferredCommands;
};

// src: PC_PDB_2019 0x141e1d260
hknpBSCharacterRigidBody::~hknpBSCharacterRigidBody()
{
    if (m_world) {
        bhkWorldWriteLock lock(m_world);
        if (m_world) {
            if (m_subscribedToWorld) {
                removeWorldSubscriptions();
            }
            m_world->removeReference();
            m_world = 0;
        }
        m_bodyId = 0x7fffffff;
    }
}
}   // namespace ns_hknpBSCharacterRigidBody_dtor

// @f4 0x141e1d4a0  bshavok/bhkCharacterRigidBody.cpp:149
namespace ns_hknpBSCharacterRigidBody_findSupportingContacts {
// src: Havok 2014.1.0 SDK, Common/Base/Container/LocalArray/hkLocalArray.h
template <typename T>
class hkLocalArray : public hkArray<T>
{
	public:

		__forceinline hkLocalArray(int capacity)
			: m_initialCapacity(capacity)
		{
			this->m_data = (capacity ? hkAllocateStack<T>(capacity) : 0);
			this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
			m_localMemory = this->m_data;
		}

		__forceinline ~hkLocalArray()
		{
			if (wasReallocated() != true)
			{
				hkArray<T>::clear();
			}
			hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
		}

		__forceinline hkBool wasReallocated() const
		{
			return m_localMemory != this->m_data;
		}

		T* m_localMemory;
		int m_initialCapacity;
};


struct hkContactPoint
{
	hkVector4f position;
	hkVector4f separatingNormal;
};

class hknpWorld;

typedef hkUint32 hknpBodyId;

struct hknpCharacterSurfaceInfo
{
	enum SupportedState
	{
	};

	hkBool m_isSurfaceDynamic;
	hkEnum<SupportedState, unsigned char> m_supportedState;
	float m_surfaceDistanceExcess;
	hkVector4f m_surfaceNormal;
	hkVector4f m_surfaceVelocity;
};

class hknpCharacterRigidBody : public hkReferencedObject
{
	public:

		enum ContactType
		{
		};

		struct ContactPointInfo
		{
			ContactPointInfo()
				: m_characterShapeKey(static_cast<hkUint32>(-1)), m_otherBodyShapeKey(static_cast<hkUint32>(-1))
			{
			}

			hkContactPoint m_contactPoint;
			hknpBodyId m_otherBodyId;
			float m_stickyFactor;
			hkUint32 m_characterShapeKey;
			hkUint32 m_otherBodyShapeKey;
			hkEnum<ContactType, unsigned char> m_contactType;
			hkDebugOnlyMember<hkBool> m_debugWasOtherBodyRemoved;
		};

		virtual ~hknpCharacterRigidBody();
		virtual void onCollisionDetected(const hknpEventHandlerInput&, const hknpEvent&);
		virtual void checkSupport(const hkStepInfo&, hknpCharacterSurfaceInfo&) const;
		virtual hknpCharacterSurfaceInfo::SupportedState findSupportingContacts(const hkStepInfo&, hkArray<int, hkContainerHeapAllocator>&) const;
		virtual void getGround(const hkArray<int, hkContainerHeapAllocator>&, hknpCharacterSurfaceInfo&) const;

	protected:

		hknpCharacterSurfaceInfo::SupportedState findSupportingContacts(const hkStepInfo&, hkArray<int, hkContainerHeapAllocator>&, const hkArray<ContactPointInfo, hkContainerHeapAllocator>&) const;
		void getGround(const hkArray<int, hkContainerHeapAllocator>&, hknpCharacterSurfaceInfo&, const hkArray<ContactPointInfo, hkContainerHeapAllocator>&) const;

	public:

		hknpBodyId m_bodyId;
		const hknpShape* m_shape;
		hknpWorld* m_world;
		hkRefPtr<hknpCharacterRigidBodyListener> m_listener;
		hkVector4f m_up;
		float m_maxSlopeCosine;
		float m_maxSpeedForSimplexSolver;
		float m_supportDistance;
		float m_hardSupportDistance;
		hkVector4f m_acceleration;
		float m_maxForce;
		hkArray<ContactPointInfo, hkContainerHeapAllocator> m_manifold;
};

class bhkCharRigidBodyManager
{
	public:

		struct ThreadLocalCharRBDeferredCmds;
};

class hknpBSCharacterRigidBody : public hknpCharacterRigidBody
{
	public:

		virtual hknpCharacterSurfaceInfo::SupportedState findSupportingContacts(const hkStepInfo&, hkArray<int, hkContainerHeapAllocator>&) const;
		virtual void getGround(const hkArray<int, hkContainerHeapAllocator>&, hknpCharacterSurfaceInfo&) const;

		hkArray<ContactPointInfo, hkContainerHeapAllocator> StairContactA;
		hkArray<ContactPointInfo, hkContainerHeapAllocator> DynamicBodyContactA;
		void* m_userData;
		bool m_subscribedToWorld;
		bhkCharRigidBodyManager::ThreadLocalCharRBDeferredCmds* pDeferredCommands;
};

// src: PC_PDB_2019 0x141e1d4a0
hknpCharacterSurfaceInfo::SupportedState hknpBSCharacterRigidBody::findSupportingContacts(const hkStepInfo& stepInfo, hkArray<int, hkContainerHeapAllocator>& contactIndicesOut) const
{
	hkLocalArray<hknpCharacterRigidBody::ContactPointInfo> localManifold(m_manifold.getSize() + StairContactA.getSize());
	localManifold.setSize(m_manifold.getSize() + StairContactA.getSize());
	hkArrayBase<hknpCharacterRigidBody::ContactPointInfo>::copy(localManifold.begin(), m_manifold.begin(), m_manifold.getSize());
	hkArrayBase<hknpCharacterRigidBody::ContactPointInfo>::copy(localManifold.begin() + m_manifold.getSize(), StairContactA.begin(), StairContactA.getSize());
	return hknpCharacterRigidBody::findSupportingContacts(stepInfo, contactIndicesOut, localManifold);
}
}   // namespace ns_hknpBSCharacterRigidBody_findSupportingContacts

// @f4 0x141e1db20  bshavok/bhkCharacterRigidBody.cpp:160
namespace ns_hknpBSCharacterRigidBody_getGround {
// src: Havok 2014.1.0 SDK, Common/Base/Container/LocalArray/hkLocalArray.h
template <typename T>
class hkLocalArray : public hkArray<T>
{
	public:

		__forceinline hkLocalArray(int capacity)
			: m_initialCapacity(capacity)
		{
			this->m_data = (capacity ? hkAllocateStack<T>(capacity) : 0);
			this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
			m_localMemory = this->m_data;
		}

		__forceinline ~hkLocalArray()
		{
			if (wasReallocated() != true)
			{
				hkArray<T>::clear();
			}
			hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
		}

		__forceinline hkBool wasReallocated() const
		{
			return m_localMemory != this->m_data;
		}

		T* m_localMemory;
		int m_initialCapacity;
};


struct hkContactPoint
{
	hkVector4f position;
	hkVector4f separatingNormal;
};

class hknpWorld;

typedef hkUint32 hknpBodyId;

struct hknpCharacterSurfaceInfo
{
	enum SupportedState
	{
	};

	hkBool m_isSurfaceDynamic;
	hkEnum<SupportedState, unsigned char> m_supportedState;
	float m_surfaceDistanceExcess;
	hkVector4f m_surfaceNormal;
	hkVector4f m_surfaceVelocity;
};

class hknpCharacterRigidBody : public hkReferencedObject
{
	public:

		enum ContactType
		{
		};

		struct ContactPointInfo
		{
			ContactPointInfo()
				: m_characterShapeKey(static_cast<hkUint32>(-1)), m_otherBodyShapeKey(static_cast<hkUint32>(-1))
			{
			}

			hkContactPoint m_contactPoint;
			hknpBodyId m_otherBodyId;
			float m_stickyFactor;
			hkUint32 m_characterShapeKey;
			hkUint32 m_otherBodyShapeKey;
			hkEnum<ContactType, unsigned char> m_contactType;
			hkDebugOnlyMember<hkBool> m_debugWasOtherBodyRemoved;
		};

		virtual ~hknpCharacterRigidBody();
		virtual void onCollisionDetected(const hknpEventHandlerInput&, const hknpEvent&);
		virtual void checkSupport(const hkStepInfo&, hknpCharacterSurfaceInfo&) const;
		virtual hknpCharacterSurfaceInfo::SupportedState findSupportingContacts(const hkStepInfo&, hkArray<int, hkContainerHeapAllocator>&) const;
		virtual void getGround(const hkArray<int, hkContainerHeapAllocator>&, hknpCharacterSurfaceInfo&) const;

	protected:

		hknpCharacterSurfaceInfo::SupportedState findSupportingContacts(const hkStepInfo&, hkArray<int, hkContainerHeapAllocator>&, const hkArray<ContactPointInfo, hkContainerHeapAllocator>&) const;
		void getGround(const hkArray<int, hkContainerHeapAllocator>&, hknpCharacterSurfaceInfo&, const hkArray<ContactPointInfo, hkContainerHeapAllocator>&) const;

	public:

		hknpBodyId m_bodyId;
		const hknpShape* m_shape;
		hknpWorld* m_world;
		hkRefPtr<hknpCharacterRigidBodyListener> m_listener;
		hkVector4f m_up;
		float m_maxSlopeCosine;
		float m_maxSpeedForSimplexSolver;
		float m_supportDistance;
		float m_hardSupportDistance;
		hkVector4f m_acceleration;
		float m_maxForce;
		hkArray<ContactPointInfo, hkContainerHeapAllocator> m_manifold;
};

class bhkCharRigidBodyManager
{
	public:

		struct ThreadLocalCharRBDeferredCmds;
};

class hknpBSCharacterRigidBody : public hknpCharacterRigidBody
{
	public:

		virtual hknpCharacterSurfaceInfo::SupportedState findSupportingContacts(const hkStepInfo&, hkArray<int, hkContainerHeapAllocator>&) const;
		virtual void getGround(const hkArray<int, hkContainerHeapAllocator>&, hknpCharacterSurfaceInfo&) const;

		hkArray<ContactPointInfo, hkContainerHeapAllocator> StairContactA;
		hkArray<ContactPointInfo, hkContainerHeapAllocator> DynamicBodyContactA;
		void* m_userData;
		bool m_subscribedToWorld;
		bhkCharRigidBodyManager::ThreadLocalCharRBDeferredCmds* pDeferredCommands;
};

// src: PC_PDB_2019 0x141e1db20
void hknpBSCharacterRigidBody::getGround(const hkArray<int, hkContainerHeapAllocator>& contactIndices, hknpCharacterSurfaceInfo& ground) const
{
	hkLocalArray<hknpCharacterRigidBody::ContactPointInfo> localManifold(m_manifold.getSize() + StairContactA.getSize());
	localManifold.setSize(m_manifold.getSize() + StairContactA.getSize());
	hkArrayBase<hknpCharacterRigidBody::ContactPointInfo>::copy(localManifold.begin(), m_manifold.begin(), m_manifold.getSize());
	hkArrayBase<hknpCharacterRigidBody::ContactPointInfo>::copy(localManifold.begin() + m_manifold.getSize(), StairContactA.begin(), StairContactA.getSize());
	hknpCharacterRigidBody::getGround(contactIndices, ground, localManifold);
}
}   // namespace ns_hknpBSCharacterRigidBody_getGround

// @f4 0x141e1e2b0  bshavok/bhkCharacterRigidBody.cpp:176
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_hknpBSCharacterRigidBody_BetweenPhysicsCollideAndSolve {
#define BSTARRAY_SPECIAL_MEMBERS


// The engine's 16-byte aligned array block.  src: RTTI (vtable of the nested functor)
template <unsigned int ALIGN>
class BSTAlignedHeapArrayAllocator
{
public:
    struct AllocatorFunctor : BSTArrayBase::IAllocatorFunctor
    {
        AllocatorFunctor(BSTAlignedHeapArrayAllocator* apAllocator) : pAllocator(apAllocator) {}
        bool Allocate(uint32_t count, uint32_t itemSize) const;
        bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize) const;
        void Deallocate() const;

        BSTAlignedHeapArrayAllocator* pAllocator;
    };

    void* data;
    uint32_t capacity;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    __forceinline void Add(T aItem)
    {
        const uint32_t index = AddUninitialized(typename Allocator::AllocatorFunctor(this), this->capacity, sizeof(T));
        if (index != 0xFFFFFFFF)
            new (static_cast<T*>(this->data) + index) T(aItem);
    }
};


class hknpSolverData;
class hknpWorld;
class hknpCharacterRigidBody;


class hknpCharacterRigidBody
{
public:
    struct ContactPointInfo
    {
        hkVector4f m_position;              // +0x00
        hkVector4f m_separatingNormal;      // +0x10
        hknpBodyId m_bodyId;                // +0x20
        hkUint32 m_shapeKey;                // +0x24
        hkUint32 m_materialId;              // +0x28
        hkUint32 m_userData;                // +0x2c
        hkUint8 m_contactType;              // +0x30
        hkUint8 m_isNew;                    // +0x31
    };

    class Listener
    {
    public:
        virtual ~Listener();
        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual hkBool32 contactPointAddedCallback(const hknpCharacterRigidBody* characterRB, const ContactPointInfo& cpi);
    };

    char m_pad0[0x10];
    hknpBodyId m_bodyId;                    // +0x10
    char m_pad14[0x28 - 0x14];
    Listener* m_listener;                   // +0x28
    char m_pad30[0x68 - 0x30];
    hkArray<ContactPointInfo, hkContainerHeapAllocator> m_contactPointInfo;  // +0x68
    char m_pad78[0x80 - 0x78];
};

namespace bhkCharRigidBodyManager
{
    struct DeferredContact
    {
        DeferredContact(const hknpCharacterRigidBody::ContactPointInfo& arInfo, hknpSolverData* apSolverData,
            hknpBodyId aCharacterId, float afFriction)
        {
            CharacterId = aCharacterId;
            OtherId = arInfo.m_bodyId;
            Position = arInfo.m_position;
            Normal = arInfo.m_separatingNormal;
            pSolverData = apSolverData;
            fFriction = afFriction;
        }

        DeferredContact(const hknpCharacterRigidBody::ContactPointInfo& arInfo, hknpSolverData* apSolverData,
            hknpBodyId aCharacterId)
        {
            CharacterId = aCharacterId;
            OtherId = arInfo.m_bodyId;
            Position = arInfo.m_position;
            Normal = arInfo.m_separatingNormal;
            pSolverData = apSolverData;
            fFriction = arInfo.m_contactType == 1 ? 0.0f : 1.0f;
        }

        hkVector4f Position;                // +0x00
        hkVector4f Normal;                  // +0x10
        hknpSolverData* pSolverData;        // +0x20
        hknpBodyId CharacterId;             // +0x28
        hknpBodyId OtherId;                 // +0x2c
        float fFriction;                    // +0x30
    };

    struct ThreadLocalCharRBDeferredCmds
    {
        char pad0[0x18];
        BSTArray<DeferredContact, BSTAlignedHeapArrayAllocator<16> > Contacts;  // +0x18
    };
}

class hknpBSCharacterRigidBody : public hknpCharacterRigidBody
{
public:
    void BetweenPhysicsCollideAndSolve(hknpWorld*, hknpSolverData* apCollideOut,
        hkArray<hknpCharacterRigidBody::ContactPointInfo, hkContainerHeapAllocator>& arNewContacts);

    __forceinline void QueueContact(const ContactPointInfo& arInfo, hknpSolverData* apCollideOut, float afFriction)
    {
        pDeferredCommands->Contacts.Add(bhkCharRigidBodyManager::DeferredContact(arInfo, apCollideOut, m_bodyId, afFriction));
    }

    __forceinline void QueueContact(const ContactPointInfo& arInfo, hknpSolverData* apCollideOut)
    {
        pDeferredCommands->Contacts.Add(bhkCharRigidBodyManager::DeferredContact(arInfo, apCollideOut, m_bodyId));
    }

    hkArray<ContactPointInfo, hkContainerHeapAllocator> StairContactA;        // +0x80
    hkArray<ContactPointInfo, hkContainerHeapAllocator> DynamicBodyContactA;  // +0x90
    void* m_userData;                                                          // +0xa0
    bool m_subscribedToWorld;                                                  // +0xa8
    bhkCharRigidBodyManager::ThreadLocalCharRBDeferredCmds* pDeferredCommands; // +0xb0
};

// src: PC_PDB_2019 0x141e1e2b0
void hknpBSCharacterRigidBody::BetweenPhysicsCollideAndSolve(hknpWorld*, hknpSolverData* apCollideOut,
    hkArray<hknpCharacterRigidBody::ContactPointInfo, hkContainerHeapAllocator>& arNewContacts)
{
    hknpMaterial blockingMaterial;
    blockingMaterial.m_dynamicFriction.setZero();
    blockingMaterial.m_staticFriction.setZero();

    for (int i = 0; i < m_contactPointInfo.getSize(); ++i)
    {
        const ContactPointInfo& info = m_contactPointInfo[i];
        if (info.m_contactType == 1)
            QueueContact(info, apCollideOut, 0.0f);
    }

    if (arNewContacts.getSize() > 0)
    for (int i = 0; i < arNewContacts.getSize(); ++i)
    {
        const ContactPointInfo& info = arNewContacts[i];
        if (m_listener && !m_listener->contactPointAddedCallback(this, info))
            continue;
        m_contactPointInfo.pushBack(info);
        QueueContact(info, apCollideOut);
    }
}
}   // namespace ns_hknpBSCharacterRigidBody_BetweenPhysicsCollideAndSolve
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x141e1e7e0  bshavok/bhkCharacterRigidBody.cpp:46
namespace ns_bhkCharacterRigidBody_dtor {
// src: PC_PDB_2019 0x141e1e7e0
extern long NiRefObject_ms_uiObjects;extern unsigned bhkCharacterRigidBody_uiCountS;
class NiRefObject{public:virtual ~NiRefObject(){_InterlockedDecrement(&NiRefObject_ms_uiObjects);}long refs;unsigned fC;};class NiObject:public NiRefObject{public:virtual ~NiObject(){}};
class hkReferencedObject{public:virtual void slot0();virtual void slot1();virtual void getClassType();virtual void Release();union Count{long bits;struct{unsigned short references,size;}words;struct{unsigned references:16;unsigned size:16;}fields;}count;void hknpCharacterRigidBody_setListener(void*);void AddReference(){if(count.words.size){long before,after;do{before=count.bits;Count next;next.bits=before;++next.fields.references;after=next.bits;}while(_InterlockedCompareExchange(&count.bits,after,before)!=before);}}void RemoveReference(){if(count.words.size){long before,after;do{before=count.bits;Count next;next.bits=before;--next.fields.references;after=next.bits;}while(_InterlockedCompareExchange(&count.bits,after,before)!=before);if((unsigned short)after==0)Release();}}};
template<class T>class hkRefPtr{public:T*value;void Reset(){if(value)value->RemoveReference();value=0;}~hkRefPtr(){Reset();}};class bhkCharacterRigidBody:public NiObject{public:hkRefPtr<hkReferencedObject>spCharRigidObject;virtual ~bhkCharacterRigidBody();};
bhkCharacterRigidBody::~bhkCharacterRigidBody(){if(spCharRigidObject.value)spCharRigidObject.value->hknpCharacterRigidBody_setListener(0);spCharRigidObject.Reset();--bhkCharacterRigidBody_uiCountS;}
}   // namespace ns_bhkCharacterRigidBody_dtor

// @f4 0x141e1e8c0  bshavok/bhkCharacterRigidBody.cpp:54
namespace ns_bhkCharacterRigidBody_Init {
class bhkCharacterRigidBody;

// src: PC_PDB_2019
struct hknpCharacterRigidBodyCinfo
{
private:
    std::aligned_storage<0xa0, 16>::type m_data; // src: reasoned opaque construction data
};

// src: PC_PDB_2019
struct bhkCharacterRigidBodyCinfo : hknpCharacterRigidBodyCinfo
{
};

// src: PC_PDB_2019
class __declspec(align(16)) hknpBSCharacterRigidBody : public hkReferencedObject
{
public:
    // src: PC_PDB_2019 0x141e1f410
    explicit hknpBSCharacterRigidBody(const hknpCharacterRigidBodyCinfo& info) throw(); // Q14: No constructor cleanup.

private:
    std::aligned_storage<0x90, 16>::type m_characterState; // src: reasoned opaque character state

public:
    bhkCharacterRigidBody* m_owner; // src: reasoned from the back pointer set during initialization

private:
    std::aligned_storage<0x10, 16>::type m_extensionState; // src: reasoned opaque derived state
};

// src: PC_PDB_2019
// src: PC_PDB_2019
class bhkCharacterRigidBody : public NiObject
{
public:
    void Init(const bhkCharacterRigidBodyCinfo& arInfo);

private:
    hkRefPtr<hkReferencedObject> spCharRigidObject; // src: PC_PDB_2019
};

// src: PC_PDB_2019
enum MEM_CONTEXT
{
    MEM_CONTEXT_CHARACTER_RIGID_BODY = 0x38 // src: reasoned allocation context for the character rigid body
};

// src: PC_PDB_2019 AutoMemContext
class AutoMemContext
{
public:
    explicit AutoMemContext(MEM_CONTEXT context) : m_previousContext(etMemContextS)
    {
        etMemContextS = context;
    }

    ~AutoMemContext()
    {
        etMemContextS = m_previousContext;
    }

private:
    uint32_t m_previousContext; // src: reasoned from restoring the previous allocation context
};

// src: PC_PDB_2019 0x141e1e8c0
void bhkCharacterRigidBody::Init(const bhkCharacterRigidBodyCinfo& arInfo)
{
    AutoMemContext context(MEM_CONTEXT_CHARACTER_RIGID_BODY);

    hknpBSCharacterRigidBody* body = new hknpBSCharacterRigidBody(arInfo);
    body->m_owner = this;
    spCharRigidObject.setAndDontIncrementRefCount(body);
}
}   // namespace ns_bhkCharacterRigidBody_Init
