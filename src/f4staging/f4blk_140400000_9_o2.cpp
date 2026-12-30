// src/f4staging/f4blk_140400000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSExtraData.h"
#include "BSFixedString.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x140409470
namespace f4m_140409470 {
// Always false (a trivial override).
bool FUN_140409470()
{
    return false;
}
}   // namespace f4m_140409470

// @f4 0x140409480
namespace f4m_140409480 {
struct NiObjectNET;
struct TESObjectREFR;

// Thread-local talking state.  // src: PDB 1.10.155
extern "C" __declspec(thread) TESObjectREFR* DAT_146a8c720;
extern "C" __declspec(thread) NiObjectNET* DAT_146a8c718;

extern "C" const float DAT_142c48d60;

struct NiControllerSequence;
struct NiControllerManager;
struct ExtraDataList;

// src: PDB 1.10.155
struct TESForm {
    char pad[0x1a];
    unsigned char cFormType;
};

// src: PDB 1.10.155
struct LOADED_REF_DATA {
    char pad[8];
    NiObjectNET* m_pObject;
};

// src: PDB 1.10.155
struct ExtraSayToTopicInfo {
    char pad[0x58];
    NiControllerSequence* pTalkingSequence;
};

// src: PDB 1.10.155
struct TESObjectREFR {
    char pad0[0xe0];
    TESForm* pObjectReference;
    char pad1[8];
    LOADED_REF_DATA* pLoadedData;
    char pad2[8];
    ExtraDataList* spExtraList;
};

// src: PDB 1.10.155
struct BSFixedString {
    char* m_pString;
};

// GetSayToTopicInfoExtraData  // src: PDB 1.10.155
extern "C" ExtraSayToTopicInfo* FUN_14008f5c0(const ExtraDataList* aList);
// NiControllerManager::GetNiControllerManager  // src: PDB 1.10.155
extern "C" NiControllerManager* FUN_141c0f840(NiObjectNET* aObject);
// NiControllerManager::GetSequenceByName  // src: PDB 1.10.155
extern "C" NiControllerSequence* FUN_14013ec10(NiControllerManager* aManager, const BSFixedString* aName);
// BSFixedString::BSFixedString  // src: PDB 1.10.155
extern "C" BSFixedString* FUN_141b41d40(BSFixedString* aString, const char* aText);
// BSFixedString::~BSFixedString  // src: PDB 1.10.155
extern "C" void FUN_141b41e60(BSFixedString* aString);
// NiControllerSequence::Activate  // src: PDB 1.10.155
extern "C" void FUN_141c15670(NiControllerSequence* aSequence, bool aFlags, bool aImmediate,
                              float aTime, float aEase, void* aPartner, bool aOverwrite);
// NiControllerSequence::Update  // src: PDB 1.10.155
extern "C" void FUN_141c14c80(NiControllerSequence* aSequence, float aTime, bool aImmediate);

// TESObjectREFR::TalkingSequenceStart  // src: PDB 1.10.155
void FUN_140409480(TESObjectREFR* aThis)
{
    NiObjectNET* pObject = nullptr;
    if (aThis == DAT_146a8c720) {
        pObject = DAT_146a8c718;
    } else {
        LOADED_REF_DATA* pLoadedData = aThis->pLoadedData;
        if (pLoadedData != nullptr)
            pObject = pLoadedData->m_pObject;
    }

    ExtraSayToTopicInfo* pSayTo = FUN_14008f5c0(aThis->spExtraList);
    if (pSayTo == nullptr)
        return;
    if (aThis->pObjectReference->cFormType != 28)
        return;
    if (pObject == nullptr)
        return;

    NiControllerManager* pManager = FUN_141c0f840(pObject);
    if (pManager == nullptr)
        return;

    BSFixedString name;
    pSayTo->pTalkingSequence = FUN_14013ec10(pManager, FUN_141b41d40(&name, "Talking"));
    FUN_141b41e60(&name);

    NiControllerSequence* pSequence = pSayTo->pTalkingSequence;
    if (pSequence == nullptr)
        return;

    const bool immediate = true;
    FUN_141c15670(pSequence, immediate, immediate, DAT_142c48d60, 0.0f, nullptr, false);
    FUN_141c14c80(pSayTo->pTalkingSequence, 0.0f, true);
}
}   // namespace f4m_140409480

// @f4 0x1404095a0
namespace f4m_1404095a0 {
// src: PC_PDB_2019 0x1404095a0
// TESObjectREFR::TalkingSequenceUpdate (Shared/TESForms/World/TESObjectREFR.cpp): drives the talking animation
// sequence of a speaking reference, from the lip-sync phonemes of the playing line when its lip file is loaded,
// otherwise by sweeping the sequence back and forth.

enum SEX
{
    SEX_MALE = 0,
    SEX_FEMALE = 1
};

class ExtraDataList;

// src: PC_PDB_2019 (BSSoundHandle, reduced)
class BSSoundHandle
{
public:
    unsigned int GetPlaybackPosition() const;

    unsigned int uiSoundID;     // 00
    bool bAssumeSuccess;        // 04
    int eState;                 // 08
};

// src: PC_PDB_2019 (NiControllerSequence, reduced)
class NiControllerSequence
{
public:
    void Update(float fTime, bool bUpdateInterpolators);

    char m_unk00[0x44];
    float m_fFrequency;         // 44
    float m_fBeginKeyTime;      // 48
    float m_fEndKeyTime;        // 4c
    float m_fLastTime;          // 50
    char m_unk54[0x14];
    int m_eState;               // 68
};

// src: PC_PDB_2019 (LipSynchAnim, reduced)
class LipSynchAnim
{
public:
    bool GetPhonemesForTime(float fTime, float* pPhonemes, unsigned int uiNumPhonemes, SEX eSex);

    void* pVTable;              // 00
    unsigned int uiNumPhonemes; // 08
};

// src: PC_PDB_2019 (BSResource entry holding a lip-sync animation, reduced)
struct LipSynchAnimEntry
{
    char m_unk00[0xc];
    volatile unsigned int uiCtrl;   // 0c
    char m_unk10[0x10];
    LipSynchAnim* pData;        // 20

    // Loaded or loaded-and-in-use: the animation can be read.
    bool IsLoaded() const
    {
        unsigned int uiState = uiCtrl & 0x70000000;
        return uiState == 0x30000000 || uiState == 0x40000000;
    }
};

// src: PC_PDB_2019 (ExtraSayToTopicInfo, reduced)
class ExtraSayToTopicInfo
{
public:
    char m_unk00[0x30];
    BSSoundHandle SoundHandle;              // 30
    char m_unk3c[0x1c];
    NiControllerSequence* pSequence;        // 58
    LipSynchAnimEntry* pLipEntry;           // 60
};

BSExtraData* GetSayToTopicInfoExtraData(const ExtraDataList* apList);

extern float DAT_145b5b6d0;         // seconds since the last frame
extern const float DAT_142c4b194;   // 0.001f, milliseconds to seconds
extern bool DAT_1436ea482;          // bdirectionUp

// src: PC_PDB_2019 (TESObjectREFR, reduced)
class TESObjectREFR
{
public:
    void TalkingSequenceUpdate();

    char m_unk00[0x100];
    ExtraDataList* spExtraList;     // 100
};

void TESObjectREFR::TalkingSequenceUpdate()
{
    ExtraDataList* pList = spExtraList;
    ExtraSayToTopicInfo* pSayTo = (ExtraSayToTopicInfo*)GetSayToTopicInfoExtraData(pList);
    if (pSayTo && pSayTo->pSequence && pSayTo->pSequence->m_eState != 0)
    {
        float fDelta = DAT_145b5b6d0;
        float fTime = 0.0f;
        float fLength = (pSayTo->pSequence->m_fEndKeyTime - pSayTo->pSequence->m_fBeginKeyTime) / pSayTo->pSequence->m_fFrequency;
        if (pSayTo->pLipEntry)
        {
            if (pSayTo->pLipEntry->IsLoaded())
            {
                LipSynchAnim* pLip = pSayTo->pLipEntry->pData;
                float fPosition = pSayTo->SoundHandle.GetPlaybackPosition() * DAT_142c4b194;
                unsigned int uiCount = pLip->uiNumPhonemes;
                if (fPosition >= 0.0f)
                {
                    float fphoneme[44];
                    pLip->GetPhonemesForTime(fPosition, fphoneme, uiCount, SEX_MALE);
                    for (unsigned int i = 0; i < uiCount; ++i)
                    {
                        if (fphoneme[i] > fTime)
                            fTime = fphoneme[i];
                    }
                    fTime *= fLength;
                }
            }
        }
        else
        {
            fTime = pSayTo->pSequence->m_fLastTime;
            if (DAT_1436ea482)
            {
                fTime += fDelta;
                if (fTime >= fLength)
                {
                    fTime = fLength;
                    DAT_1436ea482 = false;
                }
            }
            else
            {
                fTime -= fDelta;
                if (!(fTime >= 0.0f))
                {
                    fTime = 0.0f;
                    DAT_1436ea482 = true;
                }
            }
        }
        pSayTo->pSequence->Update(fTime, true);
    }
}
}   // namespace f4m_1404095a0

// @f4 0x1404097b0
namespace f4m_1404097b0 {
struct TESObjectREFR;
struct Object2;
struct Object3;
struct Object4;

struct TESObjectREFR
{
    uint8_t pad0[0xf0];
    Object3* pLoadedData; // +0xf0
    uint8_t padf8[0x8];
    void* m100; // +0x100
};

struct Object2
{
    uint8_t pad0[0x58];
    Object4* m58; // +0x58
};

struct Object3
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void* vf40(float, int);
};

struct StackObj20
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
    __int64 m10; // +0x10
    int m18; // +0x18
};

extern __declspec(thread) void* DAT_146a8c718;
extern __declspec(thread) void* DAT_146a8c720;
Object2* FUN_14008f5c0(void*);
void* FUN_141ba3c40(void*, void*);
void* FUN_141c14c80(void*, float, unsigned char);

void FUN_1404097b0(TESObjectREFR* apThis)
{
    StackObj20 tmp;
    Object2* result;
    void* result2;
    void* result3;
    void* result4;
    result = (Object2*)FUN_14008f5c0(apThis->m100);
    if (result != 0 && result->m58 != 0)
    {
        result2 = FUN_141c14c80(result->m58, 0.0f, 1);
        void* value3;
        if ((void*)apThis == (void*)DAT_146a8c720)
        {
            value3 = DAT_146a8c718;
        }
        else
        {
            if (apThis->pLoadedData == 0)
            {
                goto L_a2;
            }
            value3 = apThis->pLoadedData->m8;
        }
        if (value3 != 0)
        {
            tmp.m0 = 0;
            tmp.m8 = 0;
            tmp.m10 = 3;
            tmp.m18 = 0;
            result3 = FUN_141ba3c40(value3, &tmp);
        }
        L_a2: ;
        result4 = result->m58->vf40(0.0f, 0);
        result->m58 = 0;
    }
}
}   // namespace f4m_1404097b0

// @f4 0x140409880
namespace f4m_140409880 {
extern int DAT_1459d7578;
extern void* DAT_1459d7570;
void FUN_142936bcc(void (*)());
void FUN_142b6a250();

void* FUN_140409880()
{
    if ((DAT_1459d7578 & 1) == 0)
    {
        DAT_1459d7570 = 0;
        DAT_1459d7578 = DAT_1459d7578 | 1;
        FUN_142936bcc(FUN_142b6a250);
    }
    return &DAT_1459d7570;
}
}   // namespace f4m_140409880

// @f4 0x1404098c0
namespace f4m_1404098c0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual void vf140();
    virtual void vf141();
    virtual void vf142();
    virtual void vf143();
    virtual void vf144();
    virtual void vf145();
    virtual void vf146();
    virtual void vf147();
    virtual void vf148();
    virtual void vf149();
    virtual void vf150();
    virtual void vf151();
    virtual void vf152();
    virtual void vf153();
    virtual void vf154();
    virtual void vf155();
    virtual void vf156();
    virtual void vf157();
    virtual void vf158();
    virtual void vf159();
    virtual void vf160();
    virtual void vf161();
    virtual void vf162();
};


void FUN_1404098c0(Object* apArg1)
{
    apArg1->vf162();
}
}   // namespace f4m_1404098c0

// @f4 0x1404098d0
namespace f4m_1404098d0 {
// Does nothing (an empty override or callback).
void FUN_1404098d0()
{
}
}   // namespace f4m_1404098d0

// @f4 0x1404098e0
namespace f4m_1404098e0 {
class BGSBodyPartDefs
{
public:
    enum LIMB_ENUM { LIMB_NONE = -1 };
    enum CAUSE_OF_DEATH { COD_NONE = 0 };
};

class TESForm;
class TESObjectREFR;

class BGSObjectInstance
{
public:
    TESForm* pObject;           // 0x00
    void* spInstanceData;       // 0x08
};

class ExtraDismemberedLimbs
{
public:
    char pad00[0x38];
    TESForm* pDeathObject;                          // 0x38
    BGSBodyPartDefs::CAUSE_OF_DEATH eDeath;         // 0x40
    BGSBodyPartDefs::LIMB_ENUM eLastHitLimb;        // 0x44

    void Dismember(TESObjectREFR* apRef, BGSBodyPartDefs::LIMB_ENUM aeLimb, bool abExplodedLimb, const BSFixedString& arSeverRoot, float afOffset);
};

class ExtraDataList
{
public:
    ExtraDismemberedLimbs* AddDismembermentExtra();
};

class TESObjectREFR
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void SetChanged(uint32_t auiFlags);

    char pad08[0x100 - 8];
    ExtraDataList* spExtraList;     // 0x100

    void SetDismembered(BGSBodyPartDefs::LIMB_ENUM aeLimb, const BGSObjectInstance& arDeathObject, BGSBodyPartDefs::CAUSE_OF_DEATH aeDeath, BGSBodyPartDefs::LIMB_ENUM aeLastHitLimb, bool abExplodedLimb, const BSFixedString& arSeverRoot, float afOffset);
};

// src: PC_PDB_2019 0x1404098e0
void TESObjectREFR::SetDismembered(BGSBodyPartDefs::LIMB_ENUM aeLimb, const BGSObjectInstance& arDeathObject, BGSBodyPartDefs::CAUSE_OF_DEATH aeDeath, BGSBodyPartDefs::LIMB_ENUM aeLastHitLimb, bool abExplodedLimb, const BSFixedString& arSeverRoot, float afOffset)
{
    ExtraDataList* list = spExtraList;
    ExtraDismemberedLimbs* extra = list->AddDismembermentExtra();
    if (aeLimb != BGSBodyPartDefs::LIMB_NONE)
        extra->Dismember(this, aeLimb, abExplodedLimb, arSeverRoot, afOffset);
    extra->eDeath = aeDeath;
    extra->pDeathObject = arDeathObject.pObject;
    extra->eLastHitLimb = (aeLimb == BGSBodyPartDefs::LIMB_NONE) ? aeLastHitLimb : aeLimb;
    SetChanged(0x20000);
}
}   // namespace f4m_1404098e0

// @f4 0x140409990
namespace f4m_140409990 {
extern "C" void* FUN_1400971c0(const void* list);
extern "C" void FUN_1400b76a0(void* self, uint32_t a, uint8_t b);

extern "C" void FUN_140409990(void* self, uint32_t a, uint8_t b)
{
    void* data = FUN_1400971c0(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x100));
    if (data != nullptr) {
        FUN_1400b76a0(data, a, b);
    }
}
}   // namespace f4m_140409990

// @f4 0x1404099d0
namespace f4m_1404099d0 {
extern "C" void* FUN_1400971c0(const void* extraDataList);

struct ExtraData_1404099d0 {
    uint8_t unk00[0x18];
    uint16_t flags;
    uint8_t unk1a[0x16];
    uint32_t unk30;
};

extern "C" bool FUN_1404099d0(void* self, uint32_t index)
{
    ExtraData_1404099d0* data = static_cast<ExtraData_1404099d0*>(FUN_1400971c0(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x100)));
    if (data == nullptr) {
        return false;
    }
    if (index == 0x1A) {
        return data->unk30 != 0;
    }
    return (data->flags & (1U << index)) != 0;
}
}   // namespace f4m_1404099d0

// @f4 0x140409a20
namespace f4m_140409a20 {
class ExtraDataList;

BSExtraData* GetDismemberedLimbsExtraData(const ExtraDataList* list);

// src: RTTI
class ExtraDismemberedLimbs : public BSExtraData
{
public:
    uint16_t unk18;
    uint16_t limbs; // 0x1A, one bit per dismembered limb
};

struct Reference_140409a20
{
    void FUN_140409a20(int32_t limb);

    uint8_t        unk000[0x100];
    ExtraDataList* extraList; // 0x100
};

// Marks the limb as dismembered when the reference has dismemberment data.
void Reference_140409a20::FUN_140409a20(int32_t limb)
{
    ExtraDismemberedLimbs* data = static_cast<ExtraDismemberedLimbs*>(GetDismemberedLimbsExtraData(extraList));
    if (data && limb != -1)
    {
        data->limbs |= static_cast<uint16_t>(1 << limb);
    }
}
}   // namespace f4m_140409a20

// @f4 0x140409a60
namespace f4m_140409a60 {
struct Owner { char pad00[0x100]; void* extraData; };
struct LimbFlags { char pad00[0x1a]; uint16_t bits; char pad1c[0x14]; int32_t field30; };
extern "C" void* FUN_1400971c0(void* extraDataList);
bool FUN_140409a60(Owner* self, int32_t part)
{
    LimbFlags* data = (LimbFlags*)FUN_1400971c0(self->extraData);
    if (data == NULL)
        return false;

    if (part == 0x1a)
        return data->field30 != 0;

    return (data->bits & (1u << part)) != 0;
}
}   // namespace f4m_140409a60

// @f4 0x140409ab0
namespace f4m_140409ab0 {
uint64_t FUN_1400971c0(uint64_t);

uint32_t FUN_140409ab0(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x100);
    const uint64_t callResult1 = FUN_1400971c0(value1);
    if (!(callResult1 == 0)) {
        const uint32_t value3 = *reinterpret_cast<const uint32_t*>(callResult1 + 0x40);
        return value3;
    }
    return (static_cast<uint32_t>(callResult1) | 0xffffffffu);
}
}   // namespace f4m_140409ab0

// @f4 0x140409ae0
namespace f4m_140409ae0 {
class ExtraDataList;
class DismemberedLimbData;

BSExtraData* GetDismemberedLimbsExtraData(const ExtraDataList* list);

// The extra data this getter returns: its payload at +0x38.  src: reasoned name (registry getter)
struct ExtraDismemberedLimbs {
    char unknown000[0x38];
    DismemberedLimbData* limbs;
};

// A reference with its extra data list at +0x100.  src: reasoned name
struct ReferenceWithExtra {
    char unknown000[0x100];
    ExtraDataList* extraList;

    DismemberedLimbData* FUN_140409ae0();
};

DismemberedLimbData* ReferenceWithExtra::FUN_140409ae0()
{
    ExtraDismemberedLimbs* extra = (ExtraDismemberedLimbs*)GetDismemberedLimbsExtraData(extraList);
    if (extra)
        return extra->limbs;
    return 0;
}
}   // namespace f4m_140409ae0

// @f4 0x140409b10
namespace f4m_140409b10 {
uint64_t FUN_1400971c0(uint64_t);

uint32_t FUN_140409b10(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x100);
    const uint64_t callResult1 = FUN_1400971c0(value1);
    if (!(callResult1 == 0)) {
        const uint32_t value3 = *reinterpret_cast<const uint32_t*>(callResult1 + 0x44);
        return value3;
    }
    return (static_cast<uint32_t>(callResult1) | 0xffffffffu);
}
}   // namespace f4m_140409b10

// @f4 0x140409b40
namespace f4m_140409b40 {
// src: PC_PDB_2019 0x140409b40

struct TESObjectREFR;
struct BipedAnim;

extern unsigned int _tls_index;
extern __declspec(thread) TESObjectREFR* DAT_146a8c720;
extern __declspec(thread) BipedAnim* DAT_146a8c718;

class TESForm
{
public:
    virtual ~TESForm();
};

struct BipedAnim
{
    unsigned int refCount;
};

struct BipedHolder
{
    BipedAnim* ptr;
};

struct LoadedData
{
    uint8_t pad[8];
    BipedAnim* biped;
};

struct ObjectVTable
{
    void* pad[161];
    BipedHolder* (*slot161)(TESForm* self, bool value);
    BipedHolder* (*slot162)(TESForm* self);
};

struct BGSEquipIndex
{
    unsigned int value;
};

struct WeaponInstance
{
    uint8_t pad[8];
    TESForm* form;
};

struct TESObjectREFR : public TESForm
{
    uint8_t pad[0xe8];
    LoadedData* loadedData;
    uint8_t rest[0x180];

    void AttachWeapon(const WeaponInstance& weapon, BGSEquipIndex index);
};

extern "C" void FUN_140ebad30(void* player);
extern "C" void FUN_1401c0040(BipedAnim* biped, const WeaponInstance& weapon, BGSEquipIndex index);
extern "C" void FUN_1401bdc10(BipedAnim* biped);
extern "C" void FUN_141b0f2e0(void* buffer, void* ptr, bool flag);
extern "C" void FUN_141b0f450(void* buffer, void* fence);
extern "C" unsigned int DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980[];
extern "C" void* DAT_1459d6fd0;
extern "C" void* DAT_145aa4388;

void TESObjectREFR::AttachWeapon(const WeaponInstance& weapon, BGSEquipIndex index)
{
    TESObjectREFR* self = this;
    BipedAnim* biped = nullptr;
    if (self == DAT_146a8c720)
    {
        biped = DAT_146a8c718;
    }
    else
    {
        LoadedData* data = self->loadedData;
        if (!data)
            return;
        biped = data->biped;
    }
    if (!biped)
        return;

    BipedAnim* current = nullptr;
    if (self == DAT_1459d6fd0)
    {
        FUN_140ebad30(DAT_145aa4388);
        BipedHolder* holder = ((ObjectVTable*)*(void**)self)->slot161(self, true);
        BipedAnim* raw = holder->ptr;
        if (raw)
        {
            current = raw;
            _InterlockedIncrement((long*)&raw->refCount);
            FUN_1401c0040(raw, weapon, index);
        }
        BipedHolder* secondHolder = ((ObjectVTable*)*(void**)self)->slot161(self, false);
        BipedAnim* second = secondHolder->ptr;
        if (second != current)
        {
            BipedAnim* old = current;
            current = second;
            if (second)
                _InterlockedIncrement((long*)&second->refCount);
            if (old)
            {
                if (_InterlockedDecrement((long*)&old->refCount) == 0)
                {
                    FUN_1401bdc10(old);
                    if (DAT_1438cce00 != 2)
                        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
                    FUN_141b0f2e0(DAT_1438cc980, old, false);
                }
            }
        }
        biped = current;
    }
    else
    {
        BipedHolder* holder = ((ObjectVTable*)*(void**)self)->slot162(self);
        BipedAnim* first = holder->ptr;
        if (!first)
            return;
        _InterlockedIncrement((long*)&first->refCount);
        biped = first;
    }

    if (!biped)
        return;
    FUN_1401c0040(biped, weapon, index);
    if (_InterlockedDecrement((long*)&biped->refCount) == 0)
    {
        FUN_1401bdc10(biped);
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, biped, false);
    }
}
}   // namespace f4m_140409b40

// @f4 0x140409ce0
namespace f4m_140409ce0 {
// Does nothing (an empty override or callback).
void FUN_140409ce0()
{
}
}   // namespace f4m_140409ce0
