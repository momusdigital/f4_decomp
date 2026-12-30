// Functions of game/ai/combat/CombatCoverUtilities in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include <new>

// @f4 0x14101d270  bssystem/bstcreatefactory.h:110
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#define BSTARRAY_SPECIAL_MEMBERS

extern volatile long NiRefObject_ms_uiObjects;

// src: PC_PDB_2019 class layouts
class NiRefObject {
public:
    NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();
protected:
    virtual void DeleteThis();
public:
    unsigned int m_uiRefCount;
    unsigned char pad_000c[0x4];
};

class CombatObjectBase : public NiRefObject {};

struct PathArray : BSTArrayHeapAllocator, BSTArrayBase {};

struct Link { void* target; Link() : target(0) {} };

class CombatCoverLocation;
class CombatMantlePathController : public CombatObjectBase, public Link {
public:
    __forceinline CombatMantlePathController() throw() : pathData(0) {}
    PathArray waypoints;
    CombatCoverLocation* pathData;
    virtual ~CombatMantlePathController();
};

template <class T, class B> class BSTDerivedCreator {
public:
    virtual B* Create() const;
};

// src: PC_PDB_2019 0x14101d270
template <> CombatObjectBase* BSTDerivedCreator<CombatMantlePathController, CombatObjectBase>::Create() const
{
    void* memory = MemoryManager::Instance().Allocate(sizeof(CombatMantlePathController), 0, false);
    CombatObjectBase* created = 0;
    if (memory)
        created = new (memory) CombatMantlePathController;
    return created;
}
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
