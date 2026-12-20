#include "xell.h"

#include <ctype.h>
#include <string.h>

// Copia los siguientes `count` dígitos hexadecimales si hay exactamente esos.
static int nibble(char c) { return c <= '9' ? c - '0' : c - 'A' + 10; }

static bool hex_run(const char *text, int count, char *out)
{
	while (*text == ' ' || *text == ':' || *text == '=') text++;
	for (int i = 0; i < count; i++)
		if (!isxdigit((unsigned char)text[i])) return false;
	if (isxdigit((unsigned char)text[count])) return false;
	for (int i = 0; i < count; i++) out[i] = (char)toupper((unsigned char)text[i]);
	out[count] = 0;
	return true;
}

// Lo que sigue a `word` en la línea, sin distinguir mayúsculas.
static const char *after(const char *line, const char *word)
{
	size_t length = strlen(word);
	for (; *line; line++) {
		size_t i = 0;
		while (i < length && tolower((unsigned char)line[i]) == word[i]) i++;
		if (i == length) return line + length;
	}
	return NULL;
}

void xell_reset(XellInfo *info)
{
	memset(info, 0, sizeof(*info));
}

void xell_feed(XellInfo *info, const char *line)
{
	char found[33];
	const char *rest = after(line, "fuseset");
	if (rest) {
		while (*rest == ' ') rest++;
		if (!isdigit((unsigned char)rest[0]) || !isdigit((unsigned char)rest[1])) return;
		int n = (rest[0] - '0') * 10 + rest[1] - '0';
		if (n == 0) xell_reset(info);  // otro arranque: nada de lo anterior vale
		if (n < 12 && hex_run(rest + 2, 16, found)) strcpy(info->fuses[n], found);
		// CPU key = (fuseset 03 o 04) seguido de (fuseset 05 o 06).
		if (n == 11 && !info->key[0] && info->fuses[3][0] && info->fuses[4][0]
				&& info->fuses[5][0] && info->fuses[6][0]) {
			for (int i = 0; i < 32; i++) {
				int half = i < 16 ? 3 : 5;
				info->key[i] = "0123456789ABCDEF"[nibble(info->fuses[half][i % 16])
								   | nibble(info->fuses[half + 1][i % 16])];
			}
			info->key[32] = 0;
		}
		return;
	}
	rest = after(line, "cpu key");
	if (!rest) rest = after(line, "cpukey");
	if (rest && hex_run(rest, 32, found)) strcpy(info->key, found);
}

int xell_ldv(const XellInfo *info)
{
	int count = 0;
	for (int n = 7; n < 12; n++) {
		if (!info->fuses[n][0]) return -1;
		for (const char *c = info->fuses[n]; *c; c++) count += *c == 'F';
	}
	return count;
}

bool xell_complete(const XellInfo *info)
{
	return info->key[0] && xell_ldv(info) >= 0;
}
