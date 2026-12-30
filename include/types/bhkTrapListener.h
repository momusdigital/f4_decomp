// bhkTrapListener: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class bhkWorld;
class hknpBSWorld;
struct hknpBodyId;
struct hknpCollisionResult;
class hknpWorld;

class bhkTrapListener
{
public:
    virtual void Update(float);
    virtual bool contactPointAddedCallback(const hknpCollisionResult &);
    virtual bool contactPointRemovedCallback(const hknpCollisionResult &);
    virtual void onBodyRemovedSignalImpl(hknpBSWorld *, hknpBodyId);
    virtual void onBodyAddedSignalImpl(hknpBSWorld *, hknpBodyId);
    void onBodyRemovedSignal(hknpWorld *, hknpBodyId);
    void onBodyAddedSignal(hknpWorld *, hknpBodyId);

    const bhkWorld *pWorld;   // 0x8
};   // 0x10
