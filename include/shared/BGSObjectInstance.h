#pragma once
#include "f4_common.h"

// BGSObjectInstance // src: PDB 1.10.155
class BGSLoadFormBuffer;
class BGSLoadGameBuffer;
class BGSSaveFormBuffer;
class BGSSaveGameBuffer;
class TESForm;
class TESObjectREFR;
struct BGSObjectInstance
{
	void* pObject;
	void* spInstanceData; // BSTSmartPointer<TBO_InstanceData>, just the raw pointer

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    TESForm *QObject() const;
    bool IsValid() const;
    void SaveGame(BGSSaveFormBuffer *) const;
    void SaveGame(BGSSaveGameBuffer *, TESObjectREFR *, bool) const;
    void LoadGame(BGSLoadFormBuffer *);
    void LoadGame(BGSLoadGameBuffer *, TESObjectREFR *);
};
