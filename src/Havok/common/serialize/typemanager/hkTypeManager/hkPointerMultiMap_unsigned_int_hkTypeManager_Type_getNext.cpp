#include "hkPlanarPrelude.h"
#include "hkMultiMap.h"
class hkTypeManager {public:struct Type;};
template<class KEY,class VAL,class OPS,class ALLOC>
inline typename hkMultiMap<KEY,VAL,OPS,ALLOC>::Iterator hkMultiMap<KEY,VAL,OPS,ALLOC>::getNext(Iterator it,KEY key)const {
 int index=int(hkUlong(it))+1;
 for(;;) {
  for(;index<=m_hashMod;++index) {
   if(!OPS::isValid(m_elem[index].key)) return reinterpret_cast<Iterator>(hkUlong(m_hashMod+1));
   if(OPS::equal(m_elem[index].key,key)) return reinterpret_cast<Iterator>(hkUlong(index));
  }
  index=0;
 }
}
// src: PC_PDB_2019 0x141937e60
template<> hkPointerMultiMap<unsigned int,hkTypeManager::Type*>::Iterator hkPointerMultiMap<unsigned int,hkTypeManager::Type*>::getNext(Iterator i,unsigned int key)const {
 return m_map.getNext(i,Storage(key));
}
