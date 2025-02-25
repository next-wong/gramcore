#include "ch32v10x.h"

#include "board.h"
#include "scale_app.h"
#include "timebase.h"

int main(void) {
  NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);

  board_init();
  timebase_init();
  scale_app_init();

  for (;;) {
    scale_app_step();
  }
}
