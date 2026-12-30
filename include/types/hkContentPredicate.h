// hkContentPredicate: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct hkVariant;

class hkContentPredicate
{
public:
    // src: PC_PDB_2019
    enum PredicateIdEnum
    {
        NO_PREDICATE,
        USER_PREDICATE_1,
        USER_PREDICATE_2,
        USER_PREDICATE_3,
        USER_PREDICATE_4,
        USER_PREDICATE_5,
        USER_PREDICATE_6,
        USER_PREDICATE_7,
        USER_PREDICATE_8,
        USER_PREDICATE_9,
        USER_PREDICATE_10,
        USER_PREDICATE_11,
        USER_PREDICATE_12,
        USER_PREDICATE_13,
        USER_PREDICATE_14,
        USER_PREDICATE_15,
        USER_PREDICATE_16,
        USER_PREDICATE_17,
        USER_PREDICATE_18,
        USER_PREDICATE_19,
        HAS_ROOT_LEVEL_CONTAINER,
        MAX_PREDICATE_ID,
    };

    static hkContentPredicate *getListHead();
    static hkContentPredicate *findPredicate(unsigned short);
    bool applyPredicate(hkVariant) const;
    hkContentPredicate *getNext() const;

    uint8_t m_id[0x2];   // hkEnum<enum hkContentPredicate::PredicateIdEnum,unsigned short>, 0x0
    const char *m_predicateName;   // 0x8
    void *m_predicate;   // function *, 0x10
    hkContentPredicate *m_next;   // 0x18

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static void mergePredicateList(hkContentPredicate *);
};   // 0x20
