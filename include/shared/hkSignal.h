#pragma once
#include "f4_common.h"

class hkBool;
struct hkSlot;
class hkSignal
{
public:
	void* m_pThis;

	void destroy();

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    hkSlot *getSlots() const;
    bool hasSubscriptions();
    void unsubscribeAll(void *);
    hkBool unsubscribeInternal(void *, const void *, int);
    void reset();

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    hkSlot *find(void *, const void *, int);
    void printReport() const;
};
