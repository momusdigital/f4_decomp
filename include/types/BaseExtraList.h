// BaseExtraList: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BSExtraData;

class BaseExtraList
{
public:
    void SetHasExtra(unsigned char);
    void ClearHasExtra(unsigned char);
    static BSExtraData *GetLastExtra(const BaseExtraList *, int);
    static void CheckDirty();
    void RemoveAll(bool);
    void RemoveAllDefault(bool);
    BSExtraData *AddExtra(BSExtraData *);
    bool RemoveExtra(unsigned char);
    void RemoveExtra(BSExtraData *, bool);
    BSExtraData *UnlinkExtra(unsigned char);
    BSExtraData *GetExtraData(unsigned char) const;
    bool HasExtra(unsigned char) const;

    BSExtraData *pHead;   // 0x0
    BSExtraData **ppTail;   // 0x8
    unsigned char *pFlags;   // 0x10

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static void SetLastExtra(const BaseExtraList *, BSExtraData *);
    static void ClearLastExtraAll(BaseExtraList *);
    bool IsExtraListEmpty() const;
    unsigned int ItemsInList() const;
};   // 0x18
