// Functions of shared/tesforms/character/TESTopicInfo in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x140623580  shared/tesforms/character/TESTopicInfo.cpp:1963
class TESTopicInfo;
class PlayerCharacter;

extern "C" PlayerCharacter* pPlayer_2;

class PlayerCharacter
{
public:
    void AddSayOnceTopicInfo(const TESTopicInfo* apInfo);
};

struct TESTopic
{
    uint8_t pad00[0x30];
    uint8_t flags;
};

class TESGlobal;
class TESTopicInfo
{
public:
    virtual ~TESTopicInfo();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void vf5();
    virtual void vf6();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void SetChangeFlag(uint32_t auiFlag);

    uint8_t pad08[0x18];
    TESTopic* pParentTopic;
    TESGlobal* pSharedInfo;
    uint8_t pad30[0x13];
    uint8_t cSaidOnce;
    union
    {
        uint16_t usFlags;
        struct
        {
            uint8_t ucFlagsLow;
            uint8_t ucFlagsHigh;
        };
    };
    uint16_t usResetHours;

    TESTopicInfo* GetParentInfoGroup() const;
    void SetChildInfoSaid(const TESTopicInfo& arChild);
    void SetAllSaidTrackingData();
};

// src: PC_PDB_2019 0x140623580
void TESTopicInfo::SetAllSaidTrackingData()
{
    if (pParentTopic->flags & 1) {
        usFlags |= 0x8000;
    }

    if ((static_cast<uint8_t>(usFlags >> 4) & 1) == 0) {
        cSaidOnce = 1;
        SetChangeFlag(0x80000000);
    }

    if (static_cast<float>(usResetHours) * (1.0f / 65535.0f) != 0.0f || pSharedInfo != 0) {
        pPlayer_2->AddSayOnceTopicInfo(this);
    }

    TESTopicInfo* pParent = GetParentInfoGroup();
    if (pParent) {
        if ((static_cast<uint8_t>(~(pParent->usFlags >> 11)) & 1) != 0) {
            pParent->SetChildInfoSaid(*this);
        }
        if ((pParent->ucFlagsHigh & 1) != 0) {
            pParent->SetAllSaidTrackingData();
        }
    }
}
