// BGSDestructibleObjectForm: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BaseFormComponent.h"

class ActorValueInfo;
class BGSDamageType;
class BGSDebris;
class BGSExplosion;
class BaseFormComponent;
class DestructibleObjectData;
class DestructibleObjectStage;
class NiAVObject;
class NiNode;
class QueuedFile;
class TESBoundObject;
class TESFile;
class TESForm;
class TESModel;
class TESObjectREFR;

class BGSDestructibleObjectForm : public BaseFormComponent
{
public:
    virtual ~BGSDestructibleObjectForm();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    static void LoadChunk(BGSDestructibleObjectForm *, TESFile *);
    virtual void CopyComponent(BaseFormComponent *);
    virtual void InitComponent(TESForm *);
    DestructibleObjectStage **AllocateStages(unsigned char);
    void SortStages();
    void RemoveStage(unsigned int);
    static bool IsDestructible(TESForm *);
    static BGSDestructibleObjectForm *GetDestructionForm(TESForm *);
    static int GetModelSwapIndex(TESForm *, TESModel *);
    static TESModel *GetModelSwap(TESForm *, int);
    bool GetHasExplosion();
    unsigned int GetMaxHealth(TESObjectREFR *);
    void DamageObject(TESObjectREFR *, const ActorValueInfo *, float, bool);
    void DamageObject(TESObjectREFR *, const BGSDamageType &, float, bool);
    void DamageObject(TESObjectREFR *, float, bool);
    unsigned int SpawnExplosionsAtBlastNodes(NiAVObject *, BGSExplosion *, unsigned int, TESObjectREFR *);
    unsigned int SpawnDebrisAtDebrisNodes(NiAVObject *, BGSDebris *, unsigned int, TESObjectREFR *, unsigned int);
    static void UpdateDamageStageNodes(NiAVObject *, unsigned int);
    bool UpdateCurrentDamageStage(TESObjectREFR *, bool);
    void ApplyTerminalDamage(TESObjectREFR *);
    void FindModelSwapNodes(NiAVObject *, BSTArray<NiNode *,BSTArrayHeapAllocator> &);
    static void UpdateDestructibleObjects();
    static void RemoveDestructibleObject(TESObjectREFR *);
    static int CalcDestructionStage(TESObjectREFR *);
    void QueueFiles(TESBoundObject *, int, QueuedFile *);
    void PreloadReplacementModels(TESBoundObject *);
    void UnloadReplacementModels();
    float CalculateDangerousExplosionDamage(unsigned char, float, float, BGSExplosion **);
    static float CalculateDangerousExplosionDamage(TESObjectREFR *, float, float, BGSExplosion **);
    float CalculateDangerousExplosionTerminalTime(unsigned char, float, float, BGSExplosion **, bool *);
    static unsigned int GetSelfDamage(TESObjectREFR *, float);
    static void SetSelfDamage(TESObjectREFR *, unsigned int);
    static void ClearDestruction(TESObjectREFR *);
    void CreateData();
    void RemoveData();

    DestructibleObjectData *pData;   // 0x8
};   // 0x10
