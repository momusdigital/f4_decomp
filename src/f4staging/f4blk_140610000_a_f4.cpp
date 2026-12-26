// src/f4staging/f4blk_140610000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESObjectREFR.h"
#include "BSFixedString.h"
#include "BSSimpleList.h"
#include "BSTArray.h"

// @f4 0x14061a310
namespace f4m_14061a310 {
struct MemoryManager;
class TESQuest;
class TESTopicInfo;
class TESTopic;
class Actor;
struct TESNPC;
struct BGSVoiceType;

struct BSFixedStringCS {
    const char* data;
};

struct DialogueResponse {
    BSFixedStringCS text;
    char responseData[0x18 - sizeof(BSFixedStringCS)];
    BSFixedString voiceFile;
    char tailData[0x39 - 0x20];
    bool isPlayerAddress;
    char endPad[0x40 - 0x3a];
};

class DialogueItem {
public:
    DialogueItem(TESQuest* apQuest, TESTopic* apTopic, TESTopicInfo* apInfo, TESObjectREFR* apSpeaker);
    ~DialogueItem();
    const DialogueItem& operator=(DialogueItem&& arOther);

    DialogueResponse** responsesData;
    uint32_t responsesCapacity;
    uint32_t responsesSize;
    uint32_t responsesPad;
    TESTopicInfo* pInfo;
    TESTopic* pTopic;
    TESQuest* pQuest;
    TESObjectREFR* pSpeaker;
    unsigned int CurrentResponse;
    bool bEndResponse;
    bool bCanSkip;
    bool bSubtitle;
};

class TESTopicInfo {
public:
    char formData[0x44];
    union {
        uint16_t topicInfoFlags;
        struct {
            uint8_t flagsLow;
            uint8_t flagsHigh;
        };
    };
    char tailData[0x50 - 0x46];
};

class TESTopic {
public:
    char formAndNameData[0x40];
    TESQuest* pOwnerQuest;
    char topicTail[0x78 - 0x48];

    TESTopicInfo* FUN_14061a820(bool&, TESObjectREFR*, TESObjectREFR*, bool, TESTopic*, BSSimpleList<DialogueItem*>*, TESTopicInfo*) const;

    // src: PC_PDB_2019 0x14061a310
    bool InitDialogueItem(
        DialogueItem& arOutItem,
        TESObjectREFR* apSpeaker,
        TESObjectREFR* apTarget,
        TESTopicInfo* apInfo,
        TESTopic* apPreviousTopic,
        BSSimpleList<DialogueItem*>* apConversationList);
};

struct TESFullName {
    virtual ~TESFullName();
    virtual void VFunc1();
    virtual void VFunc2();
    virtual void VFunc3();
    virtual void VFunc4();
    virtual void VFunc5();
    virtual void VFunc6();
    virtual void VFunc7();
    virtual const char* GetFullName();
};

struct TESNPC {
    char npcHeader[0x120];
    TESFullName fullName;
};

struct BGSVoiceType {
    void** vtable;
    const char* GetFormEditorID() {
        typedef const char* (*GetEditorIDFn)(BGSVoiceType*);
        return reinterpret_cast<GetEditorIDFn>(vtable[0x1d0 / 8])(this);
    }
};

extern __declspec(thread) int32_t DAT_146a8c9c0;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern Actor* DAT_145aa4388;
extern bool DAT_143717828;
extern const char* DAT_1437161c0;
extern const char* DAT_143717868;
extern const char* DAT_143717898;
extern const char* DAT_143717880;
extern const char* DAT_1437178b0;

extern void FUN_14061e3b0(DialogueItem*, DialogueResponse*);
extern DialogueResponse* FUN_140ca1ba0(void*);
extern void* FUN_1400030d0(size_t);
extern void FUN_141b0f450(MemoryManager*, int32_t*);
extern void* FUN_141b0efd0(MemoryManager*, size_t, uint32_t, bool);
extern int FUN_1400431d0(char*, size_t, const char*, ...);
extern BGSVoiceType* FUN_1403ee420(const TESObjectREFR*);
extern TESNPC* FUN_140da4320(const Actor*);
extern int FUN_140d74610(const Actor*);
extern bool FUN_140623d60(const BSFixedString&, BSFixedStringCS&, BSFixedString&);
extern BSFixedString* FUN_141b41ca0(BSFixedString*);
extern BSFixedString* FUN_141b41d40(BSFixedString*, const char*);
extern void FUN_141b41e60(BSFixedString*);
extern BSFixedString& FUN_141b41e70(BSFixedString*, const char*);
extern BSFixedString& FUN_141b41ed0(BSFixedString*, const BSFixedString&);
extern const char* FUN_141b41fe0(const BSFixedString*);
extern unsigned int FUN_141b42170(const BSFixedString*);
extern BSFixedStringCS* FUN_141b426a0(BSFixedStringCS*);
extern BSFixedStringCS* FUN_141b42770(BSFixedStringCS*, const BSFixedStringCS&);
extern void FUN_141b427e0(BSFixedStringCS*);
extern BSFixedStringCS& FUN_141b427f0(BSFixedStringCS*, const char*);
extern BSFixedStringCS& FUN_141b42850(BSFixedStringCS*, const BSFixedStringCS&);
extern const char* FUN_141b42900(const BSFixedStringCS*);

struct AllocationContextScope {
    int32_t previous;

    AllocationContextScope(int32_t context) {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }

    ~AllocationContextScope() {
        DAT_146a8c9c0 = previous;
    }
};

static inline void* AllocateDialogueMemory(size_t size) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

static inline void SetResponseText(DialogueResponse* apResponse, const BSFixedStringCS& arText) {
    BSFixedStringCS tempText;
    FUN_141b42850(&apResponse->text, *FUN_141b42770(&tempText, arText));
    FUN_141b427e0(&tempText);
}

bool TESTopic::InitDialogueItem(
    DialogueItem& arOutItem,
    TESObjectREFR* apSpeaker,
    TESObjectREFR* apTarget,
    TESTopicInfo* apInfo,
    TESTopic* apPreviousTopic,
    BSSimpleList<DialogueItem*>* apConversationList) {
    AllocationContextScope scope(0x6c);

    bool bResult = false;
    if (!apInfo) {
        bool bscratch = false;
        apInfo = FUN_14061a820(bscratch, apSpeaker, apTarget, true, apPreviousTopic, apConversationList, 0);
    }
    if (apInfo) {
        arOutItem = DialogueItem(pOwnerQuest, this, apInfo, apSpeaker);

    if ((static_cast<uint8_t>(apInfo->topicInfoFlags >> 14) & 1) != 0) {
        arOutItem.bCanSkip = true;
    }

    if ((apInfo->flagsHigh & 1) != 0) {
        BSFixedStringCS outdisplayname;
        FUN_141b426a0(&outdisplayname);
        BSFixedString outvoicefilename;
        FUN_141b41ca0(&outvoicefilename);

        bool bAddPrefix;
        {
            BSFixedString nameStr;
            bAddPrefix = FUN_140623d60(
                *FUN_141b41d40(&nameStr, FUN_140da4320(DAT_145aa4388)->fullName.GetFullName()),
                outdisplayname,
                outvoicefilename);
            FUN_141b41e60(&nameStr);
        }

        if (FUN_141b42170(&outvoicefilename) != 0) {
            char voicePath[260];
            if (DAT_143717828) {
                BGSVoiceType* voiceType = FUN_1403ee420(apSpeaker);
                const char* ext = DAT_1437161c0;
                const char* voiceFile = FUN_141b41fe0(&outvoicefilename);
                FUN_1400431d0(
                    voicePath,
                    260,
                    "Data\\Sound\\Voice\\Fallout4.esm\\%s\\%s.%s",
                    voiceType->GetFormEditorID(),
                    voiceFile,
                    ext);
            } else {
                BGSVoiceType* voiceType = FUN_1403ee420(apSpeaker);
                const char* ext = DAT_1437161c0;
                Actor* player = DAT_145aa4388;
                const char* voiceFile = FUN_141b41fe0(&outvoicefilename);
                const char* sexTag = FUN_140d74610(player) == 0 ? "M" : "F";
                FUN_1400431d0(
                    voicePath,
                    260,
                    "Data\\Sound\\Voice\\Fallout4.esm\\%s\\%s_%s.%s",
                    voiceType->GetFormEditorID(),
                    voiceFile,
                    sexTag,
                    ext);
            }
            FUN_141b41e70(&outvoicefilename, voicePath);
        }

        if (bAddPrefix) {
            char displayPath[260];
            const char* title = FUN_140d74610(DAT_145aa4388) == 0 ? DAT_143717868 : DAT_143717898;
            FUN_1400431d0(displayPath, 260, "%s %s", title, FUN_141b42900(&outdisplayname));
            FUN_141b427f0(&outdisplayname, displayPath);
        }

        void* mem = AllocateDialogueMemory(sizeof(DialogueResponse));
        DialogueResponse* response = mem ? FUN_140ca1ba0(mem) : 0;
        SetResponseText(response, outdisplayname);
        FUN_141b41ed0(&response->voiceFile, outvoicefilename);
        response->isPlayerAddress = true;
        FUN_14061e3b0(&arOutItem, response);

        if (bAddPrefix && DAT_143717828) {
            if (FUN_140d74610(DAT_145aa4388) == 0) {
                FUN_141b41e70(&outvoicefilename, DAT_143717880);
            } else {
                FUN_141b41e70(&outvoicefilename, DAT_1437178b0);
            }
            if (FUN_141b42170(&outvoicefilename) != 0) {
                char titlePath[260];
                BGSVoiceType* voiceType = FUN_1403ee420(apSpeaker);
                const char* ext = DAT_1437161c0;
                const char* voiceFile = FUN_141b41fe0(&outvoicefilename);
                FUN_1400431d0(
                    titlePath,
                    260,
                    "Data\\Sound\\Voice\\Fallout4.esm\\%s\\%s.%s",
                    voiceType->GetFormEditorID(),
                    voiceFile,
                    ext);
                FUN_141b41e70(&outvoicefilename, titlePath);
            }

            void* mem2 = FUN_1400030d0(sizeof(DialogueResponse));
            DialogueResponse* response2 = mem2 ? FUN_140ca1ba0(mem2) : 0;
            SetResponseText(response2, outdisplayname);
            FUN_141b41ed0(&response2->voiceFile, outvoicefilename);
            response2->isPlayerAddress = true;
            FUN_14061e3b0(&arOutItem, response2);
        }

        FUN_141b41e60(&outvoicefilename);
        FUN_141b427e0(&outdisplayname);
    }

        bResult = true;
    }
    return bResult;
}
}   // namespace f4m_14061a310

// @f4 0x14061a940
namespace f4m_14061a940 {
// src: PC_PDB_2019 0x14061a940

extern "C" __declspec(thread) int DAT_146a8c9c0;

struct MemoryContextScope
{
    MemoryContextScope(int aiContext) : iOld(DAT_146a8c9c0) { DAT_146a8c9c0 = aiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = iOld; }
    int iOld;
};

class TESTopicInfo;
class TESObjectREFR;
class TESCondition;
struct ConditionCheckParams;

class TESForm
{
public:
    virtual ~TESForm();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk3A();
    virtual void Unk3B();
    virtual void Unk3C();
    virtual void Unk3D();
    virtual void Unk3E();
    virtual void Unk3F();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk4A();
    virtual void Unk4B();
    virtual TESCondition* GetConditions() const;   // +0x260
    char pad08[0x10 - 0x08];
    unsigned int iFormFlags;   // +0x10
};

struct ConditionCheckParams
{
    ConditionCheckParams(TESObjectREFR* apActionRef, TESObjectREFR* apTargetRef, const TESForm* apQuest);
    char pad00[0x70];
};

class TESCondition
{
public:
    bool IsTrue(ConditionCheckParams& arParams) const;
};

class TESQuest : public TESForm
{
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

extern "C" TESObjectREFR* DAT_1459d6fd0;

class TESTopic : public TESForm
{
public:
    class InfoTree;

    bool GetAllMatchingInfos(BSTArray<TESTopicInfo*, BSTArrayHeapAllocator>* apAddToArray, bool& abDispositionFailure, TESObjectREFR* apSpeaker, TESObjectREFR* apTarget, bool abIsConversation, TESTopic* apPreviousTopic) const;

private:
    bool GetAllMatchingInfosHelper(BSTArray<TESTopicInfo*, BSTArrayHeapAllocator>* apAddToArray, bool& abDispositionFailure, TESObjectREFR* apSpeaker, TESObjectREFR* apTarget, bool abIsConversation, TESTopic* apPreviousTopic, TESTopicInfo* apStartInfo) const;

public:
    char pad18[0x40 - 0x18];
    TESQuest* pOwnerQuest;     // +0x40
    char pad48[0x58 - 0x48];
    InfoTree* pInfoTree;       // +0x58
};

bool TESTopic::GetAllMatchingInfos(BSTArray<TESTopicInfo*, BSTArrayHeapAllocator>* apAddToArray, bool& abDispositionFailure, TESObjectREFR* apSpeaker, TESObjectREFR* apTarget, bool abIsConversation, TESTopic* apPreviousTopic) const
{
    MemoryContextScope kContext(0x6c);
    abDispositionFailure = false;
    bool bResult = false;
    if (!static_cast<bool>((iFormFlags >> 5) & 1) && pInfoTree) {
        const TESQuest* pQuest = pOwnerQuest;
        ConditionCheckParams kParams(apSpeaker, apTarget, pQuest);
        if (apSpeaker == DAT_1459d6fd0 || pQuest->GetConditions()->IsTrue(kParams))
            bResult = GetAllMatchingInfosHelper(apAddToArray, abDispositionFailure, apSpeaker, apTarget, abIsConversation, apPreviousTopic, 0);
    }
    return bResult;
}
}   // namespace f4m_14061a940

// @f4 0x14061abf0
namespace f4m_14061abf0 {
// src: Bethesda's BSFixedString (constructor and destructor are imports)
class BSFixedString
{
public:
    BSFixedString(const char* text);
    ~BSFixedString();
    void* data;
};

void FUN_141b41ed0(BSFixedString* target, const BSFixedString& value); // assign

struct Object_14061abf0
{
    bool FUN_14061abf0(const char* name);

    uint8_t       unk00[0x70];
    BSFixedString name; // 0x70
};

// Sets the name; true when it was already that name.
bool Object_14061abf0::FUN_14061abf0(const char* text)
{
    BSFixedString value(text);
    bool same = name.data == value.data;
    FUN_141b41ed0(&name, value);
    return same;
}
}   // namespace f4m_14061abf0

// @f4 0x14061ad70
namespace f4m_14061ad70 {
class BSString;
class MemoryManager;
class TESTopic;
int FormatBSString(BSString *, char const *, ...);
class MemoryManager {
    friend class TESTopic;
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
    void Deallocate(void *, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};
class TESTopic {
public:
    static void InitSDM();
};

extern uint8_t DAT_142c4a918;
extern uint8_t DAT_1437163b0;
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern uint8_t * DAT_1458e1030;
extern __declspec(thread) uint32_t DAT_146a8c9c0;
uint64_t FUN_14001f480(uint8_t *);

uint64_t FUN_141b41d40(uint8_t *, char *);

struct Ent { uint64_t prefix; int32_t idx; int32_t pad; uint64_t pad2; uint8_t *obj; uint64_t fs; };
extern Ent DAT_143716430[125];

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};

// src: PC_PDB_2019 0x14061ad70
void TESTopic::InitSDM()
{
    uint64_t *table = (uint64_t *)&DAT_1437163b0;
    MemoryContextScope ctx0(0x62);
    Ent *e = DAT_143716430;
    uint8_t *obj;
    int n = 0;
    do {
        uint64_t prefix = e->prefix;
        int64_t idx = e->idx;
        struct { char *f0; uint32_t f1; } s;
        s.f0 = 0;
        s.f1 = 0;
        FormatBSString((BSString *)((uint8_t *)&s.f0), (char const *)("sTopicSubtypeText%s%s"), table[idx * 2], prefix);
        if (DAT_1438cce00 != 2) {
            MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
        }
        uint8_t *self = ((uint8_t *)(((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Allocate(8, 0, false)));
        char *str = s.f0;
        e->fs = self ? FUN_141b41d40(self,str ? str : (char *)"") : 0;
        if (DAT_1438cce00 != 2) {
            MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
        }
        obj = ((uint8_t *)(((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Allocate(0x18, 0, false)));
        if (obj != 0) {
            char *q = ((char *)(((BSFixedString *)((uint8_t *)e->fs))->QString()));
            uint64_t pf = e->prefix;
            *(uint8_t ***)obj = (uint8_t **)&DAT_142c4a918;
            *(uint64_t *)(obj + 8) = pf;
            *(char **)(obj + 0x10) = q;
            MemoryContextScope ctx1(99);
            uint8_t *coll = DAT_1458e1030;
            if (coll == 0) {
                if (DAT_1438cce00 != 2) {
                    MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
                }
                uint8_t *mem = ((uint8_t *)(((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Allocate(0x138, 0, false)));
                DAT_1458e1030 = mem ? (uint8_t *)FUN_14001f480(mem) : 0;
                coll = DAT_1458e1030;
            }
            (*(void (**)(uint8_t *, uint8_t *))(*(int64_t *)coll + 8))(coll,obj);
        } else {
            obj = 0;
        }
        e->obj = obj;
        if (str != 0) {
            if (DAT_1438cce00 != 2) {
                MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
            }
            ((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Deallocate((void *)((uint8_t *)str), false);
            s.f0 = 0;
        }
        ++e;
        ++n;
    } while (n != 0x7d);
}
}   // namespace f4m_14061ad70
