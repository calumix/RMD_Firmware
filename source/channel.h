/*
 * channel.h
 *
 *  Created on: Mar. 31, 2026
 *      Author: slocke
 */

#ifndef CHANNEL_H_
#define CHANNEL_H_
#include <stdint.h>
#include "tca9554.h"
#include "ad5258.h"

/*
 * This wraps the mcp3551 + multiplexor options, and prevents multiple access
 */

enum {
	MEAS_ADC_VOLT_GROUP = 1,
	MEAS_ADC_CURR_GROUP = 0,
};

enum {
	RTD_ADC_RTD_GROUP = 1,
	RTD_ADC_REF_GROUP = 0,
};


struct adc {
	struct mcp3551 * dev;

	SemaphoreHandle_t lock;	//protects objects below

	uint32_t cs_port;
	uint32_t cs_pin;

	uint32_t ch_sel0_port;
	uint32_t ch_sel0_pin;
	uint32_t ch_sel1_port;
	uint32_t ch_sel1_pin;

	uint32_t group_port;
	uint32_t group_pin;
};


struct channel {
	struct tca9554 io_exp;
	struct ad5258 pot;
	bool isolate;
	/* The IO expander answered at init (io_exp.address holds where). The relay,
	 * the bias polarity and the TIA gain all hang off it, so a channel without
	 * one is held isolated for good and never streams -- see ChannelSetState. */
	bool io_exp_ok;
	/* The start sequence (channel.c, "The start bias"). start_phase is 0 when
	 * none is under way, 1 while a channel that was just connected is held at
	 * the start bias on the start range, and 2 once its bias has been lowered
	 * and it waits to be put on the range asked for. start_target and
	 * start_range (an enum channel_range) are the bias and the range that were
	 * asked for; start_held is the range it is on meanwhile; start_since is the
	 * tick at which the present phase began. All are written only under the
	 * start lock. */
	uint8_t start_phase;
	uint8_t start_range;
	uint8_t start_held;
	float start_target;
	TickType_t start_since;
};

#define NUM_CHANNELS 4
#define NUM_RANGES	4

enum channel_range {
	CH_RANGE_1UA=0,
	CH_RANGE_10UA=1,
	CH_RANGE_100UA=2,
	CH_RANGE_1MA=3,
};

struct range_map {
	enum channel_range range;
	uint16_t range_ua;
	float scale;
};

extern struct range_map ranges[NUM_RANGES];

struct channel_state {
	float voltage;
	enum channel_range range;
	/* Read-back only (ChannelGetState). 0 means the channel's IO expander, or its
	 * bias pot, did not answer, so voltage and range above are placeholders, not
	 * read-backs; the CH ack then reports range 0, which is not a real range.
	 * (A dead POT shows here while IOEXP still names the expander's address.) */
	bool io_exp_ok;
};

void ChannelInit(void);
void ChannelSetState(uint8_t channel_num, const struct channel_state *state,bool isolate);
int ChannelGetState(uint8_t channel_num, struct channel_state *state);
/* Lowers the bias of every channel whose hold at the start bias is over. Called
 * by MeasTask between two measurements; costs nothing while no start is pending. */
void ChannelStartService(void);
/* I2C address the init probe found this channel's IO expander at, or 0 if none answered. */
uint8_t ChannelIoExpAddress(uint8_t channel_num);
/* The LEDs (channel.c says how they are wired). ChannelSetLeds returns 0 when the
 * channel has no expander or it did not answer; ChannelLedsRest puts every
 * channel back to green lit, red dark. */
bool ChannelAnyOn(void);
int ChannelSetLeds(uint8_t channel_num, bool green, bool red);
void ChannelLedsRest(void);
enum channel_range ChannelRangeUaToNum(uint16_t ua);
uint16_t ChannelRangeNumToUa(enum channel_range r);
float ChannelRangeNumToScale(enum channel_range r);
float ChannelReadVoltage(uint8_t channel_num);
float ChannelReadCurrent(uint8_t channel_num);
float ChannelReadResistance(uint8_t channel_num, float * voltage, float * current);
float ChannelReadRTD(uint8_t channel_num);
void ChannelAutoRange(uint8_t channel_num, float max_voltage, float max_resistance);

#endif /* CHANNEL_H_ */
