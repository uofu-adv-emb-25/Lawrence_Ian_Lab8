#include <can2040.h>
#include <hardware/regs/intctrl.h>
#include <stdio.h>
#include <pico/stdlib.h>
#include <string.h>

#define MAX_SIZE 64
#define PACKET_SIZE 7

static struct can2040 cbus;

volatile char message[PACKET_SIZE];
volatile uint8_t msg_flag = 0;


static void can2040_cb(struct can2040 *cd, uint32_t notify, struct can2040_msg *msg)
{
    if (notify == CAN2040_NOTIFY_RX) {
        size_t len = msg->dlc;
        if (len >= PACKET_SIZE) {
            len = PACKET_SIZE - 1;   // leave room for '\0'
        }

        memcpy(message, msg->data, len);
        message[len] = '\0';         // make it a valid C string

        msg_flag = 1;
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
    }
}