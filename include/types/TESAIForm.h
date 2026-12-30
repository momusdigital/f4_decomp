// TESAIForm: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BaseFormComponent.h"
#include "types/PackageList.h"

struct AIDATA;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class BaseFormComponent;
class PackageList;
class TESForm;

class TESPackage;
class TESAIForm : public BaseFormComponent
{
public:
    virtual ~TESAIForm();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void CopyComponent(BaseFormComponent *);
    virtual void InitComponent(TESForm *);
    void CopyAIData(TESAIForm *);
    void CopyAIPackageList(TESAIForm *);
    void SetAggression(unsigned char, bool);
    void SetAssistance(unsigned char);
    static float GetConfidenceLevel(float);
    static float GetConfidenceLevel(unsigned char);
    float GetConfidenceLevel() const;
    void SetConfidence(unsigned char, bool);
    void SetEnergy(unsigned char, bool);
    void SetMorality(unsigned char, bool);
    void SetAIData(AIDATA *);
    bool HasAnAggroRadius() const;
    unsigned int GetAggroRadius(unsigned int) const;
    void SaveGame(BGSSaveFormBuffer *);
    void LoadGame(BGSLoadFormBuffer *);
    PackageList *GetPackageList();

    __declspec(align(8)) uint8_t AIData[0x10];   // AIDATA_GAME, 0x8
    PackageList AIPackList;   // 0x18

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    unsigned char GetAggression() const;
    unsigned char GetAssistance() const;
    unsigned char GetConfidence() const;
    unsigned char GetEnergy() const;
    void SetHasAggroRadius(bool);
    bool GetNoSlowApproachAggroRadius() const;
    void SetNoSlowApproachAggroRadius(bool);
    void SetAggroRadius(unsigned int, unsigned int);
    bool HasPackage(TESPackage *);
    void AddPackage(TESPackage *);
    bool MovePackage(TESPackage *, bool);
    void InsertPackageAt(TESPackage *, TESPackage *, bool);
    void DeletePackage(TESPackage *);
    void AddFormChange(int);
};   // 0x28
