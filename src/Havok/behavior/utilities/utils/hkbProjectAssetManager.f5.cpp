// Functions of Havok/behavior/utilities/utils/hkbProjectAssetManager in the original source (src: PDB 1.10.155).
#define HKVOLATILE_SPECIAL_MEMBERS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "shared/hkStringMapOperations.h"
#include "types/hkStreamReader.h"
#include "types/hkCriticalSection.h"
#include "types/hkClass.h"
#include "types/hkLocalFrame.h"
#include "types/hkaAnimation.h"

// @f4 0x14198e890  Havok/behavior/utilities/utils/hkbProjectAssetManager.cpp:74
#pragma push_macro("HKB_DECLARE_NON_REF_ALLOCATOR")
#pragma push_macro("HKVOLATILE_SPECIAL_MEMBERS")
// src: PC_PDB_2019 0x14198e890
#define HKVOLATILE_SPECIAL_MEMBERS

class Dummy;
class hkbAnimationBindingWithTriggers;
class hkbAssetBundle : public hkReferencedObject {};
class hkaMirroredSkeleton;
class hkbSymbolIdMap;
class hkbBehaviorGraph;
class hkaAnimationBinding;
class hkaBoneAttachment;
class hkaMeshBinding;

#define HKB_DECLARE_NON_REF_ALLOCATOR(Type) __forceinline void* __cdecl operator new(hk_size_t) { return hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(Type)); } __forceinline void __cdecl operator delete(void* p, hk_size_t) { if (p) { hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(Type)); } } __forceinline void* __cdecl operator new(hk_size_t, void* p) { return p; } __forceinline void __cdecl operator delete(void*, void*) {}


extern "C" const hkClass hkbProjectDataClass;
extern "C" const hkClass hkRootLevelContainerClass;
extern "C" const hkClass hkaAnimationContainerClass;
extern "C" const hkClass hkaSkeletonMapperClass;
extern "C" const hkClass hkbCharacterDataClass;

extern "C" int __cdecl hkError_messageWarning(int id, const char* description, const char* file, int line);
extern "C" void __cdecl hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_setValue(void* map, Dummy* it, hkUlong val);

template <typename Operations, typename Allocator = hkContainerHeapAllocator>
class hkCachedHashMap
{
public:
    typedef Dummy* Iterator;

    hkCachedHashMap(Operations ops = Operations());
    ~hkCachedHashMap();

    Iterator __cdecl getIterator() const;
    hkUlong __cdecl getKey(Iterator it) const;
    Iterator __cdecl getNext(Iterator it) const;
    hkBool __cdecl isValid(Iterator it) const;
    void __cdecl insert(hkUlong key, hkUlong val);
    Iterator __cdecl findKey(hkUlong key) const;
    __forceinline void setValue(Iterator it, hkUlong val)
    {
        hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_setValue(this, it, val);
    }

protected:
    void* m_elem;
    int m_numElems;
    int m_hashMod;
    Operations m_ops;
};

template <typename V, typename Allocator = hkContainerHeapAllocator>
class hkStringMap
{
public:
    typedef Dummy* Iterator;

    __forceinline hkStringMap() {}
    __forceinline ~hkStringMap() {}

    __forceinline hkBool hasKey(const char* key) const
    {
        return m_map.isValid(m_map.findKey(reinterpret_cast<hkUlong>(key)));
    }
    __forceinline Iterator getIterator() const { return m_map.getIterator(); }
    __forceinline const char* getKey(Iterator it) const { return reinterpret_cast<const char*>(m_map.getKey(it)); }
    __forceinline Iterator getNext(Iterator it) const { return m_map.getNext(it); }
    __forceinline hkBool isValid(Iterator it) const { return m_map.isValid(it); }

protected:
    hkCachedHashMap<hkStringMapOperations, Allocator> m_map;
};

template <typename V, typename Allocator = hkContainerHeapAllocator>
class hkStorageStringMap : public hkStringMap<V, Allocator>
{
public:
    typedef typename hkStringMap<V, Allocator>::Iterator Iterator;

    __forceinline const char* insert(const char* key, V val)
    {
        Iterator it = this->m_map.findKey(reinterpret_cast<hkUlong>(key));
        char* k;
        if (!this->isValid(it))
        {
            k = hkString::strDup(key, Allocator().get(this));
            this->m_map.insert(reinterpret_cast<hkUlong>(k), reinterpret_cast<hkUlong>(val));
        }
        else
        {
            k = reinterpret_cast<char*>(this->m_map.getKey(it));
            this->m_map.setValue(it, reinterpret_cast<hkUlong>(val));
        }
        return k;
    }
};

class hkRootLevelContainer
{
public:
    void* __cdecl findObjectByType(const char* typeName, const void* prevObject = 0) const;
};


class hkaBone
{
public:
    HKB_DECLARE_NON_REF_ALLOCATOR(hkaBone)
    inline hkaBone() : m_lockTranslation(false) {}
    inline hkaBone(const hkaBone& other) { *this = other; }
    inline hkaBone& operator=(const hkaBone& other)
    {
        if (this != &other)
        {
            m_name = other.m_name;
            m_lockTranslation = other.m_lockTranslation;
        }
        return *this;
    }
    hkStringPtr m_name;
    hkBool m_lockTranslation;
};

class hkaSkeleton : public hkReferencedObject
{
public:
    struct LocalFrameOnBone
    {
        HKB_DECLARE_NON_REF_ALLOCATOR(LocalFrameOnBone)
        hkRefPtr<hkLocalFrame> m_localFrame;
        short m_boneIndex;
    };

    struct Partition
    {
        HKB_DECLARE_NON_REF_ALLOCATOR(Partition)
        hkStringPtr m_name;
        short m_startBoneIndex;
        short m_numBones;
    };

    __forceinline hkaSkeleton(const hkaSkeleton& other)
    {
        m_name = other.m_name;
        m_parentIndices = other.m_parentIndices;
        m_bones = other.m_bones;
        m_referencePose = other.m_referencePose;
        m_referenceFloats = other.m_referenceFloats;
        m_floatSlots = other.m_floatSlots;
        m_localFrames = other.m_localFrames;
        m_partitions = other.m_partitions;
    }
    virtual ~hkaSkeleton();

    hkStringPtr m_name;
    hkArray<short, hkContainerHeapAllocator> m_parentIndices;
    hkArray<hkaBone, hkContainerHeapAllocator> m_bones;
    hkArray<hkQsTransformf, hkContainerHeapAllocator> m_referencePose;
    hkArray<float, hkContainerHeapAllocator> m_referenceFloats;
    hkArray<hkStringPtr, hkContainerHeapAllocator> m_floatSlots;
    hkArray<LocalFrameOnBone, hkContainerHeapAllocator> m_localFrames;
    hkArray<Partition, hkContainerHeapAllocator> m_partitions;
};

class hkaSkeletonMapperData
{
public:
    hkRefPtr<const hkaSkeleton> m_skeletonA;
    hkRefPtr<const hkaSkeleton> m_skeletonB;
    char _pad[0xa0];
};

class hkaSkeletonMapper : public hkReferencedObject
{
public:
    hkaSkeletonMapper(const hkaSkeletonMapperData& mapping);
    virtual ~hkaSkeletonMapper();

    hkaSkeletonMapperData m_mapping;
};

class hkaAnimationContainer : public hkReferencedObject
{
public:
    virtual ~hkaAnimationContainer();
    hkArray<hkRefPtr<hkaSkeleton>, hkContainerHeapAllocator> m_skeletons;
    char _pad[0x40];
};

class hkbAssetLoader : public hkReferencedObject
{
public:
    virtual ~hkbAssetLoader();
    virtual void* loadAsset(const char* rootPath, const char* filename, const hkClass& refClass) = 0;
    virtual void unloadAsset(const char* rootPath, const char* filename) = 0;
    virtual void* loadAssetFromStream(const char* rootPath, const char* filename, hkStreamReader* stream, const hkClass& refClass) = 0;
    virtual void* loadUniqueAsset(const char* rootPath, const char* filename, const hkClass& refClass);
    virtual void unloadUniqueAsset(const char* rootPath, const char* filename, void* asset);
};

class hkbScriptAssetLoader : public hkReferencedObject
{
public:
    virtual ~hkbScriptAssetLoader();
    virtual void loadScript(const char* filePath, bool forceReload);
    virtual void clearEntries();
};

class hkbRagdollInterface : public hkReferencedObject
{
public:
    virtual ~hkbRagdollInterface();
    virtual bool isInWorld() const = 0;
    virtual hkbRagdollInterface* clone() const = 0;
    virtual void scaleBy(float scale) = 0;
    virtual hkReferencedObject* getRigidBodyOfBone(int boneIndex) const = 0;
    virtual hkReferencedObject* getConstraintOfBone(int boneIndex) const = 0;
    virtual void updateConstraints() = 0;
    virtual const hkaSkeleton* getSkeleton() const = 0;
    virtual void setSkeleton(hkaSkeleton* skeleton) = 0;
};

class hkbCharacterSetup;

class hkbPhysicsInterface : public hkReferencedObject
{
public:
    virtual ~hkbPhysicsInterface();
    virtual hkbRagdollInterface* createRagdollInterface(const hkbCharacterSetup* characterSetup, const hkRootLevelContainer& rootLevelContainer) = 0;
};

class hkbAnimationBindingSet : public hkReferencedObject
{
public:
    inline hkbAnimationBindingSet() {}
    virtual ~hkbAnimationBindingSet();

    hkArray<hkbAnimationBindingWithTriggers*, hkContainerHeapAllocator> m_bindings;
    hkArray<hkRefPtr<hkbAssetBundle>, hkContainerHeapAllocator> m_assetBundles;
};

struct hkbAssetBundleStringData
{
    hkStringPtr m_bundleName;
    hkArray<hkStringPtr, hkContainerHeapAllocator> m_assetNames;
};

class hkbCharacterStringData : public hkReferencedObject
{
public:
    virtual ~hkbCharacterStringData();
    char _pad10[0x20];
    hkArray<hkbAssetBundleStringData, hkContainerHeapAllocator> m_animationBundleNameData;
    hkArray<hkbAssetBundleStringData, hkContainerHeapAllocator> m_animationBundleFilenameData;
    char _pad50[0x50];
    hkStringPtr m_name;
    hkStringPtr m_rigName;
    hkStringPtr m_ragdollName;
    hkStringPtr m_behaviorFilename;
    hkStringPtr m_luaScriptOnCharacterActivated;
    hkStringPtr m_luaScriptOnCharacterDeactivated;
    hkArray<hkStringPtr, hkContainerHeapAllocator> m_luaFiles;
};

class hkbCharacterData : public hkReferencedObject
{
public:
    virtual ~hkbCharacterData();
    char _pad10[0xa0];
    hkRefPtr<hkbCharacterStringData> m_stringData;
    char _padB8[0x28];
    float m_scale;
    short m_numHands;
    short m_numFloatSlots;
};

class hkbCharacterSetup : public hkReferencedObject
{
public:
    hkbCharacterSetup();
    virtual ~hkbCharacterSetup();

    void __cdecl setData(hkbCharacterData* data);
    void __cdecl setUnscaledSkeleton(const hkaSkeleton* skeleton);

    hkArray<hkRefPtr<const hkaSkeletonMapper>, hkContainerHeapAllocator> m_retargetingSkeletonMappers;
    hkRefPtr<const hkaSkeleton> m_animationSkeleton;
    hkRefPtr<const hkaSkeletonMapper> m_ragdollToAnimationSkeletonMapper;
    hkRefPtr<const hkaSkeletonMapper> m_animationToRagdollSkeletonMapper;
    hkRefPtr<hkbAnimationBindingSet> m_animationBindingSet;
    hkRefPtr<hkbCharacterData> m_data;
    hkRefPtr<const hkaSkeleton> m_unscaledAnimationSkeleton;
    hkRefPtr<hkaMirroredSkeleton> m_mirroredSkeleton;
    hkRefPtr<hkbSymbolIdMap> m_characterPropertyIdMap;
    hkCriticalSection* m_criticalSection;
};

class hkbProjectStringData : public hkReferencedObject
{
public:
    virtual ~hkbProjectStringData();
    hkArray<hkStringPtr, hkContainerHeapAllocator> m_animationFilenames;
    hkArray<hkStringPtr, hkContainerHeapAllocator> m_behaviorFilenames;
    hkArray<hkStringPtr, hkContainerHeapAllocator> m_characterFilenames;
    hkArray<hkStringPtr, hkContainerHeapAllocator> m_eventNames;
    hkStringPtr m_animationPath;
    hkStringPtr m_behaviorPath;
    hkStringPtr m_characterPath;
    hkStringPtr m_scriptsPath;
    hkStringPtr m_fullPathToSource;
    hkStringPtr m_rootPath;
};

class hkbProjectData : public hkReferencedObject
{
public:
    virtual ~hkbProjectData();
    hkVector4f m_worldUpWS;
    hkRefPtr<hkbProjectStringData> m_stringData;
    signed char m_defaultEventMode;
};

class hkbRagdollUtils
{
public:
    static void __cdecl scaleCharacter(hkbCharacterSetup& characterSetup, hkbRagdollInterface* ragdollInterface, hkaSkeleton* ragdollSkeleton, float oldScale, float newScale);
};

class hkbBehaviorLinkingUtils
{
public:
    static void __cdecl compileExpressions(hkbBehaviorGraph* behaviorGraph, bool isLinking);
};

class hkbBehaviorLoadingUtils
{
public:
    static hkbBehaviorGraph* __cdecl loadBehavior(const char* rootPath, const char* filename, hkbAssetLoader& assetLoader, hkStringMap<hkbBehaviorGraph*, hkContainerHeapAllocator>& behaviors);
    static void __cdecl loadRetargetingSkeletonMappers(hkbCharacterSetup* characterSetup, hkbAssetLoader& assetLoader, const char* rootPath, hkArray<hkStringPtr, hkContainerHeapAllocator>& loadedFiles);
};

class hkbProjectAssetManager : public hkReferencedObject
{
public:
    struct CharacterInfo
    {
        HKB_DECLARE_NON_REF_ALLOCATOR(CharacterInfo)
        CharacterInfo();
        ~CharacterInfo();

        hkRefPtr<hkbCharacterSetup> m_characterSetup;
        hkRefPtr<hkbRagdollInterface> m_ragdollInterface;
        hkStringPtr m_projectName;
    };

    struct ProjectDependencies
    {
        HKB_DECLARE_NON_REF_ALLOCATOR(ProjectDependencies)
        hkArray<hkStringPtr, hkContainerHeapAllocator> m_dependentFiles;
    };

    struct AnimationBindingSetInfo;

    virtual ~hkbProjectAssetManager();
    hkBool __cdecl loadProject(const char* filename);

    static void __cdecl getFullNormalizedPath(const char* rootPath, const char* filename, hkStringBuf& fullPathOut);

private:
    AnimationBindingSetInfo* __cdecl accessAnimationBindingSetInfo(hkbAnimationBindingSet* bindingSet, CharacterInfo* characterInfo);

    hkStorageStringMap<hkbProjectData*, hkContainerHeapAllocator> m_projectDatas;
    hkStorageStringMap<hkbBehaviorGraph*, hkContainerHeapAllocator> m_behaviorGraphs;
    hkStorageStringMap<CharacterInfo*, hkContainerHeapAllocator> m_characterInfos;
    char m_animationBindingSetInfos[16];
    hkRefPtr<hkbAssetLoader> m_behaviorAssetLoader;
    hkRefPtr<hkbPhysicsInterface> m_physicsInterface;
    char m_animationAssetsToLoadCountMap[16];
    signed char m_managementMode;
    hkStorageStringMap<ProjectDependencies*, hkContainerHeapAllocator> m_projectDependencies;
    hkRefPtr<hkbScriptAssetLoader> m_scriptLoader;
};

hkBool hkbProjectAssetManager::loadProject(const char* filename)
{
    hkStringBuf rootPath(filename);
    hkStringBuf projectName(filename);

    int lastSlash = hkString::lastIndexOf(filename, '/');
    int lastBackSlash = hkString::lastIndexOf(filename, '\\');
    int lastSep = hkMath::max2(lastBackSlash, lastSlash);
    if (lastSep == -1)
    {
        return false;
    }

    rootPath.slice(0, lastSep + 1);
    projectName.chompStart(lastSep + 1);

    hkbProjectData* projectData;
    {
        projectData = static_cast<hkbProjectData*>(
            m_behaviorAssetLoader->loadAsset(rootPath, projectName, hkbProjectDataClass));

        if (!projectData || projectData->m_stringData->m_characterFilenames.getSize() == 0)
        {
            hkStringBuf fullProjectPath;
            getFullNormalizedPath(rootPath, projectName, fullProjectPath);
            return false;
        }

        if (m_projectDatas.hasKey(projectName))
        {
            projectData->removeReference();
            {
                char reportBuf[512];
                hkErrStream ostr(reportBuf, sizeof(reportBuf));
                ostr << "Project already loaded.";
                hkError::messageReport(0x360b4b37, reportBuf, "Utils\\hkbProjectAssetManager.cpp", 0x6d);
            }
            return true;
        }

        m_projectDatas.insert(projectName, projectData);

        projectData->m_stringData->m_rootPath = rootPath;

        hkStringBuf scriptPath(rootPath);
        scriptPath.append(projectData->m_stringData->m_scriptsPath);
        scriptPath.pathNormalize();
        projectData->m_stringData->m_scriptsPath = scriptPath;
    }

    ProjectDependencies* deps = new ProjectDependencies();

    hkbProjectStringData* projectStringData = projectData->m_stringData;

    hkStringBuf characterPath;
    characterPath.setJoin(rootPath, projectStringData->m_characterPath);

    for (int i = 0; i < projectStringData->m_characterFilenames.getSize(); ++i)
    {
        hkStringBuf characterName(projectStringData->m_characterFilenames[i]);
        characterName.pathBasename();

        CharacterInfo* charInfo = new CharacterInfo();
        hkbCharacterSetup* charSetup = new hkbCharacterSetup();
        hkbAnimationBindingSet* bindingSet = new hkbAnimationBindingSet();
        charSetup->m_animationBindingSet.setAndDontIncrementRefCount(bindingSet);
        charInfo->m_characterSetup.setAndDontIncrementRefCount(charSetup);
        charInfo->m_projectName = projectName;

        hkbCharacterData* charData = 0;
        {
            charData = static_cast<hkbCharacterData*>(
                m_behaviorAssetLoader->loadAsset(characterPath, projectStringData->m_characterFilenames[i], hkbCharacterDataClass));

            hkStringBuf fullCharacterPath;
            getFullNormalizedPath(characterPath, projectStringData->m_characterFilenames[i], fullCharacterPath);

            if (!charData)
            {
                {
                    char assertBuf[512];
                    hkErrStream ostr(assertBuf, sizeof(assertBuf));
                    ostr << "Cannot load character file: " << fullCharacterPath;
                    hkError_messageWarning(0x7e96cb35, assertBuf, "Utils\\hkbProjectAssetManager.cpp", 0x9b);
                }
                delete charInfo;
                continue;
            }

            deps->m_dependentFiles.pushBack(fullCharacterPath.cString());

            hkbCharacterStringData* charStringData = charData->m_stringData;
            hkStringBuf animationPath;
            animationPath.setJoin(rootPath, projectStringData->m_animationPath);

            for (int j = 0; j < charStringData->m_animationBundleNameData.getSize(); ++j)
            {
                const hkbAssetBundleStringData& bundleData = charStringData->m_animationBundleNameData[j];
                const char* bundleName = bundleData.m_bundleName;
                if (bundleName != 0)
                {
                    if (j < charStringData->m_animationBundleFilenameData.getSize() &&
                        charStringData->m_animationBundleFilenameData[j].m_bundleName.cString() != 0)
                    {
                        bundleName = charStringData->m_animationBundleFilenameData[j].m_bundleName;
                    }
                    hkStringBuf fullPath;
                    getFullNormalizedPath(animationPath, bundleName, fullPath);
                    deps->m_dependentFiles.pushBack(fullPath.cString());
                }
                else if (j == 0)
                {
                    for (int k = 0; k < bundleData.m_assetNames.getSize(); ++k)
                    {
                        const char* animName = bundleData.m_assetNames[k];
                        if (charStringData->m_animationBundleFilenameData.getSize() != 0 &&
                            k < charStringData->m_animationBundleFilenameData[0].m_assetNames.getSize() &&
                            charStringData->m_animationBundleFilenameData[0].m_assetNames[k].cString() != 0)
                        {
                            animName = charStringData->m_animationBundleFilenameData[0].m_assetNames[k];
                        }
                        hkStringBuf fullPath;
                        getFullNormalizedPath(animationPath, animName, fullPath);
                        deps->m_dependentFiles.pushBack(fullPath.cString());
                    }
                }
            }

            charSetup->setData(charData);
            charData->removeReference();
        }

        accessAnimationBindingSetInfo(charSetup->m_animationBindingSet, charInfo);

        {
            const char* rigName = charData->m_stringData->m_rigName;
            if (!rigName)
            {
                {
                    char assertBuf[512];
                    hkErrStream ostr(assertBuf, sizeof(assertBuf));
                    ostr << "Rig filename for character " << projectStringData->m_characterFilenames[i].cString() << "is null.";
                    hkError_messageWarning(0x71b26ac8, assertBuf, "Utils\\hkbProjectAssetManager.cpp", 0xdd);
                }
                delete charInfo;
                continue;
            }

            hkStringBuf fullRigPath;
            getFullNormalizedPath(characterPath, rigName, fullRigPath);

            hkRootLevelContainer* rigContainer = static_cast<hkRootLevelContainer*>(
                m_behaviorAssetLoader->loadAsset(characterPath, rigName, hkRootLevelContainerClass));

            if (!rigContainer)
            {
                {
                    char assertBuf[512];
                    hkErrStream ostr(assertBuf, sizeof(assertBuf));
                    ostr << "Cannot load skeleton file: " << fullRigPath;
                    hkError_messageWarning(0x613b745a, assertBuf, "Utils\\hkbProjectAssetManager.cpp", 0xe7);
                }
                delete charInfo;
                continue;
            }

            deps->m_dependentFiles.pushBack(fullRigPath.cString());

            hkaAnimationContainer* animContainer = static_cast<hkaAnimationContainer*>(
                rigContainer->findObjectByType(hkaAnimationContainerClass.getName()));
            charSetup->m_animationSkeleton = animContainer->m_skeletons[0];
        }

        {
            hkStringPtr ragdollName = charData->m_stringData->m_ragdollName;
            if (ragdollName != 0 && m_physicsInterface != 0)
            {
                hkRootLevelContainer* ragdollContainer;
                if (charData->m_scale == 1.0f)
                {
                    ragdollContainer = static_cast<hkRootLevelContainer*>(
                        m_behaviorAssetLoader->loadAsset(characterPath, ragdollName, hkRootLevelContainerClass));
                }
                else
                {
                    ragdollContainer = static_cast<hkRootLevelContainer*>(
                        m_behaviorAssetLoader->loadUniqueAsset(characterPath, ragdollName, hkRootLevelContainerClass));
                }

                hkStringBuf fullRagdollPath;
                getFullNormalizedPath(characterPath, ragdollName, fullRagdollPath);
                deps->m_dependentFiles.pushBack(fullRagdollPath.cString());

                if (ragdollContainer != 0)
                {
                    hkbRagdollInterface* ragdoll = m_physicsInterface->createRagdollInterface(charSetup, *ragdollContainer);
                    if (ragdoll != 0)
                    {
                        hkaSkeletonMapper* mapper1 = static_cast<hkaSkeletonMapper*>(
                            ragdollContainer->findObjectByType(hkaSkeletonMapperClass.getName()));
                        hkaSkeletonMapper* mapper2 = static_cast<hkaSkeletonMapper*>(
                            ragdollContainer->findObjectByType(hkaSkeletonMapperClass.getName(), mapper1));

                        if (mapper1->m_mapping.m_skeletonA == ragdoll->getSkeleton())
                        {
                            charSetup->m_ragdollToAnimationSkeletonMapper = mapper1;
                            charSetup->m_animationToRagdollSkeletonMapper = mapper2;
                        }
                        else
                        {
                            charSetup->m_animationToRagdollSkeletonMapper = mapper1;
                            charSetup->m_ragdollToAnimationSkeletonMapper = mapper2;
                        }

                        charInfo->m_ragdollInterface.setAndDontIncrementRefCount(ragdoll);
                    }
                }
                else
                {
                    char assertBuf[512];
                    hkErrStream ostr(assertBuf, sizeof(assertBuf));
                    ostr << "Ragdoll file failed to load: " << fullRagdollPath;
                    hkError_messageWarning(0x5093baad, assertBuf, "Utils\\hkbProjectAssetManager.cpp", 0x114);
                }
            }
        }

        if (charData->m_scale != 1.0f)
        {
            hkbRagdollInterface* ragdoll = charInfo->m_ragdollInterface;
            charSetup->setUnscaledSkeleton(charSetup->m_animationSkeleton);

            hkaSkeleton* newAnimSkel = new hkaSkeleton(*charSetup->m_animationSkeleton);
            charSetup->m_animationSkeleton.setAndDontIncrementRefCount(newAnimSkel);

            hkaSkeleton* newRagdollSkel = 0;
            if (ragdoll != 0)
            {
                hkaSkeletonMapper* animToRagdoll = new hkaSkeletonMapper(
                    charSetup->m_animationToRagdollSkeletonMapper->m_mapping);
                hkaSkeletonMapper* ragdollToAnim = new hkaSkeletonMapper(
                    charSetup->m_ragdollToAnimationSkeletonMapper->m_mapping);

                newRagdollSkel = new hkaSkeleton(*ragdoll->getSkeleton());

                ragdollToAnim->m_mapping.m_skeletonA = newRagdollSkel;
                animToRagdoll->m_mapping.m_skeletonB = newRagdollSkel;

                ragdoll->setSkeleton(newRagdollSkel);

                ragdollToAnim->m_mapping.m_skeletonB = charSetup->m_animationSkeleton;
                animToRagdoll->m_mapping.m_skeletonA = charSetup->m_animationSkeleton;

                newRagdollSkel->removeReference();

                charSetup->m_ragdollToAnimationSkeletonMapper.setAndDontIncrementRefCount(ragdollToAnim);
                charSetup->m_animationToRagdollSkeletonMapper.setAndDontIncrementRefCount(animToRagdoll);
            }

            hkbRagdollUtils::scaleCharacter(*charSetup, ragdoll, newRagdollSkel, 1.0f, charData->m_scale);
        }

        hkArray<hkStringPtr, hkContainerHeapAllocator> loadedFiles;
        hkbBehaviorLoadingUtils::loadRetargetingSkeletonMappers(charSetup, *m_behaviorAssetLoader, characterPath, loadedFiles);

        m_characterInfos.insert(characterName, charInfo);

        for (int j = 0; j < loadedFiles.getSize(); ++j)
        {
            hkStringBuf fullBehaviorPath;
            getFullNormalizedPath(characterPath, loadedFiles[j], fullBehaviorPath);
            deps->m_dependentFiles.pushBack(fullBehaviorPath.cString());
        }

        hkbCharacterStringData* charStr = charData->m_stringData;
        for (int j = 0; j < charStr->m_luaFiles.getSize(); ++j)
        {
            hkStringBuf finalPath;
            getFullNormalizedPath(projectData->m_stringData->m_scriptsPath, charStr->m_luaFiles[j], finalPath);
            m_scriptLoader->loadScript(finalPath, false);
        }
    }

    hkStringMap<hkbBehaviorGraph*, hkContainerHeapAllocator> behaviors;
    hkStringBuf behaviorPath(rootPath);
    behaviorPath += projectStringData->m_behaviorPath;

    for (int i = 0; i < projectStringData->m_behaviorFilenames.getSize(); ++i)
    {
        hkStringBuf behaviorName(projectStringData->m_behaviorFilenames[i]);
        behaviorName.pathBasename();

        hkbBehaviorGraph* bg = hkbBehaviorLoadingUtils::loadBehavior(
            behaviorPath, projectStringData->m_behaviorFilenames[i], *m_behaviorAssetLoader, behaviors);
        if (bg != 0)
        {
            hkbBehaviorLinkingUtils::compileExpressions(bg, false);
            m_behaviorGraphs.insert(behaviorName, bg);
        }
    }

    for (hkStringMap<hkbBehaviorGraph*, hkContainerHeapAllocator>::Iterator it = behaviors.getIterator();
         behaviors.isValid(it);
         it = behaviors.getNext(it))
    {
        hkStringBuf fullBehaviorPath;
        hkStringPtr behaviorFilename(behaviors.getKey(it));
        getFullNormalizedPath(behaviorPath, behaviorFilename, fullBehaviorPath);
        deps->m_dependentFiles.pushBack(fullBehaviorPath.cString());
    }

    hkStringBuf fullProjectPath;
    getFullNormalizedPath(rootPath, projectName, fullProjectPath);
    m_projectDependencies.insert(fullProjectPath, deps);

    return true;
}
#pragma pop_macro("HKB_DECLARE_NON_REF_ALLOCATOR")
#pragma pop_macro("HKVOLATILE_SPECIAL_MEMBERS")
