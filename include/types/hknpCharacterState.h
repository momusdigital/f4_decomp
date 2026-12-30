// hknpCharacterState: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

class hknpCharacterContext;
struct hknpCharacterInput;
struct hknpCharacterOutput;

class hknpCharacterState : public hkReferencedObject
{
public:
    // src: PC_PDB_2019
    enum hknpCharacterStateType
    {
        HK_CHARACTER_ON_GROUND,
        HK_CHARACTER_JUMPING,
        HK_CHARACTER_IN_AIR,
        HK_CHARACTER_CLIMBING,
        HK_CHARACTER_FLYING,
        HK_CHARACTER_USER_STATE_0,
        HK_CHARACTER_USER_STATE_1,
        HK_CHARACTER_USER_STATE_2,
        HK_CHARACTER_USER_STATE_3,
        HK_CHARACTER_USER_STATE_4,
        HK_CHARACTER_USER_STATE_5,
        HK_CHARACTER_MAX_STATE_ID,
    };

    virtual ~hknpCharacterState();
    virtual int getType() const;
    virtual void update(hknpCharacterContext &, const hknpCharacterInput &, hknpCharacterOutput &);
    virtual void change(hknpCharacterContext &, const hknpCharacterInput &, hknpCharacterOutput &);
    virtual void enterState(hknpCharacterContext &, int, const hknpCharacterInput &, hknpCharacterOutput &);
    virtual void leaveState(hknpCharacterContext &, int, const hknpCharacterInput &, hknpCharacterOutput &);
};   // 0x10
