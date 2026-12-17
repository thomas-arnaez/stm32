#include <platform/assert.h>
#include "soc/stm32f7/ll/i2c.h"
#include "soc/stm32f7/registers/i2c.h"
#include <soc/stm32f7/ll/i2c_timing.h>
#include <stdint.h>

typedef struct {
	uint32_t max_hz;
	uint32_t rise_max_ns;
	uint32_t fall_max_ns;
	uint32_t setup_min_ns;
	uint32_t data_valid_max_ns;
	uint32_t low_min_ns;
	uint32_t high_min_ns;
} mode_limits_t;

static constexpr mode_limits_t mode_limits[] = {
	[STM32F7_I2C_MODE_STANDARD] = {
		.max_hz = 100'000,
		.rise_max_ns = 1000,
		.fall_max_ns = 300,
		.setup_min_ns = 250,
		.data_valid_max_ns = 3450,
		.low_min_ns = 4700,
		.high_min_ns = 4000
	},
	[STM32F7_I2C_MODE_FAST] = {
		.max_hz = 400'000,
		.rise_max_ns = 300,
		.fall_max_ns = 300,
		.setup_min_ns = 100,
		.data_valid_max_ns = 900,
		.low_min_ns = 1300,
		.high_min_ns = 600
	},
	[STM32F7_I2C_MODE_FAST_PLUS] = {
		.max_hz = 1'000'000,
		.rise_max_ns = 120,
		.fall_max_ns = 120,
		.setup_min_ns = 50,
		.data_valid_max_ns = 450,
		.low_min_ns = 500,
		.high_min_ns = 260
	}
};

/* STM32F756xx datasheet, Table 76; independent of bus mode */
static constexpr uint32_t f756_af_min_ns = 50;
static constexpr uint32_t f756_af_max_ns = 150;

constexpr int64_t kernel_cycle_scaled = 1'000'000'000; // one kernel cycle in ns x kernel_hz

static bool find_data_delays(
	const stm32f7_i2c_timing_request_t* request,
	const mode_limits_t* limits,
	stm32f7_i2c_config_t* candidate) {
	const int64_t hz = request->kernel_hz;
	const int64_t tick = (candidate->presc + 1) * kernel_cycle_scaled;
	const int64_t dnf = request->digital_filter;

	const int64_t rise_ns = request->rise_max_ns;
	const int64_t fall_ns = request->fall_max_ns;
	const int64_t edge_ns = rise_ns > fall_ns ? rise_ns : fall_ns;
	const int64_t af_min_ns = request->analog_filter_enabled ? f756_af_min_ns : 0;
	const int64_t af_max_ns = request->analog_filter_enabled ? f756_af_max_ns : 0;

	const int64_t setup_need = (edge_ns + limits->setup_min_ns) * hz;
	const int64_t sdadel_min = (fall_ns - af_min_ns) * hz - (dnf + 3) * kernel_cycle_scaled;
	const int64_t sdadel_max = (limits->data_valid_max_ns - edge_ns - af_max_ns) * hz
							 - (dnf + 4) * kernel_cycle_scaled;

	int scldel = 0;
	while (scldel < 16 && (scldel + 1) * tick < setup_need) {
		++scldel;
	}

	int sdadel = 0;
	while (sdadel < 16 && sdadel * tick < sdadel_min) {
		++sdadel;
	}

	if (scldel == 16 || sdadel == 16 || sdadel * tick > sdadel_max) {
		return false;
	}

	candidate->scldel = (uint8_t)scldel;
	candidate->sdadel = (uint8_t)sdadel;

	return true;
}

static bool find_scl_counts(
		const stm32f7_i2c_timing_request_t* request,
		const mode_limits_t* limits,
		stm32f7_i2c_config_t* candidate,
		uint64_t* period_scaled) {
	const int64_t hz = request->kernel_hz;
	const int64_t tick = (candidate->presc + 1) * kernel_cycle_scaled;

	const int64_t af_min_ns = request->analog_filter_enabled ? f756_af_min_ns : 0;
	const int64_t filter = af_min_ns * hz + request->digital_filter * kernel_cycle_scaled;
	const int64_t sync = filter + 2 * kernel_cycle_scaled;

	const int64_t low_required = limits->low_min_ns * hz;
	const int64_t high_required = limits->high_min_ns * hz; // 30.4.9, Table 185
	const int64_t period_required = (hz * kernel_cycle_scaled + request->scl_max_hz - 1)
	/ request->scl_max_hz;

	const int64_t data_windows = (candidate->sdadel + candidate->scldel + 1) * tick
		+ kernel_cycle_scaled;

	int scll = 0;
	int sclh = 0;

	while (scll <= UINT8_MAX && sclh <= UINT8_MAX) {
		const int64_t low_count = (scll + 1) * tick;
		const int64_t low = sync + low_count;
		const int64_t high = sync + (sclh + 1) * tick;

		if (low_count < data_windows ||
			low < low_required ||
			low - filter <= 4 * kernel_cycle_scaled) { // 30.4.3
			++scll;
			continue;
		}

		if (high < high_required) { // high must also > ti2cclk as per 30.4.3, but this is satisfied by sync
			++sclh;
			continue;
		}

		// try to maintain 50% duty cycle when adjusting for period required
		if (low + high < period_required) {
			if (low < high) {
				++scll;
			} else {
				++sclh;
			}
			continue;
		}

		candidate->sclh = (uint8_t)sclh;
		candidate->scll = (uint8_t)scll;

		*period_scaled = (uint64_t)(low + high);

		return true;
	}

	return false;
}

bool stm32f7_i2c_calculate_timing(
	const stm32f7_i2c_timing_request_t* request,
	stm32f7_i2c_config_t* out) {
	ASSERT(request != nullptr);
	ASSERT(out != nullptr);
	ASSERT((unsigned)request->mode < sizeof(mode_limits) / sizeof(mode_limits[0]));
	ASSERT(request->kernel_hz != 0u);
	ASSERT(request->scl_max_hz != 0u);
	ASSERT(request->digital_filter <= 0xFu);

	const mode_limits_t* limits = &mode_limits[request->mode];
	ASSERT(request->scl_max_hz <= limits->max_hz);
	ASSERT(request->rise_max_ns <= limits->rise_max_ns);
	ASSERT(request->fall_max_ns <= limits->fall_max_ns);

	uint64_t best_period_scaled = UINT64_MAX;
	for (int presc = 0; presc < 16; ++presc) {
		stm32f7_i2c_config_t candidate = {
			.presc = (uint8_t)presc,
			.analog_filter_enabled = request->analog_filter_enabled,
			.digital_filter = request->digital_filter
		};

		if (!find_data_delays(request, limits, &candidate)) {
			continue;
		}

		uint64_t period_scaled;

		if (!find_scl_counts(request, limits, &candidate, &period_scaled)) {
			continue;
		}

		if (period_scaled < best_period_scaled) {
			best_period_scaled = period_scaled;
			*out = candidate;
		}
	}

	return best_period_scaled != UINT64_MAX;
}
