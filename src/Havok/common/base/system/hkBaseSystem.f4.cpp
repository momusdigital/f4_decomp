// Functions of Havok/common/base/system/hkBaseSystem in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141893c20  Havok/common/base/system/hkBaseSystem.cpp:181
namespace ns_hkBaseSystem_initSingletons {
// src: rebuilt from the listing, the PDB layouts and the PDB line map of hkBaseSystem.cpp (no SDK source ships for hkBaseSystem.cpp)
extern hkSingletonInitNode* hkSingletonInitList_2;   // hkSingletonInitList

namespace hkBaseSystem {
    void initSingletons();   // the target
}

void hkBaseSystem::initSingletons()
{
    hkArray<hkSingletonInitNode*, hkContainerTempAllocator> again;
    {
        hkSingletonInitNode** prev = &hkSingletonInitList_2;
        hkSingletonInitNode* node = hkSingletonInitList_2;
        while (node)
        {
            if (*node->m_value == 0 && node->m_createFunc)
            {
                hkReferencedObject* obj = node->m_createFunc();
                if (obj)
                {
                    *node->m_value = obj;
                }
                else
                {
                    again.pushBack(node);
                    hkSingletonInitNode* cur = *prev;
                    node = node->m_next;
                    cur->m_next = 0;
                    *prev = node;
                    continue;
                }
            }
            prev = &node->m_next;
            node = node->m_next;
        }
        while (again.getSize())
        {
            for (int i = again.getSize() - 1; i >= 0; --i)
            {
                hkSingletonInitNode* n = again[i];
                hkReferencedObject* obj = n->m_createFunc();
                if (obj)
                {
                    *n->m_value = obj;
                    *prev = n;
                    prev = &n->m_next;
                    again.removeAt(i);
                }
            }
        }
    }
}
}   // namespace ns_hkBaseSystem_initSingletons

// @f4 0x141893db0  Havok/common/base/system/hkBaseSystem.cpp:267
namespace ns_hkBaseSystem_quitSingletons {
extern hkSingletonInitNode* hkSingletonInitList_2;

namespace hkBaseSystem
{
// src: PC_PDB_2019 0x141893db0
void quitSingletons()
{
    hkInplaceArray<hkSingletonInitNode*, 128> nodes;
    for (hkSingletonInitNode* node = hkSingletonInitList_2; node; node = node->m_next) {
        if (*node->m_value && node->m_createFunc) {
            nodes.pushBack(node);
        }
    }

    for (int index = nodes.getSize() - 1; index >= 0; --index) {
        static_cast<hkReferencedObject*>(*nodes[index]->m_value)->removeReference();
        *nodes[index]->m_value = 0;
    }
}
}
}   // namespace ns_hkBaseSystem_quitSingletons
