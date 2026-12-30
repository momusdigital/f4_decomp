// hclWorldListener: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hclClothInstance;
class hclCollidable;
class hclWorld;

class hclWorldListener
{
public:
    virtual ~hclWorldListener();
    virtual void clothAddedCallback(hclClothInstance *);
    virtual void clothRemovedCallback(hclClothInstance *);
    virtual void collidableAddedCallback(const hclCollidable *);
    virtual void collidableRemovedCallback(const hclCollidable *);
    virtual void preSimulationCallback(hclWorld *, float);
    virtual void postSimulationCallback(hclWorld *, float);
};   // 0x8
