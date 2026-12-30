// BSAnimNotes: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiObject.h"

class BSAnimNote;
class NiCloningProcess;
class NiObject;
class NiRTTI;

class BSAnimNotes : public NiObject
{
public:
    virtual ~BSAnimNotes();
    virtual const NiRTTI *GetRTTI() const;
    static NiObject *CreateObject();
    void CopyMembers(BSAnimNotes *, NiCloningProcess &);

    BSAnimNote **NoteA;   // 0x10
    unsigned short usNumNotes;   // 0x18
};   // 0x20
