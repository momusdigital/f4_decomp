#include "f4_common.h"
#include "TESForm.h"
#include "MemoryManager.h"
#include "Setting.h"

class ActorValueInfo;
class TESObjectBOOK;
class BGSPerk;

class BSString
{
public:
    BSString() : pString(0), uiLen(0), uiMaxLen(0) {}
    ~BSString()
    {
        if (pString)
        {
            MemoryManager::Instance().Deallocate(pString, false);
        }
    }

    char* pString;
    uint16_t uiLen;
    uint16_t uiMaxLen;
};

__declspec(noalias) int FormatBSString(BSString* apString, const char* apFormat, ...);

class TESFullName : public BaseFormComponent
{
public:
    virtual unsigned int GetFullNameLength() const;
    virtual const char* GetFullName() const;

    void* sFullName;
};

class TESBoundObject : public TESForm
{
public:
    uint8_t unk020[0x68 - 0x20];
};

class SpellItem : public TESBoundObject, public TESFullName
{
};

enum ACTOR_VALUE_MODIFIER
{
    ACTOR_VALUE_MODIFIER_PERMANENT = 0
};

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& arInfo);
    virtual float GetPermanentActorValue(const ActorValueInfo& arInfo);
    virtual float GetBaseActorValue(const ActorValueInfo& arInfo);
    virtual void SetBaseActorValue(const ActorValueInfo& arInfo, float afValue);
    virtual void ModBaseActorValue(const ActorValueInfo& arInfo, float afValue);
    virtual void ModActorValue(ACTOR_VALUE_MODIFIER aeModifier, const ActorValueInfo& arInfo, float afValue);
};

class TESObjectREFRPad : public TESForm
{
public:
    uint8_t unk020[0x58 - 0x20];
};

class TESObjectREFR : public TESObjectREFRPad, public ActorValueOwner
{
};

class Actor : public TESObjectREFR
{
public:
    bool AddSpell(SpellItem* apSpell);
    unsigned char GetPerkRank(const BGSPerk* apPerk);
    void AddPerk(BGSPerk* apPerk, unsigned char aucRank);
};

class PlayerCharacter : public Actor
{
};

class BGSEntryPoint
{
public:
    enum ENTRY_POINT
    {
        ENTRY_POINT_MOD_BOOK_ACTOR_VALUE_BONUS = 5
    };
    static bool HandleEntryPoint(ENTRY_POINT aeEntryPoint, Actor* apPerkOwner, ...);
};

namespace SendHUDMessage
{
void ShowHUDMessage(const char* apMessage, const char* apSound, bool abThrottle, bool abWarning);
}

namespace BooksRead
{
struct Event
{
    Event(const TESObjectBOOK* apBook, bool abAdvancedSkill, bool abAddedPerk)
        : pBook(apBook), bAdvancedSkill(abAdvancedSkill), bAddedPerk(abAddedPerk) {}

    const TESObjectBOOK* pBook;
    bool bAdvancedSkill;
    bool bAddedPerk;
};
}

template <class Event>
class BSTEventSource
{
public:
    void Notify(const Event& arEvent);
};

// BooksRead::GetEventSource
BSTEventSource<BooksRead::Event>* BooksRead_QEventSource();

struct OBJ_BOOK
{
    enum
    {
        kTeachesSkill = 1,
        kCantBeTaken = 2,
        kTeachesSpell = 4,
        kRead = 8,
        kTeachesPerk = 0x10
    };

    uint8_t cFlags;
    union
    {
        ActorValueInfo* pSkill;
        SpellItem* pSpell;
        BGSPerk* pPerk;
    } Teaches;
};

class TESObjectBOOK : public TESBoundObject
{
public:
    bool Read(TESObjectREFR* apActionRef);
    void SetDoesNotTeach();

    bool TeachesSkill() const { return (Data.cFlags & OBJ_BOOK::kTeachesSkill) != 0; }
    bool TeachesSpell() const { return (Data.cFlags & OBJ_BOOK::kTeachesSpell) != 0; }
    bool TeachesPerk() const { return (Data.cFlags & OBJ_BOOK::kTeachesPerk) != 0; }
    ActorValueInfo* GetSkill() const { return TeachesSkill() ? Data.Teaches.pSkill : 0; }

    uint8_t unk068[0x170 - 0x68];
    OBJ_BOOK Data; // 0x170
};

extern TESObjectREFR* TESObjectREFR_pPlayerRefr;
extern PlayerCharacter* pPlayer_2;
extern float real_3f800000;
extern SettingT<GameSettingCollection> sSpellAdded;
extern SettingT<GameSettingCollection> sAlreadyKnown;

// src: PC_PDB_2019 0x140336eb0
bool TESObjectBOOK::Read(TESObjectREFR* apActionRef)
{
    bool bResult = false;
    BSString strmsg;
    if (apActionRef && apActionRef == TESObjectREFR_pPlayerRefr)
    {
        if (!(Data.cFlags & OBJ_BOOK::kRead))
        {
            ActorValueInfo* pSkill = GetSkill();
            if (TeachesSkill() && pSkill)
            {
                float fdelta = real_3f800000;
                BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::ENTRY_POINT_MOD_BOOK_ACTOR_VALUE_BONUS, pPlayer_2, &fdelta);
                pPlayer_2->ModActorValue(ACTOR_VALUE_MODIFIER_PERMANENT, *pSkill, fdelta);
                SetDoesNotTeach();
                AddChange(0x20);
                bResult = true;
            }
            else if (TeachesSpell())
            {
                SpellItem* pSpell = Data.Teaches.pSpell;
                if (pSpell)
                {
                    bResult = pPlayer_2->AddSpell(pSpell);
                    if (bResult)
                    {
                        const char* pAdded = sSpellAdded.uValue.str;
                        FormatBSString(&strmsg, "%s: %s", pAdded, pSpell->GetFullName());
                    }
                    else
                    {
                        const char* pKnown = sAlreadyKnown.uValue.str;
                        FormatBSString(&strmsg, "%s %s", pKnown, pSpell->GetFullName());
                    }
                }
            }
            else if (TeachesPerk())
            {
                BGSPerk* pPerk = Data.Teaches.pPerk;
                if (pPerk)
                {
                    unsigned char ucRank = pPlayer_2->GetPerkRank(pPerk);
                    pPlayer_2->AddPerk(pPerk, 0);
                    bResult = ucRank != pPlayer_2->GetPerkRank(pPerk);
                }
            }
            BooksRead::Event kEvent(this, bResult && TeachesSkill(), bResult && TeachesPerk());
            BooksRead_QEventSource()->Notify(kEvent);
            OBJ_BOOK& rData = Data;
            rData.cFlags |= OBJ_BOOK::kRead;
            AddChange(0x40);
            if (strmsg.uiLen)
            {
                if (bResult && TeachesSpell())
                {
                    SendHUDMessage::ShowHUDMessage(strmsg.pString ? strmsg.pString : "", "UISpellLearned", true, true);
                }
                else
                {
                    SendHUDMessage::ShowHUDMessage(strmsg.pString ? strmsg.pString : "", 0, true, true);
                }
            }
        }
    }
    return bResult;
}
