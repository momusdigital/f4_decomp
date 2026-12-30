// CommandEffect: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/ActiveEffect.h"

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class MagicTarget;

class CommandEffect : public ActiveEffect
{
public:
    virtual ~CommandEffect();
    virtual void ClearTargetImpl();
    virtual void OnAdd(MagicTarget *);
    virtual void Update(float);
    virtual void SaveGame(BGSSaveFormBuffer *) const;
    virtual void LoadGame(BGSLoadFormBuffer *);
    virtual void Start();
    virtual void Finish();

    __declspec(align(4)) uint8_t hCommandedActor[0x4];   // BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >, 0x98
};   // 0xa0
