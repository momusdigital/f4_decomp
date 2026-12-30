// IFadeDoneCallback: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"

class IFadeDoneCallback : public BSIntrusiveRefCounted
{
public:
    virtual ~IFadeDoneCallback();
    virtual void OnFadeComplete();
};   // 0x10
