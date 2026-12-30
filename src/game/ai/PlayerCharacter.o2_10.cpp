// Functions of game/ai/PlayerCharacter in the original source (src: PDB 1.10.155).
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "TESForm.h"
#include "shared/BSISoundOutputModel.h"
#include "NiPointer.h"
#include "types/BGSSoundOutput.h"

// @f4 0x140ec58c0  game/ai/PlayerCharacter.cpp:5121
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

class NiNode;
class NiAVObject {
public:
    virtual ~NiAVObject();
    virtual void DeleteThis();
    virtual const void *GetRTTI() const;
    virtual void *IsFadeNode();
    virtual NiNode *IsNode();
    char objectData[0x120 - 8];
};


template <class T> struct NiTObjectArray {
    void *vtbl;
    T *m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
    unsigned short GetSize() const { return m_usSize; }
    T &GetAt(unsigned int i) { return m_pBase[i]; }
};

class NiNode : public NiAVObject {
public:
    NiTObjectArray<NiPointer<NiAVObject> > m_children;
};


namespace BGSAudio {
const BGSSoundOutput *QPlayer3rdOtherOutputModel();
}

class BSAudioManager {
public:
    void RegisterObjectOutputOverride(const NiAVObject *apObj, const BSISoundOutputModel *apAlternateOutput);
    void SetLocationOverride(const NiAVObject *apAVObj, const NiPoint3A &arLoc);
};
class BSAudio : public BSAudioManager {};

extern BSAudio &BSAudioManager_QInstance();  // BSAudioManager::QPlatformInstance
extern const BGSSoundOutput *BGSAudio_QPlayer1stVoiceOutputModel();
extern const BGSSoundOutput *BGSAudio_QPlayer1stOtherOutputModel();
extern const BGSSoundOutput *BGSAudio_QPlayer3rdVoiceOutputModel();

namespace {

inline NiAVObject *GetFirstChild(NiAVObject *apObj) {
    if (!apObj) return 0;
    NiNode* node = apObj->IsNode();
    if (!node || node->m_children.GetSize() <= 0) return 0;
    return node->m_children.GetAt(0);
}

// src: PC_PDB_2019 0x140ec58c0
void SetupPlayerAudioOverrides(NiAVObject *apFirst, NiAVObject *apThird, const NiPoint3 &arLoc) {
    const BGSSoundOutput *pFirstVoice = BGSAudio_QPlayer1stVoiceOutputModel();
    const BGSSoundOutput *pThirdVoice = BGSAudio_QPlayer1stOtherOutputModel();
    const BGSSoundOutput *pFirstOther = BGSAudio_QPlayer3rdVoiceOutputModel();
    const BGSSoundOutput *pThirdOther = BGSAudio::QPlayer3rdOtherOutputModel();
    if (!pFirstVoice)
        pFirstVoice = pThirdVoice;
    else if (!pThirdVoice)
        pThirdVoice = pFirstVoice;
    if (!pFirstOther)
        pFirstOther = pThirdOther;
    else if (!pThirdOther)
        pThirdOther = pFirstOther;

    NiAVObject *pFirstChild = GetFirstChild(apFirst);
    NiAVObject *pFirstHead = pFirstChild ? pFirstChild : apFirst;
    NiAVObject *pThirdChild = GetFirstChild(apThird);
    NiAVObject *pThirdHead = pThirdChild ? pThirdChild : apThird;

    if (pFirstVoice) {
        BSAudioManager_QInstance().RegisterObjectOutputOverride(pFirstHead, pFirstVoice);
        BSAudioManager_QInstance().RegisterObjectOutputOverride(apFirst, pThirdVoice);
    }
    if (pFirstOther) {
        BSAudioManager_QInstance().RegisterObjectOutputOverride(pThirdHead, pFirstOther);
        BSAudioManager_QInstance().RegisterObjectOutputOverride(apThird, pThirdOther);
    }
    BSAudioManager_QInstance().SetLocationOverride(pFirstHead, NiPoint3A(arLoc));
    BSAudioManager_QInstance().SetLocationOverride(apFirst, NiPoint3A(arLoc));
}

}  // namespace
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
