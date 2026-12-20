/* Test für src/output_size.h:
 *   gcc -std=c17 -Wall -Wextra -Isrc tests/test_output_size.c -o /tmp/t && /tmp/t
 * Die Kommentare nennen, was vor dem Fix herauskam. */
#include <stdio.h>
#include "output_size.h"

static int fails;
static void check(uint32_t w, uint32_t h, double f, uint32_t ew, uint32_t eh)
{
	uint32_t ow, oh;
	fsr_output_size(w, h, f, 8192, &ow, &oh);
	int ok = ow == ew && oh == eh;
	printf("%s %ux%u * %.2f -> %ux%u (erwartet %ux%u)\n", ok ? "ok  " : "FAIL", w, h, f, ow, oh, ew, eh);
	fails += !ok;
}

static void check_custom(uint32_t want, uint32_t src, uint32_t ew)
{
	uint32_t o = fsr_custom_dim(want, src, 8192);
	int ok = o == ew;
	printf("%s fest %u, Quelle %u -> %u (erwartet %u)\n", ok ? "ok  " : "FAIL", want, src, o, ew);
	fails += !ok;
}

int main(void)
{
	check_custom(1280, 1920, 1920); /* kleiner als Quelle -> Quellgröße (vorher 1280: EASU verkleinert) */
	check_custom(3840, 1920, 3840); /* größer bleibt */
	check_custom(9000, 1920, 8192); /* Obergrenze */
	check_custom(1, 1, 2);          /* Mindestgröße 2 */
	check(1920, 1080, 1.5, 2880, 1620);  /* normal */
	check(1920, 1080, 0.5, 1920, 1080);  /* Faktor unter 1 -> 1 */
	check(2560, 1440, 4.0, 8192, 4608);  /* vorher 8192x5760 (verzerrt) */
	check(5120, 1440, 2.0, 8192, 2304);  /* vorher 8192x2880 */
	check(3840, 2160, 4.0, 8192, 4608);  /* vorher 8192x8192 */
	check(1080, 1920, 8.0, 4608, 8192);  /* Hochformat */
	check(10000, 100, 1.0, 8192, 82);    /* Quelle breiter als max: Verhältnis bleibt */
	return fails ? 1 : 0;
}
