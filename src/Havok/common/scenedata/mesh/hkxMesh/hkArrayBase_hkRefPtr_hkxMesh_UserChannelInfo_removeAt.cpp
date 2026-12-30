#include "hkPlanarPrelude.h"

namespace hkxMesh
{
class UserChannelInfo : public hkReferencedObject
{
};
}

// src: PC_PDB_2019 0x141a893f0
template void hkArrayBase<hkRefPtr<hkxMesh::UserChannelInfo> >::removeAt(int);
