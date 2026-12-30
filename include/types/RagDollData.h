// RagDollData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"

class NiNode;
struct RagDollBone;
class TESFile;
class TESObjectREFR;

class RagDollData
{
public:
    bool Load(TESFile *);
    void Copy(RagDollData *);
    bool UpdateDataFromReference(TESObjectREFR *);
    bool UpdateReferenceFromData(TESObjectREFR *);
    void CreateRagDollBoneArray(TESObjectREFR *);
    bool UpdateRagDollDataFromNode(NiNode *, unsigned int &, bool);
    bool UpdateNodeFromRagDollData(NiNode *, unsigned int &);
    void UpdateBip01NodeFromRagdollData(TESObjectREFR *);

    unsigned char iBoneCount;   // 0x0
    RagDollBone *pBoneArray;   // 0x8
    NiPoint3 Bip01Rot;   // 0x10

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool Compare(RagDollData *);
    static unsigned char CountRagDollBones(NiNode *);
};   // 0x20
