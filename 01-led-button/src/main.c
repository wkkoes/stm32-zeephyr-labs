#include <zephyr/kernel.h>
#include <stdio.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/logging/log.h>

#define LED0_NODE DT_ALIAS(led0)
#define BUTTON_NODE DT_ALIAS(sw0)

LOG_MODULE_REGISTER(my_app, LOG_LEVEL_INF);

static const struct gpio_dt_spec led = GPIO_DT_SPEC_GET(LED0_NODE, gpios);
static const struct gpio_dt_spec button = GPIO_DT_SPEC_GET(BUTTON_NODE, gpios);


int main(void)
{
    int ret;

    if(!gpio_is_ready_dt(&led))
    {
        LOG_INF("LED devide not ready");
        return -1;
    }

    ret = gpio_pin_configure_dt(&led, GPIO_OUTPUT_INACTIVE);
    if(ret< 0)
    {
        LOG_INF("Error initializing gpio LED");
        return ret;
    }

    if(!gpio_is_ready_dt(&button))
    {
        LOG_INF("Button device not ready");
        return -1;
    }

    ret = gpio_pin_configure_dt(&button, GPIO_INPUT);
    if(ret < 0)
    {
        LOG_INF("Error initializing gpio Button");
        return ret;
    } 

    int last_state = 0;
    while(1)
    {
      int state = gpio_pin_get_dt(&button);

      if(state >= 0 && state != last_state)
      {
        if(state == 1)
        {
            LOG_INF("Button pressed");
            gpio_pin_set_dt(&led, 1);
        }
        else
        {
            LOG_INF("Button released");
            gpio_pin_set_dt(&led, 0);
        }

        last_state = state;
      }

      k_msleep(20);

    }
}