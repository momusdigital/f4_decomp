// Functions of shared/nvflex/NVFlex in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x1402680c0  shared/nvflex/nvflex.cpp:524
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* cs);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* cs);
extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(void* handle, long count, long* previous);

class hknpBSWorld;

extern bool bNVFlexEnable_uValue_str;
extern bool NVFlex_disabled;
extern char NVFlex_critSec;
extern float real_3d2aaaab;
extern float BSTimer_fGlobalTimeMultiplier;
extern float NVFlex_lastGlobalTimeMultiplier;
extern float NVFlex_frameDt;
extern bool NVFlex_smoothReset;
extern int NVFlex_sims_iSize;

struct SolverSync
{
    char pad0[0x51];
    bool pending;       // 0x51
    char pad1[6];
    void* semaphore;    // 0x58
};
extern SolverSync* NVFlex_flexThread;

namespace NVFlex
{
    namespace timer { class CPU; }

    template <class T>
    class Timer
    {
    public:
        Timer(const char* name) throw();
        ~Timer() throw();
        char data[0x20];
    };

    const hknpBSWorld* getHavokWorld() throw();

    // src: PC_PDB_2019 0x1402680c0
    void BeginFrame(float dt)
    {
        if (bNVFlexEnable_uValue_str && !NVFlex_disabled)
        {
            EnterCriticalSection(&NVFlex_critSec);
            {
            Timer<timer::CPU> t("NVFlex::BeginFrame");
            if (dt > real_3d2aaaab)
                dt = real_3d2aaaab;
            NVFlex_frameDt = dt;
            NVFlex_smoothReset = true;
            if (NVFlex_lastGlobalTimeMultiplier == BSTimer_fGlobalTimeMultiplier)
                NVFlex_smoothReset = false;
            NVFlex_lastGlobalTimeMultiplier = BSTimer_fGlobalTimeMultiplier;
            if (NVFlex_sims_iSize && getHavokWorld())
            {
                ReleaseSemaphore(NVFlex_flexThread->semaphore, 1, 0);
                NVFlex_flexThread->pending = true;
            }
            }
            LeaveCriticalSection(&NVFlex_critSec);
        }
    }
}
