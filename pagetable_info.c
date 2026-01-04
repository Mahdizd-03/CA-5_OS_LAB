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
