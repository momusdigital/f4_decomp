// Functions of game/misc/TextureManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <windows.h>
#include "types/TextureUpdateStage.h"

// @f4 0x140d6a2a0  game/misc/TextureManager.cpp:1204
struct TextureUpdateTask {
    virtual bool Process();
};

extern BSSpinLock TextureUpdateInProgress;
extern bool TextureUpdateStage_bEnabledS;
extern bool TextureUpdateStage_bUseTextureUpgrade_uValue_str;
extern int TextureUpdateStage_Timer_uiUpdateCount;
extern bool TextureUpdateStage_Timer_bStopped;
extern int TextureUpdateStage_uiFrameS;
extern unsigned TextureUpdateStage_uiUpdateStageS;
extern int64_t TextureUpdateStage_Timer;
extern int64_t TextureUpdateStage_Timer_iTargetTime;
extern float BSPrecisionTimer_fFrequencyMS;
extern TextureUpdateTask* TextureUpdateStage_StageA[];
extern __declspec(thread) int etMemContextS;
int64_t BSPrecisionTimer_GetTimer();

struct ScopedThreadTag {
    int previous;
    explicit ScopedThreadTag(int tag) : previous(etMemContextS) { etMemContextS = tag; }
    ~ScopedThreadTag() { etMemContextS = previous; }
};


// src: PC_PDB_2019 0x140d6a2a0
void TextureUpdateStage::Update(float afTime)
{
    BSSpinLock& lock = TextureUpdateInProgress;
    uint32_t threadId = GetCurrentThreadId();
    if (lock.owningThread == threadId) {
        _InterlockedIncrement((long*)&lock.lockCount);
    } else {
        bool acquired = _InterlockedCompareExchange((long*)&lock.lockCount, 1, 0) == 0;
        if (!acquired) {
            return;
        }
        lock.owningThread = threadId;
        _mm_mfence();
    }
    if (TextureUpdateStage_bEnabledS && TextureUpdateStage_bUseTextureUpgrade_uValue_str) {
        TextureUpdateStage_Timer_uiUpdateCount = 0;
        ScopedThreadTag scopedTag(0x56);
        TextureUpdateStage_Timer_bStopped = false;
        TextureUpdateStage_Timer = BSPrecisionTimer_GetTimer();
        ++TextureUpdateStage_uiFrameS;
        TextureUpdateStage_Timer_iTargetTime = (int64_t)(BSPrecisionTimer_fFrequencyMS * afTime);
        while (!TextureUpdateStage_StageA[TextureUpdateStage_uiUpdateStageS]->Process()) {
        }
    }
    lock.Unlock();
}
