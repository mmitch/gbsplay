/*
 * gbsplay is a Game Boy sound player
 *
 * 2026 (C) by Christian Garbs <mitch@cgarbs.de>
 *
 * Licensed under GNU GPL v1 or, at your option, any later version.
 */

#include "stereo.h"
#include "common.h"
#include <stdint.h>

static int32_t coeff_own;
static int32_t coeff_other;

void stereo_default(void *buf, const size_t count) {
	UNUSED(buf);
	UNUSED(count);
}

void stereo_to_mono(void *buf, const size_t count) {
	int16_t *samples = buf;
	size_t i;

	for (i = 0; i < count / 2; i += 2) {
		samples[i] = samples[i+1] = (samples[i] / 2) + (samples[i+1] / 2);
	}
}

void stereo_swap_channels(void *buf, const size_t count) {
	int16_t *samples = buf;
	int16_t tmp;
	size_t i;

	for (i = 0; i < count / 2; i += 2) {
		tmp = samples[i];
		samples[i] = samples[i + 1];
		samples[i+1] = tmp;
	}
}

void stereo_fraction(void *buf, const size_t count) {
	int32_t l, r;
	int16_t *samples = buf;
	size_t i;

	for (i = 0; i < count / 2; i += 2) {
		l = samples[i]   * coeff_own + samples[i+1] * coeff_other;
		r = samples[i+1] * coeff_own + samples[i]   * coeff_other;

		samples[i]   = (int16_t) (l / (1<<15));
		samples[i+1] = (int16_t) (r / (1<<15));
	}
}

apply_stereo_mode_fn setup_stereo_mode(const double separation) {
	if (separation < -1 || separation > 1) {
		fprintf(stderr, _("Stereo separation out of range [1, -1]: %lf.\n"),
			separation);
		return NULL;
	}

	if (separation == 1) {
		return stereo_default;
	}

	if (separation == 0) {
		return stereo_to_mono;
	}

	if (separation == -1) {
		return stereo_swap_channels;
	}

	coeff_own   = (1<<16) * ((separation + 1) / 2);
	coeff_other = (1<<16) - coeff_own;

	return stereo_fraction;
}

/********************* unit tests *********************/

#ifdef ENABLE_TEST

#include "test.h"

apply_stereo_mode_fn selected_mode;

test void test_setup_stereo_mode_too_low() {
	// given
	double separation = -99;

	// when
	selected_mode = setup_stereo_mode(separation);

	// then
	ASSERT_EQUAL("selected mode %p", selected_mode, NULL);
}
TEST(test_setup_stereo_mode_too_low);

test void test_setup_stereo_mode_too_high() {
	// given
	double separation = 1.1;

	// when
	selected_mode = setup_stereo_mode(separation);

	// then
	ASSERT_EQUAL("selected mode %p", selected_mode, NULL);
}
TEST(test_setup_stereo_mode_too_high);

test void test_setup_stereo_mode_default() {
	// given
	double separation = 1;

	// when
	selected_mode = setup_stereo_mode(separation);

	// then
	ASSERT_EQUAL("selected mode %p", selected_mode, stereo_default);
}
TEST(test_setup_stereo_mode_default);

test void test_setup_stereo_mode_to_mono() {
	// given
	double separation = 0;

	// when
	selected_mode = setup_stereo_mode(separation);

	// then
	ASSERT_EQUAL("selected mode %p", selected_mode, stereo_to_mono);
}
TEST(test_setup_stereo_mode_to_mono);

test void test_setup_stereo_mode_swap_channels() {
	// given
	double separation = -1;

	// when
	selected_mode = setup_stereo_mode(separation);

	// then
	ASSERT_EQUAL("selected mode %p", selected_mode, stereo_swap_channels);
}
TEST(test_setup_stereo_mode_swap_channels);

test void test_setup_stereo_mode_fraction_0_8() {
	// given
	double separation = 0.8;

	// when
	selected_mode = setup_stereo_mode(separation);

	// then
	ASSERT_EQUAL("selected mode %p", selected_mode, stereo_fraction);
	ASSERT_EQUAL("coeff_own %d",   coeff_own,   58982);
	ASSERT_EQUAL("coeff_other %d", coeff_other,  6554);
}
TEST(test_setup_stereo_mode_fraction_0_8);

test void test_setup_stereo_mode_fraction_neg_0_2() {
	// given
	double separation = -0.2;

	// when
	selected_mode = setup_stereo_mode(separation);

	// then
	ASSERT_EQUAL("selected mode %p", selected_mode, stereo_fraction);
	ASSERT_EQUAL("coeff_own %d",   coeff_own,   26214);
	ASSERT_EQUAL("coeff_other %d", coeff_other, 39322);
}
TEST(test_setup_stereo_mode_fraction_neg_0_2);

TEST_EOF;

#endif /* ENABLE_TEST */
