/*
 * Ausgabegröße für obs-fsr1-filter.
 * Ohne libobs, damit sie sich einzeln testen lässt (tests/test_output_size.c).
 */
#pragma once

#include <stdint.h>

static inline uint32_t fsr_clamp_dim(double v, uint32_t max_dim)
{
	if (v < 2.0)
		return 2;
	if (v > (double)max_dim)
		return max_dim;
	return (uint32_t)(v + 0.5);
}

/*
 * w x h mit dem Faktor (mindestens 1,0) vergrößern. Der Faktor wird gemeinsam
 * begrenzt, sodass keine Seite max_dim überschreitet; jede Achse einzeln zu
 * begrenzen würde das Seitenverhältnis verzerren (z. B. 2560x1440 * 4 ->
 * 8192x5760 statt 8192x4608).
 */
static inline void fsr_output_size(uint32_t w, uint32_t h, double factor, uint32_t max_dim, uint32_t *out_w,
				   uint32_t *out_h)
{
	if (factor < 1.0)
		factor = 1.0;
	double fw = (double)max_dim / (double)w;
	double fh = (double)max_dim / (double)h;
	if (factor > fw)
		factor = fw;
	if (factor > fh)
		factor = fh;
	*out_w = fsr_clamp_dim((double)w * factor, max_dim);
	*out_h = fsr_clamp_dim((double)h * factor, max_dim);
}

/*
 * Feste Ausgabegröße einer Achse: mindestens die Quellgröße (der Filter hochskaliert nur;
 * darunter verkleinert EASU ohne Vorfilter und flimmert), höchstens max_dim.
 */
static inline uint32_t fsr_custom_dim(uint32_t want, uint32_t src, uint32_t max_dim)
{
	uint32_t v = want < src ? src : want;
	return fsr_clamp_dim((double)v, max_dim);
}
