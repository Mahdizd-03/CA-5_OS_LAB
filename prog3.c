#include "types.h"
#include "user.h"

int
main(void)
{
  for (int r = 0; r < 50; r++) {
    // hot
    writepage(0, 1);
    writepage(1, 1);
    writepage(2, 1);

    // cold
    for (int j = 3; j < 8; j++) {
      writepage(j, 1);
    }
  }

  pti_stats();
  exit();
}
