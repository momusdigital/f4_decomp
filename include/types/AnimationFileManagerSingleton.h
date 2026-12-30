// AnimationFileManagerSingleton: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTSingletonSDM.h"
#include "types/IAnimationClipLoaderSingleton.h"

class BSFixedString;
class hkbAnimationBindingWithTriggers;
class hkbClipGenerator;
class hkbContext;

class BSAnimationGraphManager;
class AnimationFileManagerSingleton : public IAnimationClipLoaderSingleton, public BSTSingletonSDM<AnimationFileManagerSingleton,BSTSingletonSDMOpStaticBuffer>
{
public:
    virtual ~AnimationFileManagerSingleton();
    static void KillSDM();
    bool LoadSavedIdle(const BSFixedString &, unsigned __int64) const;
    void Update();
    virtual hkbAnimationBindingWithTriggers *GetBindingForDynamicClipImpl(const hkbContext &, hkbClipGenerator &);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static void InitSDM();
    bool ClearAllLoadedIdlesForGraphManager(const BSAnimationGraphManager &);
};   // 0x10
