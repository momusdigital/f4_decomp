// Functions of Havok/behavior/utilities/utils/hkbProjectAssetManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "shared/hkStringMapOperations.h"

// @f4 0x14198e6e0  Havok/behavior/utilities/utils/hkbProjectAssetManager.cpp:69
namespace ns_hkbProjectAssetManager_dtor {
// src: PC_PDB_2019 0x14198e6e0

class hkMemoryAllocator {
public:
    virtual void f00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern "C" char hkContainerHeapAllocator_s_alloc[];

struct hkContainerHeapAllocator {
    static __forceinline hkMemoryAllocator& get() {
        return *reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc);
    }
};

class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject {
public:
    virtual void vfn08();
    virtual void vfn10();
    virtual void deleteThis() const;

    union {
        long m_refCountAndSize;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };

    __forceinline void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refCountAndSize), nextVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(nextVal) == 0) {
                deleteThis();
            }
        }
    }
};

template <class T>
struct hkRefPtr {
    T* m_pntr;

    __forceinline ~hkRefPtr() {
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }
};

struct hkStringMapOperations {};

template <class Ops, class Alloc>
class hkCachedHashMap {
public:
    uint8_t unk[0x18];
    ~hkCachedHashMap();
};

template <class V, class Alloc>
class hkStorageStringMap : public hkCachedHashMap<hkStringMapOperations, Alloc> {
public:
    void clear();
    __forceinline ~hkStorageStringMap() {
        clear();
    }
};


template <class K, class V, class Ops>
class hkMapBase {
public:
    uint8_t unk[0x10];
    ~hkMapBase();
    void clearAndDeallocate(hkMemoryAllocator& alloc);
};

template <class K, class V, class Alloc>
class hkPointerMap {
public:
    hkMapBase<uint64_t, uint64_t, hkMapOperations<uint64_t> > m_map;
    __forceinline ~hkPointerMap() {
        m_map.clearAndDeallocate(hkContainerHeapAllocator::get());
    }
};

class hkbProjectData;
class hkbBehaviorGraph;

class hkbProjectAssetManager : public hkReferencedObject {
public:
    struct CharacterInfo;
    struct ProjectDependencies;

    virtual ~hkbProjectAssetManager();
    void clearAssets();

    hkStorageStringMap<hkbProjectData*, hkContainerHeapAllocator> m_unk10;      // +0x10
    hkStorageStringMap<hkbBehaviorGraph*, hkContainerHeapAllocator> m_unk28;    // +0x28
    hkStorageStringMap<CharacterInfo*, hkContainerHeapAllocator> m_unk40;       // +0x40
    hkPointerMap<uint64_t, uint64_t, hkContainerHeapAllocator> m_unk58;         // +0x58
    hkRefPtr<hkReferencedObject> m_unk68;                                       // +0x68
    hkRefPtr<hkReferencedObject> m_unk70;                                       // +0x70
    hkPointerMap<uint64_t, uint64_t, hkContainerHeapAllocator> m_unk78;         // +0x78
    uint64_t unk88;                                                             // +0x88
    hkStorageStringMap<ProjectDependencies*, hkContainerHeapAllocator> m_unk90; // +0x90
    hkRefPtr<hkReferencedObject> m_unkA8;                                       // +0xa8
};

hkbProjectAssetManager::~hkbProjectAssetManager() {
    clearAssets();
}
}   // namespace ns_hkbProjectAssetManager_dtor

// @f4 0x141991760  Havok/behavior/utilities/utils/hkbProjectAssetManager.cpp:528
namespace ns_hkbProjectAssetManager_createCharacter {
extern hkContainerHeapAllocator::Allocator hkContainerTempAllocator_s_alloc;
inline hkMemoryAllocator &getTempAllocator() { return hkContainerTempAllocator_s_alloc; }
class PathBuf;
extern void hkStringBuf_ctor_char(PathBuf *self, const char *s) throw();
extern void hkStringBuf_append(PathBuf *self, const char *s, int len) throw();
class PathBuf {
public:
  PathBuf(const char *s) throw() { hkStringBuf_ctor_char(this, s); }
  ~PathBuf() throw() {
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
      getTempAllocator().bufFree(m_data, m_capacityAndFlags & 0x3fffffff);
    }
  }
  void append(const char *s) throw() { hkStringBuf_append(this, s, -1); }
  const char *cString() const { return m_data; }
  char *m_data;
  int m_size;
  int m_capacityAndFlags;
  char m_inplace[128];
};

template <class Ops, class A> class hkCachedHashMap {
public:
  hkUlong getWithDefault(hkUlong key, hkUlong def) const;
  hkUlong m_mapState[3];
};
template <typename V, typename A> class hkStringMap {};

class hkbPhysicsInterface;
class hkbAttachmentManager;
class hkbAssetLoader;
class hkbCharacterStringData;
class hkbAnimationBindingSet;
class hkbWorld;
class hkbCharacter;
class hkbBehaviorGraph;
class hkbGenerator;
class hkbProjectAssetManager;
class hkbSymbolIdMap;

struct hkbUtils {
  struct NodeBehaviorPair {
    void *m_node;
    hkbBehaviorGraph *m_behavior;
  };
};

class hkaSkeleton : public hkReferencedObject {};

class hkbRagdollInterface : public hkReferencedObject {
public:
  virtual void isInWorld();
  virtual hkbRagdollInterface *clone() const;
};

class hkbProjectStringData {
public:
  char m_pad[0x50];
  hkStringPtr m_animationPath;
  char m_pad2[0x78 - 0x58];
  hkStringPtr m_rootPath;
};

class hkbProjectData : public hkReferencedObject {
public:
  char m_pad[0x10];
  hkbProjectStringData *m_stringData;
};

struct hkbCharacterData {
  char m_pad[0xb0];
  hkbCharacterStringData *m_stringData;
};

class hkaSkeletonMapper;
class hkbCharacterSetup : public hkReferencedObject {
public:
  char m_pad[0x10];
  hkaSkeleton *m_skeleton;
  hkaSkeletonMapper* m_ragdollToAnimationSkeletonMapper;
  hkaSkeletonMapper* m_animationToRagdollSkeletonMapper;
  char m_pad2[0x40 - 0x38];
  hkbCharacterData *m_data;
};

struct hkbCharacterStringDataArrays {
  char m_pad[0x80];
  hkArray<hkStringPtr> m_mirrorA;
  hkArray<hkStringPtr> m_mirrorB;
};

class hkbBehaviorGraph : public hkReferencedObject {
public:
  char m_pad[0x1ab - 0x10];
  hkBool m_isTemplate;
  hkbBehaviorGraph *cloneShallow(hkbGenerator *optionalRootGenerator);
  void initializeMirroredEventMapping(const hkStringMap<int, hkContainerHeapAllocator> &nameToIdMap,
                                      const hkArray<hkStringPtr> &mirrorStringA,
                                      const hkArray<hkStringPtr> &mirrorStringB);
};

class hkbCharacter : public hkReferencedObject {
public:
  hkbCharacter(int id);
  char m_pad0[0x78 - 0x10];
  hkRefPtr<hkbCharacterSetup> m_setup;
  hkRefPtr<hkbBehaviorGraph> m_behaviorGraph;
  hkRefPtr<hkbProjectData> m_projectData;
  char m_pad1[0xd8 - 0x90];
  void setAssetManager(hkbProjectAssetManager *assetManager);
  void setAnimationBindingSet(hkbAnimationBindingSet *animationBindingSet);
  void initializeLua();
  void setRagdollInterface(hkbRagdollInterface *ragdoll);
  hkbAnimationBindingSet *accessAnimationBindingSet();
  void setBehavior(hkbBehaviorGraph *newBehavior);
  void optimizeCapabilities();
  void allocateOutput();
  friend class hkbProjectAssetManager;

private:
  void refreshOutput();
};

class hkbContext {
public:
  hkbContext(hkbCharacter *character, hkbPhysicsInterface *physicsInterface, hkbAttachmentManager *attachmentManager);
  ~hkbContext();
  hkbCharacter *m_character;
  hkbBehaviorGraph *m_rootBehavior;
  char m_pad[0x50];
};

class hkbWorld {
public:
  void link(hkbCharacter *character, hkbBehaviorGraph *templateBehavior);
};

class hkbBehaviorLinkingUtils {
public:
  static void linkClipBindings(const hkbCharacterStringData *stringData, hkbBehaviorGraph *rootBehavior,
                               hkArray<hkbUtils::NodeBehaviorPair> &clipsFailingToLink);
  static void precomputeNodeTemplates(hkbContext &context, hkbBehaviorGraph *behaviorTemplate);
};

class hkbBehaviorLoadingUtils {
public:
  static void loadClips(const hkbCharacterStringData *stringData, hkbAnimationBindingSet *bindingSet,
                        hkbAssetLoader &assetLoader, hkbBehaviorGraph *rootBehavior, const hkaSkeleton &skeleton,
                        const char *animationPath, const hkStringMap<int, hkContainerHeapAllocator> *annotationToEventIdMap,
                        const hkArrayBase<const char *> *assetsToLoad,
                        hkPointerMap<void *, int, hkContainerHeapAllocator> *animationAssetsToLoadCountMap);
};

class hkbRagdollUtils {
public:
  static void addCharacterPropertyToRagdollRigidBodies(hkbPhysicsInterface *physicsInterface, hkbCharacter *character,
                                                       unsigned short propertyKey, int *rigidBodyIndices,
                                                       int numRigidBodyIndices);
};

class hkbProjectAssetManager : public hkReferencedObject {
public:
  struct CharacterInfo {
    hkbCharacterSetup *m_characterSetup;
    hkbRagdollInterface *m_ragdollInterface;
    hkStringPtr m_projectName;
  };
  struct AnimationBindingSetInfo {
    hkArray<hkbCharacter *> m_characters;
    CharacterInfo *m_characterInfo;
  };
  typedef hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> Map;

  hkbCharacter *createCharacter(const char *projectName, const char *characterName, const char *behaviorName,
                                hkbWorld *world, int characterId,
                                const hkStringMap<int, hkContainerHeapAllocator> *annotationToEventIdMap,
                                const hkStringMap<int, hkContainerHeapAllocator> *eventNameToIdMap,
                                const hkArrayBase<const char *> *assetsToLoad,
                                hkbAnimationBindingSet *animationBindingSet);

private:
  AnimationBindingSetInfo *accessAnimationBindingSetInfo(hkbAnimationBindingSet *animationBindingSet,
                                                         CharacterInfo *characterInfo);
  void unlinkBehavior(hkbBehaviorGraph *rootBehaviorTemplate);

  Map m_projectDatas;
  Map m_behaviorGraphs;
  Map m_characterInfos;
  hkPointerMap<const hkbAnimationBindingSet *, AnimationBindingSetInfo *> m_animationBindingSetInfos;
  hkbAssetLoader *m_behaviorAssetLoader;
  hkbPhysicsInterface *m_physicsInterface;
  hkPointerMap<void *, int, hkContainerHeapAllocator> m_animationAssetsToLoadCountMap;
  hkInt8 m_managementMode;
};

// src: PC_PDB_2019 0x141991760
hkbCharacter *hkbProjectAssetManager::createCharacter(
    const char *projectName, const char *characterName, const char *behaviorName, hkbWorld *world, int characterCapabilities,
    const hkStringMap<int, hkContainerHeapAllocator> *annotationToEventIdMap,
    const hkStringMap<int, hkContainerHeapAllocator> *eventNameToEventIdMap,
    const hkArrayBase<const char *> *assetsToLoad, hkbAnimationBindingSet *uniqueAnimationBindingSet) {
  CharacterInfo *characterInfo = (CharacterInfo *)m_characterInfos.getWithDefault((hkUlong)characterName, 0);
  if (!characterInfo) return 0;
  hkbProjectData *projectData = (hkbProjectData *)m_projectDatas.getWithDefault((hkUlong)projectName, 0);
  hkbCharacterSetup *setup = characterInfo->m_characterSetup;
  hkbCharacterData *characterData = setup->m_data;
  hkbBehaviorGraph *behavior = (hkbBehaviorGraph *)m_behaviorGraphs.getWithDefault((hkUlong)behaviorName, 0);
  hkaSkeleton *skeleton = setup->m_skeleton;
  if (!projectData || !characterData || !behavior || !skeleton) return 0;

  hkbCharacter *character = new hkbCharacter(characterCapabilities);
  character->m_setup = setup;
  character->refreshOutput();
  character->m_projectData = projectData;
  character->setAssetManager(this);
  character->setAnimationBindingSet(uniqueAnimationBindingSet);
  character->initializeLua();

  if (characterInfo->m_ragdollInterface && m_physicsInterface && setup->m_animationToRagdollSkeletonMapper &&
      setup->m_ragdollToAnimationSkeletonMapper) {
    hkbRagdollInterface *ragdoll = characterInfo->m_ragdollInterface->clone();
    character->setRagdollInterface(ragdoll);
    ragdoll->removeReference();
    hkbRagdollUtils::addCharacterPropertyToRagdollRigidBodies(m_physicsInterface, character, 0x1400, 0, 0);
  }

  hkbAnimationBindingSet *bindingSet = character->accessAnimationBindingSet();
  hkbCharacterStringData *stringData = characterData->m_stringData;
  if (m_managementMode == 1) {
    hkArray<hkbUtils::NodeBehaviorPair> clipsFailingToBind;
    hkbBehaviorLinkingUtils::linkClipBindings(stringData, behavior, clipsFailingToBind);
  } else {
    hkbProjectStringData *stringDataP = projectData->m_stringData;
    PathBuf animationPath(stringDataP->m_rootPath.cString());
    animationPath.append(stringDataP->m_animationPath.cString());
    hkbBehaviorLoadingUtils::loadClips(stringData, bindingSet, *m_behaviorAssetLoader, behavior, *skeleton,
                                       animationPath.cString(), annotationToEventIdMap, assetsToLoad,
                                       &m_animationAssetsToLoadCountMap);
  }

  AnimationBindingSetInfo *info = accessAnimationBindingSetInfo(bindingSet, characterInfo);
  info->m_characters.pushBack(character);

  bool linked = false;
  if (world) {
    unlinkBehavior(behavior);
    if (!behavior->m_isTemplate) {
      world->link(character, behavior);
      linked = true;
    }
  }
  if (!linked) {
    hkbContext context(character, 0, 0);
    context.m_rootBehavior = behavior;
    hkbBehaviorLinkingUtils::precomputeNodeTemplates(context, behavior);
  }
  hkbBehaviorGraph *clone = behavior->cloneShallow(0);
  character->setBehavior(clone);
  clone->removeReference();

  if (eventNameToEventIdMap) {
    hkbCharacterStringDataArrays *s = (hkbCharacterStringDataArrays *)character->m_setup->m_data->m_stringData;
    character->m_behaviorGraph->initializeMirroredEventMapping(*eventNameToEventIdMap, s->m_mirrorA, s->m_mirrorB);
  }
  character->optimizeCapabilities();
  character->allocateOutput();
  return character;
}
}   // namespace ns_hkbProjectAssetManager_createCharacter

// @f4 0x1419927b0  Havok/behavior/utilities/utils/hkbProjectAssetManager.cpp:1102
namespace ns_hkbProjectAssetManager_getFullNormalizedPath {
extern hkContainerHeapAllocator::Allocator hkContainerTempAllocator_s_alloc;
inline hkMemoryAllocator &getTempAllocator() { return hkContainerTempAllocator_s_alloc; }
class PathBuf;
extern void hkStringBuf_ctor_char(PathBuf *self, const char *s);
extern void hkStringBuf_pathNormalize(PathBuf *self);
class PathBuf {
public:
    PathBuf(const char *s) { hkStringBuf_ctor_char(this, s); }
    ~PathBuf() {
        m_size = 0;
        if (m_capacityAndFlags >= 0) {
            getTempAllocator().bufFree(m_data, m_capacityAndFlags & 0x3fffffff);
        }
    }
    void pathNormalize() { hkStringBuf_pathNormalize(this); }
    const char *cString() const { return m_data; }
    char *m_data;
    int m_size;
    int m_capacityAndFlags;
    char m_inplace[128];
};

class hkbProjectAssetManager {
public:
    static void getFullNormalizedPath(const char* rootPath, const char* fileName, hkStringBuf& fullPath);
    static bool isPathAbsolute(const char* filePath);
};

// src: PC_PDB_2019 0x1419927b0
void hkbProjectAssetManager::getFullNormalizedPath(const char* rootPath, const char* fileName, hkStringBuf& fullPath)
{
    if (!rootPath)
    {
        fullPath = fileName;
    }
    else if (!fileName)
    {
        fullPath = rootPath;
    }
    else if (isPathAbsolute(fileName))
    {
        fullPath = fileName;
    }
    else
    {
        PathBuf assetPathString(fileName);
        fullPath = rootPath;
        fullPath.pathNormalize();
        assetPathString.pathNormalize();
        if (fullPath.getLength() == 0)
        {
            fullPath = ".";
        }
        char last = fullPath.cString()[fullPath.getLength() - 1];
        if (last != 0x2f && last != 0x5c)
        {
            fullPath += "\\";
        }
        fullPath += assetPathString.cString();
    }
    fullPath.pathNormalize();
}
}   // namespace ns_hkbProjectAssetManager_getFullNormalizedPath

// @f4 0x1419928c0  Havok/behavior/utilities/utils/hkbProjectAssetManager.cpp:1157
namespace ns_hkbProjectAssetManager_isPathAbsolute {
extern const char str_empty_54[];
extern const char str_empty_43[];
extern hkContainerHeapAllocator::Allocator hkContainerTempAllocator_s_alloc;
inline hkMemoryAllocator &getTempAllocator() { return hkContainerTempAllocator_s_alloc; }
class hkStringBuf;
extern void hkStringBuf_ctor_char(hkStringBuf *self, const char *s);
extern unsigned int hkStringBuf_startsWith(const hkStringBuf *self, const char *s);
class hkStringBuf {
public:
  hkStringBuf(const char *s) { hkStringBuf_ctor_char(this, s); }
  ~hkStringBuf() {
    m_string_m_size = 0;
    if (m_string_m_capacityAndFlags >= 0) {
      getTempAllocator().bufFree(m_data, m_string_m_capacityAndFlags & 0x3fffffff);
    }
  }
  unsigned int startsWith(const char *s) const { return hkStringBuf_startsWith(this, s); }
  int getLength() const { return m_string_m_size - 1; }
  const char *cString() const { return m_data; }
  char *m_data;
  int m_string_m_size;
  int m_string_m_capacityAndFlags;
  char m_inplace[128];
};
// src: PC_PDB_2019 0x1419928c0
bool hkbProjectAssetManager_isPathAbsolute(const char *filePath) {
  hkStringBuf fileBuf(filePath);
  bool result;
  if (fileBuf.getLength() == 0) {
    result = false;
  } else {
    result = fileBuf.cString()[1] == 0x3a;
    bool rooted = fileBuf.startsWith(str_empty_54) || fileBuf.startsWith(str_empty_43);
    if (result || rooted) result = true;
  }
  return result;
}
}   // namespace ns_hkbProjectAssetManager_isPathAbsolute

// @f4 0x141992b60  Havok/behavior/utilities/utils/hkbProjectAssetManager.cpp:870
namespace ns_hkbProjectAssetManager_loadOrUnloadAnimationsInternal {
extern hkContainerHeapAllocator::Allocator hkContainerTempAllocator_s_alloc;
inline hkMemoryAllocator &getTempAllocator() { return hkContainerTempAllocator_s_alloc; }
class PathBuf;
extern void hkStringBuf_ctor_char(PathBuf *self, const char *s) throw();
extern void hkStringBuf_append(PathBuf *self, const char *s, int len) throw();
class PathBuf {
public:
  PathBuf(const char *s) throw() { hkStringBuf_ctor_char(this, s); }
  ~PathBuf() throw() {
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
      getTempAllocator().bufFree(m_data, m_capacityAndFlags & 0x3fffffff);
    }
  }
  void append(const char *s) throw() { hkStringBuf_append(this, s, -1); }
  const char *cString() const { return m_data; }
  char *m_data;
  int m_size;
  int m_capacityAndFlags;
  char m_inplace[128];
};

template <class T>
struct hkLocalArray : hkArray<T> {
  __forceinline hkLocalArray(int capacity) : m_initialCapacity(capacity) {
    this->m_data = (capacity ? hkAllocateStack<T>(capacity) : 0);
    this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
    m_localMemory = this->m_data;
  }
  __forceinline ~hkLocalArray() {
    if (m_localMemory == this->m_data) {
      this->clear();
    }
    hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
  }
  T *m_localMemory;
  int m_initialCapacity;
};

class hkbCharacterStringData;
class hkbAssetLoader;
class hkaSkeleton;
class hkbProjectData;
class hkbCharacter;
class hkbSymbolIdMap;
template <typename V, typename A> class hkStringMap {};

class hkbBehaviorGraph {
public:
  void clearAllJobs();
};

class hkbAnimationBindingSet {
public:
  char m_pad[0x10];
  hkArray<void *> m_bindings;
};

struct hkbProjectStringData {
  char m_pad[0x50];
  hkStringPtr m_animationPath;
  char m_pad2[0x78 - 0x58];
  hkStringPtr m_rootPath;
};

class hkbProjectData {
public:
  char m_pad[0x20];
  hkbProjectStringData *m_stringData;
};

struct hkbCharacterData {
  char m_pad[0xb0];
  hkbCharacterStringData *m_stringData;
};

class hkbCharacterSetup {
public:
  char m_pad[0x20];
  hkaSkeleton *m_skeleton;
  char m_pad2[0x38 - 0x28];
  hkbAnimationBindingSet *m_animationBindingSet;
  hkbCharacterData *m_data;
};

class hkbCharacter {
public:
  char m_pad[0x80];
  hkbBehaviorGraph *m_behaviorGraph;
};

class hkbBehaviorLinkingUtils {
public:
  static void initAnimationBindingSet(const hkbCharacterStringData *stringData, hkbAnimationBindingSet *abs) throw();
  static void reactivateClips(const hkArrayBase<hkbCharacter *> &characters,
                              const hkArrayBase<hkBool> &bindingIndicesUpdated) throw();
};

class hkbBehaviorLoadingUtils {
public:
  static hkBool loadAnimations(const hkbCharacterStringData *stringData, hkbAnimationBindingSet *abs,
                               hkbAssetLoader &assetLoader, const hkaSkeleton &skeleton, const char *animationPath,
                               const hkStringMap<int, hkContainerHeapAllocator> *annotationToEventIdMap,
                               const hkArrayBase<const char *> *assetsToLoad,
                               hkPointerMap<void *, int, hkContainerHeapAllocator> *animationAssetsToLoadCountMap,
                               hkArray<hkBool, hkContainerHeapAllocator> *bindingIndicesUpdated) throw();
  static hkBool unloadAnimations(const hkbCharacterStringData *stringData, hkbAnimationBindingSet *abs,
                                 hkbAssetLoader &assetLoader, const char *animationPath,
                                 const hkArrayBase<const char *> *assetsToUnload,
                                 hkPointerMap<void *, int, hkContainerHeapAllocator> *animationAssetsToLoadCountMap,
                                 hkArray<hkBool, hkContainerHeapAllocator> *bindingIndicesUpdated) throw();
};

class hkbPhysicsInterface;
class hkbProjectAssetManager {
public:
  struct CharacterInfo {
    void *m_characterSetup;
    void *m_ragdollInterface;
    hkStringPtr m_projectName;
  };

  struct AnimationBindingSetInfo {
    hkArray<hkbCharacter *> m_characters;
    CharacterInfo *m_characterInfo;
  };

  void loadOrUnloadAnimationsInternal(hkBool loadAssets, const hkbProjectData *projectData,
                                      const hkbCharacterSetup *characterSetup,
                                      hkbAnimationBindingSet *animationBindingSet,
                                      const hkArrayBase<const char *> *animationAssetsToLoadOrUnload,
                                      const hkStringMap<int, hkContainerHeapAllocator> *annotationToEventIdMap,
                                      const hkArrayBase<hkbCharacter *> *charactersToReactivate);

private:
  AnimationBindingSetInfo *getAnimationBindingSetInfo(hkbAnimationBindingSet *animationBindingSet) throw();

  char m_pad[0x10];
  char m_projectDatas[0x18];
  char m_behaviorGraphs[0x18];
  char m_characterInfos[0x18];
  hkPointerMap<const hkbAnimationBindingSet *, AnimationBindingSetInfo *> m_animationBindingSetInfos;
  hkbAssetLoader *m_behaviorAssetLoader;
  hkbPhysicsInterface* m_physicsInterface;
  hkPointerMap<void *, int, hkContainerHeapAllocator> m_animationAssetsToLoadCountMap;
  hkInt8 m_managementMode;
};

// src: PC_PDB_2019 0x141992b60
void hkbProjectAssetManager::loadOrUnloadAnimationsInternal(
    hkBool loadAssets, const hkbProjectData *projectData, const hkbCharacterSetup *characterSetup,
    hkbAnimationBindingSet *animationBindingSet, const hkArrayBase<const char *> *animationAssetsToLoadOrUnload,
    const hkStringMap<int, hkContainerHeapAllocator> *annotationToEventIdMap,
    const hkArrayBase<hkbCharacter *> *charactersToReactivate) {
  if (!projectData || !characterSetup || !animationBindingSet) {
    char assertBuf[512];
    hkErrStream ostr(assertBuf, sizeof(assertBuf));
    ostr << "Invalid function input.";
    if (hkError::messageError(0x66107571, assertBuf, "Utils\\hkbProjectAssetManager.cpp", 0x369))
      __debugbreak();
    return;
  }
  AnimationBindingSetInfo *info = getAnimationBindingSetInfo(animationBindingSet);
  if (!info || (info->m_characters.getSize() == 0 && !m_managementMode))
    return;
  const hkbProjectStringData *projectStringData = projectData->m_stringData;
  PathBuf animationPath(projectStringData->m_rootPath.cString());
  animationPath.append(projectStringData->m_animationPath.cString());
  const hkbCharacterStringData *stringData = characterSetup->m_data->m_stringData;
  hkLocalArray<hkBool> updatedBindingIndices(animationBindingSet->m_bindings.getSize());
  hkBool bindingsUpdated;
  if (loadAssets) {
    hkbBehaviorLinkingUtils::initAnimationBindingSet(stringData, animationBindingSet);
    const hkaSkeleton &skeleton = *characterSetup->m_skeleton;
    bindingsUpdated = hkbBehaviorLoadingUtils::loadAnimations(
        stringData, animationBindingSet, *m_behaviorAssetLoader, skeleton, animationPath.cString(),
        annotationToEventIdMap, animationAssetsToLoadOrUnload, &m_animationAssetsToLoadCountMap,
        &updatedBindingIndices);
  } else {
    bindingsUpdated = hkbBehaviorLoadingUtils::unloadAnimations(
        stringData, animationBindingSet, *m_behaviorAssetLoader, animationPath.cString(), animationAssetsToLoadOrUnload,
        &m_animationAssetsToLoadCountMap, &updatedBindingIndices);
  }
  if (bindingsUpdated) {
    hkbBehaviorLinkingUtils::reactivateClips(charactersToReactivate ? *charactersToReactivate : info->m_characters,
                                             updatedBindingIndices);
    for (int i = 0; i < info->m_characters.getSize(); i++) {
      hkbBehaviorGraph *behaviorGraph = info->m_characters[i]->m_behaviorGraph;
      if (behaviorGraph)
        behaviorGraph->clearAllJobs();
    }
  }
}
}   // namespace ns_hkbProjectAssetManager_loadOrUnloadAnimationsInternal

// @f4 0x141993100  Havok/behavior/utilities/utils/hkbProjectAssetManager.cpp:1005
namespace ns_hkbProjectAssetManager_accessAnimationBindingSetInfo {
class hkMemoryAllocator;

extern "C" {
    extern unsigned long hkMemoryRouter_s_memoryRouter;
    extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
    __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
}

class hkbAnimationBindingSet;

class hkMemoryAllocator
{
public:
    virtual void* reserve0() = 0;
    virtual void* allocate(int size) = 0;
};


template <class K, class V, class OPS>
class hkMapBase
{
public:
    unsigned int insert(hkMemoryAllocator& allocator, K key, V value);
};




struct hkThreadMemory
{
    char padding[0x58];
    hkMemoryAllocator* allocator;
};

class hkbProjectAssetManager
{
    struct CharacterInfo
    {
        char padding[24];
    };

    struct AnimationBindingSetInfo
    {
        void* characterData;
        int characterCount;
        unsigned int characterCapacity;
        CharacterInfo* characterInfo;
    };

    AnimationBindingSetInfo* getAnimationBindingSetInfo(hkbAnimationBindingSet* animationBindingSet);
    AnimationBindingSetInfo* accessAnimationBindingSetInfo(hkbAnimationBindingSet* animationBindingSet,
                                                           CharacterInfo* characterInfo);

    char padding[0x58];
    hkMapBase<uint64_t, uint64_t, hkMapOperations<uint64_t> > m_animationBindingSetInfos;
};

// src: PC_PDB_2019 0x141993100
hkbProjectAssetManager::AnimationBindingSetInfo* hkbProjectAssetManager::accessAnimationBindingSetInfo(
    hkbAnimationBindingSet* animationBindingSet, CharacterInfo* characterInfo)
{
    if (animationBindingSet == nullptr || characterInfo == nullptr)
    {
        char assertBuf[0x200];
        hkErrStream ostr(assertBuf, 0x200);
        ostr << "Invalid function input.";
        if (hkError::messageError(0x28958f25, assertBuf, "Utils\\hkbProjectAssetManager.cpp", 0x3f0) != 0)
        {
            __debugbreak();
        }
        return nullptr;
    }

    AnimationBindingSetInfo* info = getAnimationBindingSetInfo(animationBindingSet);
    if (info == nullptr)
    {
        hkThreadMemory* memory = static_cast<hkThreadMemory*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        info = static_cast<AnimationBindingSetInfo*>(memory->allocator->allocate(sizeof(AnimationBindingSetInfo)));
        if (info != nullptr)
        {
            info->characterData = nullptr;
            info->characterCount = 0;
            info->characterCapacity = 0x80000000u;
        }
        else
        {
            info = nullptr;
        }
        info->characterInfo = characterInfo;
        m_animationBindingSetInfos.insert(hkContainerHeapAllocator_s_alloc, reinterpret_cast<uint64_t>(animationBindingSet),
                                          reinterpret_cast<uint64_t>(info));
    }
    return info;
}
}   // namespace ns_hkbProjectAssetManager_accessAnimationBindingSetInfo

// @f4 0x1419936c0
namespace ns_hkbProjectAssetManager_CharacterInfo_dtor {

// src: Havok (hkbCharacterSetup)
class hkbCharacterSetup : public hkReferencedObject
{
};

// src: Havok (hkbRagdollInterface)
class hkbRagdollInterface : public hkReferencedObject
{
};



// src: PC_PDB_2019 (hkbProjectAssetManager, Havok/Behavior/Utilities/Utils/hkbProjectAssetManager.cpp)
class hkbProjectAssetManager
{
public:
    // src: PC_PDB_2019 (hkbProjectAssetManager::CharacterInfo)
    struct CharacterInfo
    {
        ~CharacterInfo();

        hkRefPtr<hkbCharacterSetup> m_characterSetup;        // 00
        hkRefPtr<hkbRagdollInterface> m_ragdollInterface;    // 08
        hkStringPtr m_projectName;                           // 10
    };
};

// src: PC_PDB_2019 0x1419936c0
// Releases the project name, then the ragdoll interface and character setup references.
hkbProjectAssetManager::CharacterInfo::~CharacterInfo()
{
}
}   // namespace ns_hkbProjectAssetManager_CharacterInfo_dtor
