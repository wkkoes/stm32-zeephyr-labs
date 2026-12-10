#include <stdint.h>
#include <stdbool.h>

#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>
#include <zephyr/drivers/gpio.h>

#define DEBOUNCE_MS 50
#define BUTTON_PRESSED 1

#define LED0_NODE DT_ALIAS(led0)
#define BUTTON_NODE DT_ALIAS(sw0)

LOG_MODULE_REGISTER(main, LOG_LEVEL_INF);

static const struct gpio_dt_spec led0 = GPIO_DT_SPEC_GET(LED0_NODE, gpios);
static const struct gpio_dt_spec button = GPIO_DT_SPEC_GET(BUTTON_NODE, gpios);

static struct gpio_callback button_cb_data;
static struct k_work_delayable button_work;

static void button_work_handler(struct k_work *work)
{
    ARG_UNUSED(work);

    static uint32_t press_count = 0;

    int val = gpio_pin_get_dt(&button);

    if(val == BUTTON_PRESSED)
    {
        press_count++;
        LOG_INF("Button pressed #%u, LED ON", press_count);
        gpio_pin_set_dt(&led0, 1);
    }

    else
    {
        LOG_INF("Button released, LED OFF");
        gpio_pin_set_dt(&led0, 0);
    }
    
}

static void button_isr(const struct device *dev, struct gpio_callback *cb, uint32_t pins)
{
    ARG_UNUSED(dev);
    ARG_UNUSED(cb);
    ARG_UNUSED(pins);

    k_work_reschedule(&button_work, K_MSEC(DEBOUNCE_MS));
}   

int main(void)
{
    int ret;

    if(!gpio_is_ready_dt(&led0))
    {
        LOG_ERR("LED device not ready");
        return 0;
    }

    ret = gpio_pin_configure_dt(&led0, GPIO_OUTPUT_INACTIVE);
    if(ret < 0)
    {
        LOG_ERR("Pin configuration error");
        return ret;
    }

    if(!gpio_is_ready_dt(&button))
    {
        LOG_ERR("Button device not ready");
        return 0;
    }

    ret = gpio_pin_configure_dt(&button, GPIO_INPUT);
    if(ret < 0)
    {
        LOG_ERR("Pin configuration error");
        return ret;
    }

    k_work_init_delayable(&button_work, button_work_handler);

    gpio_init_callback(&button_cb_data, button_isr, BIT(button.pin));

    ret = gpio_add_callback(button.port, &button_cb_data);
    if(ret != 0)
    {
        LOG_ERR("Failed to add callback (%d)", ret);
        return ret;

    }

    ret = gpio_pin_interrupt_configure_dt(&button, GPIO_INT_EDGE_BOTH);
    if(ret != 0)
    {
        LOG_ERR("failed to configure interrupt on gpio pin");
        return ret;
    }

    LOG_INF("Button IRQ ready");
    return 0;
}
