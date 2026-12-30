#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSScrapArray.h"
#include "types/BGSHeadPart.h"
#include "types/BSFaceGenPendingHeadData.h"
#include "NiAVObject.h"
#include "types/NiCamera.h"
#include "types/BSFaceGenNiNode.h"

class TESNPC;

// A head part list on the scrap heap
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {};

template <>
class BSTArray<BGSHeadPart*, BSScrapArrayAllocator> : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    class const_iterator
    {
    public:
        const_iterator(BGSHeadPart* const* a_p) : m_p(a_p) {}
        BGSHeadPart* const& operator*() const { return *m_p; }
        const_iterator& operator++() { ++m_p; return *this; }
        bool operator!=(const const_iterator& a_rhs) const { return m_p != a_rhs.m_p; }

    private:
        BGSHeadPart* const* m_p;
    };

    bool empty() const { return size == 0; }
    const_iterator begin() const { return const_iterator(empty() ? nullptr : static_cast<BGSHeadPart* const*>(data)); }
    const_iterator end() const { return const_iterator(empty() ? nullptr : static_cast<BGSHeadPart* const*>(data) + size); }
};


// The engine's per-frame update arguments
class NiUpdateData {
public:
    NiUpdateData(float afTime = 0.0f, const NiCamera* apCamera = nullptr) : m_fTime(afTime), m_spCamera(apCamera), m_uiFlags(0), RenderObjects(0), FadeNodeDepth(0) {}

    float m_fTime;
    const NiCamera* m_spCamera;
    unsigned int m_uiFlags;
    unsigned int RenderObjects;
    unsigned int FadeNodeDepth;
};



namespace BSFaceGenUtils {
void PrepareHeadForShaders(const BSScrapArray<BGSHeadPart*>& arHeadPartA, BSFaceGenNiNode* apNode, TESNPC* apNPC, BSFaceGenPendingHeadData* apPendingData);
void PrepareHeadPartForShaders(BSFaceGenNiNode* apFaceNode, BGSHeadPart* apHeadPart, TESNPC* apNPC, BSFaceGenPendingHeadData* apPendingData);
}

// The thread's current memory context
extern __declspec(thread) unsigned int etMemContextS;

class ScopedMemoryContext {
public:
    ScopedMemoryContext(unsigned int auiContext) : m_uiOldContext(etMemContextS) { etMemContextS = auiContext; }
    ~ScopedMemoryContext() { etMemContextS = m_uiOldContext; }

private:
    unsigned int m_uiOldContext;
};

// src: PC_PDB_2019 0x14068beb0
void BSFaceGenUtils::PrepareHeadForShaders(const BSScrapArray<BGSHeadPart*>& arHeadPartA, BSFaceGenNiNode* apNode, TESNPC* apNPC, BSFaceGenPendingHeadData* apPendingHeadData)
{
    ScopedMemoryContext context(0x4d);
    if (!apNode)
        return;
    for (BGSHeadPart* pHeadPart : arHeadPartA)
        PrepareHeadPartForShaders(apNode, pHeadPart, apNPC, apPendingHeadData);
    NiUpdateData UpdateData;
    apNode->Update(UpdateData);
}
