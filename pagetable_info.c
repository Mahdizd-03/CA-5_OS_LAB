#include "types.h"
#include "defs.h"
#include "pagetable_info.h"

struct page_table_info pti;

void
pti_init(void)
{
  initlock(&pti.lock, "pti");
  for (int i = 0; i < MAX_PAGES; i++) {
    pti.pages[i].valid = 0;
  }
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


