// BGSMessageIcon: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BaseFormComponent.h"
#include "types/TESIcon.h"

class BaseFormComponent;
class TESFile;

class BGSMessageIcon : public BaseFormComponent
{
public:
    virtual ~BGSMessageIcon();
    static void LoadMessageIcon(BGSMessageIcon *, TESFile *);
    virtual void CopyComponent(BaseFormComponent *);
    void SetMessageIconTextureName(const char *);

    TESIcon Icon;   // 0x8

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    unsigned int GetMessageIconTextureNameLength() const;
};   // 0x18
