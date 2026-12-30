// BSAnimNoteListener: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BSAnimNote;
class IBSAnimNoteReceiver;

class BSAnimNoteListener
{
public:
    bool Register(int, IBSAnimNoteReceiver *);
    bool Unregister(int, IBSAnimNoteReceiver *);
    void Update(BSAnimNote *);

    __declspec(align(8)) uint8_t ReceiverA[0x18];   // NiTPrimitiveArray<BSAnimNoteListener::BSAnimReceiverType *>, 0x0

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool UnregisterAll();
};   // 0x18
