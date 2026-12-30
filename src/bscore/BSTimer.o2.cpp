// Functions of bscore/BSTimer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <random>
#include <string.h>
#include "MemoryManager.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <windows.h>
#include "types/BSTimer.h"

// @f4 0x141b13a80  bscore/BSTimer.cpp:125
extern uint64_t BSTimer_uiFrequency;

uint64_t BSTimer_GetHighPrecisionTime();


void BSTimer::Enable()
{
    if (uiDisableCounter != 0)
    {
        uiDisableCounter--;
        if (uiDisableCounter == 0)
        {
            uint64_t now = BSTimer_GetHighPrecisionTime();
            uint32_t ticks = (uint32_t)(((now - iHighPrecisionInitTime) * 1000) / BSTimer_uiFrequency);
            uiLastTime = (uint32_t)ticks - uiDisabledLastTime;
            uiFirstTime = ticks - uiDisabledFirstTime;
        }
    }
}

// @f4 0x141b13ad0  bscore/BSTimer.cpp:147
extern uint64_t BSTimer_uiFrequency;
uint64_t BSTimer_GetHighPrecisionTime();


void BSTimer::Disable()
{
    uint32_t count = uiDisableCounter;
    uiDisableCounter = count + 1;
    if (count == 0) {
        uint64_t now = BSTimer_GetHighPrecisionTime();
        uint64_t elapsed = (now - iHighPrecisionInitTime) * 1000 / BSTimer_uiFrequency;
        uint32_t ms = (uint32_t)elapsed;
        uiDisabledLastTime = (uint64_t)ms - uiLastTime;
        uiDisabledFirstTime = (uint64_t)ms - uiFirstTime;
    }
}

// @f4 0x142aecdb0  bscore/BSTimer.cpp:23
extern unsigned char appTimer[];
void BSTimer_Init(void* apData, int aiValue);

void init_appTimer()
{
	BSTimer_Init(appTimer, 0);
}
