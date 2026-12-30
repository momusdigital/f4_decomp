// Functions of Havok/common/base/memory/tracker/scancalculator/hkTrackerSnapshotUtil in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "havok_base.h"
#include "types/hkTrackerSnapshot.h"
#include "types/hkTrackerScanSnapshot.h"

// @f4 0x141a9dd10  Havok/common/base/memory/tracker/scancalculator/hkTrackerSnapshotUtil.cpp:22
extern uint64_t makeSnapshot(uint64_t);
extern void hkTrackerSnapshot_ctor(uint64_t);
extern void hkTrackerSnapshot_dtor(uint64_t);

uint64_t hkTrackerSnapshotUtil_createSnapshot(void)
{
  uint64_t value1;
  uint8_t buffer98 [144];

  hkTrackerSnapshot_ctor((uint64_t)(buffer98));
  value1 = makeSnapshot((uint64_t)(buffer98));
  hkTrackerSnapshot_dtor((uint64_t)(buffer98));
  return value1;
}

// @f4 0x141a9dd50  Havok/common/base/memory/tracker/scancalculator/hkTrackerSnapshotUtil.cpp:28
extern uint64_t makeSnapshot(uint64_t);
extern void hkTrackerSnapshot_ctor_hkMemoryAllocator(uint64_t, uint64_t);
extern void hkTrackerSnapshot_dtor(uint64_t);

uint64_t hkTrackerSnapshotUtil_createSnapshot_hkMemoryAllocator(uint64_t mem)
{
  uint64_t value1;
  uint8_t buffer98 [144];

  hkTrackerSnapshot_ctor_hkMemoryAllocator((uint64_t)(buffer98), (uint64_t)(mem));
  value1 = makeSnapshot((uint64_t)(buffer98));
  hkTrackerSnapshot_dtor((uint64_t)(buffer98));
  return value1;
}

// @f4 0x141a9dd90  Havok/common/base/memory/tracker/scancalculator/hkTrackerSnapshotUtil.cpp:34
class hkTrackerLayoutCalculator;

class hkTrackerTypeTreeCache : public hkReferencedObject
{
public:
    hkTrackerTypeTreeCache() throw();
};

class hkTrackerLayoutCalculator : public hkReferencedObject
{
public:
    hkTrackerLayoutCalculator(hkTrackerTypeTreeCache* typeCache) throw();
};

class hkTrackerScanCalculator
{
public:
    hkTrackerScanSnapshot* createSnapshot(const hkTrackerSnapshot* snapshot, hkTrackerLayoutCalculator* layoutCalc);
};

class hkTrackerSnapshotUtil
{
public:
    static hkTrackerScanSnapshot* createSnapshot(const hkTrackerSnapshot& snapshot, hkTrackerLayoutCalculator* layoutCalc);
};

// src: PC_PDB_2019 0x141a9dd90
hkTrackerScanSnapshot* hkTrackerSnapshotUtil::createSnapshot(const hkTrackerSnapshot& snapshot, hkTrackerLayoutCalculator* layoutCalc)
{
    hkTrackerScanCalculator scanCalc;
    if (layoutCalc == nullptr) {
        void* cacheMem = hkMemoryRouter::getInstance().heap().blockAlloc(0x170);
        hkTrackerTypeTreeCache* typeCache = cacheMem ? new (cacheMem) hkTrackerTypeTreeCache() : nullptr;

        void* calcMem = hkMemoryRouter::getInstance().heap().blockAlloc(0x60);
        hkTrackerLayoutCalculator* calc = calcMem ? new (calcMem) hkTrackerLayoutCalculator(typeCache) : nullptr;
        typeCache->removeReference();

        hkTrackerScanSnapshot* result = scanCalc.createSnapshot(&snapshot, calc);
        calc->removeReference();
        return result;
    }

    return scanCalc.createSnapshot(&snapshot, layoutCalc);
}

// @f4 0x141a9dec0  Havok/common/base/memory/tracker/scancalculator/hkTrackerSnapshotUtil.cpp:13
extern "C" void hkTrackerSnapshot_init(void* snapshot, void** out, int a, int b);
extern "C" void hkTrackerSnapshotUtil_createSnapshot_hkTrackerSnapshot(void* snapshot, int zero);

// src: PC_PDB_2019 0x141a9dec0
void makeSnapshot(void* snapshot)
{
    {
        void* out;
        hkTrackerSnapshot_init(snapshot, &out, 0, 0);
    }
    return hkTrackerSnapshotUtil_createSnapshot_hkTrackerSnapshot(snapshot, 0);
}

// @f4 0x141a9def0  Havok/common/base/memory/tracker/layoutcalculator/hkTrackerLayoutCalculator.h:107
namespace ns_hkTrackerLayoutCalculator_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class hkMemoryAllocator
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    hkMemoryAllocator* handler;
};

void hkTrackerLayoutCalculator_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkTrackerLayoutCalculator_operator_new

// @f4 0x141a9df20  Havok/common/base/reflection/typetree/hkTrackerTypeTreeCache.h:30
namespace ns_hkTrackerTypeTreeCache_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class hkMemoryAllocator
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    hkMemoryAllocator* handler;
};

void hkTrackerTypeTreeCache_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkTrackerTypeTreeCache_operator_new
