// ITempEffectFactory: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BSTempEffect;

class ITempEffectFactory
{
public:
    virtual ~ITempEffectFactory();
    virtual BSTempEffect *Create();

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static ITempEffectFactory *GetFactory(unsigned char);
    static void RegisterFactory(unsigned char, ITempEffectFactory *);
    static void UnregisterFactory(unsigned char);
};   // 0x8
