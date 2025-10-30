#include <stdio.h>
#include <string.h>
#include <inttypes.h>

#include "pico/stdlib.h"
#include "pico/multicore.h"
#include "hardware/dma.h"

#include "hardware/gpio.h"
#include "hardware/pio.h"

#include "pico/time.h"

#include "debug.pio.h"

#define PIN_DEBUG_BASE 2

// Buffer to hold our sniffed error codes.
static uint8_t buffer[0x1000];

// DMA channel we'll use to read what PIO sends us.
static const int dma_chan = 0;

int main(void) {
    // Initialize rp2040 standard IO
    stdio_init_all();

    sleep_ms(2000);

    printf("Wii errorcode sniffer\n");

    // Start capturing errorcodes
    pio_debug_log_init(pio0, 0, pio_add_program(pio0, &debug_log_program), PIN_DEBUG_BASE);

    // Set up DMA from PIO RX fifo to SRAM
    // 8 bit transfers, increment write, but not read, after each transfer.
    dma_channel_config dma_c = dma_channel_get_default_config(dma_chan);
    channel_config_set_high_priority(&dma_c, true);
    channel_config_set_transfer_data_size(&dma_c, DMA_SIZE_8);
    channel_config_set_read_increment(&dma_c, false);
    channel_config_set_write_increment(&dma_c, true);

    // Select PIO0_RX0 DREQ so DMA only reads when data is available from the PIO instance.
    channel_config_set_dreq(&dma_c, DREQ_PIO0_RX0);

    // Main loop. Schedule DMAs when we run out of buffer space, and clear the next buffer once the new one is being written to.
    while(1) {
        // Start the DMA
        dma_channel_configure(
            dma_chan,                // Channel to be configured
            &dma_c,                  // The configuration for serving data reads
            &buffer[0],              // The initial write address
            &pio0->rxf[0],           // The initial read address
            0x1000,                  // Number of transfers; in this case each is 4 bytes.
            true                     // Start immediately
        );

        int buf_position = 0;
        while(dma_channel_is_busy(dma_chan) || buf_position != 0x1000) {
            int dma_position = 0x1000 - dma_hw->ch[dma_chan].transfer_count;

            if(buf_position != dma_position) {
                printf("%02x\n", buffer[buf_position]);
                buf_position++;
            }
        }
    }

    return 0;
}
