// Functions of bnet/SuspendFlow in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <algorithm>
#include <atomic>
#include "BSSpinLock.h"
#include "shared/QueueEntry.h"

// @f4 0x1425fc040
extern void bnet_impl_Observable_bnet_impl_AsyncOperation_bnet_BNetError_Destroy(void*);
extern void bnet_ProducerConsumerQueue_QueueInternal_dtor(void*);
extern void eh_vector_destructor_iterator(void*,unsigned __int64,int,void(*)(void*));
namespace bnet { class Job; template<class T> class UniquePtr; template<class T> class IProducerConsumerQueue { public: virtual ~IProducerConsumerQueue(){} unsigned __int64 field08; }; }
struct JobStorage { virtual ~JobStorage(); unsigned __int64 field08,field10; };
struct JobCollectionStorage { virtual ~JobCollectionStorage(); unsigned __int64 field20; unsigned __int64 field28; unsigned __int64 field30; unsigned __int64 field38; unsigned __int64 field40; unsigned __int64 field48; unsigned __int64 field50; unsigned __int64 field58; unsigned __int64 field60; unsigned __int64 field68; unsigned __int64 field70; unsigned __int64 field78; unsigned __int64 field80; unsigned __int64 field88; unsigned __int64 field90; unsigned __int64 field98; unsigned __int64 fielda0; unsigned __int64 fielda8; unsigned __int64 fieldb0; unsigned __int64 fieldb8; unsigned __int64 fieldc0; unsigned __int64 fieldc8; unsigned __int64 fieldd0; unsigned __int64 fieldd8; };
struct JobBase_bnet_detail_Composite_dtor : JobStorage, JobCollectionStorage { virtual ~JobBase_bnet_detail_Composite_dtor(); };
struct Queue { bnet::IProducerConsumerQueue<bnet::UniquePtr<bnet::Job> > interface; QueueEntry entries[2]; ~Queue(){eh_vector_destructor_iterator(entries,sizeof(QueueEntry),2,bnet_ProducerConsumerQueue_QueueInternal_dtor);} };
// Never final classes, so they have no tables of their own.
struct __declspec(novtable) FlowStorage : JobBase_bnet_detail_Composite_dtor { virtual ~FlowStorage() {} };
struct __declspec(novtable) ImplStorage : FlowStorage { Queue queue; virtual ~ImplStorage() {} };
struct AsyncOperationStorage { virtual ~AsyncOperationStorage() {} };
struct ObservableStorage : public AsyncOperationStorage {
    unsigned __int64 field08, field10, field18, field20;
    virtual ~ObservableStorage() { bnet_impl_Observable_bnet_impl_AsyncOperation_bnet_BNetError_Destroy(this); }
};
struct CallbackHandle { void* pointer; void(*destroy)(void*); ~CallbackHandle(){if(destroy)destroy(pointer);pointer=0;} };
class bnet_SuspendFlow_dtor : public ImplStorage, public ObservableStorage { public: CallbackHandle callback; virtual ~bnet_SuspendFlow_dtor(); };
// src: RTTI SuspendFlow destructor and its Job, IJobCollection and operation vtables, 0x1425fc040
bnet_SuspendFlow_dtor::~bnet_SuspendFlow_dtor(){bnet_impl_Observable_bnet_impl_AsyncOperation_bnet_BNetError_Destroy(static_cast<ObservableStorage*>(this));}
