// MenuCursor: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTSingletonSDM.h"
#include "types/BSInputEventSingleUser.h"

class MenuCursor : public BSTSingletonSDM<MenuCursor,BSTSingletonSDMOpStaticBuffer>, public BSInputEventSingleUser
{
public:
    virtual ~MenuCursor();
    int QCursorX() const;
    int QCursorY() const;
    void CenterCursor();
    void RefreshCursorPos();
    void ForceCenterCursor();
    bool HasCursorConstraints() const;
    void GetCursorConstraints(float &, float &, float &, float &);
    void SetCursorConstraintsRaw(unsigned int, unsigned int, unsigned int, unsigned int);
    void ClearConstraints();
    void RegisterCursor();
    void UnregisterCursor();
    void SetCursorPos(int, int);

    int iCursorPosX;   // 0x24
    int iCursorPosY;   // 0x28
    int iMinCursorX;   // 0x2c
    int iMinCursorY;   // 0x30
    int iMaxCursorX;   // 0x34
    int iMaxCursorY;   // 0x38
    float fLeftConstraintPct;   // 0x3c
    float fRightConstraintPct;   // 0x40
    float fTopConstraintPct;   // 0x44
    float fBottomConstraintPct;   // 0x48
    float fGamepadCursorSpeed;   // 0x4c
    unsigned int uiRegisteredCursors;   // 0x50
    bool bForceOSCursorPos;   // 0x54
    bool _AllowGamepadCursorOverride;   // 0x55

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SetCursorBounds(int, int, int, int);
    void ForceCursorPos(int, int);
    void SetCursorConstraints(float, float, float, float);
    bool GetShouldForceOSCursor();
    void RestoreDefaultGamepadCursorSpeed();
};   // 0x58
