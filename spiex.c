/*
 * Copyright (c) 2022 Balázs Triszka <balika011@gmail.com>
 *
 * This program is free software; you can redistribute it and/or modify it
 * under the terms and conditions of the GNU General Public License,
 * version 2, as published by the Free Software Foundation.
 *
 * This program is distributed in the hope it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE.  See the GNU General Public License for
 * more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <http://www.gnu.org/licenses/>.
 */

// SPI con la consola por PIO y DMA, con la idea y el programa PIO de hax360/PicoFlasher (GPL-2.0,
// Mate Kukri). Va en pio1: pio0 es para los códigos POST / UART de XeLL y el ISD.

#include "pico/stdlib.h"
#include "hardware/dma.h"
#include "hardware/pio.h"
#include "pins.h"
#include "spiex.h"
#include "xbox_spi.pio.h"

#define XBOX_SPI_PIO pio1
#define XBOX_SPI_SM 0

#ifndef SPI_CLKDIV
#define SPI_CLKDIV 1
#endif

extern void xbox_stop_smc();

static int program_offset = -1;
static int tx_channel = -1, rx_channel = -1;

void spiex_init()
{
	if (program_offset >= 0)
		return;

	program_offset = pio_add_program(XBOX_SPI_PIO, &xbox_spi_program);
	// Con clk_sys a 150 MHz: divisor 1 = SPI a 25 MHz (rápido), divisor 2 = 12,5 MHz (seguro).
	xbox_spi_init(XBOX_SPI_PIO, XBOX_SPI_SM, program_offset, SPI_CLKDIV, SPI_SS_N, SPI_CLK, SPI_MOSI, SPI_MISO);

	if (tx_channel < 0)
	{
		tx_channel = dma_claim_unused_channel(true);
		dma_channel_config tc = dma_channel_get_default_config(tx_channel);
		channel_config_set_transfer_data_size(&tc, DMA_SIZE_32);
		channel_config_set_dreq(&tc, pio_get_dreq(XBOX_SPI_PIO, XBOX_SPI_SM, true));
		dma_channel_configure(tx_channel, &tc, &XBOX_SPI_PIO->txf[XBOX_SPI_SM], NULL, 0, false);

		rx_channel = dma_claim_unused_channel(true);
		dma_channel_config rc = dma_channel_get_default_config(rx_channel);
		channel_config_set_transfer_data_size(&rc, DMA_SIZE_32);
		channel_config_set_read_increment(&rc, false);
		channel_config_set_write_increment(&rc, true);
		channel_config_set_dreq(&rc, pio_get_dreq(XBOX_SPI_PIO, XBOX_SPI_SM, false));
		dma_channel_configure(rx_channel, &rc, NULL, &XBOX_SPI_PIO->rxf[XBOX_SPI_SM], 0, false);
	}
}

// Espera a que salga todo lo encolado: la máquina se queda parada pidiendo la orden siguiente.
static void spiex_flush()
{
	uint32_t stalled = 1u << (PIO_FDEBUG_TXSTALL_LSB + XBOX_SPI_SM);
	XBOX_SPI_PIO->fdebug = stalled;
	while (!(XBOX_SPI_PIO->fdebug & stalled))
		tight_loop_contents();
}

void spiex_deinit()
{
	if (program_offset < 0)
		return;

	spiex_flush();
	pio_sm_set_enabled(XBOX_SPI_PIO, XBOX_SPI_SM, false);
	pio_remove_program(XBOX_SPI_PIO, &xbox_spi_program, program_offset);
	program_offset = -1;

	// Se sueltan las líneas; SS vuelve a GPIO en alto, como al arrancar.
	gpio_init(SPI_SS_N);
	gpio_put(SPI_SS_N, 1);
	gpio_set_dir(SPI_SS_N, GPIO_OUT);
	gpio_init(SPI_CLK);
	gpio_init(SPI_MOSI);
	gpio_init(SPI_MISO);
}

uint32_t spiex_read_reg(uint8_t reg)
{
	xbox_stop_smc();
	pio_sm_put_blocking(XBOX_SPI_PIO, XBOX_SPI_SM, 0);
	pio_sm_put_blocking(XBOX_SPI_PIO, XBOX_SPI_SM, (reg << 2) | 1);
	return pio_sm_get_blocking(XBOX_SPI_PIO, XBOX_SPI_SM);
}

void spiex_write_reg(uint8_t reg, uint32_t val)
{
	xbox_stop_smc();
	pio_sm_put_blocking(XBOX_SPI_PIO, XBOX_SPI_SM, 1);
	pio_sm_put_blocking(XBOX_SPI_PIO, XBOX_SPI_SM, (reg << 2) | 2);
	pio_sm_put_blocking(XBOX_SPI_PIO, XBOX_SPI_SM, val);
}

void spiex_bulk(const uint32_t *tx, uint32_t tx_words, uint32_t *rx, uint32_t rx_words)
{
	xbox_stop_smc();
	if (rx)
		dma_channel_transfer_to_buffer_now(rx_channel, rx, rx_words);
	dma_channel_transfer_from_buffer_now(tx_channel, tx, tx_words);
	dma_channel_wait_for_finish_blocking(rx ? rx_channel : tx_channel);
}
