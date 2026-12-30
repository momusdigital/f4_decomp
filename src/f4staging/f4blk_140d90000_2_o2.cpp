// src/f4staging/f4blk_140d90000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSoundHandle.h"
#include "TESForm.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "NiPoint3.h"

// @f4 0x140d928f0
namespace f4m_140d928f0 {
class AIProcess;
class Actor;
class BGSScene;
class BGSSoundOutput;
class BSISoundOutputModel;
class BGSSoundDescriptorForm;
class DialogueItem;
class ExtraDataList;
class NiAVObject;
class TESTopic;
class TESTopicInfo;
class PlayerCamera;
class SubtitleManager;
class BSFixedStringCS : public BSFixedString {};
template<unsigned Bits, unsigned AgeBits> class BSUntypedPointerHandle { public: unsigned value; };
template<class T, class B> class BSPointerHandle : public B {
public:
    BSPointerHandle(const BSPointerHandle& other) { this->value = other.value; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > ObjectHandle;
class TESObjectREFR : public TESForm {
public:
    struct Methods {
        void* formAndReference[92];
        BGSScene* (*GetCurrentScene)(TESObjectREFR*);
        void* sceneAndDialogue[4];
        void (*SetDialogueWithPlayer)(TESObjectREFR*, bool);
        void* reference3D[42];
        NiAVObject* (*Get3D)(TESObjectREFR*);
    };
    const Methods& MethodsOf() { return **reinterpret_cast<const Methods* const*>(this); }
    ObjectHandle GetHandle();
    char referenceState[0xd0-sizeof(TESForm)];
    NiPoint3 position;
    char referenceData[0x100-0xdc];
    ExtraDataList* extraList;
};
class Actor : public TESObjectREFR {
public:
    char actorState[0x2d0-sizeof(TESObjectREFR)];
    unsigned m_uFlags;
    char processState[0x300-0x2d4];
    AIProcess* pCurrentProcess;
    char voiceState[0x38c-0x308];
    float fVoiceTimer, fVoiceLengthTotal;
    bool TestFlag(unsigned bit) const { return (m_uFlags >> bit) & 1; }
    void VoiceSoundFunctionEx(BSSoundHandle&, TESTopic*, Actor*, BGSSoundOutput*, bool, bool, bool);
    BSSoundHandle PlayASound(const BGSSoundDescriptorForm&, bool);
    static void SayToCallBack(void*, bool);
};
class TESTopicInfo : public TESForm {
public:
    TESTopic* pParentTopic;
    class TESGlobal* pResetGlobal;
    TESTopicInfo* pDataInfo;
    void* objConditions;
    unsigned short iInfoIndex;
    unsigned char ucSubtitlePriority;
    bool bSaidOnce;
    unsigned short infoFlags;
    bool HasFlag(unsigned bit) const { return (infoFlags >> bit) & 1; }
};
class DialogueResponse {
public:
    BSFixedStringCS cText;
    class BGSKeyword* pAnimFaceArchType;
    unsigned short uiPercent;
    BSFixedString strVoice;
    class TESIdleForm *pSpeakerIdle, *pListenIdle;
    BGSSoundDescriptorForm* pVoiceSound;
};
class DialogueItem {
public:
    struct Responses : BSTArrayHeapAllocator, BSTArrayBase {} lResponses;
    TESTopicInfo* pInfo;
    TESTopic* pTopic;
};
class BSISoundOutputModel { public: virtual ~BSISoundOutputModel(); };
class BGSSoundOutput : public TESForm, public BSISoundOutputModel {
public:
    char outputState[0x18];
    unsigned char outputFlags;
};
class BGSDefaultObjectManager : public TESForm { public: BGSSoundOutput* defaultObjects[194]; };
class BSAudioManager;
class BSAudio;
namespace BSResource { struct ID { unsigned file, extension, uiDir; ID(const char*); }; }
extern BSAudioManager& FUN_141ac9a70();
extern void FUN_14047f6b0(TESObjectREFR*, DialogueItem*, BGSSoundOutput*, bool);
extern BGSScene* FUN_140623250(TESTopicInfo*, int, ObjectHandle, bool);
extern PlayerCamera* DAT_1458ceb28;
extern SubtitleManager* DAT_1458d0ae0;
extern class DialogueItem * FUN_14061a200(TESTopic *self, class TESObjectREFR * apSpeaker, class TESObjectREFR * apTarget, class TESTopicInfo * apInfo, class TESTopic * apPreviousTopic, void * apConversationList);
extern void FUN_14047f6e0(TESObjectREFR *self, class TESTopic * apTopic);
extern class BGSSoundOutput * FUN_140622bf0(TESTopicInfo const *self);
extern class BGSSoundOutput * FUN_1400970d0(ExtraDataList *self);
extern bool FUN_140ca0ba0(DialogueItem *self);
extern class DialogueResponse * FUN_140ca0c20(DialogueItem const *self);
extern char const * FUN_141b41fe0(BSFixedString const *self);
extern class BGSDefaultObjectManager & FUN_14006b2a0();
extern char const * FUN_141b7cd40(char * apBuffer, unsigned int auiBufferSize, char const * apName, char const * apPrefix);
extern void FUN_141aca3d0(BSAudioManager *self, class BSSoundHandle & arHandle, void * arFile, unsigned int auiUsageFlags, unsigned char aucPriority, char const * apDebugString);
extern void FUN_141ac8360(BSSoundHandle *self, class BSISoundOutputModel const * apOutputModel);
extern bool FUN_141ac8680(BSSoundHandle *self, class NiPoint3 const & arPos);
extern void FUN_141ac8720(BSSoundHandle *self, class NiAVObject * apObj);
extern bool FUN_14124e7f0(PlayerCamera const *self, unsigned int auiState);
extern void FUN_140d6e790(class Actor const & arActor, class BSSoundHandle & arVoice, bool aFirstPerson);
extern void FUN_140c8c190(class TESObjectREFR & arSpeaker, class BSSoundHandle & arVoiceHandle, class BGSScene * apScene, class TESTopic * apTopic, class BGSSoundOutput const * apOutputModel);
extern bool FUN_141ac8040(BSSoundHandle *self);
extern void FUN_140e3cb40(AIProcess *self, int aeType, class BSSoundHandle const & aSound);
extern unsigned __int64 FUN_141ac8600(BSSoundHandle const *self);
extern void FUN_1412b2f70(SubtitleManager *self, class TESObjectREFR * apSpeaker, class BSFixedStringCS const & arSubtitleText, class TESTopicInfo * apTopicInfo, bool aSpokenToPlayer);
extern const char DAT_142c5fa3c[];
struct SoundPath {
    char buffer[260];
    const char* name;
    explicit SoundPath(const char* file) : name(FUN_141b7cd40(buffer, sizeof(buffer), file, DAT_142c5fa3c)) {}
};

// src: PC_PDB_2019 0x140d928f0
void Actor::VoiceSoundFunctionEx(BSSoundHandle& arOutHandle, TESTopic* apTopic, Actor* apTarget,
    BGSSoundOutput* apOutputModel, bool abNeverSubtitle, bool abForceCorrectDuration, bool abSayTo) {
    DialogueItem* item = FUN_14061a200(apTopic, this, apTarget, 0, 0, 0);
    MethodsOf().SetDialogueWithPlayer(this, false);
    FUN_14047f6e0(this, apTopic);
    if (!item) return;
    TESTopicInfo* info = item->pInfo;
    FUN_14047f6b0(this, item, apOutputModel, false);
    if (info) {
        FUN_140623250(info, 0, GetHandle(), false);
        if (!apOutputModel) {
            if (info->HasFlag(13) || (info->pDataInfo && info->pDataInfo->HasFlag(13)))
                apOutputModel = FUN_140622bf0(info);
            if (!apOutputModel) apOutputModel = FUN_1400970d0(extraList);
        }
    }
    FUN_140ca0ba0(item);
    DialogueResponse* response = FUN_140ca0c20(item);
    if (response) {
        if (response->pVoiceSound && TestFlag(7)) {
            PlayASound(*response->pVoiceSound, true);
            m_uFlags &= ~0x80u;
        } else if (TestFlag(7)) {
            if (FUN_141b41fe0(&response->strVoice)) {
                if (!apOutputModel) {
                    int index = MethodsOf().Get3D(this) ? 192 : 193;
                    apOutputModel = FUN_14006b2a0().defaultObjects[index];
                }
                SoundPath path(FUN_141b41fe0(&response->strVoice));
                BSResource::ID fileID(path.name);
                FUN_141aca3d0(&FUN_141ac9a70(), arOutHandle, &fileID, 16, 128, FUN_141b41fe0(&response->strVoice));
                FUN_141ac8360(&arOutHandle, apOutputModel);
                if (apOutputModel->outputFlags & 1) {
                    FUN_141ac8680(&arOutHandle, position);
                    FUN_141ac8720(&arOutHandle, MethodsOf().Get3D(this));
                }
                FUN_140d6e790(*this, arOutHandle, FUN_14124e7f0(DAT_1458ceb28, 0));
                TESTopic* topic = item->pTopic;
                FUN_140c8c190(*this, arOutHandle, MethodsOf().GetCurrentScene(this), topic, apOutputModel);
                FUN_141ac8040(&arOutHandle);
                m_uFlags &= ~0x100u;
                FUN_140e3cb40((&pCurrentProcess)[0], 0, arOutHandle);
                fVoiceLengthTotal = fVoiceTimer = static_cast<float>(FUN_141ac8600(&arOutHandle)) * 0.001f;
            } else if (info && abSayTo)
                SayToCallBack(reinterpret_cast<void*>(static_cast<size_t>(iFormID)), true);
        }
        if (!abNeverSubtitle)
            FUN_1412b2f70(DAT_1458d0ae0, this, response->cText, info, info && info->ucSubtitlePriority == 3);
    }
}
}   // namespace f4m_140d928f0
