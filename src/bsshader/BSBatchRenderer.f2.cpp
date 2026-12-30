// Functions of bsshader/BSBatchRenderer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiBound.h"
#include "NiPoint3.h"
#include "types/BSGeometry.h"

// @f4 0x14287d8f0  bsshader/BSBatchRenderer.cpp:1723
namespace ns_PersistentPassList_AlphaSort {

class NiAVObject {
public:
    char objectData[0x70];
    float m_kWorldRotate[3][4];
    NiPoint3 m_kWorldTranslate;
    float m_fWorldScale;
    NiBound m_kWorldBound;
};

class NiCamera : public NiAVObject {
};


class BSRenderPass {
public:
    char passData[0x18];
    BSGeometry* pGeometry;
    char passState[0x40 - 0x20];
    BSRenderPass* pNext;
};

class PersistentPassList {
public:
    BSRenderPass* pHead;
    BSRenderPass* pTail;

    void AlphaSort(const NiCamera* apCamera, bool abGetSortByClosestPoint);
};

// src: PC_PDB_2019 0x14287d8f0
void PersistentPassList::AlphaSort(const NiCamera* apCamera, bool abGetSortByClosestPoint)
{
    float fX = apCamera->m_kWorldRotate[0][0];
    float fY = apCamera->m_kWorldRotate[0][1];
    float fZ = apCamera->m_kWorldRotate[0][2];
    bool bDone = pHead == 0;
    unsigned int uiInSize = 1;
    while (!bDone) {
        BSRenderPass* p = pHead;
        unsigned int uiMerges = 0;
        BSRenderPass** ppTail = &pHead;
        pHead = 0;
        while (p) {
            ++uiMerges;
            BSRenderPass* q = p;
            unsigned int uiPSize = 0;
            for (unsigned int i = 0; i < uiInSize && q; ++i) {
                ++uiPSize;
                q = q->pNext;
            }
            unsigned int uiQSize = uiInSize;
            while (uiPSize > 0 || (uiQSize > 0 && q != 0)) {
                BSRenderPass* e;
                if (uiPSize == 0) {
                    e = q;
                    q = q->pNext;
                    --uiQSize;
                } else if (uiQSize == 0 || !q) {
                    e = p;
                    p = p->pNext;
                    --uiPSize;
                } else {
                    const NiBound& kP = p->pGeometry->m_kWorldBound;
                    const NiBound& kQ = q->pGeometry->m_kWorldBound;
                    float fP = fX * kP.m_kCenter.x + fY * kP.m_kCenter.y + fZ * kP.m_kCenter.z;
                    float fQ = fX * kQ.m_kCenter.x + fY * kQ.m_kCenter.y + fZ * kQ.m_kCenter.z;
                    if (abGetSortByClosestPoint) {
                        fP -= kP.m_fRadius;
                        fQ -= kQ.m_fRadius;
                    }
                    int iResult = 0;
                    if (fP != fQ)
                        iResult = fQ > fP ? 1 : -1;
                    if (iResult <= 0) {
                        e = p;
                        p = p->pNext;
                        --uiPSize;
                    } else {
                        e = q;
                        q = q->pNext;
                        --uiQSize;
                    }
                }
                *ppTail = e;
                pTail = e;
                ppTail = &e->pNext;
            }
            p = q;
        }
        pTail->pNext = 0;
        if (uiMerges <= 1)
            bDone = true;
        uiInSize *= 2;
    }
}
}   // namespace ns_PersistentPassList_AlphaSort
