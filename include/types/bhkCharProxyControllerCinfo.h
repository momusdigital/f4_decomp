// bhkCharProxyControllerCinfo: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/bhkCharacterControllerCinfo.h"
#include "types/hknpCharacterProxyCinfo.h"

class bhkCharProxyControllerCinfo : public bhkCharacterControllerCinfo
{
public:
    virtual ~bhkCharProxyControllerCinfo();

    hknpCharacterProxyCinfo ProxyInfo;   // 0xa0
};   // 0x150
