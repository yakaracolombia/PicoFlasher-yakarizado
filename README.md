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

![Connection Diagram](https://raw.githubusercontent.com/15432/PicoFlasher/refs/heads/master/IMG_20241128_201825_526.jpg)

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
