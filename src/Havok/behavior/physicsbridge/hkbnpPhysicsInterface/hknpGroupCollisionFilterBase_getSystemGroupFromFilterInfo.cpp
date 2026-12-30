#include "f4_common.h"
namespace hknpGroupCollisionFilterTypes { template<int A,int B,int C,int D> class Config; }
template<class Config> class hknpGroupCollisionFilterBase { public: static int getSystemGroupFromFilterInfo(unsigned int filterInfo); };
// src: PC_PDB_2019 0x1418dab40
template<> int hknpGroupCollisionFilterBase<hknpGroupCollisionFilterTypes::Config<5,5,5,16> >::getSystemGroupFromFilterInfo(unsigned int filterInfo) { return static_cast<unsigned short>(filterInfo >> 15); }
