/*
 * gbsplay is a Game Boy sound player
 *
 * 2026 (C) by Christian Garbs <mitch@cgarbs.de>
 *
 * Licensed under GNU GPL v1 or, at your option, any later version.
 */

#ifndef _STEREO_H_
#define _STEREO_H_

#include <stddef.h>

typedef void (*apply_stereo_mode_fn)(void *buf, const size_t count);

apply_stereo_mode_fn setup_stereo_mode(const double separation);
void stereo_default(void *buf, const size_t count);

#endif
