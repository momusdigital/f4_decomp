#include "f4_common.h"
#define _HAS_EXCEPTIONS 0
#include <map>

typedef std::map<const char*, std::pair<long, double>> Map;
typedef Map::_Mybase Tree;

// src: PC_PDB_2019 0x140259070
template Tree::iterator Tree::_Insert_hint<Map::value_type&, Tree::_Nodeptr>(Tree::const_iterator, Map::value_type&, Tree::_Nodeptr);
