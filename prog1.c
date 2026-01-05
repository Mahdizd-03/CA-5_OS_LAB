#include "types.h"
#include "user.h"
#include "mmu.h"

int
main(void)
{
  char *buf = sbrk(10 * PGSIZE);

  for (int i = 0; i < 10; i++) {
    writepage(buf + i * PGSIZE, i);
  }

  pti_stats();
  exit();
}
