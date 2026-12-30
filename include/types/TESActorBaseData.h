// TESActorBaseData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BaseFormComponent.h"
#include "shared/FACTION_RANK.h"
#include "types/ACTOR_BASE_DATA.h"

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class BGSVoiceType;
class BaseFormComponent;
class TESActorBase;
class TESFaction;
class TESForm;
class TESGlobal;
class TESLevItem;
class TESObjectREFR;

class TESActorBaseData : public BaseFormComponent
{
public:
    // src: PC_PDB_2019
    enum TEMPLATE_USE_FLAG
    {
        TU_TRAITS,
        TU_STATS,
        TU_FACTIONS,
        TU_SPELLS,
        TU_AIDATA,
        TU_AIPACKAGES,
        TU_UNUSED,
        TU_BASEDATA,
        TU_INVENTORY,
        TU_SCRIPT,
        TU_AIDEFPACKLIST,
        TU_ATTACKDATA,
        TU_KEYWORDS,
        TU_COUNT,
        TU_COPIED = 0xf,
    };

    // src: PC_PDB_2019
    enum ALIGNMENT
    {
        ALIGNMENT_GOOD,
        ALIGNMENT_NEUTRAL,
        ALIGNMENT_EVIL,
        ALIGNMENT_VERY_GOOD,
        ALIGNMENT_VERY_EVIL,
        ALIGNMENT_COUNT,
    };

    virtual ~TESActorBaseData();
    virtual void CopyFromTemplateForms(TESActorBase **);
    virtual bool GetIsGhost() const;
    virtual bool GetInvulnerable() const;
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void CopyComponent(BaseFormComponent *);
    virtual void InitComponent(TESForm *);
    bool QCopiedTemplate();
    void SetCopiedTemplate(bool);
    bool GetTemplateUseFlag(int) const;
    TESForm *GetTemplateForm(int) const;
    void SetTemplateForm(TESForm *, int);
    bool GetUsesLeveledTemplate(unsigned int) const;
    bool GetUsesTemplate() const;
    bool ShouldCalcLegendary() const;
    void CalcTemplateForRef(TESObjectREFR *, bool);
    static TESActorBase *CreateTemplateActorBase(TESActorBase *, TESActorBase **);
    static TESForm *GetLeveledTemplateForFlagInHierarchy(TESActorBase *, int);
    void SetFlags(int);
    void SetFlagBit(int, bool, bool);
    void SetEssential(bool);
    bool GetNoRumors() const;
    void SetInvulnerable(bool);
    unsigned short GetLevel() const;
    void SetLevel(unsigned short);
    void SetCalcLevelMin(unsigned short);
    void SetCalcLevelMax(unsigned short);
    TESLevItem *GetDeathItem();
    void SetXPValueOffset(short);
    int GetFactionReaction(TESActorBase *, int &);
    char GetFactionRank(const TESFaction *, bool) const;
    void SetFactionRank(TESFaction *, char);
    void SetVoiceType(BGSVoiceType *);
    BGSVoiceType *GetVoiceType() const;
    void AddChangeFlags(int);
    void SaveGame(BGSSaveFormBuffer *);
    void LoadGame(BGSLoadFormBuffer *);
    void SetPCFactionFlags(int);
    bool IsInFaction(const TESFaction *) const;
    void CopyFactions(const TESActorBaseData &);

    ACTOR_BASE_DATA actorData;   // 0x8
    int iChangeFlags;   // 0x1c
    TESLevItem *pDeathItem;   // 0x20
    BGSVoiceType *pVoiceType;   // 0x28
    TESForm *pBaseTemplateForm;   // 0x30
    TESForm **ppTemplateFormA;   // 0x38
    TESGlobal *pLegendChance;   // 0x40
    TESForm *pLegendTemplate;   // 0x48
    BSTArray<FACTION_RANK,BSTArrayHeapAllocator> FactionsA;   // 0x50

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool QCalcForAllTemplates() const;
    void SetTemplateUseFlag(int, bool);
    TESForm *QBaseTemplateForm() const;
    void SetBaseTemplateForm(TESForm *);
    bool IsTemplateLeveled(unsigned int) const;
    static bool HasCircularTemplateHierarchy(TESActorBase *);
    static bool IsActorBaseInTemplateHierarchy(TESActorBase *, TESActorBase *);
    bool GetFlagBit(int) const;
    bool GetProtected();
    void SetProtected(bool);
    bool QUnique() const;
    bool GetRespawn() const;
    bool GetIsBleedoutOverridden() const;
    unsigned short GetLevelExact() const;
    short QXPValueOffset() const;
    void AddFormChange(int);
    void RemoveFormChange(int);
    void RemoveChangeFlags(int);
    void ClearFactions();
};   // 0x68
