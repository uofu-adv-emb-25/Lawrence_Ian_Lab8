#include <can2040.h>
#include <hardware/regs/intctrl.h>
#include <stdio.h>
#include <pico/stdlib.h>
#include "FreeRTOS.h"
#include "string.h"
#include <task.h>
#include <queue.h>

UBaseType_t priority = tskIDLE_PRIORITY + 1;
uint32_t id = 0x0;

static struct can2040 cbus;
#define MAX_SIZE 64
#define PACKET_SIZE 7
#define DELAY 1
#define DELAY_MS 1

int tx_flag = 0;
QueueHandle_t q;

static void can2040_cb(struct can2040 *cd, uint32_t notify, struct can2040_msg *msg)
{
    if (notify == CAN2040_NOTIFY_RX) {
        xQueueSendToBack(q, msg, portMAX_DELAY);
    }
    if(notify == CAN2040_NOTIFY_TX)
        tx_flag=1;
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

void tx_task(void *params)
{
    struct can2040_msg msg;
    const char *text = "Hello\n";

    msg.id = id;
    msg.dlc = strlen(text);
    memcpy(msg.data, text, msg.dlc);

    while (1)
    {
        can2040_transmit(&cbus, &msg);

        if (tx_flag) {
            tx_flag = 0;
            printf("TX complete\n");
        }
        #ifdef DELAY
            vTaskDelay(pdMS_TO_TICKS(DELAY_MS));
        #endif
    }
}

void rx_task(void)
{
    while(1){
        struct can2040_msg message;
        if(xQueueReceive(q, &message, portMAX_DELAY) == pdPASS){
            printf("Received message: %s\n", message.data);
        }
    }
}

int main() {
    stdio_init_all();
    canbus_setup();

    q = xQueueCreate(50, sizeof(struct can2040_msg));
    xTaskCreate(tx_task, "tx", configMINIMAL_STACK_SIZE, NULL, priority, NULL);
    xTaskCreate(rx_task, "rx", configMINIMAL_STACK_SIZE, NULL, priority, NULL);

    vTaskStartScheduler();

    // Should never get here
    while(1);
}