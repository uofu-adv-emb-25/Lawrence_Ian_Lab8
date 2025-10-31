#include <can2040.h>
#include <hardware/regs/intctrl.h>
#include <stdio.h>
#include <pico/stdlib.h>
#include <string.h>

#define MAX_SIZE 64
#define PACKET_SIZE 8

static struct can2040 cbus;

char message[PACKET_SIZE];
uint8_t msg_flag = 0;


static void can2040_cb(struct can2040 *cd, uint32_t notify, struct can2040_msg *msg)
{
    // Recieve message and add to a variable that we'll print from in main
    if(notify == CAN2040_NOTIFY_RX) {
        msg_flag = 1;
        strncpy(message, msg, PACKET_SIZE);
    }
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

    while(1){
        if(msg_flag){
            msg_flag=0;
            printf("Receieved string: %s", message);
        }
        else printf("x");
    }
}