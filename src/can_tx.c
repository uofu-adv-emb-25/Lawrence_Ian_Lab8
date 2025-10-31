#include <can2040.h>
#include <hardware/regs/intctrl.h>
#include <stdio.h>
#include <pico/stdlib.h>
#include "FreeRTOS.h"
#include "string.h"

static struct can2040 cbus;

void printtx(){
    printf("successful tx");
}

static void can2040_cb(struct can2040 *cd, uint32_t notify, struct can2040_msg *msg)
{
    // currently don't care about tx event as we'll be validating arrival on RX pico
    if(notify == CAN2040_NOTIFY_TX)
     printtx();
}

static void PIOx_IRQHandler(void)
{
    can2040_pio_irq_handler(&cbus);
}

void canbus_setup(void)
{
    uint32_t pio_num = 0;
    uint32_t sys_clock = 125000000, bitrate = 500000;
    uint32_t gpio_rx = 4, gpio_tx = 5;

    // Setup canbus
    can2040_setup(&cbus, pio_num);
    can2040_callback_config(&cbus, can2040_cb);

    // Enable irqs
    irq_set_exclusive_handler(PIO0_IRQ_0, PIOx_IRQHandler);
    irq_set_priority(PIO0_IRQ_0, PICO_DEFAULT_IRQ_PRIORITY - 1);
    irq_set_enabled(PIO0_IRQ_0, 1);

    // Start canbus
    can2040_start(&cbus, sys_clock, bitrate, gpio_rx, gpio_tx);
}

int main() {
    stdio_init_all();
    canbus_setup();

    struct can2040_msg msg;
    const char *text = "Hello\n\0";

    msg.id = 0x123;
    msg.dlc = strlen(text);
    memset(msg.data, 0, sizeof(msg.data));
    memcpy(msg.data, text, msg.dlc);

    while(1){
        sleep_ms(5);
        can2040_transmit(&cbus, &msg);
    }
}