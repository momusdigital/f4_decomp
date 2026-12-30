// hkbBehaviorLoadingUtils: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkBool;
class hkaAnimationBinding;
class hkaSkeleton;
class hkbAnimationBindingSet;
class hkbAnimationBindingWithTriggers;
class hkbAssetLoader;
class hkbBehaviorGraph;
class hkbCharacterStringData;

class hkbBehaviorLoadingUtils
{
public:
    static void loadClips(const hkbCharacterStringData *, hkbAnimationBindingSet *, hkbAssetLoader &, hkbBehaviorGraph *, const hkaSkeleton &, const char *, void *, void *, void *);
    static hkBool loadAnimations(const hkbCharacterStringData *, hkbAnimationBindingSet *, hkbAssetLoader &, const hkaSkeleton &, const char *, void *, void *, void *, void *);
    static hkBool unloadAnimations(const hkbCharacterStringData *, hkbAnimationBindingSet *, hkbAssetLoader &, const char *, void *, void *, void *);
    static bool assignAnimationBinding(hkbAnimationBindingWithTriggers *, hkaAnimationBinding *, void *, const hkaSkeleton &);
};   // 0x1
