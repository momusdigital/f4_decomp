#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "BSScrapArray.h"
#include "BSSimpleList.h"
#include "MemoryManager.h"
#include "TESForm.h"
#include "ActorValueOwner.h"

class Actor;
class ActorValueInfo;
class BGSKeyword;
class CreatureSounds;
class PlayerCharacter;
class TESFile;
class TESNPC;
class TESRace;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() {}
    ~BSTArray() {
        if (this->QBuffer()) {
            this->Deallocate();
            size = 0;
        }
    }
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
    unsigned int QSize() const { return size; }
    void Clear() {
        if (this->QBuffer())
            size = 0;
    }
    void RemoveAt(unsigned int auiIndex) {
        if (size == 1) {
            Clear();
        } else {
            MoveItems(this->QBuffer(), auiIndex, auiIndex + 1, size - auiIndex - 1, sizeof(T));
            --size;
        }
    }
};
template <class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {};

class TESObjectARMO : public TESForm {};
class TESClass : public TESForm {};
class BGSTextureSet : public TESForm {};
class TESCombatStyle : public TESForm {};
class BGSListForm : public TESForm {};
class BGSHeadPart : public TESForm {};
class TESFurniture : public TESForm {};
class BGSOutfit : public TESForm {};
class TESFaction : public TESForm {};
class BGSColorForm : public TESForm {
public:
    char pad_0020[0x10];
    unsigned int uiColor;        // 0x30
    char pad_0034[0xc];
    unsigned int uiFlags;        // 0x40
    unsigned int GetColor() const { return (uiFlags & 2) ? 0 : uiColor; }
};

namespace BGSCharacterTint {
    namespace Template {
        class Groups;
        class Entry {
        public:
            char pad_0000[0x30];
        };
        class Palette : public Entry {
        public:
            struct ColorData {
                BGSColorForm* pColorForm;   // 0x0
                float fAlpha;               // 0x8
                unsigned int pad_000c;
                unsigned short usSwatchID;  // 0x10
                unsigned int GetColor() const { return pColorForm ? pColorForm->GetColor() : 0xffffffff; }
            };
            BSTArray<ColorData> SwatchesA;   // 0x30
        };
    }
    class Entry {
    public:
        virtual ~Entry();
        virtual bool GetIsIdentical(const Entry& arCompare) const;
        virtual void CopyData(const Entry& arCopy);
        virtual void SetFromTemplateDefault(const Template::Entry& arTemplate);
        virtual bool GetMatchesTemplateDefault(const Template::Entry& arTemplate) const;
        virtual int GetType() const;
        Template::Entry* pTemplate;        // 0x8
        const unsigned short usIDLink;     // 0x10
        unsigned char cTintingValue;       // 0x12
    };
    class PaletteEntry : public Entry {
    public:
        unsigned int uiColor;              // 0x18
        unsigned short usSwatchID;         // 0x1c
    };
    class Entries {
    public:
        BSTArray<Entry*> EntriesA;         // 0x0
    };
}

class TESRace {
public:
    struct FaceRelatedData {
        BGSCharacterTint::Template::Groups* pTintingTemplate;
    };
    char pad_0000[0x390];
    unsigned short* pAttachParentArray;      // 0x390
    unsigned int uiAttachParentCount;        // 0x398
    char pad_039c[0x2fc];
    FaceRelatedData* pFaceRelatedData[2];    // 0x698
};

class TESActorBaseData {
public:
    void* vtbl;
    unsigned int iActorBaseFlags;            // 0x8
    char pad_000c[0x5c];
    bool GetFlag2() const { return ((iActorBaseFlags >> 2) & 1) != 0; }
    bool GetFlag8() const { return ((iActorBaseFlags >> 8) & 1) != 0; }
};
inline bool IsFormInitialized(const TESForm* apForm) { return ((apForm->iFormFlags >> 3) & 1) != 0; }

class TESNPC : public TESForm {
public:
    struct HeadRelatedData {
        BGSColorForm* pHairColor;            // 0x0
        BGSColorForm* pFacialHairColor;      // 0x8
        BGSTextureSet* pFaceDetails;         // 0x10
    };
    virtual bool IsBoundAnimObject();        // slot 74
    virtual void* GetWaterType() const;      // slot 75
    virtual bool IsAutoCalc() const;         // slot 76 (+0x260)
    virtual void SetAutoCalc(); virtual void v78(); virtual void UnClone3D(); virtual void IsMarker(); virtual void IsOcclusionMarker();
    virtual void v82(); virtual void IncRef(); virtual void DecRef(); virtual void LoadGraphics(); virtual void CreateInstanceData();
    virtual void GetBaseInstanceData(); virtual void GetAttachedMarkersVisible(); virtual void SetAttachedMarkersVisible(); virtual void QSupportsCountPerInstance(); virtual void SetObjectVoiceType();
    virtual void GetObjectVoiceType(); virtual void GetSoundForTag(); virtual void v94(); virtual void v95(); virtual void GetActivateText();
    virtual void CalculateDoFavor(); virtual void HandleRemoveItemFromContainer(); virtual void OnRemove3D(); virtual void OnCheckModels(); virtual void OnCopyReference();
    virtual void OnFinishScale(); virtual void GetHasPLSpecTex();
    virtual TESCombatStyle* GetCombatStyle() const;          // slot 104 (+0x340)
    virtual void SetCombatStyle(TESCombatStyle* apStyle);    // slot 105 (+0x348)
    virtual void InitItemImpl();

    char pad_0020[0x48];
    TESActorBaseData baseData;               // 0x68
    char pad_00d0[0x60];
    ActorValueOwner avOwner;                 // 0x130
    char pad_0138[0x80];
    TESRace* pRace;                          // 0x1b8
    char pad_01c0[0x68];
    char AttachParents[0x10];                // 0x228
    char pad_0238[0x8];
    TESClass* pCl;                           // 0x240
    HeadRelatedData* pHeadRelatedData;       // 0x248
    BGSListForm* pGiftFilter;                // 0x250
    TESCombatStyle* pCombatStyle;            // 0x258
    char pad_0260[0x24];
    float fHeight;                           // 0x284
    float fHeightMax;                        // 0x288
    union {
        TESNPC* pSoundCreature;              // 0x290
        CreatureSounds* pCreatureSounds;
    };
    void* ShortName;                         // 0x298
    TESObjectARMO* pFarSkin;                 // 0x2a0
    TESFurniture* pPowerArmorFurn;           // 0x2a8
    BGSOutfit* pDefOutfit;                   // 0x2b0
    BGSOutfit* pSleepOutfit;                 // 0x2b8
    BGSListForm* pDefaultPackList;           // 0x2c0
    TESFaction* pCrimeFaction;               // 0x2c8
    BGSHeadPart** pHeadPartsA;               // 0x2d0
    void* pMorphRegionSliderValuesA;         // 0x2d8
    void* pFacialBoneRegionSliderValues;     // 0x2e0
    unsigned char uiNumHeadParts;            // 0x2e8
    char pad_02e9[0x7];
    void* pRelationshipA;                    // 0x2f0
    void* pMorphSliderValues;                // 0x2f8
    BGSCharacterTint::Entries* pTintingData; // 0x300
};

class PlayerCharacter {
public:
    char pad_0000[0xd10];
    TESRace* pCharGenRace;                   // 0xd10
    void SetCharGenRace(TESRace* apRace) { pCharGenRace = apRace; }
};

class ActorValue {
public:
    char pad_0000[0x238];
    ActorValueInfo* pSPEED_MULT;             // 0x238
};

extern BGSKeyword* BGSKeyword_GetTypedKeywordByIndex(int aeType, unsigned short aIndex);
extern void BGSTypedKeywordValueArray_2_AddKeyword(void* self, BGSKeyword* apKeyword);
extern TESFile* TESForm_GetFile(const TESForm* self, int aiIndex);
extern void TESForm_AddCompileIndex(unsigned int& aiID, TESFile* apFile);
extern TESForm* TESForm_GetFormByNumericID(unsigned int aiSearchID);
extern void TESNPC_AutoCalcSkillsAttributes(TESNPC* self);
extern TESCombatStyle* TESCombatStyle_GetDefaultCombatStyle();
extern bool TESActorBaseData_GetUsesTemplate(const TESActorBaseData* self);
extern void CreatureSounds_InitCreatureSounds(CreatureSounds* self, TESNPC* apOwner);
extern void TESNPC_GenerateFlattenedHeadPartArray(const TESNPC* self, BSScrapArray<BGSHeadPart*>& arScrapHeadPartA);
extern void TESNPC_CopyHeadPartsFrom_uint(TESNPC* self, BGSHeadPart* const* apFromHeadPartsA, unsigned int auiFromNumHeadParts,
                          BGSHeadPart**& apToHeadPartsA, unsigned int& auiToNumHeadParts);
extern BGSCharacterTint::Template::Entry* TESRace_GetTintingTemplateEntryByID(const TESRace* self, unsigned short ausID);
extern unsigned int BGSCharacterTint_Template_Palette_GetTintingSwatchIndex(const BGSCharacterTint::Template::Palette* self, unsigned short usSwatchID);
extern int TESActorBase_GetSex(const TESNPC* self);
extern void BGSCharacterTint_Entries_Sort(BGSCharacterTint::Entries* self, const BGSCharacterTint::Template::Groups* apTemplate);
extern TESNPC* Actor_GetNPC(const PlayerCharacter* self);
extern void PlayerCharacter_CopyTintingDataFrom(PlayerCharacter* self, BGSCharacterTint::Entries* apTintingData);
extern void TESForm_SetInitialized(TESForm* self, bool abInit);
extern bool TESActorBaseData_GetTemplateUseFlag(const TESActorBaseData* self, int aeFlag);
extern ActorValue& BSTSingletonImplicit_ActorValue_QInstance();

extern BSSimpleList<TESNPC*> TESNPC_CharGenPresetFaceList;
// The player global reads as a one-pointer class object: a plain pointer global gives other registers here.
struct PlayerSingleton {
    PlayerCharacter* pInstance;
    PlayerCharacter* operator->() const { return pInstance; }
    operator PlayerCharacter*() const { return pInstance; }
};
extern PlayerSingleton pPlayer_2;

struct NPCListNode : BSSimpleList<TESNPC*> {
    void* operator new(size_t aSize) throw() { return MemoryManager::Instance().Allocate(aSize, 0, false); }
    NPCListNode(TESNPC* apItem) { m_item = apItem; m_pkNext = 0; }
};

// src: PC_PDB_2019 (TESNPC::InitItemImpl, unit TESNPC.obj)
void TESNPC::InitItemImpl()
{
    if (IsFormInitialized(this))
        return;


    TESRace* pkRace = pRace;
    if (pkRace) {
        for (unsigned int i = 0; i < pkRace->uiAttachParentCount; ++i)
            BGSTypedKeywordValueArray_2_AddKeyword(AttachParents, BGSKeyword_GetTypedKeywordByIndex(2, pkRace->pAttachParentArray[i]));
    }

    if (baseData.GetFlag2()) {
        if (TESNPC_CharGenPresetFaceList.m_item) {
            NPCListNode* pNode = new NPCListNode(TESNPC_CharGenPresetFaceList.m_item);
            pNode->m_pkNext = TESNPC_CharGenPresetFaceList.m_pkNext;
            TESNPC_CharGenPresetFaceList.m_pkNext = pNode;
        }
        TESNPC_CharGenPresetFaceList.m_item = this;
    }

    if (pFarSkin) {
        unsigned int uiID;
        uiID = static_cast<unsigned int>(reinterpret_cast<uintptr_t>(pFarSkin));
        TESForm_AddCompileIndex(uiID, TESForm_GetFile(this, -1));
        pFarSkin = dynamic_cast<TESObjectARMO*>(TESForm_GetFormByNumericID(uiID));
    }
    if (pCl) {
        unsigned int uiID;
        uiID = static_cast<unsigned int>(reinterpret_cast<uintptr_t>(pCl));
        TESForm_AddCompileIndex(uiID, TESForm_GetFile(this, -1));
        pCl = dynamic_cast<TESClass*>(TESForm_GetFormByNumericID(uiID));
    }

    unsigned int tempID = 0;
    if (pHeadRelatedData) {
        BGSColorForm*& rpHair = pHeadRelatedData->pHairColor;
        tempID = static_cast<unsigned int>(reinterpret_cast<uintptr_t>(rpHair));
        if (tempID) {
            TESForm_AddCompileIndex(tempID, TESForm_GetFile(this, -1));
            rpHair = dynamic_cast<BGSColorForm*>(TESForm_GetFormByNumericID(tempID));
        }
        BGSColorForm*& rpFacial = pHeadRelatedData->pFacialHairColor;
        tempID = static_cast<unsigned int>(reinterpret_cast<uintptr_t>(rpFacial));
        if (tempID) {
            TESForm_AddCompileIndex(tempID, TESForm_GetFile(this, -1));
            rpFacial = dynamic_cast<BGSColorForm*>(TESForm_GetFormByNumericID(tempID));
        }
        BGSTextureSet*& rpFace = pHeadRelatedData->pFaceDetails;
        tempID = static_cast<unsigned int>(reinterpret_cast<uintptr_t>(rpFace));
        if (tempID) {
            TESForm_AddCompileIndex(tempID, TESForm_GetFile(this, -1));
            rpFace = dynamic_cast<BGSTextureSet*>(TESForm_GetFormByNumericID(tempID));
        }
    }

    if (IsAutoCalc() && pRace && pCl) {
        if (IsAutoCalc())
            TESNPC_AutoCalcSkillsAttributes(this);
        AddChange(0x208);
    }

    if (pCombatStyle) {
        unsigned int uiID;
        uiID = static_cast<unsigned int>(reinterpret_cast<uintptr_t>(GetCombatStyle()));
        if (uiID) {
            TESForm_AddCompileIndex(uiID, TESForm_GetFile(this, -1));
            pCombatStyle = dynamic_cast<TESCombatStyle*>(TESForm_GetFormByNumericID(uiID));
        }
    }
    if (!GetCombatStyle())
        SetCombatStyle(TESCombatStyle_GetDefaultCombatStyle());

    if (pGiftFilter) {
        unsigned int uiID;
        uiID = static_cast<unsigned int>(reinterpret_cast<uintptr_t>(pGiftFilter));
        if (uiID) {
            TESForm_AddCompileIndex(uiID, TESForm_GetFile(this, -1));
            pGiftFilter = dynamic_cast<BGSListForm*>(TESForm_GetFormByNumericID(uiID));
        }
    }

    for (unsigned int i = 0; i < uiNumHeadParts; ++i) {
        BGSHeadPart*& rpPart = pHeadPartsA[i];
        unsigned int uiID = 0;
        uiID = static_cast<unsigned int>(reinterpret_cast<uintptr_t>(rpPart));
        if (uiID) {
            TESForm_AddCompileIndex(uiID, TESForm_GetFile(this, -1));
            rpPart = dynamic_cast<BGSHeadPart*>(TESForm_GetFormByNumericID(uiID));
            if (!rpPart) {
                for (int j = i; j < uiNumHeadParts - 1; ++j)
                    pHeadPartsA[j] = pHeadPartsA[j + 1];
                --uiNumHeadParts;
                --i;
            }
        }
    }

    if (fHeight == 0.0f)
        fHeight = 1.0f;
    if (fHeightMax == 0.0f)
        fHeightMax = 1.0f;

    if (!baseData.GetFlag8()) {
        unsigned int uiID;
        uiID = static_cast<unsigned int>(reinterpret_cast<uintptr_t>(pSoundCreature));
        if (uiID) {
            TESForm_AddCompileIndex(uiID, TESForm_GetFile(this, -1));
            pSoundCreature = dynamic_cast<TESNPC*>(TESForm_GetFormByNumericID(uiID));
            if (!pSoundCreature)
                goto soundDone;
        }
        if (pSoundCreature) {
            if (pSoundCreature == this || TESActorBaseData_GetUsesTemplate(&pSoundCreature->baseData))
                pSoundCreature = 0;
        }
soundDone:;
    } else if (pCreatureSounds) {
        CreatureSounds_InitCreatureSounds(pCreatureSounds, this);
    }

    if (pPowerArmorFurn) {
        unsigned int uiID;
        uiID = static_cast<unsigned int>(reinterpret_cast<uintptr_t>(pPowerArmorFurn));
        if (uiID) {
            TESForm_AddCompileIndex(uiID, TESForm_GetFile(this, -1));
            pPowerArmorFurn = dynamic_cast<TESFurniture*>(TESForm_GetFormByNumericID(uiID));
        }
    }
    if (pDefOutfit) {
        unsigned int uiID;
        uiID = static_cast<unsigned int>(reinterpret_cast<uintptr_t>(pDefOutfit));
        TESForm_AddCompileIndex(uiID, TESForm_GetFile(this, -1));
        TESForm* pForm = TESForm_GetFormByNumericID(uiID);
        if (pForm && pForm->cFormType == 0x80)
            pDefOutfit = static_cast<BGSOutfit*>(pForm);
        else
            pDefOutfit = 0;
    }
    if (pSleepOutfit) {
        unsigned int uiID;
        uiID = static_cast<unsigned int>(reinterpret_cast<uintptr_t>(pSleepOutfit));
        TESForm_AddCompileIndex(uiID, TESForm_GetFile(this, -1));
        TESForm* pForm = TESForm_GetFormByNumericID(uiID);
        if (pForm && pForm->cFormType == 0x80)
            pSleepOutfit = static_cast<BGSOutfit*>(pForm);
        else
            pSleepOutfit = 0;
    }
    if (pCrimeFaction) {
        unsigned int uiID;
        uiID = static_cast<unsigned int>(reinterpret_cast<uintptr_t>(pCrimeFaction));
        TESForm_AddCompileIndex(uiID, TESForm_GetFile(this, -1));
        TESForm* pForm = TESForm_GetFormByNumericID(uiID);
        if (pForm && pForm->cFormType == 0xe)
            pCrimeFaction = static_cast<TESFaction*>(pForm);
        else
            pCrimeFaction = 0;
    }
    if (pDefaultPackList) {
        unsigned int uiID;
        uiID = static_cast<unsigned int>(reinterpret_cast<uintptr_t>(pDefaultPackList));
        TESForm_AddCompileIndex(uiID, TESForm_GetFile(this, -1));
        TESForm* pForm = TESForm_GetFormByNumericID(uiID);
        if (pForm && pForm->cFormType == 0x5e)
            pDefaultPackList = static_cast<BGSListForm*>(pForm);
        else
            pDefaultPackList = 0;
    }

    BSScrapArray<BGSHeadPart*> flattenedHeadPartsA;
    TESNPC_GenerateFlattenedHeadPartArray(this, flattenedHeadPartsA);
    BGSHeadPart** ppOldParts = pHeadPartsA;
    unsigned int ucNumParts = uiNumHeadParts;
    if (ppOldParts) {
        MemoryManager::Instance().Deallocate(ppOldParts, false);
        pHeadPartsA = 0;
        ucNumParts = 0;
    }
    uiNumHeadParts = static_cast<unsigned char>(ucNumParts);
    if (flattenedHeadPartsA.QSize()) {
        unsigned int uitempint = static_cast<unsigned char>(ucNumParts);
        TESNPC_CopyHeadPartsFrom_uint(this, static_cast<BGSHeadPart**>(flattenedHeadPartsA.QBuffer()), flattenedHeadPartsA.QSize(),
                      pHeadPartsA, uitempint);
        uiNumHeadParts = static_cast<unsigned char>(uitempint);
    }

    TESRace* pkTintRace = pRace;
    if (pTintingData && pkTintRace) {
        for (int i = 0; i < static_cast<int>(pTintingData->EntriesA.QSize()); ++i) {
            BGSCharacterTint::Entry* pEntry = pTintingData->EntriesA[i];
            BGSCharacterTint::Template::Entry* pTemplate = TESRace_GetTintingTemplateEntryByID(pkTintRace, pEntry->usIDLink);
            if (pTemplate) {
                if (pEntry->GetType() == 1) {
                    BGSCharacterTint::PaletteEntry* pPalEntry = static_cast<BGSCharacterTint::PaletteEntry*>(pEntry);
                    BGSCharacterTint::Template::Palette* pPalette =
                        static_cast<BGSCharacterTint::Template::Palette*>(pTemplate);
                    unsigned int uiSwatch = BGSCharacterTint_Template_Palette_GetTintingSwatchIndex(pPalette, pPalEntry->usSwatchID);
                    if (uiSwatch < 0xffffffff) {
                        if (uiSwatch >= pPalette->SwatchesA.QSize())
                            pPalEntry->usSwatchID = 0xffff;
                        else
                            pPalEntry->uiColor = pPalette->SwatchesA[uiSwatch].GetColor();
                    } else {
                        unsigned int uiCount = pPalette->SwatchesA.QSize();
                        unsigned int uiFound = 0xffffffff;
                        for (unsigned int j = 0; uiFound == 0xffffffff && j < uiCount; ++j) {
                            BGSColorForm* pColor = pPalette->SwatchesA[j].pColorForm;
                            if (pColor && pColor->GetColor() == pPalEntry->uiColor)
                                uiFound = j;
                        }
                        if (uiFound < uiCount)
                            pPalEntry->usSwatchID = pPalette->SwatchesA[uiFound].usSwatchID;
                    }
                }
            } else {
                pTintingData->EntriesA.RemoveAt(i);
                --i;
            }
        }
    }

    if (iFormID == 7) {
        if (pPlayer_2)
            pPlayer_2->SetCharGenRace(pRace);
    }

    if (pTintingData) {
        TESRace* pkSortRace = pRace;
        const BGSCharacterTint::Template::Groups* pGroups;
        TESRace::FaceRelatedData* pFace;
        if (pkSortRace && (pFace = pkSortRace->pFaceRelatedData[TESActorBase_GetSex(this)]) != 0)
            pGroups = pFace->pTintingTemplate;
        else
            pGroups = 0;
        BGSCharacterTint_Entries_Sort(pTintingData, pGroups);
        if (this == Actor_GetNPC(pPlayer_2))
            PlayerCharacter_CopyTintingDataFrom(pPlayer_2, pTintingData);
    }

    TESForm_SetInitialized(this, true);
    if (!TESActorBaseData_GetTemplateUseFlag(&baseData, 1)) {
        ActorValue& rAV = BSTSingletonImplicit_ActorValue_QInstance();
        avOwner.GetActorValue(*rAV.pSPEED_MULT);
    }
}
