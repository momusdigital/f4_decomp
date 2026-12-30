#include "f4_common.h"

namespace bnet {
enum BNetError { kNone = 0 };
namespace _impl {
class AsyncOperation;
template <class T, class E> class Observable;
template <class T> class Observer {
public:
	void* unk00;
	void* unk08;
	void* unk10;
	void Release();
};
}
}

typedef bnet::_impl::Observer<bnet::_impl::Observable<bnet::_impl::AsyncOperation, bnet::BNetError> > OpObserver;

struct Source {
	void* unk00;
};

namespace bnet {
class AsyncOperationProxy : public ::OpObserver {
public:
	AsyncOperationProxy(const AsyncOperationProxy& arOther);
	~AsyncOperationProxy() { Release(); }

private:
	void* unk18;
};
}

struct Handle : public bnet::AsyncOperationProxy {
	Handle(Source* apSource);
};

namespace bnet {

class Job;

class HttpTransport {
public:
	void* unk00;
	void* unk08;
	void* unk10;
	Source observable;
};

template <class T>
class UniquePtr {
public:
	T* pObject;
	void (*pfnRelease)(T* apObject);

	~UniquePtr()
	{
		if (pfnRelease)
			pfnRelease(pObject);
		pObject = 0;
	}
};

class JobQueue {
public:
	virtual void v00();
	virtual void v08();
	virtual void v10();
	virtual void Push(const UniquePtr<Job>& arJob);
};

}

bnet::UniquePtr<bnet::HttpTransport> bnet_TransportFactory_Create_Optional(void* apRequest, void* apCallbackQueue, uint32_t* apHttpConfig);
bnet::UniquePtr<bnet::Job> bnet_impl_UniquePtrFactory_StaticCast_bnet_Job_bnet_HttpTransport(const bnet::UniquePtr<bnet::HttpTransport>& arTransport);
bnet::AsyncOperationProxy bnet_AsyncOperationProxy_ctor(Handle& arHandle);

namespace bnet {

class Network {
public:
	void* unk000;
	char unk008[0x438];
	uint32_t httpConfig;
	uint32_t unk444;
	uint64_t unk448;
	JobQueue jobQueue;
	char unk458[0x1a270];
	void* pCallbackQueue;

	AsyncOperationProxy SendHttpRequest(void* apRequest);
};

// src: RTTI bnet::Network, bnet::HttpTransport, bnet::ProducerConsumerQueue<bnet::UniquePtr<bnet::Job>, bnet::ta::ThreadSafe>, and reasoned method name
AsyncOperationProxy Network::SendHttpRequest(void* apRequest)
{
	UniquePtr<HttpTransport> transport = bnet_TransportFactory_Create_Optional(apRequest, pCallbackQueue, &httpConfig);
	Handle proxy(transport.pObject ? &transport.pObject->observable : 0);
	jobQueue.Push(bnet_impl_UniquePtrFactory_StaticCast_bnet_Job_bnet_HttpTransport(transport));
	// Q14: a constant-false return path before the final return reproduces the empty state-0 unwind slot
	if (false)
		return bnet_AsyncOperationProxy_ctor(proxy);
	return bnet_AsyncOperationProxy_ctor(proxy);
}

}
