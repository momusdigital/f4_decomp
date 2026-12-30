// hknpActionManager: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

struct hkResult;
class hknpAction;
class hknpWorld;

class hknpActionManager : public hkReferencedObject
{
public:
    virtual ~hknpActionManager();
    hkResult addAction(hknpAction *);
    hkResult removeAction(hknpAction *);
    bool isActionAdded(hknpAction *) const;
    void applyActions(float);

    hknpWorld *m_world;   // 0x10
    __declspec(align(8)) uint8_t m_actions[0x10];   // hkArray<hkRefPtr<hknpAction>,hkContainerHeapAllocator>, 0x18
    __declspec(align(8)) uint8_t m_bodies[0x18];   // hkBitField, 0x28
    __declspec(align(8)) uint8_t m_signals[0x10];   // hknpActionManager::Signals, 0x40
};   // 0x50
