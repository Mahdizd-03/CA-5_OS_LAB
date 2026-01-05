#include "types.h"
#include "user.h"

int
main(void)
{
  for (int r = 0; r < 100; r++) {
    writepage(0, r);
    writepage(1, r);
    writepage(2, r);
    writepage(3, r);
  }

  writepage(0, 1);
  writepage(1, 1);

  writepage(4, 1);

  pti_stats();
  exit();
}
