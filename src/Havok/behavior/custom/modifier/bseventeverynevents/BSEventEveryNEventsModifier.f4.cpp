// Functions of Havok/behavior/custom/modifier/bseventeverynevents/BSEventEveryNEventsModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x141f66c90  Havok/behavior/custom/modifier/bseventeverynevents/BSEventEveryNEventsModifier.cpp:63
// BSEventEveryNEventsModifier copy constructor (src: RTTI vtable names stored). Copies the
// two events and the counting settings.

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void Unk01();
    virtual void getClassType();
    virtual void DeleteThisReferencedObject();
    union {
        uint32_t memSizeAndRefCount;  // +0x08
        struct {
            uint16_t refCount;        // +0x08
            uint16_t memSize;         // +0x0a
        };
    };
};

static inline void AddReference(hkReferencedObject* obj)
{
    if (obj->memSize != 0) {
        uint32_t old;
        uint32_t next;
        do {
            old = obj->memSizeAndRefCount;
            next = ((old + 1) ^ old) & 0xffff ^ old;
        } while ((uint32_t)_InterlockedCompareExchange((long*)&obj->memSizeAndRefCount, next, old) != old);
    }
}

static inline void RemoveReference(hkReferencedObject* obj)
{
    if (obj->memSize != 0) {
        uint32_t old;
        uint32_t next;
        do {
            old = obj->memSizeAndRefCount;
            next = ((old - 1) ^ old) & 0xffff ^ old;
        } while ((uint32_t)_InterlockedCompareExchange((long*)&obj->memSizeAndRefCount, next, old) != old);
        if ((uint16_t)next == 0)
            obj->DeleteThisReferencedObject();
    }
}

struct hkRefPtr {
    hkReferencedObject* pntr;
    void operator=(const hkRefPtr& o)
    {
        hkReferencedObject* e = o.pntr;
        if (e)
            AddReference(e);
        if (pntr)
            RemoveReference(pntr);
        pntr = e;
    }
};

struct hkbEventProperty {
    int32_t id;          // +0x00
    hkRefPtr payload;    // +0x08
};

class hkbNode_ctor_ {
public:
    hkbNode_ctor_(const hkbNode_ctor_& o);
    virtual ~hkbNode_ctor_();
    uint8_t unk08[0x28];
    struct Flags { uint64_t bits; void Or(uint64_t m) { bits |= m; } } flags; // +0x30
    uint8_t unk38[0x18];
};

class hkbModifier : public hkbNode_ctor_ {
public:
    hkbModifier(const hkbModifier& o) : hkbNode_ctor_(o) { enable = o.enable; }
    virtual ~hkbModifier();
    bool enable;         // +0x50
};

class BSEventEveryNEventsModifier : public hkbModifier {
public:
    BSEventEveryNEventsModifier(const BSEventEveryNEventsModifier& o);
    virtual ~BSEventEveryNEventsModifier();

    hkbEventProperty eventToCheckFor;  // +0x58
    hkbEventProperty eventToSend;      // +0x68
    char numEventsBeforeSend;          // +0x78
    char minNumEventsBeforeSend;       // +0x79
    char maxNumEventsBeforeSend;       // +0x7a
    int32_t numEventsSeen;             // +0x7c
    char randomize;                    // +0x80
};

BSEventEveryNEventsModifier::BSEventEveryNEventsModifier(const BSEventEveryNEventsModifier& arToCopy)
    : hkbModifier(arToCopy)
{
    eventToCheckFor.id = arToCopy.eventToCheckFor.id;
    eventToCheckFor.payload.pntr = 0;
    {
        hkReferencedObject* e = arToCopy.eventToCheckFor.payload.pntr;
        if (e)
            AddReference(e);
        if (eventToCheckFor.payload.pntr)
            RemoveReference(eventToCheckFor.payload.pntr);
        eventToCheckFor.payload.pntr = e;
    }    eventToSend.id = arToCopy.eventToSend.id;
    eventToSend.payload.pntr = 0;
    {
        hkReferencedObject* e = arToCopy.eventToSend.payload.pntr;
        if (e)
            AddReference(e);
        if (eventToSend.payload.pntr)
            RemoveReference(eventToSend.payload.pntr);
        eventToSend.payload.pntr = e;
    }    numEventsBeforeSend = arToCopy.numEventsBeforeSend;
    minNumEventsBeforeSend = arToCopy.minNumEventsBeforeSend;
    maxNumEventsBeforeSend = arToCopy.maxNumEventsBeforeSend;
    numEventsSeen = arToCopy.numEventsSeen;
    randomize = arToCopy.randomize;
    flags.bits |= 3;
}
