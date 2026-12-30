// Functions of Havok/behavior/custom/modifier/bseventonfalsetotrue/BSEventOnFalseToTrueModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "shared/hkbVariableBindingSet.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "types/hkbEventPayload.h"

// @f4 0x141f67380  Havok/behavior/custom/modifier/bseventonfalsetotrue/BSEventOnFalseToTrueModifier.cpp:38
namespace ns_BSEventOnFalseToTrueModifier_ctor {
class hkbBindable;

// src: RTTI for hkbNode. The suffix identifies its out-of-line constructor.
class hkbNode_ctor_hkbNodeType_ {
protected:
    enum NodeType {
        kEventOnFalseToTrue = 0x6e
    };

    enum NodeFlag {
        kHasInternalState = 2
    };

    explicit hkbNode_ctor_hkbNodeType_(NodeType nodeType);
    virtual ~hkbNode_ctor_hkbNodeType_();

    uint32_t referenceCount;
    hkbVariableBindingSet* variableBindingSet;
    hkbBindable** cachedBindables;
    int32_t cachedBindableCount;
    int32_t cachedBindableCapacity;
    bool bindablesCached;
    uint64_t nodeFlags;
    uint64_t userData;
    const char* name;
    uint16_t nodeId;
    int8_t cloneState;
};

// src: RTTI
class hkbModifier : public hkbNode_ctor_hkbNodeType_ {
protected:
    explicit hkbModifier(NodeType nodeType) : hkbNode_ctor_hkbNodeType_(nodeType), enabled(true)
    {
    }

    bool enabled;
};

// src: reasoned name for an event identifier and its optional payload.
struct hkbEventProperty {
    hkbEventProperty()
    {
        payload = nullptr;
        id = -1;
    }

    int32_t id;
    hkbEventPayload* payload;
};

// src: RTTI
class BSEventOnFalseToTrueModifier : public hkbModifier {
public:
    BSEventOnFalseToTrueModifier();

private:
    struct EventBinding {
        EventBinding() : enabled(false), variableToTest(false)
        {
        }

        bool enabled;
        bool variableToTest;
        hkbEventProperty event;
    };

    EventBinding firstEvent;
    EventBinding secondEvent;
    EventBinding thirdEvent;
    bool firstWasTrue;
    bool secondWasTrue;
    bool thirdWasTrue;
};

BSEventOnFalseToTrueModifier::BSEventOnFalseToTrueModifier() : hkbModifier(kEventOnFalseToTrue)
{
    nodeFlags |= kHasInternalState;
    firstWasTrue = false;
    secondWasTrue = false;
    thirdWasTrue = false;
}
}   // namespace ns_BSEventOnFalseToTrueModifier_ctor

// @f4 0x141f67400  Havok/behavior/custom/modifier/bseventonfalsetotrue/BSEventOnFalseToTrueModifier.cpp:52
namespace ns_BSEventOnFalseToTrueModifier_ctor_hkFinishLoadedObjectFlag {
// src: RTTI (BSEventOnFalseToTrueModifier : hkbModifier : hkbNode) and Havok's serialization shape: the
// hkFinishLoadedObjectFlag constructor. Rebuilds the node part (hkbNode_ctor_hkFinishLoadedObjectFlag), sets bit 1 of the node flags
// (+0x30), clears the runtime state (+0xa0..+0xa2), and when the object is being finished, sets the node type 0x6e.


class hkbNode;
void hkbNode_ctor_hkFinishLoadedObjectFlag(hkbNode* node, hkFinishLoadedObjectFlag flag) throw();   // hkbNode(hkFinishLoadedObjectFlag)

// src: Havok (hkbNode)
class __declspec(novtable) hkbNode
{
public:
    hkbNode(hkFinishLoadedObjectFlag flag) { hkbNode_ctor_hkFinishLoadedObjectFlag(this, flag); }
    virtual ~hkbNode();

    char unk08[0x30 - 0x08];
    uint64_t flags;   // 30
    char unk38[0x43 - 0x38];
    uint8_t m_type;   // 43
    char unk44[0x50 - 0x44];
};

// src: Havok (hkbModifier)
class __declspec(novtable) hkbModifier : public hkbNode
{
public:
    hkbModifier(hkFinishLoadedObjectFlag flag) : hkbNode(flag) {}

    bool m_enable;   // 50
};

// src: RTTI (BSEventOnFalseToTrueModifier)
class BSEventOnFalseToTrueModifier : public hkbModifier
{
public:
    BSEventOnFalseToTrueModifier(hkFinishLoadedObjectFlag flag);
    virtual ~BSEventOnFalseToTrueModifier();

    char unk58[0xa0 - 0x58];
    bool previousValue1;       // a0
    bool previousValue2;       // a1
    bool triggered;            // a2
};

BSEventOnFalseToTrueModifier::BSEventOnFalseToTrueModifier(hkFinishLoadedObjectFlag flag)
    : hkbModifier(flag), previousValue1(false), previousValue2(false), triggered(false)
{
    flags |= 2;
    if (flag.m_finishing)
        m_type = 0x6e;
}
}   // namespace ns_BSEventOnFalseToTrueModifier_ctor_hkFinishLoadedObjectFlag

// @f4 0x141f67450  Havok/behavior/custom/modifier/bseventonfalsetotrue/BSEventOnFalseToTrueModifier.cpp:86
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    Object2* m0;
    int8_t pad8[0x8];
    Object3* m10;
    uint8_t pad18[0x8u];
    void* __restrict m20;
};

struct Object2
{
    uint8_t pad0[0xb8];
    void* mb8;
};

struct Object3
{
    virtual void vf1();
    virtual void vf0();
    virtual void vf2();
    virtual void vf3();
    virtual int32_t vf4(unsigned int);
    uint8_t pad8[0xe8];
    void* mf0;
};

struct Object4
{
    char pad0[0x58];
    unsigned char m58;
    bool m59;
    uint8_t pad5a[0x6u];
    int m60;
    uint8_t pad64[0x4];
    void* m68;
    unsigned char m70;
    unsigned char m71;
    bool pad72[0x6];
    int32_t m78;
    bool pad7c[0x4];
    void* __restrict m80;
    unsigned char m88;
    unsigned char m89;
    uint8_t pad8a[0x6];
    unsigned int m90;
    uint8_t pad94[0x4];
    void* m98;
    bool ma0;
    bool ma1;
    unsigned char ma2;
};

struct StackObj20
{
    int m0;
    bool pad4[0x4];
    void* m8;
    void* __restrict m10;
};

void* hkQueue_hkbEvent_enqueue(void*, void*);

void BSEventOnFalseToTrueModifier_update(Object4* apArg1, Object* __restrict apArg2)
{
    StackObj20 tmp;
    void* value = apArg2->m20;
    if (apArg2->m20 == 0)
    {
        value = apArg2->m0->mb8;
    }
    Object3* value2 = apArg2->m10;
    if (apArg2->m10 != 0)
    {
        value2 = (Object3*)apArg2->m10->mf0;
    }
    if (0 != value)
    {
        if (((!apArg1->ma0 && apArg1->m58) && apArg1->m59 != 0) && apArg1->m60 != -1)
        {
            void* value3 = apArg1->m68;
            tmp.m0 = apArg1->m60;
            tmp.m10 = apArg1;
            tmp.m8 = value3;
            if (0 != value2)
            {
                auto t1 = apArg1->m60;
                int result = value2->vf4(((t1)));
                tmp.m0 = result;
            }
            hkQueue_hkbEvent_enqueue(value, &tmp);
        }
        if (((0 == apArg1->ma1 && apArg1->m70 != 0) && apArg1->m71 != 0) && apArg1->m78 != -1)
        {
            tmp.m0 = apArg1->m78;
            tmp.m10 = apArg1;
            tmp.m8 = (((apArg1->m80)));
            if (value2 != 0)
            {
                tmp.m0 = (value2->vf4((((&apArg1->m78)[0]))));
            }
            hkQueue_hkbEvent_enqueue(value, &tmp);
        }
        if (((apArg1->ma2 == 0 && 0 != apArg1->m88) && apArg1->m89) && apArg1->m90 != -1)
        {
            int value12;
            value12 = apArg1->m90;
            tmp.m0 = (&apArg1->m90)[0];
            tmp.m10 = apArg1;
            tmp.m8 = (apArg1->m98);
            if (value2 != 0)
            {
                tmp.m0 = (value2->vf4(value12));
            }
            hkQueue_hkbEvent_enqueue(value, &tmp);
        }
    }
    apArg1->ma0 = (((apArg1->m58)) != 0 && apArg1->m59 != 0);
    apArg1->ma1 = ((apArg1->m70) && apArg1->m71);
    apArg1->ma2 = (!(apArg1->m88 != 0 && apArg1->m89 != 0) ? 0 : 1);
}

// @f4 0x141f67610  Havok/behavior/custom/modifier/bseventonfalsetotrue/BSEventOnFalseToTrueModifier.cpp:109
namespace ns_BSEventOnFalseToTrueModifier_cloneNode {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* BSEventOnFalseToTrueModifier_ctor(void* mem, void* arg);


struct hkMemoryRouter {
    uint64_t unk00[11];
    hkMemoryAllocator* m_heap;
};

// src: Havok SDK (hkMemoryRouter heap alloc + construct)
void* AllocAndConstruct(void* arg) {
    hkMemoryRouter* router = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void* mem = router->m_heap->blockAlloc(0xa8);
    return mem ? BSEventOnFalseToTrueModifier_ctor(mem, arg) : 0;
}
}   // namespace ns_BSEventOnFalseToTrueModifier_cloneNode

// @f4 0x141f67660  Havok/behavior/custom/modifier/bseventonfalsetotrue/BSEventOnFalseToTrueModifier.cpp:117
struct Report;
void hkStringPtr_operator_assign_char(Report* report, const char* message);
int hkStringPtr_getLength(Report* report);

// src: RTTI (class name)
class BSEventOnFalseToTrueModifier
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void collectBindables();
    virtual void copyVariablesToMembers();
    virtual void copyVariableToEnable();
    virtual void activate();
    virtual void update();
    virtual void handleEvent();
    virtual void deactivate();
    virtual void getMaxNumChildren();
    virtual void getChildren();
    virtual bool isValid(void* unused, Report* report);

    char pad08[0x60 - 0x8];
    int event0;             // 0x60
    char pad64[0x78 - 0x64];
    int event1;             // 0x78
    char pad7c[0x90 - 0x7c];
    int event2;             // 0x90
};

bool BSEventOnFalseToTrueModifier::isValid(void* unused, Report* report)
{
    if (event0 == -1 && event1 == -1 && event2 == -1)
        hkStringPtr_operator_assign_char(report, "At least one event has to be valid.");
    return hkStringPtr_getLength(report) == 0;
}

// @f4 0x141f678f0
namespace ns_BSEventOnFalseToTrueModifier_dtor {
// BSEventOnFalseToTrueModifier_dtor: releases the three 16-bit-counted resources (deleting each with its last
// reference), clears them and runs the base teardown.

struct hkReferencedObject
{
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void getClassType();
    virtual void DeleteThis();

    long m_memSizeAndRefCount;
};

inline void ReleaseRef16(hkReferencedObject* a_resource)
{
    if (a_resource && reinterpret_cast<unsigned short*>(&a_resource->m_memSizeAndRefCount)[1] != 0) {
        long oldValue;
        long newValue;
        do {
            oldValue = a_resource->m_memSizeAndRefCount;
            newValue = (((oldValue - 1) ^ oldValue) & 0xFFFF) ^ oldValue;
        } while (_InterlockedCompareExchange(&a_resource->m_memSizeAndRefCount, newValue, oldValue) != oldValue);
        if (static_cast<unsigned short>(newValue) == 0) {
            a_resource->DeleteThis();
        }
    }
}

struct Ref16Ptr
{
    void Reset()
    {
        ReleaseRef16(ptr);
        ptr = 0;
    }

    hkReferencedObject* ptr;
};

struct BSEventOnFalseToTrueModifier
{
    void BSEventOnFalseToTrueModifier_dtor();
    void hkbNode_dtor();

    unsigned char pad00[0x68];
    Ref16Ptr third;
    unsigned char pad70[0x10];
    Ref16Ptr second;
    unsigned char pad88[0x10];
    Ref16Ptr first;
};

void BSEventOnFalseToTrueModifier::BSEventOnFalseToTrueModifier_dtor()
{
    first.Reset();
    second.Reset();
    third.Reset();
    hkbNode_dtor();
}
}   // namespace ns_BSEventOnFalseToTrueModifier_dtor

// @f4 0x141f679f0  Havok/behavior/custom/modifier/bseventonfalsetotrue/BSEventOnFalseToTrueModifier.h:33
namespace ns_BSEventOnFalseToTrueModifier_operator_new {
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
void* BSEventOnFalseToTrueModifier_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_BSEventOnFalseToTrueModifier_operator_new

// @f4 0x141f67a20  Havok/behavior/custom/modifier/bseventonfalsetotrue/BSEventOnFalseToTrueModifier.h:33
namespace ns_BSEventOnFalseToTrueModifier_operator_delete {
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
void BSEventOnFalseToTrueModifier_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_BSEventOnFalseToTrueModifier_operator_delete

// @f4 0x141f67a70
namespace ns_BSEventOnFalseToTrueModifier_scalar_deleting_dtor {
void BSEventOnFalseToTrueModifier_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI BSEventOnFalseToTrueModifier; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSEventOnFalseToTrueModifier(void* object, uint32_t flags) {
    BSEventOnFalseToTrueModifier_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 168 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_BSEventOnFalseToTrueModifier_scalar_deleting_dtor
