// IAITarget: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/IPackageDataAIWorldLocationHandle.h"

class AITargetContext;
class AIWorldLocationContext;
class IAIWorldLocation;
class ObjectListIterInterface;
class TESBoundObject;
class TESObjectREFR;

class BSFixedString;
class IAITarget : public IPackageDataAIWorldLocationHandle
{
public:
    virtual ~IAITarget();
    virtual void GetRefOrContainer();
    virtual TESBoundObject *GetObjectA(AITargetContext &) const;
    virtual unsigned int GetAcquireType() const;
    virtual bool IsValidTarget(AITargetContext &, const TESObjectREFR &) const;
    virtual bool GetHasFurtherTargets() const;
    virtual void AdvanceToNextTarget();
    virtual int GetCount() const;
    virtual ObjectListIterInterface *GetIterInterface();
    virtual const IAIWorldLocation *AllocateLocation(AIWorldLocationContext &) const;

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const BSFixedString &QTypeS();
};   // 0x10
