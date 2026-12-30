// Functions of Havok/behavior/behavior/modifier/handik/hkbHandIkControlsModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "shared/hkbVariableBindingSet.h"
#include "havok_base.h"
#include "types/hkbHandle.h"
#include "types/hkbNodeInfo.h"

// @f4 0x141edf0c0  Havok/behavior/behavior/modifier/handik/hkbHandIkControlsModifier.cpp:18
namespace ns_hkbHandIkControlsModifier_ctor {
// src: Fallout 4 HKX reflection, hkbBindable, hkbNode and hkbModifier
class hkbVariableBindingSet;
class hkbHandle;
class hkbBindable : public hkReferencedObject {
protected:
    hkbVariableBindingSet* m_variableBindingSet;
    hkArray<void*> m_cachedBindables;
    hkBool m_areBindablesCached;
    hkBool m_hasEnableChanged;
};
class hkbNodeInfo;
class hkbNode : public hkbBindable {
protected:
    hkbNode(const hkbNode&);
    hkUlong m_userData;
    hkStringPtr m_name;
    hkUint16 m_id;
    hkInt8 m_cloneState;
    hkUint8 m_type;
    hkbNodeInfo* m_nodeInfo;
};
class hkbModifier : public hkbNode {
protected:
    hkbModifier(const hkbModifier& mod) : hkbNode(mod), m_enable(mod.m_enable) {}
    hkBool m_enable;
    hkBool m_padModifier[3];
};

// src: Fallout 4 HKX reflection, hkbHandIkControlData version 2
struct hkbHandIkControlData {
    enum HandleChangeMode { HANDLE_CHANGE_MODE_ABRUPT, HANDLE_CHANGE_MODE_CONSTANT_VELOCITY };
    hkVector4 m_targetPosition;
    hkQuaternion m_targetRotation;
    hkVector4 m_targetNormal;
    hkbHandle* m_targetHandle;
    hkReal m_transformOnFraction;
    hkReal m_normalOnFraction;
    hkReal m_fadeInDuration;
    hkReal m_fadeOutDuration;
    hkReal m_extrapolationTimeStep;
    hkReal m_handleChangeSpeed;
    hkEnum<HandleChangeMode, hkInt8> m_handleChangeMode;
    hkBool m_fixUp;
};

class hkbHandIkControlsModifier : public hkbModifier {
public:
    struct Hand {
        hkbHandIkControlData m_controlData;
        hkInt32 m_handIndex;
        hkBool m_enable;
    };
protected:
    hkbHandIkControlsModifier(const hkbHandIkControlsModifier& mod);
    hkArray<Hand> m_hands;
};

static_assert(sizeof(hkbBindable)==0x30,"binding data");
static_assert(sizeof(hkbNode)==0x50,"node");
static_assert(sizeof(hkbModifier)==0x58,"modifier");
static_assert(sizeof(hkbHandIkControlData)==0x60,"control data");
static_assert(sizeof(hkbHandIkControlsModifier::Hand)==0x70,"hand");

// src: PC_PDB_2019 0x141edf0c0
hkbHandIkControlsModifier::hkbHandIkControlsModifier(const hkbHandIkControlsModifier& mod)
    : hkbModifier(mod)
{
    m_hands = mod.m_hands;
}
}   // namespace ns_hkbHandIkControlsModifier_ctor

// @f4 0x141edf8f0  Havok/behavior/behavior/modifier/handik/hkbHandIkControlsModifier.cpp:45
class hkbCharacter;

void hkString_memSet(void* dst, int c, int n);



class hkbBindable : public hkReferencedObject
{
public:
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
    hkArray<hkbBindable*> m_cachedBindables;
    hkBool m_areBindablesCached;
    hkBool m_hasEnableChanged;
};

class hkbNode : public hkbBindable
{
public:
    virtual bool isValid(const hkbCharacter* character, hkStringPtr& errorString) const;

    hkUlong m_userData;
    hkStringPtr m_name;
    hkInt16 m_id;
    hkInt8 m_cloneState;
    hkInt8 m_type;
    hkbNodeInfo* m_nodeInfo;
};

class hkbModifier : public hkbNode
{
public:
    hkBool m_enable;
    hkUint8 m_padModifier[3];
};

template <typename T>
class hkLocalBuffer
{
public:
    hkLocalBuffer(int n) : m_n(n) { m_p = hkAllocateStack<T>(n); }
    ~hkLocalBuffer() { hkDeallocateStack<T>(m_p, m_n); }
    T* begin() { return m_p; }
    T& operator[](int i) { return m_p[i]; }

    T* m_p;
    int m_n;
};

struct hkbHandIkControlData
{
    hkVector4f m_targetPosition;
    hkQuaternionf m_targetRotation;
    hkVector4f m_targetNormal;
    hkRefPtr<hkbHandle> m_targetHandle;
    hkReal m_transformOnFraction;
    hkReal m_normalOnFraction;
    hkReal m_fadeInDuration;
    hkReal m_fadeOutDuration;
    hkReal m_extrapolationTimeStep;
    hkReal m_handleChangeSpeed;
    hkInt8 m_handleChangeMode;
    hkBool m_fixUp;
};

class hkbHandIkControlsModifier : public hkbModifier
{
public:
    struct Hand
    {
        hkbHandIkControlData m_controlData;
        int m_handIndex;
        hkBool m_enable;
    };

    virtual bool isValid(const hkbCharacter* character, hkStringPtr& errorString) const;

    hkArray<Hand> m_hands;
};

// src: PC_PDB_2019 0x141edf8f0
bool hkbHandIkControlsModifier::isValid(const hkbCharacter* character, hkStringPtr& errorString) const
{
    if (m_hands.getSize() > 4)
    {
        errorString = "Too many hands.";
        return false;
    }
    hkLocalBuffer<hkBool> usedIndices(4);
    hkString_memSet(usedIndices.begin(), 0, 4);
    for (int i = 0; i < m_hands.getSize(); i++)
    {
        if (usedIndices[m_hands[i].m_handIndex])
        {
            errorString = "Each hand must have a unique index.";
            return false;
        }
        usedIndices[m_hands[i].m_handIndex] = true;
        if (m_hands[i].m_handIndex >= 4)
        {
            errorString = "Invalid hand index.";
            return false;
        }
    }
    return true;
}

// @f4 0x141ee0960
namespace ns_hkbHandIkControlsModifier_scalar_deleting_dtor {
// src: PC_PDB_2019 0x141ee0960
// hkbHandIkControlsModifier's vector deleting destructor: runs the destructor, then (when asked) returns the object to the thread's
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


struct Element_58
{
    uint8_t unk00[0x70];
};


class hkReferencedObject : public hkBaseObject
{
public:
    uint16_t m_referenceCount;
    uint16_t m_memSizeAndFlags;
};

class hkbNode : public hkReferencedObject
{
public:
    virtual ~hkbNode();

    uint8_t unk10[0x58 - 0x10];
};

class __declspec(novtable) hkbHandIkControlsModifier : public hkbNode
{
public:
    virtual ~hkbHandIkControlsModifier() {}

    void operator delete(void* p)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        int size = (b->m_memSizeAndFlags == 0xffff) ? (int)sizeof(hkbHandIkControlsModifier) : b->m_memSizeAndFlags;
        hkMemoryRouter::getInstance().heap().blockFree(p, size);
    }

    void* hkbHandIkControlsModifier_scalar_deleting_dtor(unsigned int auiFlags);

    hkArray<Element_58, hkContainerHeapAllocator> m_array58;
};

// The compiler-generated vector deleting destructor, written out under the placeholder name.
void* hkbHandIkControlsModifier::hkbHandIkControlsModifier_scalar_deleting_dtor(unsigned int auiFlags)
{
    this->hkbHandIkControlsModifier::~hkbHandIkControlsModifier();
    if (auiFlags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_hkbHandIkControlsModifier_scalar_deleting_dtor
