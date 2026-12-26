// src/f4staging/f4blk_140d40000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"


// @f4 0x140d478b0
namespace f4m_140d478b0 {
void FUN_141b427e0(void* a_string);

// The other one-pointer string kind the value holds; its destructor is the routine at 0x141b427e0.
struct PooledStringB
{
	~PooledStringB() { FUN_141b427e0(this); }

	const char* m_data;
};

// The value this source holds: two one-pointer strings (layout from this destructor).
class HUDSubtitleDisplayEvent
{
public:
	PooledStringB m_first;
	PooledStringB m_second;
};

template <class T>
class BSTValueRequestEvent
{
};

template <class Event>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}
	virtual int ProcessEvent(const Event* a_event, void* a_source);
};

// An optional value: storage for one T and a flag saying whether it holds one.
template <class T>
class BSTOptional
{
public:
	~BSTOptional() { Reset(); }

	void Reset()
	{
		if (m_hasValue)
		{
			reinterpret_cast<T*>(m_storage)->~T();
			m_hasValue = false;
		}
	}

	__declspec(align(8)) char m_storage[sizeof(T)];
	bool m_hasValue;
};

// The global source of value requests; value event sources register with its sink list at +0x10.
struct ValueRequestEventSourceLayout
{
	void* m_unk00;
	void* m_unk08;
	void* m_sinks;
};

extern ValueRequestEventSourceLayout* DAT_145a66960;

void FUN_140d53ad0(void* a_sinks, void* a_sink);
void FUN_140d4bdf0(void* a_source);

// A value event source: answers value requests for T with the value it holds (the lock after the value).
template <class T>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<T> >
{
public:
	virtual ~BSTValueEventSource();

	BSTOptional<T> m_value;
	void* m_lock;
};

// src: RTTI (the vtable ??_7?$BSTValueEventSource@VHUDSubtitleDisplayEvent@@@@6B@ this destructor installs)
// Unregisters from the global source of value requests, clears the held value through FUN_140d4bdf0, then the
// members and the base are destroyed.
template <>
BSTValueEventSource<HUDSubtitleDisplayEvent>::~BSTValueEventSource()
{
	if (DAT_145a66960)
		FUN_140d53ad0(&DAT_145a66960->m_sinks, this);
	FUN_140d4bdf0(this);
}
}   // namespace f4m_140d478b0
