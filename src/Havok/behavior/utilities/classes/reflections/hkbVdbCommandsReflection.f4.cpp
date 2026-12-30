// Functions of Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <new>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141dea690  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:224
namespace ns_finishLoadedObjecthkbAuxiliaryNodeInfo {
// src: REASONED 0x141dea690

class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag(bool finishing) : m_finishing(finishing) {}

    bool m_finishing;
};

class hkStringPtr
{
public:
    hkStringPtr(hkFinishLoadedObjectFlag flag);
};

class hkbAuxiliaryNodeInfo
{
public:
    virtual ~hkbAuxiliaryNodeInfo();

    hkbAuxiliaryNodeInfo(hkFinishLoadedObjectFlag flag) : m_name(flag) {}

private:
    unsigned char m_reserved[16];
    hkStringPtr m_name;
};

void finishLoadedObjecthkbAuxiliaryNodeInfo(void* p, bool finishing)
{
    if (p)
        new (p) hkbAuxiliaryNodeInfo(hkFinishLoadedObjectFlag(finishing));
}

}   // namespace ns_finishLoadedObjecthkbAuxiliaryNodeInfo

// @f4 0x141deaaa0  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:1090
namespace ns_finishLoadedObjecthkbEventRaisedInfo {
// src: REASONED 0x141deaaa0

class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag(bool finishing) : m_finishing(finishing) {}

    bool m_finishing;
};

class hkStringPtr
{
public:
    hkStringPtr(hkFinishLoadedObjectFlag flag);
};

class hkbEventRaisedInfo
{
public:
    virtual ~hkbEventRaisedInfo();

    hkbEventRaisedInfo(hkFinishLoadedObjectFlag flag) : m_name(flag) {}

private:
    unsigned char m_reserved[16];
    hkStringPtr m_name;
};

void finishLoadedObjecthkbEventRaisedInfo(void* p, bool finishing)
{
    if (p)
        new (p) hkbEventRaisedInfo(hkFinishLoadedObjectFlag(finishing));
}

}   // namespace ns_finishLoadedObjecthkbEventRaisedInfo

// @f4 0x141deb050  Havok/behavior/utilities/visualdebugger/hkbvdbcommands.h:414
namespace ns_hkbBehaviorInfo_IdToNamePair_ctor {
// src: PC_PDB_2019 0x141deb050 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)


class hkStringPtr
{
public:
    hkStringPtr(hkFinishLoadedObjectFlag);
    ~hkStringPtr();

    uint8_t data[0x8];
};

namespace hkbBehaviorInfo {
class IdToNamePair
{
public:
    IdToNamePair(hkFinishLoadedObjectFlag);

    hkStringPtr m_behaviorName;   // 00
    hkStringPtr m_nodeName;   // 08
    uint8_t m_toolType[0x2];   // 10 hkEnum<enum hkbToolNodeType::NodeType,unsigned short>
    unsigned short m_id;   // 12
};
}


hkbBehaviorInfo::IdToNamePair::IdToNamePair(hkFinishLoadedObjectFlag flag)
    : m_behaviorName(flag), m_nodeName(flag)
{
}
}   // namespace ns_hkbBehaviorInfo_IdToNamePair_ctor

// @f4 0x141deb110  Havok/behavior/utilities/visualdebugger/hkbvdbcommands.h:303
namespace ns_hkbCharacterAddedInfo_ctor {
// src: PC_PDB_2019 0x141deb110 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)


class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    uint8_t pad08[0x8];
};


class hkbCharacterAddedInfo : public hkReferencedObject
{
public:
    hkbCharacterAddedInfo(hkFinishLoadedObjectFlag);

    unsigned __int64 m_characterId;   // 10
    hkStringPtr m_instanceName;   // 18
    hkStringPtr m_templateName;   // 20
    hkStringPtr m_fullPathToProject;   // 28
    hkStringPtr m_localScriptsPath;   // 30
    hkStringPtr m_remoteScriptsPath;   // 38
    uint8_t m_skeleton[0x10];   // 40 hkRefPtr<hkaSkeleton>
    uint8_t m_worldFromModel[0x30];   // 50 hkQsTransformf
    uint8_t m_poseModelSpace[0x10];   // 80 hkArray<hkQsTransformf,hkContainerHeapAllocator>
};

hkbCharacterAddedInfo::hkbCharacterAddedInfo(hkFinishLoadedObjectFlag flag)
    : m_instanceName(flag), m_templateName(flag), m_fullPathToProject(flag), m_localScriptsPath(flag), m_remoteScriptsPath(flag)
{
}
}   // namespace ns_hkbCharacterAddedInfo_ctor

// @f4 0x141deb1c0  Havok/behavior/utilities/visualdebugger/hkbvdbcommands.h:463
namespace ns_hkbEventRaisedInfo_ctor {
// src: PC_PDB_2019 0x141deb1c0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)


class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    uint8_t pad08[0x8];
};


class hkbEventRaisedInfo : public hkReferencedObject
{
public:
    hkbEventRaisedInfo(hkFinishLoadedObjectFlag);

    unsigned __int64 m_characterId;   // 10
    hkStringPtr m_eventName;   // 18
    uint8_t m_raisedBySdk[0x4];   // 20 hkBool
    int m_senderId;   // 24
    int m_padding;   // 28
};

hkbEventRaisedInfo::hkbEventRaisedInfo(hkFinishLoadedObjectFlag flag)
    : m_eventName(flag)
{
}
}   // namespace ns_hkbEventRaisedInfo_ctor

// @f4 0x141deb240  Havok/behavior/utilities/visualdebugger/hkbvdbcommands.h:196
namespace ns_hkbSetNodePropertyCommand_ctor_hkFinishLoadedObjectFlag {
// src: PC_PDB_2019 0x141deb240 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)


class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    uint8_t pad08[0x8];
};


class hkbSetNodePropertyCommand : public hkReferencedObject
{
public:
    hkbSetNodePropertyCommand(hkFinishLoadedObjectFlag);

    unsigned __int64 m_characterId;   // 10
    hkStringPtr m_nodeName;   // 18
    hkStringPtr m_propertyName;   // 20
    uint8_t m_propertyValue[0x4];   // 28 hkbVariableValue
    int m_padding;   // 2C
};

hkbSetNodePropertyCommand::hkbSetNodePropertyCommand(hkFinishLoadedObjectFlag flag)
    : m_nodeName(flag), m_propertyName(flag)
{
}
}   // namespace ns_hkbSetNodePropertyCommand_ctor_hkFinishLoadedObjectFlag

// @f4 0x141deb290  Havok/behavior/utilities/visualdebugger/hkbvdbcommands.h:140
namespace ns_hkbSetWordVariableCommand_ctor_hkFinishLoadedObjectFlag {
// src: PC_PDB_2019 0x141deb290 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)


class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    uint8_t pad08[0x8];
};


class hkbSetWordVariableCommand : public hkReferencedObject
{
public:
    hkbSetWordVariableCommand(hkFinishLoadedObjectFlag);

    unsigned __int64 m_characterId;   // 10
    hkStringPtr m_variableName;   // 18
    uint8_t m_value[0x10];   // 20 hkbVariableValue
    uint8_t m_quadValue[0x10];   // 30 hkVector4f
    uint8_t m_type[0x1];   // 40 hkEnum<enum hkbVariableInfo::VariableType,unsigned char>
    uint8_t m_global[0xf];   // 41 hkBool
};

hkbSetWordVariableCommand::hkbSetWordVariableCommand(hkFinishLoadedObjectFlag flag)
    : m_variableName(flag)
{
}
}   // namespace ns_hkbSetWordVariableCommand_ctor_hkFinishLoadedObjectFlag

// @f4 0x141deb2e0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkbBehaviorInfo_IdToNamePair_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x141deb2e0
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;


struct Elem
{
	hkStringPtr m_name;
	hkStringPtr m_value;
	char m_tail[8];

	~Elem() {}
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
};

// src: PC_PDB_2019 0x141deb2e0
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template hkArray<Elem, hkContainerHeapAllocator>::~hkArray();
}   // namespace ns_hkArray_hkbBehaviorInfo_IdToNamePair_hkContainerHeapAllocator_dtor

// @f4 0x141deb730
namespace ns_hkbBehaviorGraphInternalStateInfo_dtor {
// src: PC_PDB_2019 0x141deb730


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

class __declspec(novtable) hkbBehaviorGraphInternalStateInfo : public hkReferencedObject {
public:
    virtual ~hkbBehaviorGraphInternalStateInfo();
    uint64_t m_characterId;                                   // +0x10
    hkRefPtr<hkReferencedObject> m_unk18;             // +0x18
    hkObjArray<hkRefPtr<hkReferencedObject> > m_unk20; // +0x20
    hkPodArray<uint16_t> m_unk30;                     // +0x30
    hkPodArray<uint16_t> m_unk40;                     // +0x40
};

hkbBehaviorGraphInternalStateInfo::~hkbBehaviorGraphInternalStateInfo() {
}
}   // namespace ns_hkbBehaviorGraphInternalStateInfo_dtor

// @f4 0x141deb9a0
namespace ns_hkbCameraVariablesChangedCommand_dtor {
// src: PC_PDB_2019 0x141deb9a0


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


struct Elem16 {
    uint8_t b[16];
};

class __declspec(novtable) hkbCameraVariablesChangedCommand : public hkReferencedObject {
public:
    virtual ~hkbCameraVariablesChangedCommand();
    hkObjArray<hkStringPtr> m_unk10;      // +0x10
    hkPodArray<uint32_t> m_unk20;         // +0x20
    hkObjArray<hkStringPtr> m_unk30;      // +0x30
    hkPodArray<Elem16> m_unk40;           // +0x40
};

hkbCameraVariablesChangedCommand::~hkbCameraVariablesChangedCommand() {
}
}   // namespace ns_hkbCameraVariablesChangedCommand_dtor

// @f4 0x141debb00
// src: PC_PDB_2019 0x141debb00


extern char hkContainerHeapAllocator_s_alloc[];




class hkaSkeleton : public hkReferencedObject {};




class hkbCharacterAddedInfo : public hkReferencedObject {
public:
    uint64_t m_characterId;
    hkStringPtr m_instanceName;
    hkStringPtr m_templateName;
    hkStringPtr m_fullPathToProject;
    hkStringPtr m_localScriptsPath;
    hkStringPtr m_remoteScriptsPath;
    hkRefPtr<hkaSkeleton> m_skeleton;
    uint64_t m_pad48;
    hkQsTransformf m_worldFromModel;
    hkArray<hkQsTransformf> m_poseModelSpace;
};

inline void destroyCharacterAddedInfo(hkbCharacterAddedInfo* p) {
    p->hkbCharacterAddedInfo::~hkbCharacterAddedInfo();
}

void (*g_keepDtor)(hkbCharacterAddedInfo*) = &destroyCharacterAddedInfo;

// @f4 0x141debea0
namespace ns_hkbSetBehaviorCommand_dtor {
// src: PC_PDB_2019 0x141debea0


extern "C" char hkContainerHeapAllocator_s_alloc[];

struct hkContainerHeapAllocator {
    static __forceinline hkMemoryAllocator& get() {
        return *reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc);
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

class __declspec(novtable) hkbSetBehaviorCommand : public hkReferencedObject {
public:
    virtual ~hkbSetBehaviorCommand();
    uint64_t m_characterId;                                   // +0x10
    hkRefPtr<hkReferencedObject> m_unk18;             // +0x18
    hkRefPtr<hkReferencedObject> m_unk20;             // +0x20
    hkObjArray<hkRefPtr<hkReferencedObject> > m_unk28; // +0x28
};

hkbSetBehaviorCommand::~hkbSetBehaviorCommand() {
}
}   // namespace ns_hkbSetBehaviorCommand_dtor

// @f4 0x141decbf0
namespace ns_hkbBehaviorEventsInfo_scalar_deleting_dtor {
// src: PC_PDB_2019 0x141decbf0
// hkbBehaviorEventsInfo's vector deleting destructor: runs the destructor, then (when asked) returns the object to the thread's
// Havok heap using its recorded allocation size (or the class size when none was recorded).

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance();
    hkMemoryAllocator& heap() { return *m_heap; }

    uint8_t unk00[0x58];
    hkMemoryAllocator* m_heap;
};

extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS index)

inline hkMemoryRouter& hkMemoryRouter::getInstance()
{
    return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
}

class hkContainerHeapAllocator
{
public:
    class Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get();
};

extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc

inline hkMemoryAllocator& hkContainerHeapAllocator::get()
{
    return hkContainerHeapAllocator_s_alloc;
}

template <typename T, typename Allocator>
class hkArray
{
public:
    ~hkArray()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0)
            Allocator::get().bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (int)sizeof(T));
        m_data = 0;
        m_capacityAndFlags = (int)0x80000000;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};


struct Element_18
{
    uint8_t unk00[0x2];
};


class hkReferencedObject : public hkBaseObject
{
public:
    uint16_t m_referenceCount;
    uint16_t m_memSizeAndFlags;
};

class __declspec(novtable) hkbBehaviorEventsInfo : public hkReferencedObject
{
public:
    virtual ~hkbBehaviorEventsInfo() {}

    void operator delete(void* p)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        int size = (b->m_memSizeAndFlags == 0xffff) ? (int)sizeof(hkbBehaviorEventsInfo) : b->m_memSizeAndFlags;
        hkMemoryRouter::getInstance().heap().blockFree(p, size);
    }

    void* hkbBehaviorEventsInfo_scalar_deleting_dtor(unsigned int auiFlags);

    uint8_t unk10[0x18 - 0x10];
    hkArray<Element_18, hkContainerHeapAllocator> m_array18;
    uint8_t unk28[0x30 - 0x28];
};

// The compiler-generated vector deleting destructor, written out under the placeholder name.
void* hkbBehaviorEventsInfo::hkbBehaviorEventsInfo_scalar_deleting_dtor(unsigned int auiFlags)
{
    this->hkbBehaviorEventsInfo::~hkbBehaviorEventsInfo();
    if (auiFlags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_hkbBehaviorEventsInfo_scalar_deleting_dtor

// @f4 0x141decff0
namespace ns_hkbEventRaisedInfo_scalar_deleting_dtor {
// src: PC_PDB_2019 0x141decff0
// hkbEventRaisedInfo's vector deleting destructor: runs the destructor, then (when asked) returns the object to the thread's
// Havok heap using its recorded allocation size (or the class size when none was recorded).

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);


class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance();
    hkMemoryAllocator& heap() { return *m_heap; }

    uint8_t unk00[0x58];
    hkMemoryAllocator* m_heap;
};

extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS index)

inline hkMemoryRouter& hkMemoryRouter::getInstance()
{
    return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
}


class hkReferencedObject : public hkBaseObject
{
public:
    uint16_t m_referenceCount;
    uint16_t m_memSizeAndFlags;
};

class hkStringPtr
{
public:
    ~hkStringPtr();

    uint8_t unk00[0x18];
};

class __declspec(novtable) hkbEventRaisedInfo : public hkReferencedObject
{
public:
    virtual ~hkbEventRaisedInfo() {}

    void operator delete(void* p)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        int size = (b->m_memSizeAndFlags == 0xffff) ? (int)sizeof(hkbEventRaisedInfo) : b->m_memSizeAndFlags;
        hkMemoryRouter::getInstance().heap().blockFree(p, size);
    }

    void* hkbEventRaisedInfo_scalar_deleting_dtor(unsigned int auiFlags);

    uint8_t unk10[0x18 - 0x10];
    hkStringPtr m_member18;
};

// The compiler-generated vector deleting destructor, written out under the placeholder name.
void* hkbEventRaisedInfo::hkbEventRaisedInfo_scalar_deleting_dtor(unsigned int auiFlags)
{
    this->hkbEventRaisedInfo::~hkbEventRaisedInfo();
    if (auiFlags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_hkbEventRaisedInfo_scalar_deleting_dtor

// @f4 0x141ded440  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkbBehaviorInfo_IdToNamePair_clearAndDeallocate {

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void clear() { m_size = 0; }
    void _clearAndDeallocate(hkMemoryAllocator& alloc);
    static __forceinline void destruct(T* p, int n) {
        for (int i = n - 1; i >= 0; --i)
            p[i].~T();
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
struct hkbBehaviorInfo { struct IdToNamePair { hkStringPtr m_behaviorName; hkStringPtr m_nodeName; int16_t m_toolType; int16_t m_id; }; };

// src: PC_PDB_2019 0x141ded440
template <>
void hkArrayBase<hkbBehaviorInfo::IdToNamePair>::_clearAndDeallocate(hkMemoryAllocator& alloc) {
    destruct(m_data, m_size);
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc.bufFree(m_data, getCapacity() * sizeof(hkbBehaviorInfo::IdToNamePair));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArrayBase_hkbBehaviorInfo_IdToNamePair_clearAndDeallocate

// @f4 0x141ded670  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_hkbBehaviorInfo_IdToNamePair_clear {

namespace hkArrayUtil
{
    template<typename T>
    inline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
}

template<typename T>
class hkArrayBase
{
public:
    // src: PC_PDB_2019 0x141ded670
    void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkbBehaviorInfo { struct IdToNamePair
{
    hkStringPtr m_string00;
    hkStringPtr m_string08;
    uint64_t unk10;
};
}

template void hkArrayBase<hkbBehaviorInfo::IdToNamePair>::clear();
}   // namespace ns_hkArrayBase_hkbBehaviorInfo_IdToNamePair_clear

// @f4 0x141ded830  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkbBehaviorInfo {
// src: PC_PDB_2019 0x141ded830
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;


struct Elem
{
	hkStringPtr m_name;
	hkStringPtr m_value;
	char m_tail[8];

	~Elem() {}
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void clearAndDeallocate();
};

// src: PC_PDB_2019 0x141ded830
template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template void hkArray<Elem, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace ns_hkArray_clearAndDeallocate_hkbBehaviorInfo
