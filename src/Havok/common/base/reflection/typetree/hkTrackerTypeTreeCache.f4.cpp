// Functions of Havok/common/base/reflection/typetree/hkTrackerTypeTreeCache in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141abc6b0  Havok/common/base/reflection/typetree/hkTrackerTypeTreeCache.cpp:59
// Havok 2014.1 hkSubString.h
struct hkSubString
{
	inline int length() const { return int(m_end - m_start); }

	const char* m_start;
	const char* m_end;
};

// Havok 2014.1 hkTrackerTypeTreeNode.h
class hkTrackerTypeTreeNode
{
	public:
		enum Type
		{
			TYPE_UNKNOWN,
			TYPE_POINTER,
			TYPE_REFERENCE,
			TYPE_CLASS_TEMPLATE,
			TYPE_INT8,
			TYPE_INT16,
			TYPE_INT32,
			TYPE_INT64,
			TYPE_UINT8,
			TYPE_UINT16,
			TYPE_UINT32,
			TYPE_UINT64,
			TYPE_FLOAT32,
			TYPE_FLOAT64,
			TYPE_BOOL,
			TYPE_VOID,
			TYPE_NAMED,
			TYPE_ENUM,
			TYPE_CLASS,
			TYPE_ARRAY,
			TYPE_INT_VALUE,
			TYPE_END,
		};
};

// Havok 2014.1 hkTrackerTypeTreeCache.h
class hkTrackerTypeTreeCache : public hkReferencedObject
{
	public:
		typedef hkTrackerTypeTreeNode Node;
		typedef hkTrackerTypeTreeNode::Type Type;

		const Node* newNamedNode(Type type, const hkSubString& name, hkBool allocName = true);
		const Node* newNamedNode(Type type, const char* name, hkBool allocName = true);
};

// Havok 2014.1 hkLocalBuffer.h
template <typename T>
class hkFixedArray
{
	public:
		__forceinline T& operator[] (int i) { return m_data[i]; }
		__forceinline T* begin() { return m_data; }

	protected:
		__forceinline hkFixedArray() {}

		hkPadSpu<T*> m_data;
		hkPadSpu<int> m_size;
};

template <typename T>
class hkLocalBuffer : public hkFixedArray<T>
{
	public:
		__forceinline hkLocalBuffer(int capacity, const char* what = 0)
		{
			this->m_data = hkAllocateStack<T>(capacity);
			this->m_size = capacity;
		}

		__forceinline ~hkLocalBuffer()
		{
			hkDeallocateStack(this->m_data.val(), this->m_size);
		}
};

// src: PC_PDB_2019 0x141abc6b0
const hkTrackerTypeTreeCache::Node* hkTrackerTypeTreeCache::newNamedNode(Type type, const hkSubString& name, hkBool allocName)
{
	const int len = name.length();
	hkLocalBuffer<char> buffer(len + 1);
	hkString::strNcpy(buffer.begin(), name.m_start, len);
	buffer[len] = 0;
	return newNamedNode(type, buffer.begin());
}
