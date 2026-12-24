#include "lcd4_lvgl.h"
#include "lv_demos.h"

void app_main(void)
{
    lcd4_lvgl_start(NULL);
    lvgl_port_lock(0);

#if CONFIG_EXAMPLE_LVGL_WIDGETS
    lv_demo_widgets();
#else
    lv_demo_benchmark();
#endif

    lvgl_port_unlock();
}
