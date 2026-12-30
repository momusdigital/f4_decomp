// hkbProjectAssetManager: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

class hkBool;
class hkStringBuf;
class hkbAnimationBindingSet;
class hkbAssetLoader;
class hkbBehaviorGraph;
class hkbCharacter;
class hkbCharacterData;
class hkbCharacterSetup;
class hkbPhysicsInterface;
class hkbProjectData;
class hkbScriptAssetLoader;
class hkbSymbolLinker;
class hkbWorld;

class hkbProjectAssetManager : public hkReferencedObject
{
public:
    virtual ~hkbProjectAssetManager();
    hkBool loadProject(const char *);
    void linkAll(hkbWorld *);
    void linkAll(hkbSymbolLinker *, hkbSymbolLinker *, hkbSymbolLinker *, hkbSymbolLinker *);
    hkbCharacter *createCharacter(const char *, hkbWorld *, int, void *, void *, void *, hkbAnimationBindingSet *);
    hkbCharacter *createCharacter(const char *, const char *, const char *, hkbWorld *, int, void *, void *, void *, hkbAnimationBindingSet *);
    const hkbCharacterData *findCharacterData(const char *) const;
    const hkbCharacterSetup *findCharacterSetup(const char *) const;
    void setAssetLoader(hkbAssetLoader *);
    hkbScriptAssetLoader *accessScriptAssetLoader() const;
    void setScriptAssetLoader(hkbScriptAssetLoader *);
    void loadAnimations(hkbCharacter &, void *, void *, void *);
    void loadAnimations(const char *, void *, void *, void *);
    void unloadAnimations(hkbCharacter &, void *, void *);
    void unloadAnimations(const char *, void *, void *);
    void clearAssets();
    static void getFullNormalizedPath(const char *, const char *, hkStringBuf &);
    static bool isPathAbsolute(const char *);
    void setPhysicsInterface(hkbPhysicsInterface *);
    void init(hkbAssetLoader *, hkbPhysicsInterface *, int);
    void loadOrUnloadAnimationsInternal(hkBool, const hkbProjectData *, const hkbCharacterSetup *, hkbAnimationBindingSet *, void *, void *, void *);
    void unloadCharacterInstanceInternal(hkbCharacter *);
    void *getAnimationBindingSetInfo(hkbAnimationBindingSet *);
    void *accessAnimationBindingSetInfo(hkbAnimationBindingSet *, void *);
    void unlinkBehavior(hkbBehaviorGraph *);

    __declspec(align(8)) uint8_t m_projectDatas[0x18];   // hkStorageStringMap<hkbProjectData *,hkContainerHeapAllocator>, 0x10
    __declspec(align(8)) uint8_t m_behaviorGraphs[0x18];   // hkStorageStringMap<hkbBehaviorGraph *,hkContainerHeapAllocator>, 0x28
    __declspec(align(8)) uint8_t m_characterInfos[0x18];   // hkStorageStringMap<hkbProjectAssetManager::CharacterInfo *,hkContainerHeapAllocator>, 0x40
    __declspec(align(8)) uint8_t m_animationBindingSetInfos[0x10];   // hkPointerMap<hkbAnimationBindingSet const *,hkbProjectAssetManager::AnimationBindingSetInf, 0x58
    __declspec(align(8)) uint8_t m_behaviorAssetLoader[0x8];   // hkRefPtr<hkbAssetLoader>, 0x68
    __declspec(align(8)) uint8_t m_physicsInterface[0x8];   // hkRefPtr<hkbPhysicsInterface>, 0x70
    __declspec(align(8)) uint8_t m_animationAssetsToLoadCountMap[0x10];   // hkPointerMap<void *,int,hkContainerHeapAllocator>, 0x78
    uint8_t m_managementMode[0x1];   // hkEnum<enum hkbProjectAssetManager::AssetManagementMode,signed char>, 0x88
    __declspec(align(8)) uint8_t m_projectDependencies[0x18];   // hkStorageStringMap<hkbProjectAssetManager::ProjectDependencies *,hkContainerHeapAllocator>, 0x90
    __declspec(align(8)) uint8_t m_scriptLoader[0x8];   // hkRefPtr<hkbScriptAssetLoader>, 0xa8

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void linkCharacter(const char *, hkbWorld *);
    void linkBehavior(const char *, hkbWorld *);
    hkbBehaviorGraph *findBehavior(const char *) const;
};   // 0xb0
