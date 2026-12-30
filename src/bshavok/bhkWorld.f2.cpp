// Functions of bshavok/bhkWorld in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>
#include "types/WindUpdateData.h"

// @f4 0x141d6ea00  bshavok/bhkWorld.cpp:1122
namespace ns_bhkWorld_SetDeltaTime {
extern unsigned long hkMonitorStream_m_instance;
extern const char str_Et[];

extern bool bhkWorld_bWorldUpdatedLastFrame;
extern float bhkWorld_fDeltaTimeS;
extern float bhkWorld_fStepTimeS;
extern float bhkWorld_fPreviousFrameRealStepTimeS;
extern float bhkWorld_fPhysicsUpdateRemainderS;
extern float bhkWorld_fPrevFramePhysicsUpdateReminderS;
extern float bhkWorld_fPhysicsUpdateTimeS;
extern unsigned int bhkWorld_uiNumPhysicsStepsS;
extern float bhkWorld_fInitialStepTimeSC;
extern float BSTimer_fGlobalTimeMultiplier;

struct hkMonitorStream {
    struct TimerCommand {
        const char *m_commandAndMonitor;
        unsigned int m_time0;
        __forceinline void setTime() { m_time0 = static_cast<unsigned int>(__rdtsc()); }
    };
    char *m_start;
    char *m_end;
    char *m_capacity;
    char *m_capacityMinus16;
    __forceinline char *getEnd() { return m_end; }
    __forceinline char *getCapacityMinus16() { return m_capacityMinus16; }
    __forceinline bool memoryAvailable() { return getEnd() < getCapacityMinus16(); }
    __forceinline void setEnd(char *ptr) { m_end = ptr; }
    __forceinline void timer(const char *name) {
        if (memoryAvailable()) {
            TimerCommand *h = reinterpret_cast<TimerCommand *>(getEnd());
            h->m_commandAndMonitor = name;
            h->setTime();
            setEnd(reinterpret_cast<char *>(h + 1));
        }
    }
    static __forceinline hkMonitorStream *getInstancePtr() {
        return static_cast<hkMonitorStream *>(TlsGetValue(hkMonitorStream_m_instance));
    }
};

struct hkTimeFunctionHelper {
    __forceinline hkTimeFunctionHelper(hkMonitorStream *ptr) : m_streamPtr(ptr) {}
    __forceinline ~hkTimeFunctionHelper() { m_streamPtr->timer(str_Et); }
    hkMonitorStream *m_streamPtr;
};

class bhkWorld {
public:
    static void SetDeltaTime(float afDeltaTime, bool abQuickSimulate, bool abSimulateEveryFrame);
};

// src: PC_PDB_2019 0x141d6ea00
void bhkWorld::SetDeltaTime(float afDeltaTime, bool abQuickSimulate, bool abSimulateEveryFrame) {
    hkMonitorStream *_timerStreamPtr1 = hkMonitorStream::getInstancePtr();
    _timerStreamPtr1->timer("TtbhkWorld::SetDeltaTime");
    hkTimeFunctionHelper _timerHelper1(_timerStreamPtr1);
    hkMonitorStream *_timerStreamPtr2 = hkMonitorStream::getInstancePtr();
    _timerStreamPtr2->timer("TtbhkWorld::SetDeltaTime");
    hkTimeFunctionHelper _timerHelper2(_timerStreamPtr2);
    float fRemainder = bhkWorld_fPhysicsUpdateRemainderS;
    float fTotal = fRemainder + afDeltaTime;
    bhkWorld_fPhysicsUpdateTimeS = fTotal;
    bhkWorld_fDeltaTimeS = afDeltaTime;
    float fStep;
    if (bhkWorld_fStepTimeS == 0.0f) {
        bhkWorld_fPreviousFrameRealStepTimeS = bhkWorld_fInitialStepTimeSC;
        fStep = bhkWorld_fPreviousFrameRealStepTimeS;
    } else if (bhkWorld_bWorldUpdatedLastFrame) {
        float fMult = BSTimer_fGlobalTimeMultiplier;
        float fBase = bhkWorld_fPreviousFrameRealStepTimeS;
        if (afDeltaTime > fMult * 0.035714287f || fRemainder > fBase) {
            fBase *= 1.05f;
        } else {
            float fDecrease = fBase * 0.05f * 0.1f;
            fBase -= fDecrease;
        }
        bhkWorld_bWorldUpdatedLastFrame = false;
        bhkWorld_fPreviousFrameRealStepTimeS = hkMath::clamp(fBase, 0.016666668f, 0.033333335f);
        fStep = bhkWorld_fPreviousFrameRealStepTimeS * fMult;
    } else {
        fStep = BSTimer_fGlobalTimeMultiplier * bhkWorld_fPreviousFrameRealStepTimeS;
    }
    bhkWorld_fStepTimeS = fStep;
    bhkWorld_fPrevFramePhysicsUpdateReminderS = fRemainder;
    bhkWorld_fPhysicsUpdateRemainderS = 0.0f;
    unsigned int uiSteps = static_cast<unsigned int>(fTotal / fStep);
    bhkWorld_uiNumPhysicsStepsS = (uiSteps < 6) ? uiSteps : 6;
}
}   // namespace ns_bhkWorld_SetDeltaTime

// @f4 0x141d728a0  bshavok/bhkWorld.cpp:1370
namespace ns_bhkWorld_UpdateGlobalWindValues {
// A four-float SIMD vector.  src: modding community (hkVector4)
class hkVector4 {
public:
    void set(float a, float b, float c, float d)
    {
        m_quad = _mm_setr_ps(a, b, c, d);
    }

    __m128 m_quad;
};


struct Unknown_Entry {
    uint64_t unk00;
    uint64_t unk08;
    hkVector4 unk10;
    float unk20;
    float unk24;
    float unk28;
};

extern WindUpdateData bhkWorld_CachedWindValues;
extern uint32_t bhkWorld_uiactionPoolSize;
extern Unknown_Entry** bhkWorld_WindActionPoolA;
extern float fHavokWindMultiplier_uValue_str;

class bhkWorld {
public:
    void bhkWorld_UpdateGlobalWindValues(const WindUpdateData* settings);
};

// Applies changed settings to every registered entry and remembers them.
void bhkWorld::bhkWorld_UpdateGlobalWindValues(const WindUpdateData* arUpdateData)
{
    if (bhkWorld_CachedWindValues.fWindDirectionX == arUpdateData->fWindDirectionX && bhkWorld_CachedWindValues.fWindDirectionY == arUpdateData->fWindDirectionY && bhkWorld_CachedWindValues.fWindMinSpeed == arUpdateData->fWindMinSpeed &&
        bhkWorld_CachedWindValues.fWindMaxSpeed == arUpdateData->fWindMaxSpeed && bhkWorld_CachedWindValues.fWindFrequency == arUpdateData->fWindFrequency) {
        return;
    }
    for (uint32_t i = 0; i < bhkWorld_uiactionPoolSize; ++i) {
        if (bhkWorld_WindActionPoolA[i]) {
            bhkWorld_WindActionPoolA[i]->unk10.set(arUpdateData->fWindDirectionX, arUpdateData->fWindDirectionY, 0.0f, 0.0f);
            bhkWorld_WindActionPoolA[i]->unk20 = fHavokWindMultiplier_uValue_str * arUpdateData->fWindMinSpeed;
            bhkWorld_WindActionPoolA[i]->unk24 = fHavokWindMultiplier_uValue_str * arUpdateData->fWindMaxSpeed;
            bhkWorld_WindActionPoolA[i]->unk28 = arUpdateData->fWindFrequency;
        }
    }
    bhkWorld_CachedWindValues.fWindDirectionX = arUpdateData->fWindDirectionX;
    bhkWorld_CachedWindValues.fWindDirectionY = arUpdateData->fWindDirectionY;
    bhkWorld_CachedWindValues.fWindMinSpeed = arUpdateData->fWindMinSpeed;
    bhkWorld_CachedWindValues.fWindMaxSpeed = arUpdateData->fWindMaxSpeed;
    bhkWorld_CachedWindValues.fWindFrequency = arUpdateData->fWindFrequency;
}
}   // namespace ns_bhkWorld_UpdateGlobalWindValues
