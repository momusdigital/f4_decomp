// Functions of game/ai/custompackages/FleePackage in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSimpleList.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "BSTArray.h"
#include "TESObjectREFR.h"
#include "MemoryManager.h"
#include "BSTArray_inst.h"
#include "types/TESPackage.h"
#include "types/PackageTarget.h"

// @f4 0x140f53e90  game/ai/custompackages/FleePackage.cpp:96
namespace ns_FleePackage_dtor {
// FleePackage_dtor: 116 bytes.
// Real name (PC_PDB_2019): FleePackage::~FleePackage
// Declaration: virtual FleePackage::~FleePackage()
// Decorated: ??1FleePackage@@UEAA@XZ
// Original source file: Game/Ai/CustomPackages/FleePackage.cpp
// Tag it: // src: PC_PDB_2019 0x140f53e90   (pack.json "pdb" has the layouts of the classes involved)
// Read it with `python3 f4check.py --disasm 0x140f53e90` (from your own executable),
// write it below, then check with `python3 f4check.py starter.cpp --pack .`


void BSTArrayBase_dtor(BSTArrayBase* apBase);                     // BSTArrayBase::~BSTArrayBase
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* apAllocator);       // BSTArrayHeapAllocator::~BSTArrayHeapAllocator

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        Clear();
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }

    void Clear()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
};


template <class T>
class BSPointerHandle
{
public:
    unsigned int uiHandle;
};


class FleePackage : public TESPackage
{
public:
    virtual ~FleePackage();

    BSTArray<BSPointerHandle<TESObjectREFR> > AvoidRefsA;   // C8
    NiPoint3 pFleePoint;                                      // E0
    float fFleeTimer;                                         // EC
    BSPointerHandle<TESObjectREFR> hTeleportDoor;             // F0
    BSPointerHandle<TESObjectREFR> hRefFleeTo;                // F4
    bool bEvaluatePoint;                                      // F8
    bool bCombatMode;                                         // F9
    bool bFleeSucceeded;                                      // FA
    bool bknowstarget;                                        // FB
    bool busehorse;                                           // FC
};

// src: PC_PDB_2019 0x140f53e90
FleePackage::~FleePackage()
{
    AvoidRefsA.Clear();
    hTeleportDoor.uiHandle = 0;
    hRefFleeTo.uiHandle = 0;
}
}   // namespace ns_FleePackage_dtor

// @f4 0x140f55350  game/ai/custompackages/FleePackage.cpp:350
namespace ns_FleePackage_CreateAvoidNodeArray {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* apInstanceBuffer, unsigned* apuiInitFence) throw();
extern void* MemoryManager_Allocate(MemoryManager* self, unsigned __int64 aSize, unsigned auiAlignment, bool abAlignmentRequired) throw();
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self) throw();
extern void BSTArrayBase_ctor(BSTArrayBase* self) throw();


struct BSPathingAvoidNodeArray {
    static void* operator new(size_t) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(BSPathingAvoidNodeArray), 0, false);
    }
    BSPathingAvoidNodeArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
        uiRefCount = 0;
    }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    unsigned unk14;
    unsigned uiRefCount;
};

typedef BSTArray<unsigned, BSTArrayHeapAllocator> AvoidRefs;

struct AvoidIterator {
    AvoidIterator(AvoidRefs& refs, bool atEnd) {
        pointer = refs.size == 0 ? 0 : static_cast<unsigned*>(refs.data) + (atEnd ? refs.size : 0);
    }
    AvoidIterator(const AvoidIterator& other) : pointer(other.pointer) {}
    ~AvoidIterator() {}
    bool operator!=(const AvoidIterator& other) const { return pointer != other.pointer; }
    void Erase(AvoidRefs& refs) {
        unsigned* data = static_cast<unsigned*>(refs.data);
        unsigned index = static_cast<unsigned>(pointer - data);
        if (refs.size == 1) {
            if (data)
                refs.size = 0;
        } else {
            unsigned remaining = refs.size - index - 1;
            refs.MoveItems(data, index, index + 1, remaining, sizeof(unsigned));
            --refs.size;
        }
        pointer = !refs.size ? 0 : static_cast<unsigned*>(refs.data) + index;
    }
    unsigned* pointer;
};

class FleePackage {
public:
    BSPathingAvoidNodeArray* CreateAvoidNodeArray();

    char pad[0x40];
    PackageTarget* pTarget;
    char pad48[0xc8 - 0x48];
    AvoidRefs AvoidRefsA;
};

struct AvoidVisitor {
    BSPathingAvoidNodeArray** ppavoidNodeArray;
    float* pfavoidNodeRadius;
    AvoidVisitor(BSPathingAvoidNodeArray** a, float* r) : ppavoidNodeArray(a), pfavoidNodeRadius(r) {}
};
enum VisitAction { Stop, Continue };
extern VisitAction FleePackage_lambda_9205c370_operator_call(AvoidVisitor* visitor, unsigned* handle, bool* remove) throw();

// src: PC_PDB_2019 0x140f55350
BSPathingAvoidNodeArray* FleePackage::CreateAvoidNodeArray()
{
    BSPathingAvoidNodeArray* pavoidNodeArray = new BSPathingAvoidNodeArray;
    float favoidNodeRadius;
    if (pTarget) {
        favoidNodeRadius = (float)pTarget->GetTargValue();
        if (!(favoidNodeRadius > 256.0f))
            favoidNodeRadius = 256.0f;
    } else {
        favoidNodeRadius = 512.0f;
    }
    {
        AvoidVisitor visitor(&pavoidNodeArray, &favoidNodeRadius);
        AvoidIterator it(AvoidRefsA, false);
        VisitAction action = Continue;
        while (it != AvoidIterator(AvoidRefsA, true) && action == Continue) {
            bool remove = false;
            action = FleePackage_lambda_9205c370_operator_call(&visitor, it.pointer, &remove);
            if (remove) {
                it.Erase(AvoidRefsA);
            } else {
                ++it.pointer;
            }
        }
    }
    return pavoidNodeArray;
}
}   // namespace ns_FleePackage_CreateAvoidNodeArray
