// BGSDebris: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSSimpleList.h"
#include "TESForm.h"
#include "shared/BGSPreloadable.h"

struct BGSDebrisData;
class NiAVObject;
class NiPoint3;
class TESFile;
class TESObjectCELL;
class TESObjectREFR;

class BGSDebris : public TESForm, public BGSPreloadable
{
public:
    virtual ~BGSDebris();
    void SpawnDebris(TESObjectCELL *, const NiPoint3 &, unsigned int, float, TESObjectREFR *) const;
    static bool TestHavokLayer(NiAVObject *);
    static void TestHavokLayer(const char *);
    void TestHavokLayer();
    virtual bool Load(TESFile *);
    bool AddDebrisData(BGSDebrisData *);
    BGSDebrisData *AddDebrisData(char, const char *, char);

    BSSimpleList<BGSDebrisData *> DataList;   // 0x28

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void RemoveDebrisData(BGSDebrisData *);
};   // 0x38
