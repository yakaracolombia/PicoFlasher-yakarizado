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

#ifndef __PINS_H__
#define __PINS_H__

#define SPI_MISO 0
#define SPI_SS_N 1
#define SPI_CLK 2
#define SPI_MOSI 3
#define SMC_DBG_EN 4
#define SMC_RST_XDK_N 5

#define NUVOTON_SPI_RDY 15 // FT2V4
#define NUVOTON_SPI_MISO 26 // FT2R7
#define NUVOTON_SPI_SS_N 27 // FT2R6
#define NUVOTON_SPI_CLK 28 // FT2T4
#define NUVOTON_SPI_MOSI 29 // FT2T5

#define SMC_CPU_RST 7
#define SMC_POST_0 8

// Reservados para funciones de hax360 aún sin implementar. Todos en los bordes de la RP2040-Zero.
// El ISD se queda donde estaba (GP15 y GP26-GP29). GP9-GP13 eran del bus de códigos POST
// (GP8-GP15), que deja de poder usarse cuando estas funciones se activen.
#define SMC_DBG_UART_RX 9  // UART1: solo recibir (GP8 sigue siendo la CPU key)
#define SMBUS_SDA 10       // I2C1
#define SMBUS_SCL 11       // I2C1
#define KER_DBG_UART_TX 12 // UART0
#define KER_DBG_UART_RX 13 // UART0

#endif
