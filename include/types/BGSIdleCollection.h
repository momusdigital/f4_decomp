// BGSIdleCollection: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BaseFormComponent.h"

class Actor;
class BaseFormComponent;
class TESFile;
class TESForm;
class TESIdleForm;
class TESObjectREFR;

class BGSIdleCollection : public BaseFormComponent
{
public:
    virtual ~BGSIdleCollection();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void CopyComponent(BaseFormComponent *);
    virtual void InitComponent(TESForm *);
    void Load(TESFile *);
    int GetPickType();
    void InsertIdleAtIndex(TESIdleForm *, unsigned int);
    void RemoveIdleAtIndex(unsigned int);
    bool HasIdleForActor(Actor *, TESObjectREFR *);
    unsigned int GetIdlesForActor(Actor *, TESObjectREFR *, void *);

    unsigned char cIdleFlags;   // 0x8
    unsigned char cIdleCount;   // 0x9
    TESIdleForm **pIdleArray;   // 0x10
    float fTimerCheckForIdle;   // 0x18

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SetPickType(int);
    bool GetDoOnce() const;
    bool GetNoSandboxAllowed() const;
    float QTimerCheckForIdle() const;
};   // 0x20
