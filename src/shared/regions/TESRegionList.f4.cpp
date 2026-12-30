// Functions of shared/regions/TESRegionList in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x140292230  shared/regions/TESRegionList.cpp:74
// Reference: saved FNV tesregionlist.cpp last-owner paired-cache teardown; target has eight pairs and an embedded list.
struct Cache {virtual ~Cache();};struct CachePair {Cache* first;Cache* second;};extern CachePair TESRegionList_pCachedData[8];extern unsigned TESRegionList_iOwnLists;
struct List_BSSimpleList_TESRegion_dtor {void* first;void* last;~List_BSSimpleList_TESRegion_dtor();};
// src: original RTTI TESRegionList.
struct TESRegionList {virtual ~TESRegionList();List_BSSimpleList_TESRegion_dtor regions;bool ownsCache;void Clear();};
TESRegionList::~TESRegionList(){Clear();if(ownsCache && --TESRegionList_iOwnLists==0){Cache* second=0;Cache* first=0;for(unsigned i=0;i<8;++i){first=TESRegionList_pCachedData[i].first;if(first){TESRegionList_pCachedData[i].first=0;delete first;}second=TESRegionList_pCachedData[i].second;if(second){TESRegionList_pCachedData[i].second=0;delete second;}}}}
