// OwnedCameraEffectController: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/OwnedController.h"

class BGSLoadGameBuffer;
class BGSSaveGameBuffer;

class OwnedCameraEffectController : public OwnedController
{
public:
    virtual ~OwnedCameraEffectController();
    virtual bool EffectAttachesToCamera() const;
    virtual bool EffectRotatesWithCamera() const;
    virtual bool GetClearWhenCellIsUnloaded() const;
    virtual void SaveGame(BGSSaveGameBuffer *) const;
    virtual void LoadGame(BGSLoadGameBuffer *);

    bool bInheritRotation;   // 0x28
};   // 0x30
