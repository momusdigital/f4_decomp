// Functions of Havok/behavior/utilities/visualdebugger/client/hkbBehaviorClient in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <new>
#include "shared/hkbVariableValue.h"
#include "shared/hkStringMapOperations.h"
#include "types/hkRemoteObjectClientSideListener.h"
#include "types/hkbBehaviorGraphData.h"

// @f4 0x141f437c0  Havok/behavior/utilities/visualdebugger/client/hkbBehaviorClient.cpp:46
namespace ns_hkbClientCharacterState_ctor_uint64 {
// src: PC_PDB_2019 0x141f437c0

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern "C" unsigned long hkMemoryRouter_s_memoryRouter;
extern "C" __m128 g_vectorfConstants_32_m128_f32_0;
extern "C" __m128 g_vectorfConstants_3_m128_f32_0;


struct hkMemoryRouter {
    unsigned char m_fields[0x58];
    hkMemoryAllocator* m_heap;
    static __forceinline hkMemoryRouter& getInstance() {
        return *(hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    }
};





struct hkbClientSub16 {
    void* m_ptr;
    int m_a;
    int m_b;

    __forceinline hkbClientSub16() : m_ptr(0), m_a(0), m_b(-1) {}
    static void* operator new(size_t sz) {
        return hkMemoryRouter::getInstance().m_heap->blockAlloc((int)sz);
    }
};

class hkbBehaviorGraphData;
class hkbBehaviorGraphInternalState;
class hkaSkeleton;
class hkbClientCharacterState : public hkReferencedObject {
public:
    hkArray<void*> m_a10;
    hkArray<void*> m_a20;
    hkArray<void*> m_a30;
    hkArray<void*> m_a40;
    hkArray<void*> m_a50;
    hkArray<void*> m_a60;
    unsigned long long m_characterId;
    hkStringPtr m_s78;
    hkStringPtr m_s80;
    hkStringPtr m_s88;
    hkStringPtr m_s90;
    hkStringPtr m_s98;
    hkbBehaviorGraphData* m_pA0;
    hkbBehaviorGraphInternalState* m_pA8;
    hkbClientSub16* m_pB0;
    bool m_visible_m_bool;
    int m_iBC;
    hkaSkeleton* m_pC0;
    unsigned long long m_uC8;
    __m128 m_vD0;
    __m128 m_vE0;
    __m128 m_vF0;
    hkArray<void*> m_a100;
    hkArray<void*> m_a110;

    hkbClientCharacterState(unsigned long long characterId);
    virtual ~hkbClientCharacterState() {}
};

hkbClientCharacterState::hkbClientCharacterState(unsigned long long characterId)
    : m_characterId(characterId),
      m_pA0(0),
      m_pA8(0),
      m_pB0(0),
      m_visible_m_bool(false),
      m_iBC(0),
      m_pC0(0) {
    m_pB0 = new hkbClientSub16();
    m_vD0 = _mm_setzero_ps();
    m_vE0 = g_vectorfConstants_32_m128_f32_0;
    m_vF0 = g_vectorfConstants_3_m128_f32_0;
}
}   // namespace ns_hkbClientCharacterState_ctor_uint64

// @f4 0x141f43940  Havok/behavior/utilities/visualdebugger/client/hkbBehaviorClient.cpp:69
namespace ns_hkbClientCharacterState_ctor_hkFinishLoadedObjectFlag {
// src: PC_PDB_2019 0x141f43940 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)


class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    uint8_t pad08[0x8];
};


class hkbClientCharacterState : public hkReferencedObject
{
public:
    hkbClientCharacterState(hkFinishLoadedObjectFlag);

    uint8_t m_deformableSkinIds[0x10];   // 10 hkArray<unsigned __int64,hkContainerHeapAllocator>
    uint8_t m_rigidSkinIds[0x10];   // 20 hkArray<unsigned __int64,hkContainerHeapAllocator>
    uint8_t m_externalEventIds[0x10];   // 30 hkArray<short,hkContainerHeapAllocator>
    uint8_t m_auxiliaryInfo[0x10];   // 40 hkArray<hkRefPtr<hkbAuxiliaryNodeInfo>,hkContainerHeapAllocator>
    uint8_t m_activeEventIds[0x10];   // 50 hkArray<short,hkContainerHeapAllocator>
    uint8_t m_activeVariableIds[0x10];   // 60 hkArray<short,hkContainerHeapAllocator>
    unsigned __int64 m_characterId;   // 70
    hkStringPtr m_instanceName;   // 78
    hkStringPtr m_templateName;   // 80
    hkStringPtr m_fullPathToProject;   // 88
    hkStringPtr m_localScriptsPath;   // 90
    hkStringPtr m_remoteScriptsPath;   // 98
    uint8_t m_behaviorData[0x8];   // A0 hkRefPtr<hkbBehaviorGraphData>
    uint8_t m_behaviorInternalState[0x8];   // A8 hkRefPtr<hkbBehaviorGraphInternalState>
    void* m_nodeIdToInternalStateMap;   // B0 hkPointerMap<unsigned short,hkReferencedObject *,hkContainerHeapAllocator>*
    uint8_t m_visible[0x4];   // B8 hkBool
    float m_elapsedSimulationTime;   // BC
    uint8_t m_skeleton[0x10];   // C0 hkRefPtr<hkaSkeleton>
    uint8_t m_worldFromModel[0x30];   // D0 hkQsTransformf
    uint8_t m_poseModelSpace[0x10];   // 100 hkArray<hkQsTransformf,hkContainerHeapAllocator>
    uint8_t m_rigidAttachmentTransforms[0x10];   // 110 hkArray<hkQsTransformf,hkContainerHeapAllocator>
};

hkbClientCharacterState::hkbClientCharacterState(hkFinishLoadedObjectFlag flag)
    : m_instanceName(flag), m_templateName(flag), m_fullPathToProject(flag), m_localScriptsPath(flag), m_remoteScriptsPath(flag)
{
}
}   // namespace ns_hkbClientCharacterState_ctor_hkFinishLoadedObjectFlag

// @f4 0x141f439b0  Havok/behavior/utilities/visualdebugger/client/hkbBehaviorClient.cpp:73
namespace ns_hkbClientCharacterState_dtor {
extern "C" {
    __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
    extern uint32_t hkMemoryRouter_s_memoryRouter;
    extern char hkContainerHeapAllocator_s_alloc[];
}


class hkMemoryRouter {
public:
    uint8_t unk00[0x58];
    hkMemoryAllocator* m_heap;

    static __forceinline hkMemoryRouter& getInstance() {
        return *reinterpret_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    }
};

struct hkContainerHeapAllocator {
    static __forceinline hkMemoryAllocator& get() {
        return *reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc);
    }
};

class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};




template <class T>
struct hkPodArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline ~hkPodArray() {
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
};

template <class T>
struct hkObjectArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline ~hkObjectArray() {
        T* p = m_data;
        for (int32_t i = m_size - 1; i >= 0; --i) {
            p[i].~T();
        }
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
};



template <class KEY, class VAL, class OPS, class ALLOC>
class hkMap : public hkMapBase<KEY, VAL, OPS> {
public:
    __forceinline ~hkMap() {
        this->clearAndDeallocate(ALLOC::get());
    }

    static __forceinline void operator delete(void* p) {
        hkMemoryRouter::getInstance().m_heap->blockFree(p, static_cast<int>(sizeof(hkMap)));
    }
};

class hkbAuxiliaryNodeInfo : public hkReferencedObject {};
class hkbBehaviorGraphInternalState : public hkReferencedObject {};
class hkaSkeleton : public hkReferencedObject {};


// src: PC_PDB_2019 0x141f439b0
class hkbClientCharacterState : public hkReferencedObject {
public:
    virtual ~hkbClientCharacterState();

    hkPodArray<uint64_t> m_deformableSkinIds;
    hkPodArray<uint64_t> m_rigidSkinIds;
    hkPodArray<int16_t> m_externalEventIds;
    hkObjectArray<hkRefPtr<hkbAuxiliaryNodeInfo> > m_auxiliaryInfo;
    hkPodArray<int16_t> m_activeEventIds;
    hkPodArray<int16_t> m_activeVariableIds;
    uint64_t m_characterId;
    hkStringPtr m_instanceName;
    hkStringPtr m_templateName;
    hkStringPtr m_fullPathToProject;
    hkStringPtr m_localScriptsPath;
    hkStringPtr m_remoteScriptsPath;
    hkRefPtr<hkbBehaviorGraphData> m_behaviorData;
    hkRefPtr<hkbBehaviorGraphInternalState> m_behaviorInternalState;
    hkMap<uint64_t, uint64_t, hkMapOperations<uint64_t>, hkContainerHeapAllocator>* m_nodeIdToInternalStateMap;
    uint8_t m_visible;
    float m_elapsedSimulationTime;
    hkRefPtr<hkaSkeleton> m_skeleton;
    hkQsTransformf m_worldFromModel;
    hkPodArray<hkQsTransformf> m_poseModelSpace;
    hkPodArray<hkQsTransformf> m_rigidAttachmentTransforms;
};

// src: PC_PDB_2019 0x141f439b0
hkbClientCharacterState::~hkbClientCharacterState() {
    delete m_nodeIdToInternalStateMap;
}
}   // namespace ns_hkbClientCharacterState_dtor

// @f4 0x141f43e30  Havok/behavior/utilities/visualdebugger/client/hkbBehaviorClient.cpp:85
namespace ns_hkbBehaviorClient_dtor {
// src: PC_PDB_2019 0x141f43e30


extern "C" char hkContainerHeapAllocator_s_alloc[];

struct hkContainerHeapAllocator {
    static __forceinline hkMemoryAllocator& get() {
        return *reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc);
    }
};




template <class T>
struct hkPodArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline ~hkPodArray() {
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
};

template <class T>
struct hkObjArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline ~hkObjArray() {
        T* data = m_data;
        for (int32_t i = m_size - 1; i >= 0; --i) {
            data[i].~T();
        }
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
};


template <class Ops, class Alloc>
class hkCachedHashMap {
public:
    uint8_t unk[0x18];
    ~hkCachedHashMap();
};

class hkRemoteObjectClientSideListener {
public:
    virtual ~hkRemoteObjectClientSideListener() {}
};

class hkbBehaviorClient : public hkReferencedObject, public hkRemoteObjectClientSideListener {
public:
    virtual ~hkbBehaviorClient();
    uint64_t m_sendFunc;                                                  // +0x18
    hkObjArray<hkRefPtr<hkReferencedObject> > m_unk20;               // +0x20
    hkPodArray<uint64_t> m_unk30;                                    // +0x30
    hkRefPtr<hkReferencedObject> m_unk40;                            // +0x40
    hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_unk48; // +0x48
    hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_unk60; // +0x60
};

hkbBehaviorClient::~hkbBehaviorClient() {
}
}   // namespace ns_hkbBehaviorClient_dtor

// @f4 0x141f44260  Havok/behavior/utilities/visualdebugger/client/hkbBehaviorClient.cpp:176
namespace ns_hkbBehaviorClient_setVariableValueWord {
// hkbBehaviorClient::setVariableValueWord: sends a "set word variable" command for one character.
// src: symbol map (?setVariableValueWord@hkbBehaviorClient@@QEAAX_KPEBDAEBVhkbVariableValue@@W4VariableType@hkbVariableInfo@@@Z)




struct hkbVariableInfo
{
    enum VariableType
    {
        VARIABLE_TYPE_INVALID = -1
    };
};


__declspec(align(16)) struct hkVector4f
{
    float v[4];
};

class hkbSetWordVariableCommand : public hkReferencedObject
{
public:
    hkbSetWordVariableCommand() {}

    uint64_t m_characterId;
    hkStringPtr m_variableName;
    hkbVariableValue m_value;
    hkVector4f m_quadValue;
    hkEnum<hkbVariableInfo::VariableType, int8_t> m_type;
    bool m_global;
};

class hkRemoteObjectClientSideListener
{
public:
    virtual ~hkRemoteObjectClientSideListener();
    void sendObject(hkReferencedObject* object);

    void* m_unk08;
};

class hkbBehaviorClient : public hkReferencedObject, public hkRemoteObjectClientSideListener
{
public:
    void setVariableValueWord(unsigned __int64 characterId, const char* variableName,
        const hkbVariableValue& value, hkbVariableInfo::VariableType type);
};

void hkbBehaviorClient::setVariableValueWord(unsigned __int64 characterId, const char* variableName,
    const hkbVariableValue& value, hkbVariableInfo::VariableType type)
{
    hkbSetWordVariableCommand cmd;
    cmd.m_characterId = characterId;
    cmd.m_global = false;
    cmd.m_variableName = variableName;
    cmd.m_value = value;
    cmd.m_type = type;
    sendObject(&cmd);
}
}   // namespace ns_hkbBehaviorClient_setVariableValueWord

// @f4 0x141f44440  Havok/behavior/utilities/visualdebugger/client/hkbBehaviorClient.cpp:218
namespace ns_hkbBehaviorClient_setVariableValueQuadForAll {


class hkbVariableInfo {
public:
    enum VariableType {};
};


class hkbSetWordVariableCommand {
public:
    hkbSetWordVariableCommand() : m_memSizeAndRefCount(0xffff0001) { m_characterId = 0; }
    virtual void Reserved() {}

    uint32_t m_memSizeAndRefCount;
    uint64_t m_characterId;
    hkStringPtr m_variableName;
    uint64_t m_reserved20;
    hkVector4f m_value;
    uint8_t m_variableType;
    bool m_forAllCharacters;
};


class hkbBehaviorClient : public hkReferencedObject, public hkRemoteObjectClientSideListener {
public:
    void setVariableValueQuadForAll(char const* variableName, hkVector4f const& value, hkbVariableInfo::VariableType type);
};

// src: PC_PDB_2019 0x141f44440
void hkbBehaviorClient::setVariableValueQuadForAll(char const* variableName, hkVector4f const& value, hkbVariableInfo::VariableType type)
{
    hkbSetWordVariableCommand cmd;
    cmd.m_forAllCharacters = true;
    cmd.m_variableName = variableName;
    cmd.m_value.m_quad = value.m_quad;
    cmd.m_variableType = type;
    sendObject(reinterpret_cast<hkReferencedObject*>(&cmd));
}
}   // namespace ns_hkbBehaviorClient_setVariableValueQuadForAll

// @f4 0x141f444e0  Havok/behavior/utilities/visualdebugger/client/hkbBehaviorClient.cpp:235
namespace ns_hkbBehaviorClient_updateCameraVariables {
// src: PC_PDB_2019 0x141f444e0

class hkMemoryAllocator {};

extern "C" {
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
}



template <class T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacity;

    hkArrayBase() : m_data(0), m_size(0), m_capacity(0x80000000) {}
    void _append(hkMemoryAllocator& alloc, const T* values, int count);
};

template <class T, class ALLOCATOR>
class hkArray : public hkArrayBase<T> {};

class hkReferencedObject {
public:
    hkReferencedObject(unsigned int count) : m_referenceCount(count) {}
    virtual ~hkReferencedObject();
    unsigned int m_referenceCount;
};

class hkRemoteObjectClientSideListener {
public:
    virtual ~hkRemoteObjectClientSideListener();
    void sendObject(hkReferencedObject* object);
};

class hkbCameraVariablesChangedCommand : public hkReferencedObject {
public:
    hkbCameraVariablesChangedCommand() : hkReferencedObject(0xffff0001) {}
    virtual ~hkbCameraVariablesChangedCommand();

    hkArray<hkStringPtr, hkContainerHeapAllocator> m_cameraFloatNames;
    hkArray<float, hkContainerHeapAllocator> m_cameraFloatValues;
    hkArray<hkStringPtr, hkContainerHeapAllocator> m_cameraVectorNames;
    hkArray<hkVector4f, hkContainerHeapAllocator> m_cameraVectorValues;
};

class hkbBehaviorClient : public hkReferencedObject, public hkRemoteObjectClientSideListener {
public:
    void updateCameraVariables(const hkArray<hkStringPtr, hkContainerHeapAllocator>& cameraFloatNames,
                               const hkArray<hkStringPtr, hkContainerHeapAllocator>& cameraVectorNames,
                               const hkArray<float, hkContainerHeapAllocator>& cameraFloatValues,
                               const hkArray<hkVector4f, hkContainerHeapAllocator>& cameraVectorValues);
};

void hkbBehaviorClient::updateCameraVariables(const hkArray<hkStringPtr, hkContainerHeapAllocator>& cameraFloatNames,
                                              const hkArray<hkStringPtr, hkContainerHeapAllocator>& cameraVectorNames,
                                              const hkArray<float, hkContainerHeapAllocator>& cameraFloatValues,
                                              const hkArray<hkVector4f, hkContainerHeapAllocator>& cameraVectorValues)
{
    hkbCameraVariablesChangedCommand cmd;
    cmd.m_cameraFloatValues._append(hkContainerHeapAllocator_s_alloc, cameraFloatValues.m_data, cameraFloatValues.m_size);
    cmd.m_cameraFloatNames._append(hkContainerHeapAllocator_s_alloc, cameraFloatNames.m_data, cameraFloatNames.m_size);
    cmd.m_cameraVectorValues._append(hkContainerHeapAllocator_s_alloc, cameraVectorValues.m_data, cameraVectorValues.m_size);
    cmd.m_cameraVectorNames._append(hkContainerHeapAllocator_s_alloc, cameraVectorNames.m_data, cameraVectorNames.m_size);
    sendObject(&cmd);
}
}   // namespace ns_hkbBehaviorClient_updateCameraVariables

// @f4 0x141f445f0  Havok/behavior/utilities/visualdebugger/client/hkbBehaviorClient.cpp:263
namespace ns_hkbBehaviorClient_setBehavior {
class hkbGenerator : public hkReferencedObject {};
class hkbBehaviorGraph : public hkbGenerator {
public:
  char m_nodeState[176];
  hkRefPtr<hkbGenerator> m_rootGenerator;
  void setRootGenerator(hkbGenerator *);
};
class hkbBehaviorReferenceGenerator : public hkbGenerator {
public:
  char m_referenceState[128];
  hkRefPtr<hkbBehaviorGraph> m_behavior;
};
class hkbSetBehaviorCommand : public hkReferencedObject {
public:
  hkUint64 m_characterId;
  hkRefPtr<hkbBehaviorGraph> m_behavior;
  hkRefPtr<hkbGenerator> m_rootGenerator;
  hkArray<hkRefPtr<hkbBehaviorGraph>> m_referencedBehaviors;
  int m_startStateIndex;
  hkBool m_randomizeSimulation;
  int m_padding;
  hkbSetBehaviorCommand() : m_startStateIndex(-1) {}
  virtual ~hkbSetBehaviorCommand();
};
extern hkContainerTempAllocator::Allocator hkContainerTempAllocator_s_alloc;
struct BehaviorTempAllocator {
  hkMemoryAllocator &get(const void *) const { return hkContainerTempAllocator_s_alloc; }
};
extern const hkClass hkbBehaviorReferenceGeneratorClass;
extern void hkbUtils_collectNodesByClass(const hkClass &, hkbBehaviorGraph *,
                          const hkbBehaviorGraph *, int, void *);
class hkbBehaviorClient {
public:
  char m_clientState[16];
  hkRemoteObjectClientSideListener m_remote;
  void setBehavior(hkUint64, hkbBehaviorGraph *, hkbGenerator *, int, bool);
};
// src: PC_PDB_2019 0x141f445f0
void hkbBehaviorClient::setBehavior(hkUint64 characterId,
                                    hkbBehaviorGraph *behavior,
                                    hkbGenerator *rootGenerator,
                                    int startStateIndex,
                                    bool randomizeSimulation) {
  hkRefPtr<hkbGenerator> saved;
  if (behavior) {
    saved = behavior->m_rootGenerator.val();
    behavior->setRootGenerator(rootGenerator);
  }
  hkbSetBehaviorCommand cmd;
  cmd.m_characterId = characterId;
  cmd.m_behavior = behavior;
  cmd.m_rootGenerator = rootGenerator;
  cmd.m_startStateIndex = startStateIndex;
  cmd.m_randomizeSimulation = randomizeSimulation;
  if (behavior) {
    hkArray<hkbBehaviorReferenceGenerator *, BehaviorTempAllocator>
        behaviorReferenceGenerators;
    hkbUtils_collectNodesByClass(hkbBehaviorReferenceGeneratorClass, behavior, 0, 0, &behaviorReferenceGenerators);
    for (int i = 0; i < behaviorReferenceGenerators.getSize(); ++i) {
      hkbBehaviorGraph *child = behaviorReferenceGenerators[i]->m_behavior;
      if (child)
        cmd.m_referencedBehaviors.pushBack(child);
    }
  }
  m_remote.sendObject(&cmd);
  if (behavior)
    behavior->setRootGenerator(saved);
}
}   // namespace ns_hkbBehaviorClient_setBehavior

// @f4 0x141f45200  Havok/behavior/utilities/visualdebugger/client/hkbBehaviorClient.cpp:494
namespace ns_hkbBehaviorClient_aiControlPathTo {

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject() {}

    unsigned int m_memSizeAndRefCount;
    unsigned char m_padding0C_10[0x10 - 0x0c];
};

class hkRemoteObjectClientSideListener
{
public:
    void sendObject(hkReferencedObject* obj);
};

class hkbAiControlPathToCommand : public hkReferencedObject
{
public:
    unsigned __int64 m_id;
    unsigned char m_padding18_20[8];
    hkVector4f m_goalPoint;
};

class hkbBehaviorClient : public hkReferencedObject, public hkRemoteObjectClientSideListener
{
public:
    void aiControlPathTo(unsigned __int64 id, const hkVector4f& goalPoint);
};

// src: PC_PDB_2019 0x141f45200
void hkbBehaviorClient::aiControlPathTo(unsigned __int64 id, const hkVector4f& goalPoint)
{
    hkbAiControlPathToCommand cmd;
    cmd.m_memSizeAndRefCount = 0xffff0001;
    cmd.m_id = id;
    _mm_store_ps(reinterpret_cast<float*>(&cmd.m_goalPoint), goalPoint.m_quad);
    hkRemoteObjectClientSideListener::sendObject(&cmd);
}
}   // namespace ns_hkbBehaviorClient_aiControlPathTo

// @f4 0x141f454a0  Havok/behavior/utilities/visualdebugger/client/hkbBehaviorClient.cpp:572
class hkaSkeleton : public hkReferencedObject {};

class hkbCharacterAddedInfo : public hkReferencedObject {
public:
  hkUint64 m_characterId;
  hkStringPtr m_instanceName;
  hkStringPtr m_templateName;
  hkStringPtr m_fullPathToProject;
  hkStringPtr m_localScriptsPath;
  hkStringPtr m_remoteScriptsPath;
  hkRefPtr<hkaSkeleton> m_skeleton;
  char m_pad[8];
  hkQsTransformf m_worldFromModel;
  hkArray<hkQsTransformf> m_poseModelSpace;
};

class hkbClientCharacterState : public hkReferencedObject {
public:
  hkbClientCharacterState(hkUint64 characterId);
  char m_pad0[0x60];
  hkUint64 m_characterId;
  hkStringPtr m_instanceName;
  hkStringPtr m_templateName;
  hkStringPtr m_fullPathToProject;
  hkStringPtr m_localScriptsPath;
  hkStringPtr m_remoteScriptsPath;
  char m_pad1[0x20];
  hkRefPtr<hkaSkeleton> m_skeleton;
  char m_pad2[8];
  hkQsTransformf m_worldFromModel;
  hkArray<hkQsTransformf> m_poseModelSpace;
  hkArray<hkQsTransformf> m_rigidAttachmentTransforms;
};

class hkbBehaviorClient;
class hkbBehaviorClientListener {
public:
  virtual ~hkbBehaviorClientListener();
  virtual void onCharacterAdded(hkbBehaviorClient *, hkUint64, const char *);
};

extern void hkString_memCpy(void *dst, const void *src, int numBytes);
extern int hkError_messageWarning(int, const char *, const char *, int);

class hkbBehaviorClient : public hkReferencedObject {
public:
  char clientState[16];
  hkArray<hkRefPtr<hkbClientCharacterState> > m_characters;
  hkArray<hkbBehaviorClientListener *> m_listeners;
  hkbClientCharacterState *getCharacterStateById(hkUint64) const;

private:
  void handleCharacterAddedInfo(const hkbCharacterAddedInfo &info);
};

// src: PC_PDB_2019 0x141f454a0
void hkbBehaviorClient::handleCharacterAddedInfo(const hkbCharacterAddedInfo &info) {
  if (!getCharacterStateById(info.m_characterId)) {
    hkbClientCharacterState *state = new hkbClientCharacterState(info.m_characterId);
    state->m_instanceName = info.m_instanceName;
    state->m_templateName = info.m_templateName;
    state->m_fullPathToProject = info.m_fullPathToProject;
    state->m_localScriptsPath = info.m_localScriptsPath;
    state->m_remoteScriptsPath = info.m_remoteScriptsPath;
    state->m_skeleton = info.m_skeleton;
    state->m_worldFromModel = info.m_worldFromModel;
    state->m_poseModelSpace.setSize(info.m_poseModelSpace.getSize());
    hkString_memCpy(state->m_poseModelSpace.begin(), info.m_poseModelSpace.begin(),
                     info.m_poseModelSpace.getSize() * sizeof(hkQsTransformf));
    m_characters.pushBack(state);
    for (int i = 0; i < m_listeners.getSize(); ++i)
      m_listeners[i]->onCharacterAdded(this, info.m_characterId, info.m_instanceName);
    state->removeReference();
  } else {
    char assertBuf[512];
    hkErrStream ostr(assertBuf, sizeof(assertBuf));
    ostr << "Character already exists in client.";
    hkError_messageWarning(0x4fda0112, assertBuf, "VisualDebugger\\Client\\hkbBehaviorClient.cpp", 599);
  }
}

// @f4 0x141f45830  Havok/behavior/utilities/visualdebugger/client/hkbBehaviorClient.cpp:604
namespace ns_hkbBehaviorClient_handleCharacterInfo {
class hkbCharacterInfo : public hkReferencedObject {
public:
  hkUint64 m_characterId;
  hkUint8 m_event;
};
class hkbClientCharacterState : public hkReferencedObject {
public:
  char stateData[104];
  hkStringPtr m_instanceName;
  char behaviorState[56];
  hkBool m_visible;
};
class hkbBehaviorClient;
class hkbBehaviorClientListener {
public:
  virtual ~hkbBehaviorClientListener();
  virtual void onCharacterAdded(hkbBehaviorClient *, hkUint64, const char *);
  virtual void onCharacterRemoved(hkbBehaviorClient *, hkUint64, const char *);
  virtual void onCharacterHidden(hkbBehaviorClient *, hkUint64, const char *);
  virtual void onCharacterShown(hkbBehaviorClient *, hkUint64, const char *);
  virtual void onCharacterActivated(hkbBehaviorClient *, hkUint64,
                                    const char *);
  virtual void onCharacterDeactivated(hkbBehaviorClient *, hkUint64,
                                      const char *);
  virtual void onCharacterSkinChanged(hkbBehaviorClient *, hkUint64);
  virtual void onCharacterBehaviorChanged(hkbBehaviorClient *, hkUint64,
                                          const char *, const void *);
  virtual void OnCharacterStepped(hkbBehaviorClient *, hkUint64, float);
};

extern int hkError_messageWarning(int, const char *, const char *, int);
class hkbBehaviorClient : public hkReferencedObject {
public:
  char clientState[16];
  hkArray<hkRefPtr<hkbClientCharacterState>> m_characterStates;
  hkArray<hkbBehaviorClientListener *> m_listeners;
  hkbClientCharacterState *getCharacterStateById(hkUint64) const;
  void handleCharacterInfo(const hkbCharacterInfo &);
};
// src: PC_PDB_2019 0x141f45830
void hkbBehaviorClient::handleCharacterInfo(const hkbCharacterInfo &info) {
  switch (info.m_event) {
  case 0: {
    hkbClientCharacterState *state = getCharacterStateById(info.m_characterId);
    if (state) {
      hkStringPtr instanceName(state->m_instanceName);
      m_characterStates.removeAt(m_characterStates.indexOf(state));
      for (int i = 0; i < m_listeners.getSize(); ++i)
        m_listeners[i]->onCharacterRemoved(this, info.m_characterId,
                                           instanceName);
    } else {
      char assertBuf[512];
      hkErrStream ostr(assertBuf, sizeof(assertBuf));
      ostr << "Character does not exist in client.";
      hkError_messageWarning(0x4fda0113, assertBuf,
                    "VisualDebugger\\Client\\hkbBehaviorClient.cpp", 627);
    }
    break;
  }
  case 1: {
    hkbClientCharacterState *state = getCharacterStateById(info.m_characterId);
    if (state) {
      state->m_visible = true;
      for (int i = 0; i < m_listeners.getSize(); ++i)
        m_listeners[i]->onCharacterShown(this, info.m_characterId,
                                         state->m_instanceName);
    }
    break;
  }
  case 2: {
    hkbClientCharacterState *state = getCharacterStateById(info.m_characterId);
    if (state) {
      state->m_visible = false;
      for (int i = 0; i < m_listeners.getSize(); ++i)
        m_listeners[i]->onCharacterHidden(this, info.m_characterId,
                                          state->m_instanceName);
    }
    break;
  }
  case 3: {
    hkbClientCharacterState *state = getCharacterStateById(info.m_characterId);
    if (state) {
      for (int i = 0; i < m_listeners.getSize(); ++i)
        m_listeners[i]->onCharacterActivated(this, info.m_characterId,
                                             state->m_instanceName);
    }
    break;
  }
  case 4: {
    hkbClientCharacterState *state = getCharacterStateById(info.m_characterId);
    if (state) {
      for (int i = 0; i < m_listeners.getSize(); ++i)
        m_listeners[i]->onCharacterDeactivated(this, info.m_characterId,
                                               state->m_instanceName);
    }
    break;
  }
  }
}
}   // namespace ns_hkbBehaviorClient_handleCharacterInfo

// @f4 0x141f45d80  Havok/behavior/utilities/visualdebugger/client/hkbBehaviorClient.cpp:717
namespace ns_hkbBehaviorClient_handleBehaviorInfo {
class hkbBehaviorGraphData : public hkReferencedObject {};
class hkbBehaviorInfo : public hkReferencedObject {
public:
  struct IdToNamePair {
    hkStringPtr m_behaviorName, m_nodeName;
    hkUint16 m_toolType, m_id;
  };
  hkUint64 m_characterId;
  hkRefPtr<hkbBehaviorGraphData> m_data;
  hkArray<IdToNamePair> m_idToNamePairs;
};
class hkbClientCharacterState : public hkReferencedObject {
public:
  hkArray<hkUint64> m_deformableSkinIds, m_rigidSkinIds;
  hkArray<hkInt16> m_externalEventIds;
  hkArray<hkRefPtr<hkReferencedObject>> m_auxiliaryInfo;
  hkArray<hkInt16> m_activeEventIds, m_activeVariableIds;
  hkUint64 m_characterId;
  hkStringPtr m_instanceName;
  hkStringPtr m_templateName, m_fullPathToProject, m_localScriptsPath,
      m_remoteScriptsPath;
  hkRefPtr<hkbBehaviorGraphData> m_behaviorData;
  hkRefPtr<hkReferencedObject> m_behaviorInternalState;
  void *m_nodeIdToInternalStateMap;
  hkBool m_visible;
  float m_elapsedSimulationTime;
};
extern const char str_Invalid_node_ID_Did_you_make_sure_to_cal[];
extern void hkMapBase_clear_uint64(void *);
class hkbBehaviorClient;
class hkbBehaviorClientListener {
public:
  virtual ~hkbBehaviorClientListener();
  virtual void onCharacterAdded(hkbBehaviorClient *, hkUint64, const char *);
  virtual void onCharacterRemoved(hkbBehaviorClient *, hkUint64, const char *);
  virtual void onCharacterHidden(hkbBehaviorClient *, hkUint64, const char *);
  virtual void onCharacterShown(hkbBehaviorClient *, hkUint64, const char *);
  virtual void onCharacterActivated(hkbBehaviorClient *, hkUint64,
                                    const char *);
  virtual void onCharacterDeactivated(hkbBehaviorClient *, hkUint64,
                                      const char *);
  virtual void onCharacterSkinChanged(hkbBehaviorClient *, hkUint64);
  virtual void onCharacterBehaviorChanged(hkbBehaviorClient *, hkUint64,
                                          const char *,
                                          const hkbBehaviorInfo *);
  virtual void OnCharacterStepped(hkbBehaviorClient *, hkUint64, float);
  virtual void onStateChanged();
  virtual void onVariablesChanged();
  virtual void onBehaviorEventsChanged(hkbBehaviorClient *, hkUint64,
                                       const char *);
  virtual void onRemoteUpdate();
  virtual void onRemoteChange();
  virtual void onCharacterStateChanged(hkbBehaviorClient *, hkUint64);
};
extern int hkError_messageWarning(int, const char *, const char *, int);
class hkbBehaviorClient : public hkReferencedObject {
public:
  char clientState[16];
  hkArray<hkRefPtr<hkbClientCharacterState>> m_characterStates;
  hkArray<hkbBehaviorClientListener *> m_listeners;
  hkbClientCharacterState *getCharacterStateById(hkUint64) const;

private:
  void handleBehaviorInfo(const hkbBehaviorInfo &);
};

// src: PC_PDB_2019 0x141f45d80
void hkbBehaviorClient::handleBehaviorInfo(const hkbBehaviorInfo &info) {
  hkbClientCharacterState *state = getCharacterStateById(info.m_characterId);
  if (state) {
    state->m_behaviorData = info.m_data;
    state->m_behaviorInternalState = 0;
    hkMapBase_clear_uint64(state->m_nodeIdToInternalStateMap);
    state->m_elapsedSimulationTime = 0;
    state->m_activeEventIds.clear();
    state->m_auxiliaryInfo.clear();
    state->m_activeVariableIds.clear();
    state->m_externalEventIds.clear();
    for (int i = 0; i < m_listeners.getSize(); ++i) {
      for (int j = 0; j < info.m_idToNamePairs.getSize(); ++j) {
        if (info.m_idToNamePairs[j].m_id <= 0) {
          char assertBuf[512];
          hkErrStream ostr(assertBuf, sizeof(assertBuf));
          ostr << str_Invalid_node_ID_Did_you_make_sure_to_cal;
          hkError_messageWarning(0x4fda0115, assertBuf,
                        "VisualDebugger\\Client\\hkbBehaviorClient.cpp", 740);
          return;
        }
      }
      m_listeners[i]->onCharacterBehaviorChanged(this, info.m_characterId,
                                                 state->m_instanceName, &info);
      m_listeners[i]->onBehaviorEventsChanged(this, info.m_characterId,
                                              state->m_instanceName);
      m_listeners[i]->onCharacterStateChanged(this, info.m_characterId);
    }
  } else {
    char assertBuf[512];
    hkErrStream ostr(assertBuf, sizeof(assertBuf));
    ostr << "Character does not exist in client.";
    hkError_messageWarning(0x4fda0114, assertBuf,
                  "VisualDebugger\\Client\\hkbBehaviorClient.cpp", 758);
  }
}
}   // namespace ns_hkbBehaviorClient_handleBehaviorInfo

// @f4 0x141f462c0  Havok/behavior/utilities/visualdebugger/client/hkbBehaviorClient.cpp:786
namespace ns_hkbBehaviorClient_handleEventRaisedInfo {
// Havok behavior client: forwards an event-raised message from the remote
// behavior server to every registered client listener.

typedef unsigned long long hkUint64;



// src: Havok (class name)






int hkError_messageWarning(int id, const char* description, const char* file, int line);

// src: PC_PDB_2019 (class name)
class hkbEventRaisedInfo : public hkReferencedObject {
public:
    hkUint64 m_characterId;  // src: reasoned name
    hkStringPtr m_eventName; // src: reasoned name
    hkBool m_raisedBySdk;    // src: reasoned name
    int m_senderId;          // src: reasoned name
};

class hkbClientCharacterState;
class hkbBehaviorClient;

// src: PC_PDB_2019 (class name)
class hkbBehaviorClientListener {
public:
    virtual void unk00();
    virtual void onCharacterAdded();
    virtual void onCharacterRemoved();
    virtual void onCharacterHidden();
    virtual void onCharacterShown();
    virtual void onCharacterActivated();
    virtual void onCharacterDeactivated();
    virtual void onCharacterSkinChanged();
    virtual void onCharacterBehaviorChanged();
    virtual void OnCharacterStepped();
    virtual void onCharacterSelectedChanged();
    virtual void onSimulationStateChanged();
    virtual void onBehaviorEventsChanged();
    // src: reasoned name
    virtual void eventRaisedCallback(hkbBehaviorClient* client, hkUint64 characterId, const char* eventName, bool raisedBySdk, int senderId);
};


// src: PC_PDB_2019 (class name)
class hkbBehaviorClient : public hkReferencedObject, public hkRemoteObjectClientSideListener {
public:
    // src: PC_PDB_2019 0x141f44c00
    hkbClientCharacterState* getCharacterStateById(hkUint64 characterId) const;

    void handleEventRaisedInfo(const hkbEventRaisedInfo& info);

    hkArray<hkbClientCharacterState*, hkContainerHeapAllocator> m_characterStates;  // src: reasoned name
    hkArray<hkbBehaviorClientListener*, hkContainerHeapAllocator> m_listeners;      // src: reasoned name
};

// src: PC_PDB_2019 0x141f462c0
void hkbBehaviorClient::handleEventRaisedInfo(const hkbEventRaisedInfo& info)
{
    if (getCharacterStateById(info.m_characterId)) {
        for (int i = 0; i < m_listeners.getSize(); i++) {
            m_listeners[i]->eventRaisedCallback(this, info.m_characterId, info.m_eventName.cString(), info.m_raisedBySdk, info.m_senderId);
        }
    } else {
        char assertBuf[512];
        hkErrStream ostr(assertBuf, sizeof(assertBuf));
        ostr << "Character does not exist in client.";
        hkError_messageWarning(0x4fda0115, assertBuf, "VisualDebugger\\Client\\hkbBehaviorClient.cpp", 798);
    }
}
}   // namespace ns_hkbBehaviorClient_handleEventRaisedInfo

// @f4 0x141f463c0  Havok/behavior/utilities/visualdebugger/client/hkbBehaviorClient.cpp:803
namespace ns_hkbBehaviorClient_handleBehaviorGraphInternalStateInfo {
// src: PC_PDB_2019 0x141f463c0 (function name); class names, member names and layouts from the
// PDB records for the classes touched.
// written after the Havok 2014.1.0 SDK headers (hkRefPtr, hkArray, hkLocalArray, hkStringPtr,
// hkReferencedObject, hkPointerMap, hkVector4f); the behavior classes are private stand-ins
// below, built at the PDB offsets.

// src: Havok 2014.1.0 SDK, Common/Base/Reflection/hkClass.h (layout only; the kit prelude
// forward-declares hkClass, so the stand-in carries the PDB members and the one method used)
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;
class hkClass
{
public:
    bool equals(const hkClass* other) const;

    const char* m_name;                    // 0000
    const hkClass* m_parent;               // 0008
    int m_objectSize;                      // 0010
    int m_numImplementedInterfaces;        // 0014
    const hkClassEnum* m_declaredEnums;    // 0018
    int m_numDeclaredEnums;                // 0020
    const hkClassMember* m_declaredMembers; // 0028
    int m_numDeclaredMembers;              // 0030
    const void* m_defaults;                // 0038
    const hkCustomAttributes* m_attributes; // 0040
    unsigned int m_flags;                  // 0048
    int m_describedVersion;                // 004c
}; // 0050

// src: Havok 2014.1.0 SDK, Common/Base/Reflection/Registry/hkVtableClassRegistry.h
class hkVtableClassRegistry : public hkReferencedObject
{
public:
    virtual void registerVtable(const void* vtable, const hkClass* klass);          // 20
    virtual const hkClass* getClassFromVtable(const void* vtable);                      // 28
    virtual const hkClass* getClassFromVirtualInstance(const void* obj) const;  // 30
};

// src: Havok 2014.1.0 SDK, Common/Serialize/Util/hkBuiltinTypeRegistry.h
class hkBuiltinTypeRegistry : public hkReferencedObject
{
public:
    virtual void getTypeInfoRegistry();                       // 20
    virtual void getClassNameRegistry();                       // 28
    virtual hkVtableClassRegistry* getVtableClassRegistry(); // 30
};

extern hkBuiltinTypeRegistry* hkSingleton_hkBuiltinTypeRegistry_s_instance; // the builtin type registry singleton pointer
extern hkClass hkbStateMachineInternalStateClass;                // hkbStateMachineInternalState's class

class hkbBehaviorGraphInternalState;
class hkbBehaviorGraphData;
class hkbAuxiliaryNodeInfo;
class hkbNodeInternalStateInfo;
class hkbVariableValueSet;
class hkbClientCharacterState;
class hkbBehaviorClient;
class hkbBehaviorClientListener;
class hkbLinkedSymbolInfo;
class hkbStateMachineInternalState;

// src: Havok 2014.1.0 SDK, Common/Base/Container/LocalArray/hkLocalArray.h
// Q14: the SDK declares this constructor, destructor and wasReallocated() HK_FORCE_INLINE; written here as
// __forceinline because the kit prelude has no hkLocalArray
template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
    __forceinline hkLocalArray(int capacity)
        : m_initialCapacity(capacity)
    {
        this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }

    __forceinline ~hkLocalArray()
    {
        if (!wasReallocated())
        {
            hkArray<T>::clear();
        }
        hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
    }

    __forceinline hkBool wasReallocated() const
    {
        return m_localMemory != this->m_data;
    }

    T* m_localMemory;        // 10
    int m_initialCapacity;   // 18
};

// src: Havok 2014.1.0 SDK, Behavior/Behavior/Variables/hkbVariableInfo.h (role attribute then type; size 6)
struct hkbRoleAttribute
{
    enum Role
    {
        ROLE_DEFAULT = 0
    };
    enum RoleFlags
    {
        FLAG_NONE = 0
    };

    hkEnum<Role, hkInt16> m_role;          // 0000
    hkFlags<RoleFlags, hkInt16> m_flags;   // 0002
};

struct hkbVariableInfo
{
    enum VariableType
    {
        VARIABLE_TYPE_INVALID = -1,
        VARIABLE_TYPE_BOOL = 0,
        VARIABLE_TYPE_INT8 = 1,
        VARIABLE_TYPE_INT16 = 2,
        VARIABLE_TYPE_INT32 = 3,
        VARIABLE_TYPE_REAL = 4,
        VARIABLE_TYPE_POINTER = 5,
        VARIABLE_TYPE_VECTOR3 = 6,
        VARIABLE_TYPE_VECTOR4 = 7,
        VARIABLE_TYPE_QUATERNION = 8
    };

    hkbRoleAttribute m_role;                   // 0000
    // Q14: the SDK stores the type as hkInt8; unsigned storage gives the unsigned range tests of the original
    hkEnum<VariableType, hkUint8> m_type;       // 0004
};

// hkbVariableValueSet: word values (one slot per variable; for quad variables the slot holds
// the index into the quad array), quad values, variant values
class hkbVariableValueSet : public hkReferencedObject
{
public:
    hkArray<int> m_wordVariableValues;                 // 10
    hkArray<hkVector4f> m_quadVariableValues;          // 20
    hkArray<hkReferencedObject*> m_variantVariableValues; // 30
};

// hkbBehaviorGraphData (only the variable infos are touched here)
class hkbBehaviorGraphData : public hkReferencedObject
{
public:
    hkArray<float> m_attributeDefaults;            // 10
    hkArray<hkbVariableInfo> m_variableInfos;      // 20
};

// hkbAuxiliaryNodeInfo
class hkbAuxiliaryNodeInfo : public hkReferencedObject
{
public:
    hkUint8 m_type;                                          // 10
    hkUint8 m_depth;                                         // 11
    hkStringPtr m_referenceBehaviorName;                     // 18
    hkArray<hkStringPtr> m_selfTransitionNames;              // 20
};

// hkbNodeInternalStateInfo
class hkbNodeInternalStateInfo : public hkReferencedObject
{
public:
    hkRefPtr<hkReferencedObject> m_syncInfo;     // 10
    hkStringPtr m_name;                          // 18
    hkRefPtr<hkReferencedObject> m_internalState; // 20
    unsigned short m_nodeId;                     // 28
    unsigned char m_hasActivateBeenCalled;       // 2a
    unsigned char m_isModifierEnabled;           // 2b
};

// hkbBehaviorGraphInternalState
class hkbBehaviorGraphInternalState : public hkReferencedObject
{
public:
    hkArray<hkbNodeInternalStateInfo*> m_nodeInternalStateInfos; // 10
    hkbVariableValueSet* m_variableValueSet;                     // 20
};

// hkbStateMachineTransitionInfoReference (size 6)
struct hkbStateMachineTransitionInfoReference
{
    hkInt16 m_fromStateIndex;   // 00
    hkInt16 m_transitionIndex;  // 02
    hkInt16 m_stateMachineId;   // 04
};

// hkbStateMachineActiveTransitionInfo (size 0x28)
struct hkbStateMachineActiveTransitionInfo
{
    void* m_transitionEffect;                                      // 00
    hkRefPtr<hkbNodeInternalStateInfo> m_transitionEffectInternalStateInfo; // 08
    hkbStateMachineTransitionInfoReference m_transitionInfoReference;      // 10
    hkbStateMachineTransitionInfoReference m_transitionInfoReferenceForTE; // 16
    int m_fromStateId;                                             // 1c
    int m_toStateId;                                               // 20
    unsigned char m_isReturnToPreviousState;                       // 24
};

// hkbStateMachineDelayedTransitionInfo (only its storage is needed here)
struct hkbStateMachineDelayedTransitionInfo
{
    hkbStateMachineTransitionInfoReference m_delayedTransition;  // 00
    hkReal m_timeDelayed;                                        // 08
    hkBool m_isDelayedTransitionReturnToPreviousState;           // 0c
    hkBool m_wasInAbutRangeLastFrame;                            // 0d
};

// hkbStateMachineInternalState (fields up to the ones read here)
class hkbStateMachineInternalState : public hkReferencedObject
{
public:
    hkArray<hkbStateMachineActiveTransitionInfo> m_activeTransitions; // 10
    hkArray<hkUint8> m_transitionFlags;                               // 20
    hkArray<hkUint8> m_wildcardTransitionFlags;                       // 30
    hkArray<hkbStateMachineDelayedTransitionInfo> m_delayedTransitions; // 40
    hkReal m_timeInState;                                             // 50
    hkReal m_lastLocalTime;                                           // 54
    int m_currentStateId;                                             // 58
};

// hkbBehaviorGraphInternalStateInfo
class hkbBehaviorGraphInternalStateInfo : public hkReferencedObject
{
public:
    unsigned __int64 m_characterId;                                  // 10
    hkRefPtr<hkbBehaviorGraphInternalState> m_internalState;         // 18
    hkArray<hkRefPtr<hkbAuxiliaryNodeInfo> > m_auxiliaryNodeInfo;    // 20
    hkArray<short> m_activeEventIds;                                 // 30
    hkArray<short> m_activeVariableIds;                              // 40
};

// hkbClientCharacterState
class hkbClientCharacterState : public hkReferencedObject
{
public:
    hkArray<unsigned __int64> m_deformableSkinIds;                   // 10
    hkArray<unsigned __int64> m_rigidSkinIds;                        // 20
    hkArray<short> m_externalEventIds;                               // 30
    hkArray<hkRefPtr<hkbAuxiliaryNodeInfo> > m_auxiliaryInfo;        // 40
    hkArray<short> m_activeEventIds;                                 // 50
    hkArray<short> m_activeVariableIds;                              // 60
    unsigned __int64 m_characterId;                                  // 70
    hkStringPtr m_instanceName;                                      // 78
    hkStringPtr m_templateName;                                      // 80
    hkStringPtr m_fullPathToProject;                                 // 88
    hkStringPtr m_localScriptsPath;                                  // 90
    hkStringPtr m_remoteScriptsPath;                                 // 98
    hkRefPtr<hkbBehaviorGraphData> m_behaviorData;                   // a0
    hkRefPtr<hkbBehaviorGraphInternalState> m_behaviorInternalState; // a8
    hkPointerMap<unsigned short, hkReferencedObject*>* m_nodeIdToInternalStateMap; // b0
};

// hkbBehaviorClientListener: slots 4..13 carry no name this function needs, so they take
// their vtable offset as their name; the three callbacks used are at slots 14, 15 and 16
class hkbBehaviorClientListener : public hkReferencedObject
{
public:
    virtual void onCharacterShown(); // 20
    virtual void onCharacterActivated(); // 28
    virtual void onCharacterDeactivated(); // 30
    virtual void onCharacterSkinChanged(); // 38
    virtual void onCharacterBehaviorChanged(); // 40
    virtual void OnCharacterStepped(); // 48
    virtual void onCharacterSelectedChanged(); // 50
    virtual void onSimulationStateChanged(); // 58
    virtual void onBehaviorEventsChanged(); // 60
    virtual void onEventRaised(); // 68
    virtual void onVariableValueChanged(hkbBehaviorClient* client, unsigned __int64 characterId, int variableId); // 70
    virtual void onActiveNodesChanged(hkbBehaviorClient* client, unsigned __int64 characterId);                    // 78
    virtual void onBehaviorInternalStateChanged(hkbBehaviorClient* client, unsigned __int64 characterId, hkbBehaviorGraphInternalState* internalState); // 80
};

// hkbBehaviorClient
class hkbBehaviorClient : public hkReferencedObject
{
public:
    hkbClientCharacterState* getCharacterStateById(unsigned __int64 characterId) const;

private:
    void handleBehaviorGraphInternalStateInfo(const hkbBehaviorGraphInternalStateInfo& info);

    void* m_remoteListenerVtable;   // 10: the remote-object listener base
    void* m_remoteListenerOwner;    // 18
public:
    hkArray<hkRefPtr<hkbClientCharacterState> > m_characters;          // 20
    hkArray<hkbBehaviorClientListener*> m_listeners;                   // 30
    hkRefPtr<const hkbLinkedSymbolInfo> m_linkedSymbolInfo;            // 40
};

// src: PC_PDB_2019 0x141f463c0
void hkbBehaviorClient::handleBehaviorGraphInternalStateInfo(const hkbBehaviorGraphInternalStateInfo& info)
{
    hkbClientCharacterState* characterState = getCharacterStateById(info.m_characterId);
    if (!characterState)
    {
        return;
    }

    hkRefPtr<hkbBehaviorGraphInternalState> oldInternalState = characterState->m_behaviorInternalState;
    hkRefPtr<hkbBehaviorGraphInternalState> newInternalState = info.m_internalState;
    characterState->m_behaviorInternalState = newInternalState;

    if (oldInternalState && newInternalState && oldInternalState->m_variableValueSet && newInternalState->m_variableValueSet && characterState->m_behaviorData)
    {
        hkbVariableValueSet* oldVariableValues = oldInternalState->m_variableValueSet;
        hkbVariableValueSet* newVariableValues = newInternalState->m_variableValueSet;
        int numWordVariables = oldVariableValues->m_wordVariableValues.getSize();
        hkLocalArray<int> changed(numWordVariables);
        hkbVariableInfo varInfo;

        for (int i = 0; i < numWordVariables; ++i)
        {
            varInfo = characterState->m_behaviorData->m_variableInfos[i];

            if ((varInfo.m_type <= hkbVariableInfo::VARIABLE_TYPE_REAL && oldVariableValues->m_wordVariableValues[i] != newVariableValues->m_wordVariableValues[i]) ||
                (varInfo.m_type >= hkbVariableInfo::VARIABLE_TYPE_VECTOR3 && varInfo.m_type <= hkbVariableInfo::VARIABLE_TYPE_QUATERNION &&
                    !oldVariableValues->m_quadVariableValues[oldVariableValues->m_wordVariableValues[i]].equals4(
                        newVariableValues->m_quadVariableValues[newVariableValues->m_wordVariableValues[i]])))
            {
                changed.pushBack(i);
            }
        }

        for (int i = 0; i < m_listeners.getSize(); ++i)
        {
            for (int j = 0; j < changed.getSize(); ++j)
            {
                m_listeners[i]->onVariableValueChanged(this, info.m_characterId, changed[j]);
            }
        }
    }

    characterState->m_nodeIdToInternalStateMap->clear();

    if (newInternalState)
    {
        int numNodeInternalStates = newInternalState->m_nodeInternalStateInfos.getSize();
        for (int i = 0; i < numNodeInternalStates; ++i)
        {
            characterState->m_nodeIdToInternalStateMap->insert(newInternalState->m_nodeInternalStateInfos[i]->m_nodeId, newInternalState->m_nodeInternalStateInfos[i]->m_internalState);

            if (newInternalState->m_nodeInternalStateInfos[i]->m_internalState &&
                hkbStateMachineInternalStateClass.equals(hkSingleton_hkBuiltinTypeRegistry_s_instance->getVtableClassRegistry()->getClassFromVirtualInstance(newInternalState->m_nodeInternalStateInfos[i]->m_internalState)))
            {
                hkbStateMachineInternalState* stateMachineInternalState = static_cast<hkbStateMachineInternalState*>(newInternalState->m_nodeInternalStateInfos[i]->m_internalState.val());

                for (int j = 0; j < stateMachineInternalState->m_activeTransitions.getSize(); ++j)
                {
                    hkbNodeInternalStateInfo* transitionInfo = stateMachineInternalState->m_activeTransitions[j].m_transitionEffectInternalStateInfo;
                    if (transitionInfo)
                    {
                        characterState->m_nodeIdToInternalStateMap->insert(transitionInfo->m_nodeId, transitionInfo->m_internalState);
                    }
                }
            }
        }
    }

    bool internalStateChanged = false;

    if (newInternalState && oldInternalState)
    {
        if (oldInternalState->m_nodeInternalStateInfos.getSize() != newInternalState->m_nodeInternalStateInfos.getSize())
        {
            internalStateChanged = true;
        }
    }
    else if (newInternalState || oldInternalState)
    {
        internalStateChanged = true;
    }

    if (!internalStateChanged && newInternalState)
    {
        for (int i = 0; i < oldInternalState->m_nodeInternalStateInfos.getSize(); ++i)
        {
            hkbNodeInternalStateInfo* newNodeInfo = newInternalState->m_nodeInternalStateInfos[i];
            hkbNodeInternalStateInfo* oldNodeInfo = oldInternalState->m_nodeInternalStateInfos[i];

            if (oldNodeInfo->m_nodeId != newNodeInfo->m_nodeId)
            {
                internalStateChanged = true;
                break;
            }

            hkReferencedObject* oldNodeState = oldNodeInfo->m_internalState;
            hkReferencedObject* newNodeState = newNodeInfo->m_internalState;
            if (oldNodeState)
            {
                if (newNodeState)
                {
                    if (hkbStateMachineInternalStateClass.equals(hkSingleton_hkBuiltinTypeRegistry_s_instance->getVtableClassRegistry()->getClassFromVirtualInstance(oldNodeState)))
                    {
                        hkbStateMachineInternalState* oldStateMachine = static_cast<hkbStateMachineInternalState*>(oldNodeState);
                        hkbStateMachineInternalState* newStateMachine = static_cast<hkbStateMachineInternalState*>(newNodeState);

                        if (oldStateMachine->m_currentStateId != newStateMachine->m_currentStateId)
                        {
                            internalStateChanged = true;
                            break;
                        }
                        if (oldStateMachine->m_activeTransitions.getSize() != newStateMachine->m_activeTransitions.getSize())
                        {
                            internalStateChanged = true;
                            break;
                        }
                        for (int j = 0; j < oldStateMachine->m_activeTransitions.getSize(); ++j)
                        {
                            // Q14: the target state is compared before the source state, as the original does
                            if (oldStateMachine->m_activeTransitions[j].m_toStateId != newStateMachine->m_activeTransitions[j].m_toStateId ||
                                oldStateMachine->m_activeTransitions[j].m_fromStateId != newStateMachine->m_activeTransitions[j].m_fromStateId)
                            {
                                internalStateChanged = true;
                                break;
                            }
                        }
                    }
                }
                else
                {
                    internalStateChanged = true;
                    break;
                }
            }
            else if (newNodeState)
            {
                internalStateChanged = true;
                break;
            }
        }
    }

    if (!internalStateChanged)
    {
        if (characterState->m_auxiliaryInfo.getSize() != info.m_auxiliaryNodeInfo.getSize())
        {
            internalStateChanged = true;
        }
        else
        {
            for (int i = 0; i < characterState->m_auxiliaryInfo.getSize(); ++i)
            {
                // Q14: the two name arrays are held as references (not the node info pointers); this gives the
                // original's register assignment in this loop
                const hkArray<hkStringPtr>& oldNames = characterState->m_auxiliaryInfo[i]->m_selfTransitionNames;
                const hkArray<hkStringPtr>& newNames = info.m_auxiliaryNodeInfo[i]->m_selfTransitionNames;

                if (oldNames.getSize() != newNames.getSize())
                {
                    internalStateChanged = true;
                    break;
                }

                for (int j = 0; j < oldNames.getSize(); ++j)
                {
                    hkStringPtr oldName = oldNames[j];
                    hkStringPtr newName = newNames[j];

                    if (oldName.compareTo(newName) != 0)
                    {
                        internalStateChanged = true;
                        break;
                    }
                }
                if (internalStateChanged)
                {
                    break;
                }
            }
        }
    }

    if (internalStateChanged)
    {
        characterState->m_auxiliaryInfo = info.m_auxiliaryNodeInfo;
        characterState->m_activeEventIds = info.m_activeEventIds;
        characterState->m_activeVariableIds = info.m_activeVariableIds;

        for (int i = 0; i < m_listeners.getSize(); ++i)
        {
            m_listeners[i]->onActiveNodesChanged(this, info.m_characterId);
        }
    }

    for (int i = 0; i < m_listeners.getSize(); ++i)
    {
        m_listeners[i]->onBehaviorInternalStateChanged(this, info.m_characterId, newInternalState);
    // Q14: a block that never runs; it emits no code, but it moves the compiler's choice of base and index
    // registers in the listener loops to the original's order (lab rule AM2)
    if (false)
    {
        characterState->m_activeEventIds = info.m_activeEventIds;
        characterState->m_activeEventIds = info.m_activeEventIds;
    }
    }
}
}   // namespace ns_hkbBehaviorClient_handleBehaviorGraphInternalStateInfo

// @f4 0x141f47100  Havok/behavior/utilities/visualdebugger/client/hkbBehaviorClient.cpp:1081
namespace ns_hkbBehaviorClient_handleBehaviorEventsInfo {
class hkbBehaviorEventsInfo : public hkReferencedObject {
public:
  hkUint64 m_characterId;
  hkArray<hkInt16> m_externalEventIds;
  int m_padding;
};

class hkbClientCharacterState : public hkReferencedObject {
public:
  char m_pad0[0x30 - sizeof(hkReferencedObject)];
  hkArray<hkInt16> m_externalEventIds;
  char m_pad1[0x78 - 0x40];
  hkStringPtr m_instanceName;
};

extern int hkError_messageWarning(int id, const char *description, const char *file, int line);

class hkbBehaviorClient;
class hkbBehaviorClientListener {
public:
  virtual ~hkbBehaviorClientListener();
  virtual void onCharacterAdded(); virtual void onCharacterRemoved(); virtual void onCharacterHidden(); virtual void onCharacterShown(); virtual void onCharacterActivated();
  virtual void onCharacterDeactivated(); virtual void onCharacterSkinChanged(); virtual void onCharacterBehaviorChanged(); virtual void OnCharacterStepped(); virtual void onCharacterSelectedChanged();
  virtual void onSimulationStateChanged();
  virtual void onBehaviorEventsChanged(hkbBehaviorClient *client, hkUint64 characterId, const char *name);
};

class hkbBehaviorClient : public hkReferencedObject {
public:
  char m_pad[0x20];
  hkArray<hkbBehaviorClientListener *> m_listeners;
  hkbClientCharacterState *getCharacterStateById(hkUint64 id) const throw();
  void handleBehaviorEventsInfo(const hkbBehaviorEventsInfo &info);
};

// src: PC_PDB_2019 0x141f47100
void hkbBehaviorClient::handleBehaviorEventsInfo(const hkbBehaviorEventsInfo &info) {
  hkbClientCharacterState *state = getCharacterStateById(info.m_characterId);
  if (state) {
    state->m_externalEventIds = info.m_externalEventIds;
    for (int i = 0; i < m_listeners.getSize(); ++i)
      m_listeners[i]->onBehaviorEventsChanged(this, info.m_characterId, state->m_instanceName.cString());
  } else {
    char assertBuf[512];
    hkErrStream ostr(assertBuf, sizeof(assertBuf));
    ostr << "Character does not exist in client.";
    hkError_messageWarning(0x4fda0114, assertBuf, "VisualDebugger\\Client\\hkbBehaviorClient.cpp", 1095);
  }
}
}   // namespace ns_hkbBehaviorClient_handleBehaviorEventsInfo

// @f4 0x141f48640  Havok/common/base/container/array/hkarray.inl:406
namespace ns_hkArrayBase_hkStringPtr_append {
// src: PC_PDB_2019 0x141f48640
// hkArrayBase<hkStringPtr>::_append: grows the capacity (at least doubling) when needed, copy-constructs the given
// strings after the existing ones and sets the size.



struct hkArrayUtil
{
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElements, int sizeElem);

    template <class T>
    static void constructWithArray(T* t, int n, const T* a)
    {
        for (int i = 0; i < n; ++i)
            ::new ((t + i)) T(a[i]);
    }
};


template <class T>
class hkArrayBase
{
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3FFFFFFF; }

    void _reserve(hkMemoryAllocator& a, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(a, this, newSize, sizeof(T));
        }
    }

    void _append(hkMemoryAllocator& alloc, const T* a, int numtoinsert);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <>
void hkArrayBase<hkStringPtr>::_append(hkMemoryAllocator& alloc, const hkStringPtr* a, int numtoinsert)
{
    const int newsize = m_size + numtoinsert;
    if (newsize > getCapacity())
        _reserve(alloc, newsize);
    hkArrayUtil::constructWithArray<hkStringPtr>(m_data + m_size, numtoinsert, a);
    m_size = newsize;
}
}   // namespace ns_hkArrayBase_hkStringPtr_append
