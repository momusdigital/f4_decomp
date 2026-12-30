// IMultiActivateUser: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"

struct PickRefUpdateEvent;

class IMultiActivateUser : public BSIntrusiveRefCounted
{
public:
    virtual ~IMultiActivateUser();
    virtual void UpdatePickRef(const PickRefUpdateEvent &);
    virtual void PopulateData();
    virtual void OnButtonRelease(int);
};   // 0x10
