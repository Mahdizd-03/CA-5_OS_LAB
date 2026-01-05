#include "types.h"
#include "user.h"

int
main(void)
{
  for (int round = 0; round < 4; round++) {
    for (int i = 0; i < 5; i++) {
      writepage(i, round);
    }
  }

  pti_stats();
  exit();
}
