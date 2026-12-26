// src/f4staging/f4blk_140260000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include <new>
#include <stdio.h>
#include <string.h>
#include <time.h>

// @f4 0x1402680a0
namespace f4m_1402680a0 {
extern uint8_t DAT_1436de368;
extern uint8_t DAT_1458e11dd;

bool FUN_1402680a0()
{
    if (DAT_1436de368 != 0) {
        if (DAT_1458e11dd == 0) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1402680a0

// @f4 0x1402681b0
namespace f4m_1402681b0 {
struct CriticalSection_FUN_1402681b0;

extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* handle, unsigned long ms);
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CriticalSection_FUN_1402681b0* cs);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CriticalSection_FUN_1402681b0* cs);

struct Scope_FUN_1402681b0 {
    void* a;
    void* b;
    void* c;
    void* d;
};

struct Worker_FUN_1402681b0 {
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

extern uint8_t DAT_1436de368;
extern uint8_t DAT_1458e11dd;
extern Worker_FUN_1402681b0* DAT_1458e11e0;
extern float DAT_1458e11d0;
extern void** DAT_1458e1238;
extern CriticalSection_FUN_1402681b0 DAT_1458e1298;
extern CriticalSection_FUN_1402681b0 DAT_1458e12c0;

void FUN_140259cd0(Scope_FUN_1402681b0* scope, const char* name);
void FUN_14025a620(Scope_FUN_1402681b0* scope);
void FUN_14026c710(void* target, float value);
void FUN_140268d50();
void FUN_1402690d0();
void FUN_1402692f0();

void FUN_1402681b0() {
    if (DAT_1436de368 && !DAT_1458e11dd) {
        Scope_FUN_1402681b0 scope;
        FUN_140259cd0(&scope, "NVFlex::EndFrame");
        if (DAT_1458e11e0->busy) {
            WaitForSingleObject(DAT_1458e11e0->handle, 0xffffffff);
            DAT_1458e11e0->busy = 0;
            EnterCriticalSection(&DAT_1458e1298);
            FUN_14026c710(*DAT_1458e1238, DAT_1458e11d0);
            EnterCriticalSection(&DAT_1458e12c0);
            FUN_140268d50();
            FUN_1402690d0();
            FUN_1402692f0();
            LeaveCriticalSection(&DAT_1458e12c0);
            LeaveCriticalSection(&DAT_1458e1298);
        }
        FUN_14025a620(&scope);
    }
}
}   // namespace f4m_1402681b0

// @f4 0x140268280
namespace f4m_140268280 {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void *);

class MemoryManager {
public:
    void *Allocate(unsigned __int64 aSize, unsigned int auiAlignment, bool abAlignmentRequired) throw();
    void Deallocate(void *apMem, bool abAlignmentRequired) throw();
};
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern void FUN_141b0f450(char *apInstanceBuffer, unsigned int *apuiInitFence) throw();

static __forceinline MemoryManager *GetMemoryManager() throw() {
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    return reinterpret_cast<MemoryManager *>(DAT_1438cc980);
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

extern bool DAT_1436de368;
extern char DAT_1458e1298[];
extern NVFlex::DebrisInstanceManager *DAT_1458e1160;
extern NVFlex::FlexThread *DAT_1458e11e0;
extern SimulationArray DAT_1458e1238;

namespace NVFlex {
// src: PC_PDB_2019 0x140268280
void Reset() {
    if (DAT_1436de368 == true) {
        if (!DAT_1458e11e0) {
            Initialize();
            return;
        }
        EnterCriticalSection(DAT_1458e1298);
        FlexSimulation **it = DAT_1458e1238.base.size == 0 ? 0 : static_cast<FlexSimulation **>(DAT_1458e1238.allocator.data);
        FlexSimulation **end = DAT_1458e1238.base.size == 0 ? 0 : static_cast<FlexSimulation **>(DAT_1458e1238.allocator.data) + DAT_1458e1238.base.size;
        for (; it != end; ++it)
            delete *it;
        if (DAT_1458e1238.allocator.data) {
            DAT_1458e1238.allocator.Deallocate();
            DAT_1458e1238.base.size = 0;
        }
        Simulation *pSimulation = new Simulation();
        DAT_1458e1238.Add(pSimulation);
        ShutdownDebris();
        DAT_1458e1160->Reset();
        InitDebris();
        LeaveCriticalSection(DAT_1458e1298);
    }
}
}
}   // namespace f4m_140268280

// @f4 0x140268b40
namespace f4m_140268b40 {
struct FlexSolver;

extern "C" {
    void flexSnapshot(FlexSolver* solver, const char* path);
    void flexStartRecord(FlexSolver* solver, const char* path);
    void flexStopRecord(FlexSolver* solver);
}

extern int DAT_1458e1248;                   // NVFlex initialized
extern FlexSolver*** DAT_1458e1238;         // solver holder
extern bool DAT_1458e11d9;                  // recording

namespace NVFlex
{
    void ToggleRecording(bool snapshotOnly)
    {
        if (DAT_1458e1248)
        {
            FlexSolver** holder = *DAT_1458e1238;
            if (snapshotOnly)
                flexSnapshot(*holder, "snapshot.flx");
            else if (!DAT_1458e11d9)
                flexStartRecord(*holder, "capture.flx");
            else
                flexStopRecord(*holder);
        }
    }
}
}   // namespace f4m_140268b40

// @f4 0x140268b90
namespace f4m_140268b90 {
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
    void TestScreenShot(const char* modelPath, const BSFixedString& materialName, const char* extraName, bool takeScreenShot)
    {
        if (_strnicmp("Effects\\ImpactBallistic", modelPath, 23) != 0)
            return;

        size_t pathLength = strlen(modelPath);
        unsigned long stamp = (unsigned long)_time64(0) % 1000000;
        char fileName[260];
        FormatTextBuffer(fileName, 260, "FlexScreenShot\\%.*s_%s_%s_%6lu.png", pathLength - 27, modelPath + 23,
                         materialName.QString(), extraName, stamp);

        if (takeScreenShot)
            ScreenShot::TakeScreenShot(fileName, 3, 1);
        else if (CalculateBaseDebrisType(modelPath, materialName, extraName) != DEBRIS_TYPE_UNKNOWN)
            return;

        printf("%.*s: %s: %s\n", pathLength - 27, modelPath + 23, materialName.QString(), extraName);

        char message[260];
        if (takeScreenShot)
        {
            FormatTextBuffer(message, 260, "ScreenShot: File '%s' created.", fileName);
            SendHUDMessage::ShowHUDMessage(message, 0, true, true);
        }
        else
        {
            FormatTextBuffer(message, 260, "unknown FLEX nif %s : %s : %s\n", modelPath, materialName.QString(), extraName);
        }
    }
}
}   // namespace f4m_140268b90
