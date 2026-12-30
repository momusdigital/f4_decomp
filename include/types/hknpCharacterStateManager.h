// hknpCharacterStateManager: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

class hknpCharacterState;

class hknpCharacterStateManager : public hkReferencedObject
{
public:
    virtual ~hknpCharacterStateManager();
    void registerState(hknpCharacterState *, int);
    hknpCharacterState *getState(int) const;

    hknpCharacterState *m_states[11];   // 0x10
};   // 0x68
