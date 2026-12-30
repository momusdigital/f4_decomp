// hknpContactImpulseClippedEventCreator: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "hknpCollisionTypes.h"

struct hknpCdBody;
class hknpModifierSharedData;
class hknpSimulationThreadContext;

class hknpContactImpulseClippedEventCreator : public hknpModifier
{
public:
    virtual ~hknpContactImpulseClippedEventCreator();
    virtual void manifoldCreatedCallback(const hknpSimulationThreadContext &, const hknpModifierSharedData &, const hknpCdBody &, const hknpCdBody &, void *);
};   // 0x8
