#include "f4_common.h"
#include <deque>
namespace Json { class Value; }

// src: PC_PDB_2019 0x14149a830
template void std::deque<Json::Value *,std::allocator<Json::Value *>>::push_back(Json::Value * &&);
