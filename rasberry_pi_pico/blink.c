#include "pico/cyw43_arch.h"
#include "pico/stdlib.h"

int main() {
  stdio_init_all();

  // Boot the Infineon wireless chip
  if (cyw43_arch_init()) {
    return -1;
  }

  while (true) {
    // Drive LED high
    cyw43_arch_gpio_put(CYW43_WL_GPIO_LED_PIN, 1);
    sleep_ms(500);

    // Drive LED low
    cyw43_arch_gpio_put(CYW43_WL_GPIO_LED_PIN, 0);
    sleep_ms(500);
  }
}
