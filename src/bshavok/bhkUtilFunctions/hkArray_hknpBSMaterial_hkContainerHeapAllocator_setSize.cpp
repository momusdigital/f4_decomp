#include "f4_common.h"
#include "hkPlanarPrelude.h"
class hknpBSMaterial : public hkReferencedObject {
public:
    unsigned int m_uiFilterInfo;
    unsigned int m_uiMaterialCRC;
    hknpBSMaterial() : m_uiFilterInfo(0), m_uiMaterialCRC(0) {}
    virtual ~hknpBSMaterial();
};
// src: PC_PDB_2019 0x141d95860
template void hkArray<hknpBSMaterial>::setSize(int size);

