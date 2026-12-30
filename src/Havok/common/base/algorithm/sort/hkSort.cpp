// Functions of Havok/common/base/algorithm/sort/hkSort in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <cstdint>
#include "BSTArray.h"
#include "hkPlanarPrelude.h"

// @f4 0x141a7d920  Havok/common/base/algorithm/sort/hkSort.cpp:12
// src: PC_PDB_2019 0x141a7d920

struct ListNode {
    ListNode* next;
};

ListNode* target(ListNode* list) {
    if (!list) {
        return nullptr;
    }
    int insize = 1;
    for (;;) {
        ListNode* p = list;
        int nmerges = 0;
        list = nullptr;
        ListNode** tail = &list;
        while (p) {
            ++nmerges;
            ListNode* q = p;
            int psize = 0;
            while (psize < insize && q) {
                q = q->next;
                ++psize;
            }
            int qsize = insize;
            while (psize > 0 && qsize > 0 && q) {
                ListNode* e;
                if (p <= q) {
                    e = p;
                    p = p->next;
                    --psize;
                } else {
                    e = q;
                    q = q->next;
                    --qsize;
                }
                *tail = e;
                tail = &e->next;
            }
            while (psize > 0) {
                *tail = p;
                tail = &p->next;
                p = p->next;
                --psize;
            }
            while (qsize > 0 && q) {
                *tail = q;
                tail = &q->next;
                q = q->next;
                --qsize;
            }
            p = q;
        }
        *tail = nullptr;
        if (nmerges <= 1) {
            return list;
        }
        insize *= 2;
    }
}
