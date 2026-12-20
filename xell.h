// CPU key y LDV a partir del texto que XeLL saca por su puerto serie (115200 8N1).
// Puerto en C, sin dependencias de C++/Arduino, a partir del mismo parser que ya usa el
// proyecto ESP32-S3 de la suite (esp32/firmware/lib/xbox/xell.cpp): misma lógica, mismo formato.
#ifndef __XELL_H__
#define __XELL_H__

#include <stdbool.h>

typedef struct {
	char key[33];        // 32 dígitos hexadecimales, o vacío
	char fuses[12][17];  // fusesets 00..11
} XellInfo;

void xell_reset(XellInfo *info);
void xell_feed(XellInfo *info, const char *line);
// LDV a partir de los fusesets 07 a 11 (como la app), o -1 si faltan líneas.
int xell_ldv(const XellInfo *info);
bool xell_complete(const XellInfo *info);

#endif
