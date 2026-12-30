#include <map>
#include <vector>
#include <algorithm>
#include <string.h>
#include "MemoryManager.h"

inline void operator delete(void *memory)
{
    MemoryManager::Instance().Deallocate(memory, false);
}

// Vector growth calls the out-of-line specialization at both capacity checks.
template<> void std::vector<const char *>::_Reallocate(size_t);

// The release container still calls the imported iterator cleanup before freeing storage.
extern void (*const imp_Orphan_all_Container_base0_std_QEAAXXZ)(std::_Container_base0 *);

template<> inline void std::vector<const char *>::_Tidy()
{
    if (_Myfirst) {
        imp_Orphan_all_Container_base0_std_QEAAXXZ(this);
        _Getal().deallocate(_Myfirst, _Myend - _Myfirst);
        _Myfirst = _Mylast = _Myend = 0;
    }
}

namespace NVFlex {

struct Timer {
    double time;
};

struct FrameTimer {
    int count;
    double time;
};

#define timers NVFlex_timings
#define frameTimers NVFlex_timingsCountAndLast
extern std::map<const char *, Timer> timers;
extern std::map<const char *, FrameTimer> frameTimers;

inline int round(double value)
{
    int result = (int)value;
    if (value + 0.5 >= result + 1)
        result = result + 1;
    return result;
}

void printTimerInfo(int (*printer)(const char *, ...));

}

// src: PC_PDB_2019 0x140270eb0
void NVFlex::printTimerInfo(int (*printer)(const char *, ...))
{
    double totalTime = 0.0;
    double totalFrameTime = 0.0;

    for (std::map<const char *, Timer>::iterator it = timers.begin(); it != timers.end(); ++it) {
        totalTime += it->second.time;
    }
    for (std::map<const char *, FrameTimer>::iterator it = frameTimers.begin(); it != frameTimers.end(); ++it) {
        totalFrameTime += it->second.time;
    }

    struct compCharStar {
        bool operator()(const char *a, const char *b) const { return strcmp(a, b) < 0; }
    } sortObj;

    std::vector<const char *> sortMe;
    for (std::map<const char *, Timer>::iterator it = timers.begin(); it != timers.end(); ++it)
        sortMe.push_back(it->first);
    const int count = (int)sortMe.size();
    std::sort(sortMe.begin(), sortMe.end(), sortObj);

    for (int i = 0; i < count; ++i) {
        double time = 0.0;
        for (std::map<const char *, Timer>::iterator it = timers.begin(); it != timers.end(); ++it) {
            if (strcmp(it->first, sortMe[i]) == 0) {
                printer("%2i%% T%7.2fs ", round(it->second.time * 100.0 / totalTime), it->second.time * 0.001);
                time = it->second.time;
                break;
            }
        }
        for (std::map<const char *, FrameTimer>::iterator it = frameTimers.begin(); it != frameTimers.end(); ++it) {
            if (strcmp(it->first, sortMe[i]) == 0) {
                printer("A:%7.3fms L:%2i%% %7.3fms %s\n", time / it->second.count,
                        round(it->second.time * 100.0 / totalFrameTime), it->second.time, it->first);
                break;
            }
        }
    }
    printer("TOTAL CPU CHECKED TIME = %7.2fs  CPU LastFrame = %10.3fms\n", totalTime * 0.001, totalFrameTime);
}
