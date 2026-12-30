// Functions of shared/nvflex/NVFlex in the original source (src: PDB 1.10.155).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include <new>
#include <stdio.h>
#include <string.h>
#include <time.h>
#include "NiPoint3.h"
#include "BSFixedString.h"
#include <windows.h>
#include <atomic>
#include "shared/ManagedObject.h"
#include "MemoryManager.h"
#include "shared/BSTArrayIterator.h"
#include "BSTSingletonSDM.h"
#include "types/TESObjectCELL.h"

// @f4 0x140267cd0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_NVFlex_lambda_3917b636_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool NVFlex_lambda_3917b636_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_NVFlex_lambda_3917b636_operator_call

// @f4 0x140267d20  bsmain/BSQueuedResourceCollection.h:251
namespace ns_NVFlex_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool NVFlex_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_NVFlex_lambda_4b841932_operator_call

// @f4 0x1402680a0  shared/nvflex/nvflex.cpp:351
namespace ns_NVFlex_IsEnabled {
extern uint8_t bNVFlexEnable_uValue_str;
extern uint8_t NVFlex_disabled;

bool NVFlex_IsEnabled()
{
    if (bNVFlexEnable_uValue_str != 0) {
        if (NVFlex_disabled == 0) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_NVFlex_IsEnabled

// @f4 0x1402681b0  shared/nvflex/nvflex.cpp:553
namespace ns_NVFlex_EndFrame {
struct CriticalSection_NVFlex_EndFrame;

extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* handle, unsigned long ms);
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CriticalSection_NVFlex_EndFrame* cs);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CriticalSection_NVFlex_EndFrame* cs);

struct Scope_NVFlex_EndFrame {
    void* a;
    void* b;
    void* c;
    void* d;
};

struct Worker_NVFlex_EndFrame {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    uint8_t unk50;
    uint8_t busy;
    uint16_t unk52;
    uint32_t unk54;
    void* unk58;
    void* handle;
};

extern uint8_t bNVFlexEnable_uValue_str;
extern uint8_t NVFlex_disabled;
extern Worker_NVFlex_EndFrame* NVFlex_flexThread;
extern float NVFlex_frameDt;
extern void** NVFlex_sims;
extern CriticalSection_NVFlex_EndFrame NVFlex_critSec;
extern CriticalSection_NVFlex_EndFrame NVFlex_spawnCritSec;

void NVFlex_Timer_NVFlex_timer_CPU_ctor(Scope_NVFlex_EndFrame* scope, const char* name);
void NVFlex_Timer_NVFlex_timer_CPU_dtor(Scope_NVFlex_EndFrame* scope);
void NVFlex_Simulation_finalize(void* target, float value);
void NVFlex_ProcessDebrisEvents();
void NVFlex_ProcessExplosionEvents();
void NVFlex_ProcessCreatureEvents();

void NVFlex_EndFrame() {
    if (bNVFlexEnable_uValue_str && !NVFlex_disabled) {
        Scope_NVFlex_EndFrame t;
        NVFlex_Timer_NVFlex_timer_CPU_ctor(&t, "NVFlex::EndFrame");
        if (NVFlex_flexThread->busy) {
            WaitForSingleObject(NVFlex_flexThread->handle, 0xffffffff);
            NVFlex_flexThread->busy = 0;
            EnterCriticalSection(&NVFlex_critSec);
            NVFlex_Simulation_finalize(*NVFlex_sims, NVFlex_frameDt);
            EnterCriticalSection(&NVFlex_spawnCritSec);
            NVFlex_ProcessDebrisEvents();
            NVFlex_ProcessExplosionEvents();
            NVFlex_ProcessCreatureEvents();
            LeaveCriticalSection(&NVFlex_spawnCritSec);
            LeaveCriticalSection(&NVFlex_critSec);
        }
        NVFlex_Timer_NVFlex_timer_CPU_dtor(&t);
    }
}
}   // namespace ns_NVFlex_EndFrame

// @f4 0x140268280  shared/nvflex/nvflex.cpp:635
namespace ns_NVFlex_Reset {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void *);

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned int *apuiInitFence) throw();

static __forceinline MemoryManager *GetMemoryManager() throw() {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer);
}

class FlexSimulation {
public:
    static void *operator new(size_t aSize) throw() { return GetMemoryManager()->Allocate(aSize, 0, false); }
    static void operator delete(void *apMem) throw() { GetMemoryManager()->Deallocate(apMem, false); }
    ~FlexSimulation() throw();
};

class BSThread;

namespace NVFlex {
class DebrisInstanceManager {
public:
    void Reset() throw();
};

class Simulation : public FlexSimulation {
public:
    Simulation() throw();
    char data[0x748];
};

class FlexThread;

void InitDebris() throw();
void ShutdownDebris() throw();
void Initialize() throw();
}

struct SimulationArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    __forceinline void Add(FlexSimulation *const &p) throw() {
        uint32_t uiCapacity = allocator.capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
        uint32_t index = base.AddUninitialized(functor, uiCapacity, sizeof(FlexSimulation *));
        new (static_cast<FlexSimulation **>(allocator.data) + index) FlexSimulation *(p);
    }
};

extern bool bNVFlexEnable_uValue_str;
extern char NVFlex_critSec[];
extern NVFlex::DebrisInstanceManager *BSTSingletonSDMBase_pinstanceS_NVFlex;
extern NVFlex::FlexThread *NVFlex_flexThread;
extern SimulationArray NVFlex_sims;

namespace NVFlex {
// src: PC_PDB_2019 0x140268280
void Reset() {
    if (bNVFlexEnable_uValue_str == true) {
        if (!NVFlex_flexThread) {
            Initialize();
            return;
        }
        EnterCriticalSection(NVFlex_critSec);
        FlexSimulation **it = NVFlex_sims.base.size == 0 ? 0 : static_cast<FlexSimulation **>(NVFlex_sims.allocator.data);
        FlexSimulation **end = NVFlex_sims.base.size == 0 ? 0 : static_cast<FlexSimulation **>(NVFlex_sims.allocator.data) + NVFlex_sims.base.size;
        for (; it != end; ++it)
            delete *it;
        if (NVFlex_sims.allocator.data) {
            NVFlex_sims.allocator.Deallocate();
            NVFlex_sims.base.size = 0;
        }
        Simulation *pSimulation = new Simulation();
        NVFlex_sims.Add(pSimulation);
        ShutdownDebris();
        BSTSingletonSDMBase_pinstanceS_NVFlex->Reset();
        InitDebris();
        LeaveCriticalSection(NVFlex_critSec);
    }
}
}
}   // namespace ns_NVFlex_Reset

// @f4 0x140268b40  shared/nvflex/nvflex.cpp:834
namespace ns_NVFlex_ToggleRecording {
struct FlexSolver;

extern "C" {
    void flexSnapshot(FlexSolver* solver, const char* path);
    void flexStartRecord(FlexSolver* solver, const char* path);
    void flexStopRecord(FlexSolver* solver);
}

extern int NVFlex_sims_iSize;                   // NVFlex initialized
extern FlexSolver*** NVFlex_sims;         // solver holder
extern bool NVFlex_recording;                  // recording

namespace NVFlex
{
    void ToggleRecording(bool snapshotOnly)
    {
        if (NVFlex_sims_iSize)
        {
            FlexSolver** holder = *NVFlex_sims;
            if (snapshotOnly)
                flexSnapshot(*holder, "snapshot.flx");
            else if (!NVFlex_recording)
                flexStartRecord(*holder, "capture.flx");
            else
                flexStopRecord(*holder);
        }
    }
}
}   // namespace ns_NVFlex_ToggleRecording

// @f4 0x140268b90  shared/nvflex/nvflex.cpp:802
namespace ns_NVFlex_TestScreenShot {
// src: PC_PDB_2019 0x1400431d0
int FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);

namespace ScreenShot
{
    // src: PC_PDB_2019 0x140d56710
    void TakeScreenShot(const char* fileName, unsigned int format, unsigned int flags);
}

namespace SendHUDMessage
{
    // src: PC_PDB_2019 0x140ae1e90
    void ShowHUDMessage(const char* message, const char* sound, bool throttle, bool warning);
}

namespace NVFlex
{
    enum DebrisType
    {
        DEBRIS_TYPE_UNKNOWN = 25  // src: reasoned name
    };

    // src: PC_PDB_2019 0x14025e6c0
    DebrisType CalculateBaseDebrisType(const char* modelPath, const BSFixedString& materialName, const char* extraName);

    // src: PC_PDB_2019 0x140268b90
    void TestScreenShot(const char* nifName, const BSFixedString& matName, const char* collildeeName, bool takeShot)
    {
        if (_strnicmp("Effects\\ImpactBallistic", nifName, 23) != 0)
            return;

        size_t pathLength = strlen(nifName);
        unsigned long stamp = (unsigned long)_time64(0) % 1000000;
        char fileName[260];
        FormatTextBuffer(fileName, 260, "FlexScreenShot\\%.*s_%s_%s_%6lu.png", pathLength - 27, nifName + 23,
                         matName.QString(), collildeeName, stamp);

        if (takeShot)
            ScreenShot::TakeScreenShot(fileName, 3, 1);
        else if (CalculateBaseDebrisType(nifName, matName, collildeeName) != DEBRIS_TYPE_UNKNOWN)
            return;

        printf("%.*s: %s: %s\n", pathLength - 27, nifName + 23, matName.QString(), collildeeName);

        char message[260];
        if (takeShot)
        {
            FormatTextBuffer(message, 260, "ScreenShot: File '%s' created.", fileName);
            SendHUDMessage::ShowHUDMessage(message, 0, true, true);
        }
        else
        {
            FormatTextBuffer(message, 260, "unknown FLEX nif %s : %s : %s\n", nifName, matName.QString(), collildeeName);
        }
    }
}
}   // namespace ns_NVFlex_TestScreenShot

// @f4 0x1402690d0  shared/nvflex/nvflex.cpp:400
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_NVFlex_ProcessExplosionEvents {
#define NIPOINT3_SPECIAL_MEMBERS

extern BSFixedString *BSFixedString_ctor_char(BSFixedString*, const char*);
extern void BSFixedString_dtor(BSFixedString*);
extern const char str_empty[];
namespace BSRandom { int Int(int, int); }

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  typedef BSTArrayIterator<T> iterator;
  iterator begin() { return iterator(size == 0 ? 0 : static_cast<T *>(data)); }
  iterator end() {
    return iterator(size == 0 ? 0 : static_cast<T *>(data) + size);
  }
};

namespace NVFlex {
inline void CopyPosition(NiPoint3 &dest, const NiPoint3 &source) {
    dest.x = source.x;
    dest.y = source.y;
    dest.z = source.z;
}
struct ExplosionEvent {
    TESObjectCELL *cell;
    const char *weaponName;
    NiPoint3 position;
    float radius, strength, bias, lifetime;
    ExplosionEvent &operator=(const ExplosionEvent &e) {
        cell = e.cell;
        weaponName = e.weaponName;
        CopyPosition(position, e.position);
        radius = e.radius;
        strength = e.strength;
        bias = e.bias;
        lifetime = e.lifetime;
        return *this;
    }
};
struct ExplosionTemplate {
    float strengthMin, strengthMax, bias, radius;
    char debrisProperties[8];
    int debrisCountMin, debrisCountMax;
};
struct DebrisTemplate;
class Simulation {
public:
    void addExplosion(const NiPoint3&, float, float, float, float, float);
    bool addRigid(TESObjectCELL*, const NiPoint3&, const NiPoint3&, const NiPoint3&, DebrisTemplate*);
};
ExplosionTemplate *GetExplosion(const char*);
DebrisTemplate *GetDebris(const char*, const BSFixedString&, const char*, float);
namespace timer {
class CPU;
}
template <class Clock> class Timer {
public:
  Timer(const char *) throw();
  ~Timer() throw();
  const char *name;
  double enterTime;
  bool myTimerOff;
};

}

extern BSTArray<NVFlex::ExplosionEvent> NVFlex_explosionEvents;
extern NVFlex::Simulation **NVFlex_sims;

namespace NVFlex {
// src: PC_PDB_2019 0x1402690d0
void ProcessExplosionEvents() throw() {
    Timer<timer::CPU> t("NVFlex::ProcessExplosionEvents");
    Simulation *simulation = *NVFlex_sims;
    ExplosionEvent event;
    for (const auto &source : NVFlex_explosionEvents) {
        event = source;
        ExplosionTemplate *explosion = GetExplosion(event.weaponName);
        if (!explosion)
            return;
        simulation->addExplosion(event.position, event.radius * explosion->radius,
            event.strength * explosion->strengthMin, event.strength * explosion->strengthMax,
            event.bias * explosion->bias, event.lifetime);
        int count = BSRandom::Int(explosion->debrisCountMin, explosion->debrisCountMax);
        for (int i = 0; i < count; ++i) {
            BSFixedString material;
            DebrisTemplate *debris = GetDebris("Explosion", *BSFixedString_ctor_char(&material, str_empty), str_empty, 0.0f);
            BSFixedString_dtor(&material);
            if (debris)
                (*NVFlex_sims)->addRigid(event.cell, event.position, NiPoint3(0,0,0), NiPoint3(0,0,0), debris);
        }
    }
    if (NVFlex_explosionEvents.data)
        NVFlex_explosionEvents.size = 0;
}
}
}   // namespace ns_NVFlex_ProcessExplosionEvents
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1402695a0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_NVFlex_lambda_e900c8bb_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool NVFlex_lambda_e900c8bb_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_NVFlex_lambda_e900c8bb_operator_call

// @f4 0x140269620  bsmain/BSQueuedResourceCollection.h:216
namespace ns_NVFlex_lambda_987ced20_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool NVFlex_lambda_987ced20_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_NVFlex_lambda_987ced20_operator_call

// @f4 0x1402696b0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_NVFlex_lambda_f8156feb_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool NVFlex_lambda_f8156feb_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_NVFlex_lambda_f8156feb_operator_call

// @f4 0x140269700  bsmain/BSQueuedResourceCollection.h:251
namespace ns_NVFlex_lambda_f8156feb_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool NVFlex_lambda_f8156feb_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_NVFlex_lambda_f8156feb_helper_func_cdecl

// @f4 0x140269780  bsmain/BSQueuedResourceCollection.h:251
namespace ns_NVFlex_lambda_e9da738e_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool NVFlex_lambda_e9da738e_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_NVFlex_lambda_e9da738e_operator_call

// @f4 0x1402697a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_NVFlex_lambda_e9da738e_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool NVFlex_lambda_e9da738e_helper_func_cdecl(void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_NVFlex_lambda_e9da738e_helper_func_cdecl

// @f4 0x140269810  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_SpawnCreatureEvent {
// src: PC_PDB_2019 0x140269810
// BSTArray<NVFlex::SpawnCreatureEvent,BSTArrayHeapAllocator>::ConstructItems<NVFlex::SpawnCreatureEvent const&>
// (Shared/NVFlex/NVFlex.cpp)

struct NiPoint3 {
    float x, y, z;
    NiPoint3() {}
    NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {}
};


namespace NVFlex {
struct SpawnCreatureEvent {
    TESObjectCELL* cell;
    const char* creatureName;
    NiPoint3 origin;
    NiPoint3 velocity;
};
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
private:
    template <class A0>
    void ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, A0 aP0);
};

template <class T, class Allocator>
template <class A0>
void BSTArray<T, Allocator>::ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, A0 aP0)
{
    T* p = static_cast<T*>(this->data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i) {
        ::new (p) T(aP0);
        ++p;
    }
}

template void BSTArray<NVFlex::SpawnCreatureEvent, BSTArrayHeapAllocator>::ConstructItems<const NVFlex::SpawnCreatureEvent&>(unsigned int, unsigned int, const NVFlex::SpawnCreatureEvent&);
}   // namespace ns_BSTArray_ConstructItems_SpawnCreatureEvent

// @f4 0x1402699c0  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_SpawnDebrisEvent {
class BSFixedString;
extern void BSFixedString_ctor_2(BSFixedString*, const BSFixedString&) throw();
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other) { BSFixedString_ctor_2(this, other); }
private:
    const char* data;
};

struct NiPoint3 {
    float x, y, z;
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
};

namespace NVFlex {
struct SpawnDebrisEvent {
    void* field00;
    unsigned field08;
    unsigned field0C;
    void* field10;
    BSFixedString name;
    void* field20;
    NiPoint3 point;
    float field34, field38, field3C;
};
}

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class Arg> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, Arg aP0);
};

template<> template<>
// src: PC_PDB_2019 0x1402699c0
void BSTArray<NVFlex::SpawnDebrisEvent, BSTArrayHeapAllocator>::ConstructItems<const NVFlex::SpawnDebrisEvent&>(
    unsigned aiStartIndex, unsigned aiCount, const NVFlex::SpawnDebrisEvent& aP0)
{
    NVFlex::SpawnDebrisEvent* next = static_cast<NVFlex::SpawnDebrisEvent*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) NVFlex::SpawnDebrisEvent(aP0);
}
}   // namespace ns_BSTArray_ConstructItems_SpawnDebrisEvent

// @f4 0x140269a70  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_SpawnExplosionEvent {
// src: PC_PDB_2019 0x140269a70
// BSTArray<NVFlex::SpawnExplosionEvent,BSTArrayHeapAllocator>::ConstructItems<NVFlex::SpawnExplosionEvent const&>
// (Shared/NVFlex/NVFlex.cpp)

struct NiPoint3 {
    float x, y, z;
    NiPoint3() {}
    NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {}
};


namespace NVFlex {
struct SpawnExplosionEvent {
    TESObjectCELL* cell;
    const char* weapName;
    NiPoint3 position;
    float radius;
    float strength;
    float bias;
    float lifetime;
};
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
private:
    template <class A0>
    void ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, A0 aP0);
};

template <class T, class Allocator>
template <class A0>
void BSTArray<T, Allocator>::ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, A0 aP0)
{
    T* p = static_cast<T*>(this->data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i) {
        ::new (p) T(aP0);
        ++p;
    }
}

template void BSTArray<NVFlex::SpawnExplosionEvent, BSTArrayHeapAllocator>::ConstructItems<const NVFlex::SpawnExplosionEvent&>(unsigned int, unsigned int, const NVFlex::SpawnExplosionEvent&);
}   // namespace ns_BSTArray_ConstructItems_SpawnExplosionEvent

// @f4 0x140269c50  bscore/BSTArray.inl:43
namespace ns_BSTArray_NVFlex_Simulation_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_NVFlex_Simulation_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_NVFlex_Simulation_BSTArrayHeapAllocator_ctor

// @f4 0x140269c70  bscore/BSTArray.inl:43
namespace ns_BSTArray_NVFlex_SpawnCreatureEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_NVFlex_SpawnCreatureEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_NVFlex_SpawnCreatureEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140269c90  bscore/BSTArray.inl:43
namespace ns_BSTArray_NVFlex_SpawnDebrisEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_NVFlex_SpawnDebrisEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_NVFlex_SpawnDebrisEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140269cb0  bscore/BSTArray.inl:43
namespace ns_BSTArray_NVFlex_SpawnExplosionEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_NVFlex_SpawnExplosionEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_NVFlex_SpawnExplosionEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140269d60  bscore/BSSemaphore.h:60
namespace ns_BSSemaphore_ctor_NVFlex {
struct BSSemaphore
{
    HANDLE handle;
};

BSSemaphore* BSSemaphore_ctor_NVFlex(BSSemaphore* semaphore)
{
    semaphore->handle = CreateSemaphoreA(nullptr, 0, 1, nullptr);
    return semaphore;
}
}   // namespace ns_BSSemaphore_ctor_NVFlex

// @f4 0x140269d90  bscore/win32/bssemaphore_win32.inl:22
// A counting semaphore.
struct BSSemaphoreBase {
    HANDLE handle;
};

// Creates the semaphore with the given initial and maximum count.
BSSemaphoreBase* BSSemaphoreBase_ctor(BSSemaphoreBase* semaphore, LONG initialCount, LONG maximumCount) {
    semaphore->handle = CreateSemaphoreA(0, initialCount, maximumCount, 0);
    return semaphore;
}

// @f4 0x140269db0  shared/nvflex/nvflex.cpp:240
namespace ns_NVFlex_FlexThread_ctor {
// The engine's thread base.  src: PC_PDB_2019
class BSThread
{
public:
    BSThread();
    virtual void Unknown00();
    char pad008[0x48];
};

namespace NVFlex
{
// The semaphore.  src: PC_PDB_2019
class BSSemaphore
{
public:
    BSSemaphore(long initialCount, long maxCount)
        : m_handle(CreateSemaphoreA(NULL, initialCount, maxCount, NULL)) {}
    void* m_handle;
};

class FlexThread : public BSThread
{
public:
    FlexThread();
    virtual void Unknown01();

    bool exit;          // 0x50
    bool workBegun;     // 0x51
    char pad052[6];
    BSSemaphore workReady;     // 0x58
    BSSemaphore workFinished;  // 0x60
};
}


NVFlex::FlexThread::FlexThread() : workReady(0, 1), workFinished(0, 1)
{
    exit = false;
    workBegun = false;
}
}   // namespace ns_NVFlex_FlexThread_ctor

// @f4 0x140269e60
namespace ns_NVFlex_SpawnDebrisEvent_ctor {
uint64_t BSFixedString_ctor_2(uint64_t, uint64_t);

uint64_t NVFlex_SpawnDebrisEvent_ctor(uint64_t self, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    *reinterpret_cast<uint64_t*>(self) = value1;
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg2 + 0x8);
    *reinterpret_cast<uint32_t*>((self + 0x18) - 0x10) = value3;
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(arg2 + 0xc);
    *reinterpret_cast<uint32_t*>((self + 0x18) - 0xc) = value5;
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>((arg2 + 0x18) - 0x8);
    *reinterpret_cast<uint64_t*>((self + 0x18) - 0x8) = value7;
    BSFixedString_ctor_2((self + 0x18), (arg2 + 0x18));
    const uint64_t value10 = *reinterpret_cast<const uint64_t*>(arg2 + 0x20);
    *reinterpret_cast<uint64_t*>(self + 0x20) = value10;
    const uint32_t value12 = *reinterpret_cast<const uint32_t*>(arg2 + 0x28);
    *reinterpret_cast<uint32_t*>(self + 0x28) = value12;
    const uint32_t value14 = *reinterpret_cast<const uint32_t*>(arg2 + 0x2c);
    *reinterpret_cast<uint32_t*>(self + 0x2c) = value14;
    const uint32_t value16 = *reinterpret_cast<const uint32_t*>(arg2 + 0x30);
    *reinterpret_cast<uint32_t*>(self + 0x30) = value16;
    const uint32_t value18 = *reinterpret_cast<const uint32_t*>(arg2 + 0x34);
    *reinterpret_cast<uint32_t*>(self + 0x34) = value18;
    const uint32_t value20 = *reinterpret_cast<const uint32_t*>(arg2 + 0x38);
    *reinterpret_cast<uint32_t*>(self + 0x38) = value20;
    const uint32_t value22 = *reinterpret_cast<const uint32_t*>(arg2 + 0x3c);
    *reinterpret_cast<uint32_t*>(self + 0x3c) = value22;
    return self;
}
}   // namespace ns_NVFlex_SpawnDebrisEvent_ctor

// @f4 0x140269ee0
extern "C" {
void BSFixedString_ctor(void* obj);
}

// NVFlex_SpawnDebrisEvent_ctor_2: initialize the embedded object and return this.
void* NVFlex_SpawnDebrisEvent_ctor_2(void* self)
{
    BSFixedString_ctor((char*)self + 0x18);
    return self;
}

// @f4 0x140269f50  bscore/BSTArray.inl:155
namespace ns_BSTArray_NVFlex_Simulation_BSTArrayHeapAllocator_dtor {
struct NVFlex_Simulation;  // NVFlex::Simulation
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<NVFlex::Simulation*, BSTArrayHeapAllocator>
struct NVFlex_SimulationPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_NVFlex_Simulation_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void NVFlex_SimulationPtrArray::BSTArray_NVFlex_Simulation_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_NVFlex_Simulation_BSTArrayHeapAllocator_dtor

// @f4 0x140269f90  bscore/BSTArray.inl:155
namespace ns_BSTArray_NVFlex_SpawnCreatureEvent_BSTArrayHeapAllocator_dtor {
struct NVFlex_SpawnCreatureEvent;  // NVFlex::SpawnCreatureEvent
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<NVFlex::SpawnCreatureEvent, BSTArrayHeapAllocator>
struct NVFlex_SpawnCreatureEventArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_NVFlex_SpawnCreatureEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void NVFlex_SpawnCreatureEventArray::BSTArray_NVFlex_SpawnCreatureEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_NVFlex_SpawnCreatureEvent_BSTArrayHeapAllocator_dtor

// @f4 0x140269fd0  bscore/BSTArray.inl:155
namespace ns_BSTArray_NVFlex_SpawnDebrisEvent_BSTArrayHeapAllocator_dtor {
// The engine's pooled string handle.  src: PC_PDB_2019 (class name)
class BSFixedString
{
public:
    ~BSFixedString();

    const char* data;
};

class NVFlex
{
public:
    // An element of the array; its fields are not identified yet.
    struct SpawnDebrisEvent
    {
        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
        BSFixedString unk18;
        uint64_t unk20;
        uint64_t unk28;
        uint64_t unk30;
        uint64_t unk38;
    };
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// The engine's dynamic array: the allocator's block followed by the element count.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray();

    void Clear(bool freeMemory)
    {
        T* items = static_cast<T*>(this->data);
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                items[i].~T();
            }
            if (freeMemory) {
                this->Deallocate();
            }
            size = 0;
        }
    }
};

// Destroys every element, frees the block, and destroys the bases.
// src: PC_PDB_2019 0x140269fd0
template <class T, class Allocator>
BSTArray<T, Allocator>::~BSTArray()
{
    Clear(true);
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}

template BSTArray<NVFlex::SpawnDebrisEvent, BSTArrayHeapAllocator>::~BSTArray();
}   // namespace ns_BSTArray_NVFlex_SpawnDebrisEvent_BSTArrayHeapAllocator_dtor

// @f4 0x14026a040  bscore/BSTArray.inl:155
namespace ns_BSTArray_NVFlex_SpawnExplosionEvent_BSTArrayHeapAllocator_dtor {
struct NVFlex_SpawnExplosionEvent;  // NVFlex::SpawnExplosionEvent
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<NVFlex::SpawnExplosionEvent, BSTArrayHeapAllocator>
struct NVFlex_SpawnExplosionEventArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_NVFlex_SpawnExplosionEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void NVFlex_SpawnExplosionEventArray::BSTArray_NVFlex_SpawnExplosionEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_NVFlex_SpawnExplosionEvent_BSTArrayHeapAllocator_dtor

// @f4 0x14026a100
namespace ns_BSSemaphore_dtor {
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* apHandle);

int BSSemaphore_dtor(void** apThis)
{
	return CloseHandle(*apThis);
}
}   // namespace ns_BSSemaphore_dtor

// @f4 0x14026a110  bscore/win32/bssemaphore_win32.inl:28
namespace ns_BSSemaphoreBase_dtor {
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* apHandle);

int BSSemaphoreBase_dtor(void** apThis)
{
	return CloseHandle(*apThis);
}
}   // namespace ns_BSSemaphoreBase_dtor

// @f4 0x14026a120
namespace ns_NVFlex_FlexThread_dtor {
uint64_t BSThread_dtor(uint64_t);

uint64_t NVFlex_FlexThread_dtor(uint64_t self)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x60);
    static_cast<uint32_t>(CloseHandle(reinterpret_cast<void*>(value1)));
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(self + 0x58);
    static_cast<uint32_t>(CloseHandle(reinterpret_cast<void*>(value3)));
    return BSThread_dtor(self);
}
}   // namespace ns_NVFlex_FlexThread_dtor

// @f4 0x14026a160  gamebryo/corelibs/nimain/nismartpointer.h:155
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_NVFlex_DebrisInstanceManager_operator_assign(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}

// @f4 0x14026a2b0
namespace ns_NVFlex_FlexThread_scalar_deleting_dtor {
struct FlexThread;

struct FlexThread
{
    uint8_t pad0[0x58];
    void* workReady; // +0x58
    void* workFinished; // +0x60
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern "C" __declspec(dllimport) void* __stdcall CloseHandle(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSThread_dtor(void*);

void* NVFlex_FlexThread_scalar_deleting_dtor(FlexThread* apArg1, int apArg2)
{
    CloseHandle(apArg1->workFinished);
    CloseHandle(apArg1->workReady);
    BSThread_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_NVFlex_FlexThread_scalar_deleting_dtor

// @f4 0x14026a320
namespace ns_NVFlex_Simulation_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void NVFlex_Simulation_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* NVFlex_Simulation_scalar_deleting_dtor(void* object, uint32_t flags)
{
    NVFlex_Simulation_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_NVFlex_Simulation_scalar_deleting_dtor

// @f4 0x14026a380
namespace ns_NVFlex_SpawnDebrisEvent_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*);

void* NVFlex_SpawnDebrisEvent_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSFixedString_dtor((char*)apArg1 + 0x18);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_NVFlex_SpawnDebrisEvent_scalar_deleting_dtor

// @f4 0x14026a3e0  bscore/BSTArray.inl:602
// The element type: the array holds pointers to keywords.
struct Keyword;

// The array object: the heap block and its capacity, followed by the element count.
struct KeywordPointerArray
{
    BSTArrayHeapAllocator storage;  // 0x00
    BSTArrayBase base;              // 0x10
};

// Appends one keyword pointer, growing the array first when it is full, and returns its index.
uint32_t BSTArray_NVFlex_Simulation_BSTArrayHeapAllocator_Add(KeywordPointerArray* array, Keyword* const& keyword)
{
    const uint32_t capacity = array->storage.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->storage);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, 8);
    new (static_cast<Keyword**>(array->storage.data) + index) Keyword*(keyword);
    return index;
}

// @f4 0x14026a4e0  bscore/BSTArray.inl:584
uint64_t BSTArray_ConstructItems_SpawnDebrisEvent(uint64_t, uint32_t, uint32_t, uint64_t);

uint32_t BSTArray_NVFlex_SpawnDebrisEvent_BSTArrayHeapAllocator_Add(uint64_t self, uint64_t aValue)
{
    const uint32_t value281 = *reinterpret_cast<const uint32_t*>(self + 0x8);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocatorFunctor1(reinterpret_cast<BSTArrayHeapAllocator*>(self));
    const uint32_t callResult571 = reinterpret_cast<BSTArrayBase*>((self + 16))->AddUninitialized(allocatorFunctor1, static_cast<uint32_t>(value281), static_cast<uint32_t>(0x40));
    if (!(callResult571 == 0xffffffffu)) {
        BSTArray_ConstructItems_SpawnDebrisEvent(self, callResult571, 1, aValue);
    }
    return callResult571;
}

// @f4 0x14026a550  bscore/BSTArray.inl:584
// One element of the array: two pointers followed by seven words.
// src: reasoned name
struct Item
{
    void* p0;        // 0x00
    void* p8;        // 0x08
    uint32_t d10;    // 0x10
    uint32_t d14;    // 0x14
    uint32_t d18;    // 0x18
    uint32_t d1c;    // 0x1c
    uint32_t d20;    // 0x20
    uint32_t d24;    // 0x24
    uint32_t d28;    // 0x28
};

// The array: the heap allocator followed by the shared base with its size.
// src: reasoned name
struct ItemArray
{
    BSTArrayHeapAllocator allocator;  // 0x00
    BSTArrayBase base;                // 0x10
};

// Appends a copy of the item and returns its index, or -1 when the array could
// not grow.  src: reasoned name
uint32_t BSTArray_NVFlex_SpawnExplosionEvent_BSTArrayHeapAllocator_Add(ItemArray* self, const Item* item)
{
    uint32_t capacity = self->allocator.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&self->allocator);
    uint32_t index = self->base.AddUninitialized(functor, capacity, sizeof(Item));
    if (index != 0xffffffff) {
        Item* dst = (Item*)self->allocator.data + index;
        if (dst != 0) {
            dst->p0 = item->p0;
            dst->p8 = item->p8;
            dst->d10 = item->d10;
            dst->d14 = item->d14;
            dst->d18 = item->d18;
            dst->d1c = item->d1c;
            dst->d20 = item->d20;
            dst->d24 = item->d24;
            dst->d28 = item->d28;
        }
    }
    return index;
}

// @f4 0x14026a5f0  bscore/BSTArray.inl:731
namespace ns_BSTArray_NVFlex_Simulation_BSTArrayHeapAllocator_AddUninitialized {
struct NVFlex_Simulation;  // NVFlex::Simulation

// BSTArray<NVFlex::Simulation*, BSTArrayHeapAllocator>
struct NVFlex_SimulationPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NVFlex_SimulationPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(NVFlex_Simulation*));
}
}   // namespace ns_BSTArray_NVFlex_Simulation_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x14026a630  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_SpawnCreatureEvent {
struct NVFlex_SpawnCreatureEvent;  // NVFlex::SpawnCreatureEvent

// BSTArray<NVFlex::SpawnCreatureEvent, BSTArrayHeapAllocator>
struct NVFlex_SpawnCreatureEventArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NVFlex_SpawnCreatureEventArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 40  /* sizeof(NVFlex::SpawnCreatureEvent) */);
}
}   // namespace ns_BSTArray_AddUninitialized_SpawnCreatureEvent

// @f4 0x14026a670  bscore/BSTArray.inl:731
namespace ns_BSTArray_NVFlex_SpawnDebrisEvent_BSTArrayHeapAllocator_AddUninitialized {
struct NVFlex_SpawnDebrisEvent;  // NVFlex::SpawnDebrisEvent

// BSTArray<NVFlex::SpawnDebrisEvent, BSTArrayHeapAllocator>
struct NVFlex_SpawnDebrisEventArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NVFlex_SpawnDebrisEventArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 64  /* sizeof(NVFlex::SpawnDebrisEvent) */);
}
}   // namespace ns_BSTArray_NVFlex_SpawnDebrisEvent_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x14026a6b0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_SpawnExplosionEvent {
struct NVFlex_SpawnExplosionEvent;  // NVFlex::SpawnExplosionEvent

// BSTArray<NVFlex::SpawnExplosionEvent, BSTArrayHeapAllocator>
struct NVFlex_SpawnExplosionEventArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NVFlex_SpawnExplosionEventArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 48  /* sizeof(NVFlex::SpawnExplosionEvent) */);
}
}   // namespace ns_BSTArray_AddUninitialized_SpawnExplosionEvent

// @f4 0x14026a6f0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_NVFlex_Simulation_BSTArrayHeapAllocator_Clear {
struct NVFlex_Simulation;  // NVFlex::Simulation

// BSTArray<NVFlex::Simulation*, BSTArrayHeapAllocator>
struct NVFlex_SimulationPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void NVFlex_SimulationPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_NVFlex_Simulation_BSTArrayHeapAllocator_Clear

// @f4 0x14026a720  bscore/BSTArray.inl:1188
namespace ns_BSTArray_NVFlex_SpawnCreatureEvent_BSTArrayHeapAllocator_Clear {
struct NVFlex_SpawnCreatureEvent;  // NVFlex::SpawnCreatureEvent

// BSTArray<NVFlex::SpawnCreatureEvent, BSTArrayHeapAllocator>
struct NVFlex_SpawnCreatureEventArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void NVFlex_SpawnCreatureEventArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_NVFlex_SpawnCreatureEvent_BSTArrayHeapAllocator_Clear

// @f4 0x14026a750  bscore/BSTArray.inl:1188
namespace ns_BSTArray_NVFlex_SpawnDebrisEvent_BSTArrayHeapAllocator_Clear {
extern "C" void BSFixedString_dtor(void* member);

struct Elem {
    uint8_t pad00[0x18];
    uint8_t member[0x28];
    ~Elem() { BSFixedString_dtor(member); }
};

struct ElementArray : BSTArrayHeapAllocator, BSTArrayBase {
    static __forceinline void DestroyItems(Elem* p, uint32_t count) {
        for (size_t i = count; i > 0; --i) {
            p->~Elem();
            ++p;
        }
    }

    void ClearElements(bool dealloc);
};

// Destroys all array elements via BSFixedString_dtor and optionally frees the buffer.
// src: reasoned name
void ElementArray::ClearElements(bool abFreeMemory) {
    if (data) {
        if (size) {
            DestroyItems((Elem*)data, size);
        }
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_NVFlex_SpawnDebrisEvent_BSTArrayHeapAllocator_Clear

// @f4 0x14026a7c0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_NVFlex_SpawnExplosionEvent_BSTArrayHeapAllocator_Clear {
struct NVFlex_SpawnExplosionEvent;  // NVFlex::SpawnExplosionEvent

// BSTArray<NVFlex::SpawnExplosionEvent, BSTArrayHeapAllocator>
struct NVFlex_SpawnExplosionEventArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void NVFlex_SpawnExplosionEventArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_NVFlex_SpawnExplosionEvent_BSTArrayHeapAllocator_Clear

// @f4 0x14026a7f0  shared/nvflex/DebrisInstanceManager.h:47
namespace ns_NVFlex_SingletonSDMOpShared_NVFlex_DebrisInstanceManager_Create {
struct DebrisInstanceManager {
    virtual void unk00();
    virtual void unk08();

    uint32_t refCount;
};

void MemoryManager_UpdateInitState(void* lock, int* state);
void* MemoryManager_Allocate(void* lock, uint32_t size, uint32_t flags, uint32_t extra);
DebrisInstanceManager* NVFlex_DebrisInstanceManager_ctor(void* memory);

extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern DebrisInstanceManager* NVFlex_SingletonSDMOpShared_NVFlex_DebrisInstanceManager_s_instance;

DebrisInstanceManager* NVFlex_SingletonSDMOpShared_NVFlex_DebrisInstanceManager_Create()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x50, 0, 0);
    DebrisInstanceManager* created = memory ? NVFlex_DebrisInstanceManager_ctor(memory) : 0;

    DebrisInstanceManager* previous = NVFlex_SingletonSDMOpShared_NVFlex_DebrisInstanceManager_s_instance;
    if (previous != created)
    {
        if (created)
            _InterlockedIncrement(&created->refCount);
        NVFlex_SingletonSDMOpShared_NVFlex_DebrisInstanceManager_s_instance = created;
        if (previous && _InterlockedDecrement(&previous->refCount) == 0)
            previous->unk08();
    }

    return NVFlex_SingletonSDMOpShared_NVFlex_DebrisInstanceManager_s_instance;
}
}   // namespace ns_NVFlex_SingletonSDMOpShared_NVFlex_DebrisInstanceManager_Create

// @f4 0x14026a8b0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_NVFlex_Simulation_BSTArrayHeapAllocator_DestructItems {
// Does nothing (an empty override or callback).
void BSTArray_NVFlex_Simulation_BSTArrayHeapAllocator_DestructItems()
{
}
}   // namespace ns_BSTArray_NVFlex_Simulation_BSTArrayHeapAllocator_DestructItems

// @f4 0x14026a8c0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_NVFlex_SpawnCreatureEvent_BSTArrayHeapAllocator_DestructItems {
// Does nothing (an empty override or callback).
void BSTArray_NVFlex_SpawnCreatureEvent_BSTArrayHeapAllocator_DestructItems()
{
}
}   // namespace ns_BSTArray_NVFlex_SpawnCreatureEvent_BSTArrayHeapAllocator_DestructItems

// @f4 0x14026a8d0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_NVFlex_SpawnDebrisEvent_BSTArrayHeapAllocator_DestructItems {
class BSFixedString
{
public:
    void* data;  // 0x00

    __declspec(nothrow) ~BSFixedString();
};

struct Self
{
    char* m_p0;  // 0x00
};

struct Elem
{
    char m_a[0x18];       // 0x00
    BSFixedString m_str;  // 0x18
    char m_b[0x20];       // 0x20
};

void BSTArray_NVFlex_SpawnDebrisEvent_BSTArrayHeapAllocator_DestructItems(Self* self, unsigned int aiStartIndex, unsigned int aiCount)
{
    Elem* e = (Elem*)self->m_p0 + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i)
    {
        e->m_str.~BSFixedString();
        ++e;
    }
}
}   // namespace ns_BSTArray_NVFlex_SpawnDebrisEvent_BSTArrayHeapAllocator_DestructItems

// @f4 0x14026a910  bscore/BSTArray.inl:1452
namespace ns_BSTArray_NVFlex_SpawnExplosionEvent_BSTArrayHeapAllocator_DestructItems {
// Does nothing (an empty override or callback).
void BSTArray_NVFlex_SpawnExplosionEvent_BSTArrayHeapAllocator_DestructItems()
{
}
}   // namespace ns_BSTArray_NVFlex_SpawnExplosionEvent_BSTArrayHeapAllocator_DestructItems

// @f4 0x14026a920  shared/tesforms/objects/BGSExplosion.h:156
struct BGSExplosion {
    char m_pad_0x0[0x11c];
    float Data_fForce;
    float GetForce();
};

float BGSExplosion::GetForce() { return Data_fForce; }

// @f4 0x14026a930  shared/tesforms/objects/BGSProjectile.h:188
struct BGSProjectile {
    char m_pad_0x0[0xc8];
    float Data_fSpeed;
    float GetSpeed();
};

float BGSProjectile::GetSpeed() { return Data_fSpeed; }

// @f4 0x14026a940  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_InitSDM_NVFlex {
extern void* BSTSingletonSDMBase_pinstanceS_NVFlex;
void* NVFlex_SingletonSDMOpShared_NVFlex_DebrisInstanceManager_Create();

void BSTSingletonSDM_InitSDM_NVFlex()
{
    if (BSTSingletonSDMBase_pinstanceS_NVFlex == 0)
    {
        BSTSingletonSDMBase_pinstanceS_NVFlex = NVFlex_SingletonSDMOpShared_NVFlex_DebrisInstanceManager_Create();
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_NVFlex

// @f4 0x14026a960  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_NVFlex {
extern void* BSTSingletonSDMBase_pinstanceS_NVFlex;
void* NVFlex_SingletonSDMOpShared_NVFlex_DebrisInstanceManager_Create();

void BSTSingletonSDMBase_InitSDM_NVFlex()
{
    if (BSTSingletonSDMBase_pinstanceS_NVFlex == 0)
    {
        BSTSingletonSDMBase_pinstanceS_NVFlex = NVFlex_SingletonSDMOpShared_NVFlex_DebrisInstanceManager_Create();
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_NVFlex

// @f4 0x14026a980  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_NVFlex {
namespace NVFlex {
class DebrisInstanceManager;
template <class T>
struct SingletonSDMOpShared;
}

// Reference counted object held by the debris instance manager: its second
// vtable slot releases the object once the count reaches zero.
// src: PDB 1.10.155
class NVFlex::DebrisInstanceManager
{
public:
    virtual void Unused();     // vtable slot 0
    virtual void DeleteThis(); // vtable slot 1 // src: PDB 1.10.155
    long m_uiRefCount;         // src: PDB 1.10.155
};


// Holds the instance pointer of a singleton. // src: PDB 1.10.155
template <class Traits>
struct BSTSingletonSDMBase
{
    static void* pinstanceS; // src: PDB 1.10.155
};

// src: PDB 1.10.155
template <class T, class Op>
struct BSTSingletonSDM : BSTSingletonSDMBase<BSTSDMTraits<T, Op> >
{
    static void KillSDM(); // src: PDB 1.10.155
};

// Instance pointer of the singleton. // src: PDB 1.10.155
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_NVFlex;

// Shared object pointer of the singleton op. // src: PDB 1.10.155
extern unsigned __int64 NVFlex_SingletonSDMOpShared_NVFlex_DebrisInstanceManager_s_instance;

// Clears the instance pointer and releases the object the singleton shares
// with it.
template <class T, class Op>
void BSTSingletonSDM<T, Op>::KillSDM()
{
    unsigned __int64 instance = BSTSingletonSDMBase_pinstanceS_NVFlex;

    if (!instance)
        return;

    T* object = (T*)NVFlex_SingletonSDMOpShared_NVFlex_DebrisInstanceManager_s_instance;
    if ((unsigned __int64)object == instance && object)
    {
        NVFlex_SingletonSDMOpShared_NVFlex_DebrisInstanceManager_s_instance = 0;
        if (_InterlockedDecrement(&object->m_uiRefCount) == 0)
            object->DeleteThis();
    }
    BSTSingletonSDMBase_pinstanceS_NVFlex = 0;
}

template void BSTSingletonSDM<NVFlex::DebrisInstanceManager,
                              NVFlex::SingletonSDMOpShared<NVFlex::DebrisInstanceManager> >::KillSDM();
}   // namespace ns_BSTSingletonSDM_KillSDM_NVFlex

// @f4 0x14026a9d0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_NVFlex {
class NiRefObject {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t DeleteThis() = 0;
};

extern uint64_t BSTSingletonSDMBase_pinstanceS_NVFlex;
extern uint64_t NVFlex_SingletonSDMOpShared_NVFlex_DebrisInstanceManager_s_instance;

void BSTSingletonSDMBase_KillSDM_NVFlex()
{
    const uint64_t value1 = BSTSingletonSDMBase_pinstanceS_NVFlex;
    if (value1 == 0) {
        return;
    }
    const uint64_t value2 = NVFlex_SingletonSDMOpShared_NVFlex_DebrisInstanceManager_s_instance;
    if (value2 != value1) {
        BSTSingletonSDMBase_pinstanceS_NVFlex = 0;
        return;
    }
    if (value2 == 0) {
        BSTSingletonSDMBase_pinstanceS_NVFlex = 0;
        return;
    }
    NVFlex_SingletonSDMOpShared_NVFlex_DebrisInstanceManager_s_instance = 0;
    const uint32_t atomicValue4 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value2 + 0x8)->fetch_sub(1) - 1);
    if (atomicValue4 != 0) {
        BSTSingletonSDMBase_pinstanceS_NVFlex = 0;
        return;
    }
    reinterpret_cast<NiRefObject*>(value2)->DeleteThis();
    BSTSingletonSDMBase_pinstanceS_NVFlex = 0;
    return;
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_NVFlex

// @f4 0x14026aa80  shared/nvflex/nvflex.cpp:246
namespace ns_NVFlex_FlexThread_ThreadProc {
typedef void* HANDLE;
typedef unsigned long DWORD;

struct CRITICAL_SECTION;
extern "C" __declspec(dllimport) DWORD __stdcall WaitForSingleObject(HANDLE event, DWORD milliseconds);
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lock);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lock);
extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(HANDLE semaphore, long count, long* previousCount);

struct FlexContext;
struct FlexSolver;

extern "C" void flexAcquireContext(FlexContext* context);

struct SolverArray {
    FlexSolver** entries;
    uint32_t capacity;
    uint32_t allocatorState;
    uint32_t count;

    FlexSolver** Begin() const {
        return count ? entries : 0;
    }

    FlexSolver** End() const {
        FlexSolver** end = 0;
        if (count)
            end = entries + count;
        return end;
    }
};

extern SolverArray NVFlex_sims;
extern CRITICAL_SECTION NVFlex_critSec;
extern float NVFlex_frameDt;
extern bool NVFlex_smoothReset;
extern void NVFlex_Simulation_step(FlexSolver* solver, float timeStep, bool synchronize);

struct FlexThread {
    uint8_t workerState[0x50];
    bool exit;
    HANDLE workAvailable;
    HANDLE workFinished;

    DWORD NVFlex_FlexThread_ThreadProc();
};

DWORD FlexThread::NVFlex_FlexThread_ThreadProc() {
    flexAcquireContext(reinterpret_cast<FlexContext*>(this));
    if (!exit) {
    do {
        WaitForSingleObject(workAvailable, DWORD(-1));
        if (exit)
            break;

        EnterCriticalSection(&NVFlex_critSec);
        FlexSolver** entries = NVFlex_sims.entries;
        const uint32_t count = NVFlex_sims.count;
        FlexSolver** end = 0;
        FlexSolver** current = count == 0 ? end : entries;
        if (count)
            end = entries + count;
        for (; current != end; ++current)
            NVFlex_Simulation_step(*current, NVFlex_frameDt, NVFlex_smoothReset);

        ReleaseSemaphore(workFinished, 1, 0);
        LeaveCriticalSection(&NVFlex_critSec);
    } while (!exit);
    }
    return 0;
}
}   // namespace ns_NVFlex_FlexThread_ThreadProc

// @f4 0x1429bd820  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_NVFlex {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_NVFlex();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_NVFlex() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_NVFlex);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_NVFlex

// @f4 0x1429bd850  bsmain/bspointerhandlemanager.h:614
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_NVFlex(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x1429bd860  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_NVFlex {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_NVFlex;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_NVFlex(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_NVFlex);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_NVFlex

// @f4 0x1429bd870  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_NVFlex {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_NVFlex;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_NVFlex(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_NVFlex);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_NVFlex

// @f4 0x1429bd880  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_NVFlex {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_NVFlex;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_NVFlex(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_NVFlex);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_NVFlex

// @f4 0x1429bd890  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_NVFlex {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_NVFlex;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_NVFlex(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_NVFlex);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_NVFlex

// @f4 0x1429bd8a0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NVFlex {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NVFlex;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NVFlex(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NVFlex);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NVFlex

// @f4 0x1429bd8b0  bscore/bstsingleton.h:138
namespace ns_init_NVFlex_SingletonSDMOpShared_NVFlex_DebrisInstanceManager_s_instance {
extern uint8_t atexit_NVFlex_SingletonSDMOpShared_NVFlex_DebrisInstanceManager_s_instance;
void* atexit_atonexit(void*);

void* init_NVFlex_SingletonSDMOpShared_NVFlex_DebrisInstanceManager_s_instance(void) {
    return atexit_atonexit(&atexit_NVFlex_SingletonSDMOpShared_NVFlex_DebrisInstanceManager_s_instance);
}
}   // namespace ns_init_NVFlex_SingletonSDMOpShared_NVFlex_DebrisInstanceManager_s_instance

// @f4 0x1429bd8c0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_NVFlex {
extern float DEG_1_NVFlex;
extern float real_41700000;
extern float DEG_15_NVFlex;

void init_DEG_15_NVFlex()
{
	DEG_15_NVFlex = real_41700000 * DEG_1_NVFlex;
}
}   // namespace ns_init_DEG_15_NVFlex

// @f4 0x1429bd8e0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_NVFlex {
extern float DEG_TO_RAD_NVFlex;
extern float DEG_1_NVFlex;

void init_DEG_1_NVFlex()
{
    DEG_1_NVFlex = DEG_TO_RAD_NVFlex;
}
}   // namespace ns_init_DEG_1_NVFlex

// @f4 0x1429bd900  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_NVFlex[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_NVFlex()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_NVFlex, 0);
}

// @f4 0x1429bd970  shared/nvflex/nvflex.cpp:171
namespace ns_init_NVFlex_collisionDistance {
extern float default_collisionDistance_NVFlex;
extern float NVFlex_collisionDistance;

void init_NVFlex_collisionDistance()
{
    NVFlex_collisionDistance = default_collisionDistance_NVFlex;
}
}   // namespace ns_init_NVFlex_collisionDistance

// @f4 0x1429bd990  shared/nvflex/nvflex.cpp:224
namespace ns_init_NVFlex_creatureEvents {
extern unsigned char NVFlex_creatureEvents[];
extern unsigned char NVFlex_creatureEvents_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_NVFlex_creatureEvents();

void init_NVFlex_creatureEvents()
{
    BSTArrayHeapAllocator_ctor(NVFlex_creatureEvents);
    BSTArrayBase_ctor(NVFlex_creatureEvents_iSize);
    atexit_atonexit(atexit_NVFlex_creatureEvents);
}
}   // namespace ns_init_NVFlex_creatureEvents

// @f4 0x1429bd9c0  shared/nvflex/nvflex.cpp:226
namespace ns_init_NVFlex_critSec {
extern unsigned char NVFlex_critSec[];
extern unsigned char atexit_NVFlex_critSec[];
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(void*);

void atexit_atonexit(void (*)());

void init_NVFlex_critSec()
{
    InitializeCriticalSection(&NVFlex_critSec);
    atexit_atonexit((void (*)())&atexit_NVFlex_critSec);
}
}   // namespace ns_init_NVFlex_critSec

// @f4 0x1429bd9f0  shared/nvflex/nvflex.cpp:222
namespace ns_init_NVFlex_debrisEvents {
extern unsigned char NVFlex_debrisEvents[];
extern unsigned char NVFlex_debrisEvents_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_NVFlex_debrisEvents();

void init_NVFlex_debrisEvents()
{
    BSTArrayHeapAllocator_ctor(NVFlex_debrisEvents);
    BSTArrayBase_ctor(NVFlex_debrisEvents_iSize);
    atexit_atonexit(atexit_NVFlex_debrisEvents);
}
}   // namespace ns_init_NVFlex_debrisEvents

// @f4 0x1429bda20  shared/nvflex/defaults.h:22
extern float default_radius_NVFlex;
extern float real_3f000000;
extern float default_collisionDistance_NVFlex;

void init_NVFlex_default_collisionDistance()
{
	default_collisionDistance_NVFlex = real_3f000000 * default_radius_NVFlex;
}

// @f4 0x1429bda40  shared/nvflex/defaults.h:37
namespace ns_init_NVFlex_default_gravity {
extern float fHk2BSScaleSC_NVFlex;
extern float real_c11cf5c3;
extern float default_gravity_NVFlex;

void init_NVFlex_default_gravity()
{
	default_gravity_NVFlex = real_c11cf5c3 * fHk2BSScaleSC_NVFlex;
}
}   // namespace ns_init_NVFlex_default_gravity

// @f4 0x1429bda60  shared/nvflex/defaults.h:28
namespace ns_init_NVFlex_default_maxSpeed {
extern float fHk2BSScaleSC_NVFlex;
extern float real_42480000;
extern float default_maxSpeed_NVFlex;

void init_NVFlex_default_maxSpeed()
{
	default_maxSpeed_NVFlex = real_42480000 * fHk2BSScaleSC_NVFlex;
}
}   // namespace ns_init_NVFlex_default_maxSpeed

// @f4 0x1429bda80  shared/nvflex/defaults.h:20
namespace ns_init_NVFlex_default_radius {
extern float fHk2BSScaleSC_NVFlex;
extern float real_3d4ccccd;
extern float default_radius_NVFlex;

void init_NVFlex_default_radius()
{
	default_radius_NVFlex = real_3d4ccccd * fHk2BSScaleSC_NVFlex;
}
}   // namespace ns_init_NVFlex_default_radius

// @f4 0x1429bdaa0  shared/nvflex/defaults.h:32
namespace ns_init_NVFlex_default_sleepThreshold {
extern float default_radius_NVFlex;
extern float real_3e99999a;
extern float default_sleepThreshold_NVFlex;

void init_NVFlex_default_sleepThreshold()
{
	default_sleepThreshold_NVFlex = real_3e99999a * default_radius_NVFlex;
}
}   // namespace ns_init_NVFlex_default_sleepThreshold

// @f4 0x1429bdac0  shared/nvflex/defaults.h:33
namespace ns_init_NVFlex_default_solidRestDistance {
extern float default_radius_NVFlex;
extern float default_solidRestDistance_NVFlex;

void init_NVFlex_default_solidRestDistance()
{
    default_solidRestDistance_NVFlex = default_radius_NVFlex;
}
}   // namespace ns_init_NVFlex_default_solidRestDistance

// @f4 0x1429bdae0  shared/nvflex/nvflex.cpp:223
namespace ns_init_NVFlex_explosionEvents {
extern unsigned char NVFlex_explosionEvents[];
extern unsigned char NVFlex_explosionEvents_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_NVFlex_explosionEvents();

void init_NVFlex_explosionEvents()
{
    BSTArrayHeapAllocator_ctor(NVFlex_explosionEvents);
    BSTArrayBase_ctor(NVFlex_explosionEvents_iSize);
    atexit_atonexit(atexit_NVFlex_explosionEvents);
}
}   // namespace ns_init_NVFlex_explosionEvents

// @f4 0x1429bdb10  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_NVFlex {
extern const float real_3f800000;
extern float fHk2BSScaleSC_NVFlex;
extern float fBS2HkScaleSC_NVFlex;

// Static initializer: derives the scaled value from its base and divisor.
void init_bhkConvert_fBS2HkScaleSC_NVFlex()
{
    fBS2HkScaleSC_NVFlex = real_3f800000 / fHk2BSScaleSC_NVFlex;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_NVFlex

// @f4 0x1429bdb30  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_NVFlex {
extern float DEG_15_NVFlex;
extern float fMaxAngleToConsiderForwardC_NVFlex;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_NVFlex()
{
    fMaxAngleToConsiderForwardC_NVFlex = DEG_15_NVFlex;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_NVFlex

// @f4 0x1429bdb50  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_NVFlex {
extern float DEG_1_NVFlex;
extern float fSmallAngleS_NVFlex;

void init_Movement_Constants_fSmallAngleS_NVFlex()
{
    fSmallAngleS_NVFlex = DEG_1_NVFlex;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_NVFlex

// @f4 0x1429bdb70  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_NVFlex {
extern float DEG_1_NVFlex;
extern float fSmallAngleSpeedS_NVFlex;

void init_Movement_Constants_fSmallAngleSpeedS_NVFlex()
{
    fSmallAngleSpeedS_NVFlex = DEG_1_NVFlex;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_NVFlex

// @f4 0x1429bdb90  shared/nvflex/nvflex.cpp:177
namespace ns_init_NVFlex_maxSpeed {
extern float default_maxSpeed_NVFlex;
extern float NVFlex_maxSpeed;

void init_NVFlex_maxSpeed()
{
    NVFlex_maxSpeed = default_maxSpeed_NVFlex;
}
}   // namespace ns_init_NVFlex_maxSpeed

// @f4 0x1429bdbb0  shared/nvflex/nvflex.cpp:178
namespace ns_init_NVFlex_radius {
extern float default_radius_NVFlex;
extern float NVFlex_radius;

void init_NVFlex_radius()
{
    NVFlex_radius = default_radius_NVFlex;
}
}   // namespace ns_init_NVFlex_radius

// @f4 0x1429bdbd0  shared/nvflex/nvflex.cpp:221
namespace ns_init_NVFlex_sims {
extern unsigned char NVFlex_sims[];
extern unsigned char NVFlex_sims_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_NVFlex_sims();

void init_NVFlex_sims()
{
    BSTArrayHeapAllocator_ctor(NVFlex_sims);
    BSTArrayBase_ctor(NVFlex_sims_iSize);
    atexit_atonexit(atexit_NVFlex_sims);
}
}   // namespace ns_init_NVFlex_sims

// @f4 0x1429bdc00  shared/nvflex/nvflex.cpp:180
namespace ns_init_NVFlex_sleepThreshold {
extern float default_sleepThreshold_NVFlex;
extern float NVFlex_sleepThreshold;

void init_NVFlex_sleepThreshold()
{
    NVFlex_sleepThreshold = default_sleepThreshold_NVFlex;
}
}   // namespace ns_init_NVFlex_sleepThreshold

// @f4 0x1429bdc20  shared/nvflex/nvflex.cpp:181
namespace ns_init_NVFlex_solidRestDistance {
extern float default_solidRestDistance_NVFlex;
extern float NVFlex_solidRestDistance;

void init_NVFlex_solidRestDistance()
{
    NVFlex_solidRestDistance = default_solidRestDistance_NVFlex;
}
}   // namespace ns_init_NVFlex_solidRestDistance

// @f4 0x1429bdc40  shared/nvflex/nvflex.cpp:227
namespace ns_init_NVFlex_spawnCritSec {
extern unsigned char NVFlex_spawnCritSec[];
extern unsigned char atexit_NVFlex_spawnCritSec[];
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(void*);

void atexit_atonexit(void (*)());

void init_NVFlex_spawnCritSec()
{
    InitializeCriticalSection(&NVFlex_spawnCritSec);
    atexit_atonexit((void (*)())&atexit_NVFlex_spawnCritSec);
}
}   // namespace ns_init_NVFlex_spawnCritSec

// @f4 0x1429bdc70  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_NVFlex {
extern "C" float fBS2HkScaleSC_NVFlex;
extern "C" float vBS2HkScaleSC_NVFlex;
extern "C" float vBS2HkScaleSC_m128_f32_1_NVFlex;
extern "C" float vBS2HkScaleSC_m128_f32_2_NVFlex;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_NVFlex()
{
    float v = fBS2HkScaleSC_NVFlex;
    vBS2HkScaleSC_NVFlex = v;
    vBS2HkScaleSC_m128_f32_1_NVFlex = v;
    vBS2HkScaleSC_m128_f32_2_NVFlex = v;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_NVFlex

// @f4 0x1429bdca0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_NVFlex {
extern "C" float fHk2BSScaleSC_NVFlex;
extern "C" float vHk2BSScaleSC_NVFlex;
extern "C" float vHk2BSScaleSC_m128_f32_1_NVFlex;
extern "C" float vHk2BSScaleSC_m128_f32_2_NVFlex;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vHk2BSScaleSC_NVFlex()
{
    float v = fHk2BSScaleSC_NVFlex;
    vHk2BSScaleSC_NVFlex = v;
    vHk2BSScaleSC_m128_f32_1_NVFlex = v;
    vHk2BSScaleSC_m128_f32_2_NVFlex = v;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_NVFlex

// @f4 0x142b60db0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_NVFlex {
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    volatile long referenceCountAndFlags;
};

struct ObjectHandleSlot {
    BSHandleRefObject* object;
    uint64_t handleState;
};

const int objectHandleSlotCount = 1 << 21;
extern ObjectHandleSlot BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[objectHandleSlotCount];

// src: reasoned name from releasing every object reference in the global handle table.
void ReleaseObjectHandleTable()
{
    const long referenceCountMask = 0x3ff;
    int remaining = objectHandleSlotCount - 1;
    ObjectHandleSlot* slot = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + objectHandleSlotCount;
    do {
        BSHandleRefObject* object = (--slot)->object;
        if (object && (_InterlockedDecrement(&object->referenceCountAndFlags) & referenceCountMask) == 0) {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_NVFlex

// @f4 0x142b60e10
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_NVFlex {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_NVFlex()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_NVFlex

// @f4 0x142b60e20
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_NVFlex {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_NVFlex()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_NVFlex

// @f4 0x142b60e30
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_NVFlex {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_NVFlex()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_NVFlex

// @f4 0x142b60e40
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_NVFlex {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_NVFlex()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_NVFlex

// @f4 0x142b60e50
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NVFlex {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NVFlex()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NVFlex

// @f4 0x142b60e60
namespace ns_atexit_NVFlex_SingletonSDMOpShared_NVFlex_DebrisInstanceManager_s_instance {
struct NiRefObject
{
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long refs;
};
extern NiRefObject* NVFlex_SingletonSDMOpShared_NVFlex_DebrisInstanceManager_s_instance;

void atexit_NVFlex_SingletonSDMOpShared_NVFlex_DebrisInstanceManager_s_instance()
{
    NiRefObject* object = NVFlex_SingletonSDMOpShared_NVFlex_DebrisInstanceManager_s_instance;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace ns_atexit_NVFlex_SingletonSDMOpShared_NVFlex_DebrisInstanceManager_s_instance

// @f4 0x142b60ec0
namespace ns_atexit_NVFlex_creatureEvents {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray NVFlex_creatureEvents;
void BSTArray_NVFlex_SpawnCreatureEvent_BSTArrayHeapAllocator_DestructItems(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void atexit_NVFlex_creatureEvents()
{
    if (NVFlex_creatureEvents.heap.data) {
        BSTArray_NVFlex_SpawnCreatureEvent_BSTArrayHeapAllocator_DestructItems(&NVFlex_creatureEvents, 0, NVFlex_creatureEvents.base.size);
        NVFlex_creatureEvents.heap.Deallocate();
        NVFlex_creatureEvents.base.size = 0;
    }
    BSTArrayBase_dtor(&NVFlex_creatureEvents.base);
    BSTArrayHeapAllocator_dtor(&NVFlex_creatureEvents.heap);
}
}   // namespace ns_atexit_NVFlex_creatureEvents

// @f4 0x142b60f20
namespace ns_atexit_NVFlex_critSec {
struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(_RTL_CRITICAL_SECTION*);
extern _RTL_CRITICAL_SECTION NVFlex_critSec;

void atexit_NVFlex_critSec()
{
    DeleteCriticalSection(&NVFlex_critSec);
}
}   // namespace ns_atexit_NVFlex_critSec

// @f4 0x142b60f30
namespace ns_atexit_NVFlex_debrisEvents {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

extern Object* NVFlex_debrisEvents;
extern int NVFlex_debrisEvents_iSize;
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_Deallocate(void*);
void BSTArrayHeapAllocator_dtor(void*);
void BSFixedString_dtor(void*);

void atexit_NVFlex_debrisEvents()
{
    void* value5 = NVFlex_debrisEvents;
    if (NVFlex_debrisEvents != 0)
    {
        void* value4 = NVFlex_debrisEvents;
        if (NVFlex_debrisEvents_iSize != 0)
        {
            int value = NVFlex_debrisEvents_iSize;
            void* cur = &NVFlex_debrisEvents->m18;
            unsigned __int64 cur2 = (unsigned int)value;
            do
            {
                BSFixedString_dtor(cur);
                cur = (uint8_t*)cur + 0x40;
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value4 = cur;
        }
        BSTArrayHeapAllocator_Deallocate(&NVFlex_debrisEvents);
        NVFlex_debrisEvents_iSize = 0;
        value5 = value4;
    }
    BSTArrayBase_dtor(&NVFlex_debrisEvents_iSize);
    BSTArrayHeapAllocator_dtor(&NVFlex_debrisEvents);
}
}   // namespace ns_atexit_NVFlex_debrisEvents

// @f4 0x142b60fa0
namespace ns_atexit_NVFlex_explosionEvents {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray NVFlex_explosionEvents;
void BSTArray_NVFlex_SpawnExplosionEvent_BSTArrayHeapAllocator_DestructItems(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void atexit_NVFlex_explosionEvents()
{
    if (NVFlex_explosionEvents.heap.data) {
        BSTArray_NVFlex_SpawnExplosionEvent_BSTArrayHeapAllocator_DestructItems(&NVFlex_explosionEvents, 0, NVFlex_explosionEvents.base.size);
        NVFlex_explosionEvents.heap.Deallocate();
        NVFlex_explosionEvents.base.size = 0;
    }
    BSTArrayBase_dtor(&NVFlex_explosionEvents.base);
    BSTArrayHeapAllocator_dtor(&NVFlex_explosionEvents.heap);
}
}   // namespace ns_atexit_NVFlex_explosionEvents

// @f4 0x142b61000
namespace ns_atexit_NVFlex_sims {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray NVFlex_sims;
void BSTArray_NVFlex_Simulation_BSTArrayHeapAllocator_DestructItems(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void atexit_NVFlex_sims()
{
    if (NVFlex_sims.heap.data) {
        BSTArray_NVFlex_Simulation_BSTArrayHeapAllocator_DestructItems(&NVFlex_sims, 0, NVFlex_sims.base.size);
        NVFlex_sims.heap.Deallocate();
        NVFlex_sims.base.size = 0;
    }
    BSTArrayBase_dtor(&NVFlex_sims.base);
    BSTArrayHeapAllocator_dtor(&NVFlex_sims.heap);
}
}   // namespace ns_atexit_NVFlex_sims

// @f4 0x142b61060
namespace ns_atexit_NVFlex_spawnCritSec {
struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(_RTL_CRITICAL_SECTION*);
extern _RTL_CRITICAL_SECTION NVFlex_spawnCritSec;

void atexit_NVFlex_spawnCritSec()
{
    DeleteCriticalSection(&NVFlex_spawnCritSec);
}
}   // namespace ns_atexit_NVFlex_spawnCritSec
