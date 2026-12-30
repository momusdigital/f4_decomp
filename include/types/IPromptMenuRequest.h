// IPromptMenuRequest: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSIntrusiveRefCounted.h"
#include "types/BSFixedStringCS.h"

class IPromptMenuRequest : public BSIntrusiveRefCounted
{
public:
    virtual ~IPromptMenuRequest();
    virtual void onPromptPressed();
    virtual bool Continue();

    BSFixedString strPromptInput;   // 0x10
    BSFixedStringCS strPromptMessage;   // 0x18
    float MessageDurationSecs;   // 0x20
    bool bUseHeldInput;   // 0x24
};   // 0x28
