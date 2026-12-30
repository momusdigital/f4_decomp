#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include <intrin.h>
#include "shared/BGSEquipIndex.h"
#include "BSHandleRefObject.h"


class TESForm;
class TESObjectWEAP;

class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    volatile long uiRefCount;  // +08
};

class BGSObjectInstance
{
public:
    BGSObjectInstance(const BGSObjectInstance& arOther);
    ~BGSObjectInstance()
    {
        TBO_InstanceData* data = spInstanceData;
        if (data) {
            if (_InterlockedDecrement(&data->uiRefCount) == 0)
                delete data;
        }
    }

    TESForm* pObject;
    TBO_InstanceData* spInstanceData;   // a BSTSmartPointer in the game; its release is written out in the destructor
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
};



template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};



class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
namespace BGSInventoryListEvent { class Event; }

class TESForm
{
public:
    virtual ~TESForm();
    uint64_t uiUnknown08;  // meaning unknown
    uint64_t uiUnknown10;  // meaning unknown
    uint64_t uiUnknown18;  // meaning unknown
};

// Only the bases up to ActorValueOwner (+58) are declared.
class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner
{
};

class Actor : public TESObjectREFR
{
public:
    BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex aEquipIndex) const;
    BGSObjectInstanceT<TESObjectWEAP> GetUnarmedWeapon() const;
};

extern BGSEquipIndex BGSEquipIndex_DEFAULT;
class PlayerCharacter : public Actor
{
public:
    // Partial layout: the Actor and PlayerCharacter members before +D48 are placeholders (meaning unknown).
    uint64_t uiUnknown60, uiUnknown68, uiUnknown70, uiUnknown78, uiUnknown80, uiUnknown88;
    uint64_t uiUnknown90, uiUnknown98, uiUnknownA0, uiUnknownA8, uiUnknownB0, uiUnknownB8;
    uint64_t uiUnknownC0, uiUnknownC8, uiUnknownD0, uiUnknownD8, uiUnknownE0, uiUnknownE8;
    uint64_t uiUnknownF0, uiUnknownF8, uiUnknown100, uiUnknown108, uiUnknown110, uiUnknown118;
    uint64_t uiUnknown120, uiUnknown128, uiUnknown130, uiUnknown138, uiUnknown140, uiUnknown148;
    uint64_t uiUnknown150, uiUnknown158, uiUnknown160, uiUnknown168, uiUnknown170, uiUnknown178;
    uint64_t uiUnknown180, uiUnknown188, uiUnknown190, uiUnknown198, uiUnknown1A0, uiUnknown1A8;
    uint64_t uiUnknown1B0, uiUnknown1B8, uiUnknown1C0, uiUnknown1C8, uiUnknown1D0, uiUnknown1D8;
    uint64_t uiUnknown1E0, uiUnknown1E8, uiUnknown1F0, uiUnknown1F8, uiUnknown200, uiUnknown208;
    uint64_t uiUnknown210, uiUnknown218, uiUnknown220, uiUnknown228, uiUnknown230, uiUnknown238;
    uint64_t uiUnknown240, uiUnknown248, uiUnknown250, uiUnknown258, uiUnknown260, uiUnknown268;
    uint64_t uiUnknown270, uiUnknown278, uiUnknown280, uiUnknown288, uiUnknown290, uiUnknown298;
    uint64_t uiUnknown2A0, uiUnknown2A8, uiUnknown2B0, uiUnknown2B8, uiUnknown2C0, uiUnknown2C8;
    uint64_t uiUnknown2D0, uiUnknown2D8, uiUnknown2E0, uiUnknown2E8, uiUnknown2F0, uiUnknown2F8;
    uint64_t uiUnknown300, uiUnknown308, uiUnknown310, uiUnknown318, uiUnknown320, uiUnknown328;
    uint64_t uiUnknown330, uiUnknown338, uiUnknown340, uiUnknown348, uiUnknown350, uiUnknown358;
    uint64_t uiUnknown360, uiUnknown368, uiUnknown370, uiUnknown378, uiUnknown380, uiUnknown388;
    uint64_t uiUnknown390, uiUnknown398, uiUnknown3A0, uiUnknown3A8, uiUnknown3B0, uiUnknown3B8;
    uint64_t uiUnknown3C0, uiUnknown3C8, uiUnknown3D0, uiUnknown3D8, uiUnknown3E0, uiUnknown3E8;
    uint64_t uiUnknown3F0, uiUnknown3F8, uiUnknown400, uiUnknown408, uiUnknown410, uiUnknown418;
    uint64_t uiUnknown420, uiUnknown428, uiUnknown430, uiUnknown438, uiUnknown440, uiUnknown448;
    uint64_t uiUnknown450, uiUnknown458, uiUnknown460, uiUnknown468, uiUnknown470, uiUnknown478;
    uint64_t uiUnknown480, uiUnknown488, uiUnknown490, uiUnknown498, uiUnknown4A0, uiUnknown4A8;
    uint64_t uiUnknown4B0, uiUnknown4B8, uiUnknown4C0, uiUnknown4C8, uiUnknown4D0, uiUnknown4D8;
    uint64_t uiUnknown4E0, uiUnknown4E8, uiUnknown4F0, uiUnknown4F8, uiUnknown500, uiUnknown508;
    uint64_t uiUnknown510, uiUnknown518, uiUnknown520, uiUnknown528, uiUnknown530, uiUnknown538;
    uint64_t uiUnknown540, uiUnknown548, uiUnknown550, uiUnknown558, uiUnknown560, uiUnknown568;
    uint64_t uiUnknown570, uiUnknown578, uiUnknown580, uiUnknown588, uiUnknown590, uiUnknown598;
    uint64_t uiUnknown5A0, uiUnknown5A8, uiUnknown5B0, uiUnknown5B8, uiUnknown5C0, uiUnknown5C8;
    uint64_t uiUnknown5D0, uiUnknown5D8, uiUnknown5E0, uiUnknown5E8, uiUnknown5F0, uiUnknown5F8;
    uint64_t uiUnknown600, uiUnknown608, uiUnknown610, uiUnknown618, uiUnknown620, uiUnknown628;
    uint64_t uiUnknown630, uiUnknown638, uiUnknown640, uiUnknown648, uiUnknown650, uiUnknown658;
    uint64_t uiUnknown660, uiUnknown668, uiUnknown670, uiUnknown678, uiUnknown680, uiUnknown688;
    uint64_t uiUnknown690, uiUnknown698, uiUnknown6A0, uiUnknown6A8, uiUnknown6B0, uiUnknown6B8;
    uint64_t uiUnknown6C0, uiUnknown6C8, uiUnknown6D0, uiUnknown6D8, uiUnknown6E0, uiUnknown6E8;
    uint64_t uiUnknown6F0, uiUnknown6F8, uiUnknown700, uiUnknown708, uiUnknown710, uiUnknown718;
    uint64_t uiUnknown720, uiUnknown728, uiUnknown730, uiUnknown738, uiUnknown740, uiUnknown748;
    uint64_t uiUnknown750, uiUnknown758, uiUnknown760, uiUnknown768, uiUnknown770, uiUnknown778;
    uint64_t uiUnknown780, uiUnknown788, uiUnknown790, uiUnknown798, uiUnknown7A0, uiUnknown7A8;
    uint64_t uiUnknown7B0, uiUnknown7B8, uiUnknown7C0, uiUnknown7C8, uiUnknown7D0, uiUnknown7D8;
    uint64_t uiUnknown7E0, uiUnknown7E8, uiUnknown7F0, uiUnknown7F8, uiUnknown800, uiUnknown808;
    uint64_t uiUnknown810, uiUnknown818, uiUnknown820, uiUnknown828, uiUnknown830, uiUnknown838;
    uint64_t uiUnknown840, uiUnknown848, uiUnknown850, uiUnknown858, uiUnknown860, uiUnknown868;
    uint64_t uiUnknown870, uiUnknown878, uiUnknown880, uiUnknown888, uiUnknown890, uiUnknown898;
    uint64_t uiUnknown8A0, uiUnknown8A8, uiUnknown8B0, uiUnknown8B8, uiUnknown8C0, uiUnknown8C8;
    uint64_t uiUnknown8D0, uiUnknown8D8, uiUnknown8E0, uiUnknown8E8, uiUnknown8F0, uiUnknown8F8;
    uint64_t uiUnknown900, uiUnknown908, uiUnknown910, uiUnknown918, uiUnknown920, uiUnknown928;
    uint64_t uiUnknown930, uiUnknown938, uiUnknown940, uiUnknown948, uiUnknown950, uiUnknown958;
    uint64_t uiUnknown960, uiUnknown968, uiUnknown970, uiUnknown978, uiUnknown980, uiUnknown988;
    uint64_t uiUnknown990, uiUnknown998, uiUnknown9A0, uiUnknown9A8, uiUnknown9B0, uiUnknown9B8;
    uint64_t uiUnknown9C0, uiUnknown9C8, uiUnknown9D0, uiUnknown9D8, uiUnknown9E0, uiUnknown9E8;
    uint64_t uiUnknown9F0, uiUnknown9F8, uiUnknownA00, uiUnknownA08, uiUnknownA10, uiUnknownA18;
    uint64_t uiUnknownA20, uiUnknownA28, uiUnknownA30, uiUnknownA38, uiUnknownA40, uiUnknownA48;
    uint64_t uiUnknownA50, uiUnknownA58, uiUnknownA60, uiUnknownA68, uiUnknownA70, uiUnknownA78;
    uint64_t uiUnknownA80, uiUnknownA88, uiUnknownA90, uiUnknownA98, uiUnknownAA0, uiUnknownAA8;
    uint64_t uiUnknownAB0, uiUnknownAB8, uiUnknownAC0, uiUnknownAC8, uiUnknownAD0, uiUnknownAD8;
    uint64_t uiUnknownAE0, uiUnknownAE8, uiUnknownAF0, uiUnknownAF8, uiUnknownB00, uiUnknownB08;
    uint64_t uiUnknownB10, uiUnknownB18, uiUnknownB20, uiUnknownB28, uiUnknownB30, uiUnknownB38;
    uint64_t uiUnknownB40, uiUnknownB48, uiUnknownB50, uiUnknownB58, uiUnknownB60, uiUnknownB68;
    uint64_t uiUnknownB70, uiUnknownB78, uiUnknownB80, uiUnknownB88, uiUnknownB90, uiUnknownB98;
    uint64_t uiUnknownBA0, uiUnknownBA8, uiUnknownBB0, uiUnknownBB8, uiUnknownBC0, uiUnknownBC8;
    uint64_t uiUnknownBD0, uiUnknownBD8, uiUnknownBE0, uiUnknownBE8, uiUnknownBF0, uiUnknownBF8;
    uint64_t uiUnknownC00, uiUnknownC08, uiUnknownC10, uiUnknownC18, uiUnknownC20, uiUnknownC28;
    uint64_t uiUnknownC30, uiUnknownC38, uiUnknownC40, uiUnknownC48, uiUnknownC50, uiUnknownC58;
    uint64_t uiUnknownC60, uiUnknownC68, uiUnknownC70, uiUnknownC78, uiUnknownC80, uiUnknownC88;
    uint64_t uiUnknownC90, uiUnknownC98, uiUnknownCA0, uiUnknownCA8, uiUnknownCB0, uiUnknownCB8;
    uint64_t uiUnknownCC0, uiUnknownCC8, uiUnknownCD0, uiUnknownCD8, uiUnknownCE0, uiUnknownCE8;
    uint64_t uiUnknownCF0, uiUnknownCF8, uiUnknownD00, uiUnknownD08, uiUnknownD10, uiUnknownD18;
    uint64_t uiUnknownD20, uiUnknownD28, uiUnknownD30, uiUnknownD38, uiUnknownD40;
    float fVATSCriticalCharge;     // +D48 name inferred (IncreaseCriticalCharge adds to it)
    uint32_t uiVATSCriticalCount;  // +D4C name inferred (passed to SetVATSCriticalCount)
};

class BGSEntryPoint
{
public:
    enum ENTRY_POINT
    {
        kModVATSCriticalFillChance = 0x6C  // name guessed from the local ffillCrit
    };
    static bool HandleEntryPoint(ENTRY_POINT aeEntryPoint, Actor* apPerkOwner, ...);
};

namespace GamePlayFormulas
{
    float CalculateVATSCriticalChargeReward(const ActorValueOwner& arOwner, const BGSObjectInstanceT<TESObjectWEAP>& arWeapon);
}

namespace SendHUDMessage
{
    void ShowVATSCritBarFilledAnimation();
}

void IncreaseCriticalCharge_float(float afReward, bool abFillCrit);  // `anonymous namespace'::IncreaseCriticalCharge(float, bool)

extern PlayerCharacter* pPlayer_2;  // the player

namespace
{
    // Reasoned helper (name guessed): the player's current weapon at the default equip index.
    // The game has no out-of-line copy; the target needs a by-value inline call here.
    BGSObjectInstanceT<TESObjectWEAP> GetPlayerWeapon()
    {
        return pPlayer_2->GetCurrentWeapon(BGSEquipIndex_DEFAULT);
    }

    // src: PC_PDB_2019 0x140fe77b0
    void IncreaseCriticalCharge()
    {
        BGSObjectInstanceT<TESObjectWEAP> weapon(GetPlayerWeapon().pObject ? GetPlayerWeapon() : pPlayer_2->GetUnarmedWeapon());
        float freward = GamePlayFormulas::CalculateVATSCriticalChargeReward(*pPlayer_2, weapon);
        float ffillCrit = 0.0f;
        BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::kModVATSCriticalFillChance, pPlayer_2, &weapon, &pPlayer_2, &ffillCrit);
        float foldCharge = pPlayer_2->fVATSCriticalCharge;
        uint32_t uiOldCount = pPlayer_2->uiVATSCriticalCount;
        IncreaseCriticalCharge_float(freward, ffillCrit > 0.0f);
        if (ffillCrit > 0.0f && (pPlayer_2->fVATSCriticalCharge > foldCharge || pPlayer_2->uiVATSCriticalCount > uiOldCount))
            SendHUDMessage::ShowVATSCritBarFilledAnimation();
    }
}
