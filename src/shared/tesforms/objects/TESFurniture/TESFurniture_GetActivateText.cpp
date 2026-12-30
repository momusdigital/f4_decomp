#include "f4_common.h"
#include "TESForm.h"
#include "Setting.h"
#include "shared/DynamicMemoryManagementPol.h"
#include "BSTSingletonImplicit.h"
#include "types/BGSKeyword.h"
#include "shared/BGSLocalizedString.h"

class Actor;
class PlayerCharacter;


template <class T, int iSize, class MemPol>
class BSStringT : public MemPol
{
public:
    int SPrintF(const char* apFormat, ...);

    T* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

class BSFixedStringCS
{
public:
    ~BSFixedStringCS();

    const char* pData;
};


class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apInstanceData) const;
};

class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase
{
public:
    BGSKeyword** pKeywords;
    uint32_t iNumKeywords;
};

enum LOCK_LEVEL
{
    kLockLevel_Easy = 0,
    kLockLevel_Average = 1,
    kLockLevel_Hard = 2,
    kLockLevel_VeryHard = 3,
    kLockLevel_Impossible = 4,
    kLockLevel_Inaccessible = 5
};

class TESKey : public TESForm
{
public:
    uint8_t aObjectBaseData[0x48];
    void* pFullNameVTable;
    BGSLocalizedString cFullName;
};

struct REFR_LOCK
{
    LOCK_LEVEL GetLockLevel(TESObjectREFR* apRef) const;

    bool IsLocked() const
    {
        return (cFlags & 1) != 0;
    }

    int8_t cBaseLevel;
    TESKey* pKey;
    uint8_t cFlags;
};

class TESObjectREFR : public TESForm
{
public:
    const char* GetDisplayFullName();
    REFR_LOCK* GetLock() const;
    bool HasObjectId(uint32_t auiFormID, bool abCheckExtraData) const;
    bool GetHasOwner() const;
    bool IsAnOwner(const Actor* apActor, bool abIncludeFaction, bool abIncludePlayer) const;
    bool IsCrimeToActivate();

    uint8_t aRefBaseInterfaces[0x30];
    IKeywordFormBase kKeywordForm;
};

class Actor : public TESObjectREFR
{
};

class PlayerCharacter : public Actor
{
};


class BGSDefaultObjectManager : public TESForm, public BSTSingletonImplicit<BGSDefaultObjectManager>
{
public:
    TESForm* pDefaultObjects[0x150];
};

class TESObjectACTI : public TESForm
{
public:
    bool GetActivateOverrideText(BGSLocalizedString& arText) const;

    uint8_t aActivatorBaseData[0xb0];
    BGSKeywordForm kKeywordForm;
    uint8_t aActivatorTailData[0x58];
};

class TESFurniture : public TESObjectACTI
{
public:
    struct WorkbenchData
    {
        uint8_t eType;
        uint8_t aWorkbenchFlags[3];
    };

    virtual bool GetActivateText(
        TESObjectREFR* apItemActivated,
        BSStringT<char, -1, DynamicMemoryManagementPol>& arstrResultString);

    uint8_t aFurnitureHeaderData[0x30];
    WorkbenchData WBData;
    uint32_t iFurnFlags;
};

extern SettingT<GameSettingCollection> sUnlock;
extern SettingT<GameSettingCollection> sFurnitureSleep;
extern SettingT<GameSettingCollection> sOwned;
extern SettingT<GameSettingCollection> sSit;
extern SettingT<GameSettingCollection> sUse;

extern Setting* pLockLevelNames[];
extern PlayerCharacter* pPlayer_2;
extern BGSKeyword* IgnoreWorkbenchData_DO_pForm;

static const uint8_t kFormType_Terminal = 0x37;
static const uint32_t kFurnFlag_Sleep = 0x80000000u;
static const uint32_t kFurnFlag_Sit = 0x40000000u;
static const uint32_t kDefaultObject_FurnitureNoSitKeyword = 0xdd;

// src: PC_PDB_2019 0x140315bb0
bool TESFurniture::GetActivateText(
    TESObjectREFR* apItemActivated,
    BSStringT<char, -1, DynamicMemoryManagementPol>& arstrResultString)
{
    const BGSKeyword* pNoSitKeyword = static_cast<const BGSKeyword*>(
        BGSDefaultObjectManager::QInstance().pDefaultObjects[kDefaultObject_FurnitureNoSitKeyword]);
    BGSLocalizedString alttext;

    if (GetActivateOverrideText(alttext) && !alttext.QEmpty())
    {
        arstrResultString.SPrintF("%s\n%s", apItemActivated->GetDisplayFullName(), alttext.QString());
        return true;
    }

    REFR_LOCK* pLock = apItemActivated->GetLock();
    if (pLock && pLock->IsLocked())
    {
        LOCK_LEVEL eLevel = pLock->GetLockLevel(apItemActivated);
        if (eLevel == kLockLevel_Inaccessible)
        {
            const char* pLockName = pLockLevelNames[kLockLevel_Inaccessible]->uValue.str;
            arstrResultString.SPrintF("%s\n[%s]", apItemActivated->GetDisplayFullName(), pLockName);
        }
        else
        {
            const char* pLockName;
            if (pLock->pKey && pPlayer_2->HasObjectId(pLock->pKey->iFormID, true))
            {
                pLockName = pLock->pKey->cFullName.QString();
            }
            else
            {
                pLockName = pLockLevelNames[eLevel]->uValue.str;
            }
            arstrResultString.SPrintF(
                "%s\n%s\n[%s]",
                apItemActivated->GetDisplayFullName(),
                sUnlock.uValue.str,
                pLockName);
        }
        return true;
    }

    if ((!WBData.eType ||
         ((!apItemActivated || apItemActivated->kKeywordForm.HasKeyword(IgnoreWorkbenchData_DO_pForm, 0)) &&
          kKeywordForm.HasKeyword(IgnoreWorkbenchData_DO_pForm, 0))) &&
        cFormType != kFormType_Terminal)
    {
        if ((iFurnFlags & kFurnFlag_Sleep) > 0)
        {
            if (apItemActivated->GetHasOwner() &&
                !apItemActivated->IsAnOwner(pPlayer_2, true, false) &&
                apItemActivated->IsCrimeToActivate())
            {
                arstrResultString.SPrintF(
                    "%s\n%s (%s)",
                    apItemActivated->GetDisplayFullName(),
                    sFurnitureSleep.uValue.str,
                    sOwned.uValue.str);
            }
            else
            {
                arstrResultString.SPrintF(
                    "%s\n%s",
                    apItemActivated->GetDisplayFullName(),
                    sFurnitureSleep.uValue.str);
            }
            return true;
        }

        if ((iFurnFlags & kFurnFlag_Sit) > 0 && !kKeywordForm.HasKeyword(pNoSitKeyword, 0))
        {
            arstrResultString.SPrintF("%s\n%s", apItemActivated->GetDisplayFullName(), sSit.uValue.str);
            return true;
        }
    }

    arstrResultString.SPrintF("%s\n%s", apItemActivated->GetDisplayFullName(), sUse.uValue.str);
    return true;
}
