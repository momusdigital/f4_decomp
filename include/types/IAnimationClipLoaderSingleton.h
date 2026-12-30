// IAnimationClipLoaderSingleton: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkBool;
class hkbAnimationBindingWithTriggers;
class hkbClipGenerator;
class hkbContext;

class IAnimationClipLoaderSingleton
{
public:
    virtual ~IAnimationClipLoaderSingleton();
    virtual hkbAnimationBindingWithTriggers *GetBindingForClipGeneratorImpl(const hkbContext &, hkbClipGenerator &);
    virtual hkbAnimationBindingWithTriggers *GetBindingForDynamicClipImpl(const hkbContext &, hkbClipGenerator &);
    virtual void DeactivateDynamicClipImpl(const hkbContext &, hkbClipGenerator &);
    virtual hkBool CheckLoadingClipImpl(const hkbContext &, hkbClipGenerator &);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static hkBool CheckLoadingClip(const hkbContext &, hkbClipGenerator &);
};   // 0x8
