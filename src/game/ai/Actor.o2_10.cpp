// Functions of game/ai/Actor in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x140da9970  game/ai/Actor.cpp:24145
class TESForm
{
public:
    uint8_t pad0[0x1a];
    unsigned char cFormType;
    static TESForm* GetFormByNumericID(unsigned int auiID);
    class Actor* IsActor() { return cFormType == 0x41 ? (class Actor*)this : 0; }
};

template <class T, class C>
class NiTFlags
{
public:
    T m_uFlags;
    void SetBit(T auiMask, bool abVal)
    {
        if (abVal)
            m_uFlags |= auiMask;
        else
            m_uFlags &= ~auiMask;
    }
};

extern float fSubtitleSpeechDelay_uValue_str;

class Actor : public TESForm
{
public:
    uint8_t pad1b[0x2d0 - 0x1b];
    NiTFlags<unsigned int, Actor> m_uFlags;
    uint8_t pad2d4[0x38c - 0x2d4];
    float fVoiceTimer;
    uint8_t pad390[0x489 - 0x390];
    char cSoundCallBackSet;

    static void DialogueConversationCallBack(void* apContext, bool abSucceeded);
};

// src: PC_PDB_2019 0x140da9970
void Actor::DialogueConversationCallBack(void* apContext, bool abSucceeded)
{
    TESForm* pForm = TESForm::GetFormByNumericID((unsigned int)(uintptr_t)apContext);
    if (!pForm)
        return;
    Actor* pActor = pForm->IsActor();
    if (pActor)
    {
        if (abSucceeded)
            pActor->cSoundCallBackSet = 1;
        else
            pActor->fVoiceTimer = fSubtitleSpeechDelay_uValue_str;
        pActor->m_uFlags.SetBit(0x10000000, abSucceeded);
    }
}
