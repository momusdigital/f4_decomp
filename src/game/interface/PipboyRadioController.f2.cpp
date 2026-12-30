// Functions of game/interface/PipboyRadioController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <float.h>
#include "BSFixedString.h"
#include "types/PipboyRadioController.h"

// @f4 0x140c3f2c0  game/interface/PipboyRadioController.cpp:33


struct RadioNode
{
    void* entries;
};

struct RadioEntry
{
    uint8_t pad00[0x40];
    void* graphHolder;
};

struct RadioHolderVtbl
{
    uint8_t pad00[0x508];
    RadioNode* (*getNode)(void* holder, bool flag);
};

struct RadioHolder
{
    RadioHolderVtbl** vtbl;
};

extern int S3_PipboyRadioController;
extern BSFixedString strRadioTuneVar;
extern uint8_t atexit_PipboyRadioController_SetRadioStation_strRadioTuneVar;
extern float real_3f800000;
extern float fRadioStaticBurstFreq_uValue_str;
extern RadioHolder* pPlayer_2;

extern "C" void BSFixedString_ctor_char(BSFixedString* str, const char* text);
extern "C" void atexit_atonexit(void* func);
extern "C" float RadioManager_QCurrentPlayerFreq();
extern "C" float BGSAudio_QPipboyRadioMaxFrequency();
extern "C" float BGSAudio_QPipboyRadioMinFrequency();
extern "C" void RadioManager_TunePlayerRadio(float freq, bool flag);
extern "C" bool IAnimationGraphManagerHolder_SetGraphVariable_float(void* holder, const BSFixedString& name, float value);
extern "C" int TESObjectREFR_GetPipboyObject(void* holder);
extern "C" void UIUtils_PlayPipboySound(const char* sound);

// src: PC_PDB_2019 0x140c3f2c0
void PipboyRadioController::SetRadioStation(float afStation, bool abTemporary)
{
    if ((S3_PipboyRadioController & 1) == 0)
    {
        S3_PipboyRadioController |= 1;
        BSFixedString_ctor_char(&strRadioTuneVar, "fRadioTune");
        atexit_atonexit(&atexit_PipboyRadioController_SetRadioStation_strRadioTuneVar);
    }

    float current = RadioManager_QCurrentPlayerFreq();
    float maxFreq = BGSAudio_QPipboyRadioMaxFrequency();
    float minFreq = BGSAudio_QPipboyRadioMinFrequency();

    float target = afStation;
    if (target > maxFreq)
        target = maxFreq;
    else if (target < minFreq)
        target = minFreq;

    if (current != target)
    {
        float currentPos = (BGSAudio_QPipboyRadioMaxFrequency() - current) / (BGSAudio_QPipboyRadioMaxFrequency() - BGSAudio_QPipboyRadioMinFrequency());
        float base = real_3f800000;
        currentPos = base - currentPos;

        float weight = (BGSAudio_QPipboyRadioMaxFrequency() - target) / (BGSAudio_QPipboyRadioMaxFrequency() - BGSAudio_QPipboyRadioMinFrequency());
        weight = base - weight;

        RadioManager_TunePlayerRadio(target, abTemporary);

        RadioHolder* holder = pPlayer_2;
        IAnimationGraphManagerHolder_SetGraphVariable_float((uint8_t*)holder + 0x48, strRadioTuneVar, weight);
        RadioNode* node = ((RadioHolderVtbl*)pPlayer_2->vtbl)->getNode(pPlayer_2, true);
        if (node->entries != 0)
        {
            RadioHolder* holder2 = pPlayer_2;
            RadioNode* node2 = ((RadioHolderVtbl*)holder2->vtbl)->getNode(holder2, true);
            uint8_t* entriesBase = (uint8_t*)node2->entries;
            int index = TESObjectREFR_GetPipboyObject(holder2);
            RadioEntry* entry = (RadioEntry*)(entriesBase + 0x10 + (int64_t)index * 0x58);
            if (entry != 0 && entry->graphHolder != 0)
                IAnimationGraphManagerHolder_SetGraphVariable_float(entry->graphHolder, strRadioTuneVar, weight);
        }

        float step = fRadioStaticBurstFreq_uValue_str;
        if (step != 0.0f)
        {
            float scale = base / step;
            if ((int)(scale * weight) != (int)(scale * currentPos))
                UIUtils_PlayPipboySound("UIPipBoyRadioStaticBurst");
        }
    }
}

// @f4 0x140c3f4b0  game/interface/PipboyRadioController.cpp:60
extern float fRadioStationChaseSpeed_uValue_str;
extern float real_3f800000;
extern float real_bf800000;

namespace RadioManager
{
    float QCurrentPlayerFreq();
}


// src: PC_PDB_2019 0x140c3f4b0
void PipboyRadioController::UpdateStationChase()
{
    if (fChaseStation != FLT_MAX)
    {
        float cur = RadioManager::QCurrentPlayerFreq();
        float diff = cur - fChaseStation;
        diff = diff < 0.0f ? -diff : diff;
        float threshold = fRadioStationChaseSpeed_uValue_str;
        if (diff <= threshold)
        {
            cur = fChaseStation;
            fChaseStation = FLT_MAX;
        }
        else
        {
            float scale = fChaseStation > cur ? real_3f800000 : real_bf800000;
            cur += scale * threshold;
        }
        SetRadioStation(cur, fChaseStation != FLT_MAX);
    }
}
