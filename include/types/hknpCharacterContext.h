// hknpCharacterContext: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"
#include "types/hkBool.h"
#include "types/hkVector4f.h"

struct hknpCharacterInput;
struct hknpCharacterOutput;
class hknpCharacterStateManager;

class hknpCharacterContext : public hkReferencedObject
{
public:
    virtual ~hknpCharacterContext();
    int getState() const;
    void update(const hknpCharacterInput &, hknpCharacterOutput &);
    const hknpCharacterStateManager *getCharacterStateManager() const;

    int m_characterType;   // 0x10
    const hknpCharacterStateManager *m_stateManager;   // 0x18
    int m_currentState;   // 0x20
    int m_previousState;   // 0x24
    hkBool m_filterEnable;   // 0x28
    float m_maxLinearAcceleration;   // 0x2c
    float m_maxLinearSpeed;   // 0x30
    float m_gain;   // 0x34
    hkVector4f m_previousSurfaceVelocity;   // 0x40
    int m_numUpdatesInCurrentState;   // 0x50

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void setState(int);
    void setState(int, const hknpCharacterInput &, hknpCharacterOutput &);
};   // 0x60
