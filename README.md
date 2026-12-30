![PicoFlasher logo](https://raw.githubusercontent.com/X360Tools/PicoFlasher/master/picoflasher.png)

# PicoFlasher

Open source XBOX 360 NAND flasher firmware for Raspberry Pi Pico

## Wiring:

### Nand Flash
| Pico | Xbox |
| ------------- | ------------- |
| GP0  | SPI_MISO |
| GP1  | SPI_SS_N |
| GP2  | SPI_CLK |
| GP3  | SPI_MOSI |
| GP4  | SMC_DBG_EN |
| GP5  | SMC_RST_XDK_N |
| GND  | GND |

![Connection Diagram](picoflasher-yakarizado-wiring.webp)

### ISD12xx Audible Feedback IC
|  | Pico | Trinity | Corona |
| ------------- | ------------- | ------------- | ------------- |
SPI_RDY | GP15 | FT2V4 | J2C2-A10
SPI_MISO | GP26 | FT2R7 | J2C2-B11
SPI_SS_N | GP27 | FT2R6 | J2C2-A11
SPI_CLK | GP28 | FT2T4 | J2C2-A8
SPI_MOSI | GP29 | FT2T5 | J2C2-B8

### CPU key de XeLL por UART (GP8)

GP8 (`SMC_POST_0`) hace doble función: normalmente es el bit 0 del bus paralelo de 8 pines
(GP8-GP15) que lee los códigos POST del SMC; con el comando `START_XELL_UART` (0x90) ese mismo
pin pasa a escuchar, como UART por software (115200 8N1), el texto que XeLL saca por su puerto
serie de depuración — el mismo cable que ya va a GP8, sin cableado nuevo. Es un modo exclusivo:
mientras está activo no se leen códigos POST; `STOP_XELL_UART` (0x91) vuelve al modo normal.

- `START_XELL_UART` (0x90): empieza a escuchar.
- `STOP_XELL_UART` (0x91): vuelve a leer códigos POST en GP8.
- `GET_CPU_KEY` (0x92): responde 1 byte (1 si ya se capturó la CPU key, 0 si no) y, si es 1,
  16 bytes de CPU key en binario más 1 byte de LDV.

GP8 no tiene función de hardware UART1 RX (solo TX), así que la lectura usa un UART por software
con PIO (`uart_rx.pio`), igual que el proyecto ESP32-S3 de la suite usa su propio UART1 por
hardware en otro pin para lo mismo. El parser de CPU key/LDV (`xell.c`) es el mismo, portado a C.

## v5.2: compatible otra vez con J-Runner

J-Runner with Extras 3.1.4 a 3.2.1 solo admiten un firmware que responda `3` a `GET_VERSION` y con
`4` mostraban «PicoFlasher firmware is too old». Ahora la respuesta depende de la señal DTR:

| La app abre el puerto | `GET_VERSION` | Quién |
| --- | --- | --- |
| sin DTR | `3` | J-Runner (.NET) |
| con DTR | `4` | YK-Runner (pyserial) |

Las órdenes disponibles son las mismas en los dos casos. La versión del firmware yakarizado se
pregunta aparte con `GET_CAPABILITIES` (0x93), que J-Runner no usa.

## v5.1: dos modos

Cada release trae dos firmwares del mismo código; YK-Runner permite elegir cuál instalar.

| Archivo | SPI con la consola | Cuándo |
| --- | --- | --- |
| `PicoFlasher.uf2` | 25 MHz | Rápido. Cables cortos. |
| `PicoFlasher_seguro.uf2` | 12,5 MHz | Seguro. Cables largos o lecturas con errores. |

El comando `GET_MODE` (0x94) responde 1 byte: 0 rápido, 1 seguro.

## v5.0: protocolo v4

El firmware responde `4` a `GET_VERSION` (desde la 5.2, solo con DTR activo):

- `WRITE_FLASH` y `EMMC_WRITE` devuelven el resultado real de la escritura (antes siempre 0).
- `ERASE_FLASH` (0x05) borra un bloque.
- `SET_SMC_WORKAROUND` (0x20, sin efecto), `STOP_SMC` (0x21) y `START_SMC` (0x22). Se siguen aceptando 0xC0 y 0xC1.
- Abrir el puerto a 1200 baudios reinicia en modo BOOTSEL.

El manejo del reset del SMC, la lectura descartada tras pararlo y la numeración del protocolo v4 se
toman de [hax360/PicoFlasher](https://codeberg.org/hax360/PicoFlasher), de Mate Kukri (GPL-2.0).

El SPI con la consola va por PIO y DMA a 25 MHz (`spiex.c`, `xbox_spi.pio`), también a partir del
código de hax360. El ISD pasa a `pio0`.

### Pines reservados (todavía sin función)

| RP2040-Zero | Xbox |
| --- | --- |
| GP9 | SMC_DBG_TXD (solo recibir) |
| GP10 | SMB_DATA |
| GP11 | SMB_CLK |
| GP12 | KER_DBG_RXD |
| GP13 | KER_DBG_TXD |

El ISD sigue en GP15 y GP26-GP29. GP14 queda libre. Cuando estas funciones se activen, el lector de
códigos POST (GP8-GP15) dejará de estar disponible.
