#include "types.h"
#include "defs.h"
#include "pagetable_info.h"

struct page_table_info pti;

enum replacement_algo current_algo = ALGO_FIFO;

static int clock_hand = 0;

void
pti_init(void)
{
  initlock(&pti.lock, "pti");

  for (int i = 0; i < MAX_PAGES; i++)
    pti.pages[i].valid = 0;

  pti.total_access = 0;
  pti.hit_count = 0;

  cprintf("[PTI] initialized\n");
}

// find page in table

int
pti_lookup(int pid, uint vpn)
{
  for (int i = 0; i < MAX_PAGES; i++) {
    if (pti.pages[i].valid &&
        pti.pages[i].pid == pid &&
        pti.pages[i].vpn == vpn)
      return i;
  }
  return -1;
}

// find a free slot

int
pti_find_free(void)
{
  for (int i = 0; i < MAX_PAGES; i++) {
    if (!pti.pages[i].valid)
      return i;
  }
  return -1;
}

// FIFO

int
pti_fifo_victim(void)
{
  int victim = -1;
  uint oldest = 0xFFFFFFFF;

  for (int i = 0; i < MAX_PAGES; i++) {
    if (pti.pages[i].valid && pti.pages[i].load_time < oldest) {
      oldest = pti.pages[i].load_time;
      victim = i;
    }
  }
  return victim;
}

int
pti_lru_victim(void)
{
  int victim = -1;
  uint oldest = 0xFFFFFFFF;

  for (int i = 0; i < MAX_PAGES; i++) {
    if (pti.pages[i].valid &&
        pti.pages[i].last_used < oldest) {
      oldest = pti.pages[i].last_used;
      victim = i;
    }
  }
  return victim;
}

int
pti_lfu_victim(void)
{
  int victim = -1;
  uint min_use = 0xFFFFFFFF;
  uint oldest = 0xFFFFFFFF;

  for (int i = 0; i < MAX_PAGES; i++) {
    if (!pti.pages[i].valid)
      continue;

    if (pti.pages[i].use_count < min_use ||
       (pti.pages[i].use_count == min_use &&
        pti.pages[i].load_time < oldest)) {

      min_use = pti.pages[i].use_count;
      oldest = pti.pages[i].load_time;
      victim = i;
    }
  }
  return victim;
}

int
pti_clock_victim(void)
{
  for (int scanned = 0; scanned < MAX_PAGES * 2; scanned++) {
    int i = clock_hand;
    clock_hand = (clock_hand + 1) % MAX_PAGES;

    if (!pti.pages[i].valid)
      continue;

    if (pti.pages[i].ref_bit == 0)
      return i;

    pti.pages[i].ref_bit = 0; // second chance
  }
  return 0;
}

int
pti_select_victim(void)
{
  switch (current_algo) {
  case ALGO_FIFO:
    return pti_fifo_victim();
  case ALGO_LRU:
    return pti_lru_victim();
  case ALGO_LFU:
    return pti_lfu_victim();
  case ALGO_CLOCK:
    return pti_clock_victim();
  default:
    return pti_fifo_victim();
  }
}

void
pti_record_access(int pid, uint vpn)
{
  acquire(&pti.lock);

  pti.total_access++;

  int idx = pti_lookup(pid, vpn);
  if (idx >= 0) {
    // hit 
    pti.hit_count++;
  } else {
    // update
    int free_idx = pti_find_free();
    if (free_idx < 0) {
      free_idx = pti_select_victim();
    }

    // new page shit
    pti.pages[free_idx].pa = 0; // if no pa, 0
    pti.pages[free_idx].vpn = vpn;
    pti.pages[free_idx].pid = pid;
    pti.pages[free_idx].valid = 1;

    pti.pages[free_idx].load_time = ticks;
    pti.pages[free_idx].last_used = ticks;
    pti.pages[free_idx].use_count = 1;
    pti.pages[free_idx].ref_bit = 1;
  } 

  release(&pti.lock);
}

void
pti_cleanup_pid(int pid)
{
  acquire(&pti.lock);

  for (int i = 0; i < MAX_PAGES; i++) {
    if (pti.pages[i].valid && pti.pages[i].pid == pid) {
      pti.pages[i].valid = 0;
    }
  }

  release(&pti.lock);
}

