// VertibirdMenu: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/GameMenuBase.h"

class VertibirdMenu : public GameMenuBase
{
public:
    virtual ~VertibirdMenu();
    static void OnBeginFastTravel();
    static void OnEndFastTravel();
};   // 0xe0
