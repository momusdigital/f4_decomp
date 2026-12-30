// BGSSaveLoadQueuedSubBufferMap: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BGSLoadFormBuffer;
class TESForm;

class BGSSaveLoadQueuedSubBufferMap
{
public:
    void QueueSubBuffer(int, BGSLoadFormBuffer *, TESForm *);
    void ClearQueuedSubBuffer(TESForm *);

    __declspec(align(8)) uint8_t QueuedSubBuffers[0x90];   // BSTHashMap<TESForm *,BGSLoadGameSubBuffer,BSTDefaultScatterTable>[144], 0x0

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void LoadAllQueuedSubBuffers();
    void LoadQueuedSubBuffers(int);
};   // 0x90
