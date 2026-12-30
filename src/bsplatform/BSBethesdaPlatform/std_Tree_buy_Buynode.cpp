#include "f4_common.h"

#include <xtree>

namespace BSPlatform
{
class BSAsyncRequestBase; // src: PC_PDB_2019 0x142577ac0
}

// src: reasoned names for the asynchronous request tree's template arguments
typedef std::pair<unsigned __int64, BSPlatform::BSAsyncRequestBase*> RequestEntry;
typedef std::pair<const unsigned __int64, BSPlatform::BSAsyncRequestBase*> StoredRequestEntry;
typedef std::_Tree_node<StoredRequestEntry, void*> RequestTreeNode;
typedef std::_Tree_buy<StoredRequestEntry, std::allocator<StoredRequestEntry> > RequestTreeAllocator;

// src: PC_PDB_2019 0x14257b460
template <>
RequestTreeNode* RequestTreeAllocator::_Buynode0();

// src: reasoned name for the tree allocator's node-release helper at 0x14257b620 (real name unknown)
void std_Tree_buy_Freenode0_uint64(RequestTreeAllocator* alloc, RequestTreeNode* node);

// src: PC_PDB_2019 0x142577ac0
template <>
template <>
RequestTreeNode* RequestTreeAllocator::_Buynode<RequestEntry>(RequestEntry&& _V0)
{
	RequestTreeNode* _Pnode = _Buynode0();
	this->_Color(_Pnode) = this->_Red;
	this->_Isnil(_Pnode) = false;
	try
	{
		this->_Getal().construct(
			std::addressof(this->_Myval(_Pnode)),
			std::forward<RequestEntry>(_V0));
	}
	catch (...)
	{
		std_Tree_buy_Freenode0_uint64(this, _Pnode);
		throw;
	}
	return _Pnode;
}
