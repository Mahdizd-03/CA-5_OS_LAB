#ifndef PAGETABLE_INFO_H
#define PAGETABLE_INFO_H

#include "spinlock.h"
#include "types.h"

#define MAX_PAGES 4   

struct pageinfo {
  uint pa;           // physical address
  uint vpn;          // virtual page number
  int pid;           // owner process
  int valid;         // 0 = invalid, 1 = valid
  uint load_time;    // FIFO
  uint last_used;    // LRU
  uint use_count;    // LFU
  int ref_bit;       // Clock
};

struct page_table_info {
  struct spinlock lock;
  struct pageinfo pages[MAX_PAGES];
};

extern struct page_table_info pti;

#endif
