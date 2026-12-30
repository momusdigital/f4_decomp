// IExplosionFactory: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class Explosion;
struct SpawnExplosionData;

class IExplosionFactory
{
public:
    virtual ~IExplosionFactory();
    virtual Explosion *Create(SpawnExplosionData &);
    static void UnregisterFactory(unsigned char);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static IExplosionFactory *GetFactory(unsigned char);
    static void RegisterFactory(unsigned char, IExplosionFactory *);
};   // 0x8
