// Functions of Havok/behavior/custom/modifier/bseventondeactivate/BSEventOnDeactivateModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141f67130  Havok/behavior/custom/modifier/bseventondeactivate/BSEventOnDeactivateModifier.cpp:49
// BSEventOnDeactivateModifier copy constructor (src: RTTI vtable names stored). Copies the
// event to send (id and payload).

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

class BSEventOnDeactivateModifier : public hkbModifier {
public:
    BSEventOnDeactivateModifier(const BSEventOnDeactivateModifier& o);
    virtual ~BSEventOnDeactivateModifier();

    hkbEventProperty event;          // +0x58
};

BSEventOnDeactivateModifier::BSEventOnDeactivateModifier(const BSEventOnDeactivateModifier& arToCopy)
    : hkbModifier(arToCopy)
{
    event.id = arToCopy.event.id;
    event.payload.pntr = 0;
    {
        hkReferencedObject* e = arToCopy.event.payload.pntr;
        if (e)
            AddReference(e);
        if (event.payload.pntr)
            RemoveReference(event.payload.pntr);
        event.payload.pntr = e;
    }
    flags.Or(3);
}
