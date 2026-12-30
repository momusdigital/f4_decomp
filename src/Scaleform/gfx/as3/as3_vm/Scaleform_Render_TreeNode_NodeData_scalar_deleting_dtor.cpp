#include "f4_common.h"

void FreeDefaultAlignedAllocation(void* a_ptr);

namespace Scaleform
{
	namespace Render
	{
		namespace ContextImpl
		{
			class EntryData
			{
			public:
				EntryData();
				virtual ~EntryData();
				uint8_t unk08[0x38];
			};
		}

		class StateData
		{
		public:
			~StateData()
			{
				if (pBag)
					destroyBag_NotEmpty();
			}
		protected:
			void destroyBag_NotEmpty();
		public:
			void* pBag;  // 00
		};

		class TreeNode
		{
		public:
			class __declspec(novtable) NodeDataBase : public ContextImpl::EntryData
			{
			public:
				StateData States;  // 40
			};

			// Stand-in carrying NodeData's vtable so its vector deleting destructor is emitted here.
			// src: PC_PDB_2019 0x1420773d0 (TreeNode::NodeData::`vector deleting destructor')
			template <int N>
			class NodeData : public NodeDataBase
			{
			public:
				NodeData() {}
				static void operator delete(void* p) { FreeDefaultAlignedAllocation(p); }
				static void operator delete[](void* p) { FreeDefaultAlignedAllocation(p); }
			};
		};

		template TreeNode::NodeData<0>::NodeData();
	}
}
