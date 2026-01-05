#ifndef PAGETABLE_INFO_H
#define PAGETABLE_INFO_H

#include "types.h"
#include "spinlock.h"   

#define MAX_PAGES 4

struct pageinfo {
  uint pa;
  uint vpn;
  int pid;
  int valid;
  uint load_time;
  uint last_used;
  uint use_count;
  int ref_bit;
};

enum replacement_algo {
  ALGO_FIFO = 0,
  ALGO_LRU,
  ALGO_LFU,
  ALGO_CLOCK
};

extern enum replacement_algo current_algo;

struct page_table_info {
  struct spinlock lock;      
  struct pageinfo pages[MAX_PAGES];
  // statistics
  uint total_access;
  uint hit_count;
};

extern struct page_table_info pti;

int pti_lookup(int pid, uint vpn);
int pti_find_free(void);
int pti_fifo_victim(void);
void pti_init(void);
void pti_cleanup_pid(int pid);

#endif
