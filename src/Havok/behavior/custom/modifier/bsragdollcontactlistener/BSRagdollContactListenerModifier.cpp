// Functions of Havok/behavior/custom/modifier/bsragdollcontactlistener/BSRagdollContactListenerModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <stdint.h>
#include "shared/hkbEventProperty.h"
#include "havok_base.h"
#include "types/hkbEventPayload.h"

// @f4 0x141f71d50  Havok/behavior/custom/modifier/bsragdollcontactlistener/BSRagdollContactListenerModifier.cpp:25
namespace ns_BSRagdollContactListenerModifier_ctor {
class __declspec(novtable) hkbModifier {
public:
    __forceinline explicit hkbModifier(uint32_t type) {
        hkbNode_ctor_hkbNodeType(type);
        enable = true;
    }
    virtual ~hkbModifier();

    void hkbNode_ctor_hkbNodeType(uint32_t type);

    uint8_t unk08[0x28];
    uint64_t flags;
    uint8_t unk38[0x18];
    bool enable;
    uint8_t pad51[7];
};

struct ContactListenerState {
    __forceinline ContactListenerState() : contactEvent(0xffffffff), bones(0), payload(0), throwEvent(false) {}

    uint32_t contactEvent;
    uint32_t pad04;
    void* bones;
    void* payload;
    bool throwEvent;
};

class BSRagdollContactListenerModifier : public hkbModifier {
public:
    __forceinline BSRagdollContactListenerModifier() : hkbModifier(0x77) {
        flags |= 2;
    }
    virtual ~BSRagdollContactListenerModifier();

    BSRagdollContactListenerModifier* BSRagdollContactListenerModifier_ctor();

    ContactListenerState state;
};

// Constructs the modifier in place.
BSRagdollContactListenerModifier* BSRagdollContactListenerModifier::BSRagdollContactListenerModifier_ctor() {
    this->BSRagdollContactListenerModifier::BSRagdollContactListenerModifier();
    return this;
}
}   // namespace ns_BSRagdollContactListenerModifier_ctor

// @f4 0x141f71da0  Havok/behavior/custom/modifier/bsragdollcontactlistener/BSRagdollContactListenerModifier.cpp:36
namespace ns_BSRagdollContactListenerModifier_ctor_hkFinishLoadedObjectFlag {
// BSRagdollContactListenerModifier vtable.  src: RTTI (??_7BSRagdollContactListenerModifier@@6B@)
extern "C" char BSRagdollContactListenerModifier_vftable[];

// The base node constructor.  src: traced callee
extern "C" void hkbNode_ctor_hkFinishLoadedObjectFlag(void* self, int nArg);

// The constructor argument record.  src: reasoned name
struct hkFinishLoadedObjectFlag {
    int m_finishing;   // +0x00
};

// The ragdoll contact listener modifier.  src: RTTI (BSRagdollContactListenerModifier)
struct BSRagdollContactListenerModifier {
    void* m_pVTable;              // +0x00
    uint8_t m_pad08[0x28];
    volatile uint64_t m_uFlags30; // +0x30
    uint8_t m_pad38[0x0b];
    uint8_t m_ucField43;          // +0x43
    uint8_t m_pad44[0x2c];
    uint8_t m_ucField70;          // +0x70
};

// Initialises the modifier.  src: RTTI (BSRagdollContactListenerModifier)
BSRagdollContactListenerModifier* BSRagdollContactListenerModifier_ctor_hkFinishLoadedObjectFlag(
    BSRagdollContactListenerModifier* self, hkFinishLoadedObjectFlag flag)
{
    hkbNode_ctor_hkFinishLoadedObjectFlag(self, flag.m_finishing);

    self->m_pVTable = BSRagdollContactListenerModifier_vftable;
    self->m_ucField70 = 0;
    self->m_uFlags30 |= 2;

    if (flag.m_finishing)
        self->m_ucField43 = 0x77;

    return self;
}
}   // namespace ns_BSRagdollContactListenerModifier_ctor_hkFinishLoadedObjectFlag

// @f4 0x141f71de0  Havok/behavior/custom/modifier/bsragdollcontactlistener/BSRagdollContactListenerModifier.cpp:72
namespace ns_BSRagdollContactListenerModifier_dtor {
class hkReferencedObject
{
public:
	virtual void v0();
	virtual void v1();
	virtual void getClassType();
	virtual void Destroy();

	union
	{
		volatile long state;        // 0x08
		struct
		{
			uint16_t count;
			uint16_t extra;
		};
	};

	void Release() throw()
	{
		if (extra)
		{
			long old, desired;
			do
			{
				old = state;
				desired = old ^ (((old - 1) ^ old) & 0xffff);
			} while (_InterlockedCompareExchange(&state, desired, old) != old);
			if ((desired & 0xffff) == 0)
				Destroy();
		}
	}
};


class hkBase_hkbNode_dtor
{
public:
    virtual ~hkBase_hkbNode_dtor() throw();

    uint16_t m_referenceCount;      // 0x08
    uint16_t m_memSizeAndFlags;     // 0x0a
    char pad10[0x50];
};

// src: RTTI
class BSRagdollContactListenerModifier : public hkBase_hkbNode_dtor
{
public:
    virtual ~BSRagdollContactListenerModifier() throw();

    hkReferencedObject* shared60;     // 0x60
    hkReferencedObject* shared68;     // 0x68
};

BSRagdollContactListenerModifier::~BSRagdollContactListenerModifier() throw()
{
    hkReferencedObject** p = &shared68;
    if (*p)
        (*p)->Release();
    *p = 0;
    p = &shared60;
    if (*p)
        (*p)->Release();
    *p = 0;
}
}   // namespace ns_BSRagdollContactListenerModifier_dtor

// @f4 0x141f71eb0  Havok/behavior/custom/modifier/bsragdollcontactlistener/BSRagdollContactListenerModifier.cpp:86
struct Visitor {
    virtual void Visit(void* object);
};

struct Listener {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Accept(Visitor* visitor);
};

// src: RTTI (slot 4 of BSRagdollContactListenerModifier's vtable); the function's name is not known. Lets the visitor
// visit the modifier, then hands it to the modifier's listener (+0x68) when there is one.
void BSRagdollContactListenerModifier_collectBindables(char* object, Visitor* visitor)
{
    visitor->Visit(object);
    Listener* listener = *reinterpret_cast<Listener**>(object + 0x68);
    if (listener) {
        listener->Accept(visitor);
    }
}

// @f4 0x141f71ef0  Havok/behavior/custom/modifier/bsragdollcontactlistener/BSRagdollContactListenerModifier.cpp:79
namespace ns_BSRagdollContactListenerModifier_cloneNode {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* BSRagdollContactListenerModifier_ctor_2(void* mem, void* arg);


struct hkMemoryRouter {
    uint64_t unk00[11];
    hkMemoryAllocator* m_heap;
};

// src: Havok SDK (hkMemoryRouter heap alloc + construct)
void* AllocAndConstruct(void* arg) {
    hkMemoryRouter* router = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void* mem = router->m_heap->blockAlloc(0x78);
    return mem ? BSRagdollContactListenerModifier_ctor_2(mem, arg) : 0;
}
}   // namespace ns_BSRagdollContactListenerModifier_cloneNode

// @f4 0x141f71f40  Havok/behavior/custom/modifier/bsragdollcontactlistener/BSRagdollContactListenerModifier.cpp:99
void BSIRagdollContactListenerModifierSingleton_ModifyListenerAttachment(void*, void*, unsigned char);

void BSRagdollContactListenerModifier_activate(void* apArg1, void* apArg2)
{
    BSIRagdollContactListenerModifierSingleton_ModifyListenerAttachment(apArg2, apArg1, 1);
}

// @f4 0x141f71f60  Havok/behavior/custom/modifier/bsragdollcontactlistener/BSRagdollContactListenerModifier.cpp:106
void BSIRagdollContactListenerModifierSingleton_ModifyListenerAttachment(void*, void*, int);

void BSRagdollContactListenerModifier_deactivate(void* apArg1, void* apArg2)
{
    BSIRagdollContactListenerModifierSingleton_ModifyListenerAttachment(apArg2, apArg1, 0);
}

// @f4 0x141f72310  Havok/behavior/custom/modifier/bsragdollcontactlistener/BSRagdollContactListenerModifier.cpp:114
namespace ns_BSRagdollContactListenerModifier_update {
class hkbNode;
class hkbEvent
{
public:
    int m_id;        // 0x00
    void* m_payload; // 0x08
    void* m_sender;  // 0x10
};

template <class T>
struct hkQueue
{
    void enqueue(const T& element);
};

struct hkbCharacter
{
    uint8_t unk00[0xb8];
    hkQueue<hkbEvent>* m_eventQueue; // 0xb8
};

struct hkbSymbolIdMap
{
    virtual void* unk00();
    virtual void* unk08();
    virtual void* getClassType();
    virtual void* deleteThisReferencedObject();
    virtual int getExternal(int id); // 0x20
};

struct hkbBehaviorGraph
{
    uint8_t unk00[0xf0];
    hkbSymbolIdMap* m_eventIdMap; // 0xf0
};

struct hkbContext
{
    hkbCharacter* m_character;        // 0x00
    hkbBehaviorGraph* m_rootBehavior; // 0x08
    hkbBehaviorGraph* m_behavior;     // 0x10
    uint8_t deleteThisReferencedObject[8];
    hkQueue<hkbEvent>* m_eventQueue;  // 0x20
};

// src: PC_PDB_2019 0x141f72310
class BSRagdollContactListenerModifier
{
public:
    virtual void update(const hkbContext& arContext, float);

    uint8_t unk08[0x50];             // hkbModifier base
    hkbEventProperty m_contactEvent; // 0x58
    uint8_t unk68[8];                // m_bones
    hkBool m_throwEvent;             // 0x70
};

void BSRagdollContactListenerModifier::update(const hkbContext& arContext, float)
{
    int m_id;
    hkQueue<hkbEvent>* m_eventQueue;
    hkbSymbolIdMap* m_pntr;
    void* m_payload;
    hkbEvent element;

    if (m_throwEvent && (m_id = m_contactEvent.m_id) != -1)
    {
        m_eventQueue = arContext.m_eventQueue;
        m_pntr = arContext.m_behavior->m_eventIdMap;
        if (m_eventQueue == nullptr)
            m_eventQueue = arContext.m_character->m_eventQueue;
        m_payload = m_contactEvent.m_payload;
        element.m_id = m_id;
        element.m_sender = this;
        element.m_payload = m_payload;
        if (m_pntr != nullptr)
            element.m_id = m_pntr->getExternal(m_id);
        m_eventQueue->enqueue(element);
        m_throwEvent = false;
    }
    else
    {
        m_throwEvent = false;
    }
}
}   // namespace ns_BSRagdollContactListenerModifier_update

// @f4 0x141f72590  Havok/behavior/custom/modifier/bsragdollcontactlistener/BSRagdollContactListenerModifier.h:30
namespace ns_BSRagdollContactListenerModifier_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* BSRagdollContactListenerModifier_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_BSRagdollContactListenerModifier_operator_new

// @f4 0x141f725c0  Havok/behavior/custom/modifier/bsragdollcontactlistener/BSRagdollContactListenerModifier.h:30
namespace ns_BSRagdollContactListenerModifier_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void BSRagdollContactListenerModifier_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_BSRagdollContactListenerModifier_operator_delete

// @f4 0x141f72610
namespace ns_BSRagdollContactListenerModifier_scalar_deleting_dtor {
void BSRagdollContactListenerModifier_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI BSRagdollContactListenerModifier; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSRagdollContactListenerModifier(void* object, uint32_t flags) {
    BSRagdollContactListenerModifier_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 120 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_BSRagdollContactListenerModifier_scalar_deleting_dtor
