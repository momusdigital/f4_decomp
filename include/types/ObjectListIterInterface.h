// ObjectListIterInterface: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/BSTArrayConstIterator.h"
#include "shared/BSTArrayIterator.h"

class BGSPackageDataObjectList;
class ObjectListItem;

class ObjectListIterInterface
{
public:
    BSTArrayIterator<ObjectListItem> Begin();
    BSTArrayConstIterator<ObjectListItem> End() const;

    BGSPackageDataObjectList *ObjList;   // 0x0
};   // 0x8
