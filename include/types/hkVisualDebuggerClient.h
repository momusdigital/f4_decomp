// hkVisualDebuggerClient: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkServerProcessHandler;
class hkSocket;

struct hkVisualDebuggerClient
{
public:
    hkSocket *m_socket;   // 0x0
    hkServerProcessHandler *m_processHandler;   // 0x8
};   // 0x10
