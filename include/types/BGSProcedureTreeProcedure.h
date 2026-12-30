// BGSProcedureTreeProcedure: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/BGSTypedItem.h"
#include "types/BGSProcedureTreeConditionalItem.h"

class BGSPackageDataList;
class BGSPackageFlagOverrides;
class BGSProcessContext;
class IProcedure;
class IProcedureTreeExecState;
class IProcedureTreeItem;
class IProcedureTreeVisitor;
class TESFile;
class TESForm;

class BGSProcedureTreeProcedure : public BGSTypedItem<BGSProcedureTreeProcedure,BGSProcedureTreeConditionalItem>
{
public:
    virtual ~BGSProcedureTreeProcedure();
    virtual void Copy(const IProcedureTreeItem *, TESForm *);
    virtual void Load(TESFile *);
    virtual void InitItem(TESForm *);
    virtual void Process(BGSProcessContext &) const;
    virtual bool Validate(BGSProcessContext &) const;
    virtual bool ValidateExecState(const IProcedureTreeExecState &) const;
    virtual void SetParameterListToPointerMode(const BGSPackageDataList &, bool);
    virtual IProcedureTreeExecState *CreateExecState() const;
    virtual bool GetCanSucceed() const;
    virtual bool GetAllowPreferredSpeed() const;
    virtual void ReceiveVisitor(IProcedureTreeVisitor &) const;
    virtual const BGSPackageFlagOverrides *GetFlagOverrides() const;
    virtual bool CanHaveFlagOverrides() const;
    virtual void SetFlagOverrides(BGSPackageFlagOverrides *);
    virtual bool GetSuccessCompletesPackage() const;
    virtual bool GetCombatProcedure() const;
    void SetProcedure(IProcedure *);

    IProcedure *pProcedure;   // 0x10
};   // 0x18
