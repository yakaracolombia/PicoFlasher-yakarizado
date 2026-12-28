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

#ifndef __SPIEX_H__
#define __SPIEX_H__

#include <stdint.h>

void spiex_init();
void spiex_deinit();

uint32_t spiex_read_reg(uint8_t reg);
void spiex_write_reg(uint8_t reg, uint32_t val);

// Lista de órdenes por DMA. Cada lectura son 2 palabras {0, reg<<2|1} y deja 1 en rx; cada
// escritura son 3 {1, reg<<2|2, valor}. Si rx no es NULL la lista debe acabar en una lectura.
void spiex_bulk(const uint32_t *tx, uint32_t tx_words, uint32_t *rx, uint32_t rx_words);

#endif
