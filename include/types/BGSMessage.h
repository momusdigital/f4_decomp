// BGSMessage: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSSimpleList.h"
#include "TESForm.h"
#include "shared/BGSLocalizedString.h"
#include "types/BSFixedStringCS.h"
#include "types/TESDescription.h"
#include "types/TESFullName.h"

class BGSMenuIcon;
class BSFixedString;
struct MESSAGEBOX_BUTTON;
class TESFile;
class TESQuest;

class BGSMessage : public TESForm, public TESFullName, public TESDescription
{
public:
    virtual ~BGSMessage();
    virtual bool Load(TESFile *);
    virtual void ClearData();
    virtual void InitializeData();
    void InsertButtonAfter(MESSAGEBOX_BUTTON *, MESSAGEBOX_BUTTON *);
    unsigned int GetConvertedDescription(BSFixedString &) const;
    static bool IsValidMessageText(const char *);

    BGSMenuIcon *pIcon;   // 0x48
    TESQuest *pOwnerQuest;   // 0x50
    BSSimpleList<MESSAGEBOX_BUTTON *> ButtonList;   // 0x58
    BSFixedStringCS SWFFile;   // 0x68
    BGSLocalizedString ShortName;   // 0x70
    unsigned int Flags;   // 0x78
    unsigned int DisplayTime;   // 0x7c

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    TESQuest *QOwnerQuest() const;
    void ClearButtonList();
    void AddButton(MESSAGEBOX_BUTTON *);
    void RemoveButton(MESSAGEBOX_BUTTON *);
};   // 0x80
