// hkStopwatch: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkBool.h"

class hkStopwatch
{
public:
    static unsigned __int64 getTicksPerSecond();
    static float secondsFromTicks(unsigned __int64);
    void start();
    void stop();
    void reset();
    float getElapsedSeconds() const;
    unsigned __int64 getElapsedTicks() const;
    static float divide64(unsigned __int64, unsigned __int64);

    unsigned __int64 m_ticks_at_start;   // 0x0
    unsigned __int64 m_ticks_total;   // 0x8
    unsigned __int64 m_ticks_at_split;   // 0x10
    unsigned __int64 m_split_total;   // 0x18
    hkBool m_running_flag;   // 0x20
    int m_num_timings;   // 0x24
    const char *m_name;   // 0x28

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static unsigned __int64 getTickCounter();
};   // 0x30
