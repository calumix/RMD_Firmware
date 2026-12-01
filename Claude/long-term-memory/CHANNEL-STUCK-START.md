# A channel that starts in the wrong state (the "stuck start")

A fault of the RMD board's measuring circuit, not of the firmware. A channel that is switched on can settle in a wrong state in which the sensor is driven far too hard and the board reports a resistance several times too low, with every line looking healthy. This file says how to recognise it, what is known to decide it, what was tried against it, and the bench rules that follow. A second wrong state, the jam that a range too small for the current causes, has its own section. Everything here was measured on bench boards with plain resistors in 2026-11 (dates are given where a fact rests on one test). The cause in the circuit is NOT known.

## How to recognise it

- The resistance reads 3 to 12 times too low: a 2.2 kΩ as about 660 Ω, a 4.7 kΩ as about 580 Ω, a 10 kΩ as about 1,000 to 1,450 Ω (at 8 mV, depending on the channel and the board).
- **The sensed voltage looks right.** It sits on the bias that was asked for (7.94 mV for 8 mV), in a stuck channel as in a healthy one. Only the current is off: several times what `bias ÷ resistance` gives.
- The readings are about 100 times noisier than a healthy channel's: the voltage scatters by 10 to 60 µV against 0.2 µV, the current by 30 to 55 nA against 0.03 to 0.3 nA.
- Nothing in the `MEAS` stream marks it. SPARC CS shows it as a normal reading.
- It lasts. On the 10 µA range and above no stuck start came right by itself in 40 s, and one held for 10 minutes. (On the 1 µA range a stuck start has cleared by itself, after 1 s to 26 s.)

## What is really on the sensor

- **The current is real, and the board measures it correctly.** A multimeter across a stuck 4.7 kΩ read 63.8 mV while the board sensed 7.93 mV and 13.5 µA (2026-11-27, one resistor, one channel). 63.8 mV over 4.70 kΩ is 13.6 µA.
- So the wrong reading is the board's VOLTAGE, and a stuck sensor is really driven with several times its bias. The real voltage on a stuck resistor is `sensed current × its resistance`.
- With the bias at 0 mV a stuck channel still pushes 0.6 to 1.9 µA through 2.2 kΩ to 10 kΩ (4 to 8 mV really on them) while sensing 0.15 mV. As the bias is raised the real voltage rises about 9 times as fast as the sensed one, and flattens near 55 to 64 mV.

## What decides whether a start sticks

- **The bias.** Straight starts on 2.2 kΩ, 4.7 kΩ and 10 kΩ at the 10 µA range (one board, 5 starts each): every start at 2, 4 and 8 mV stuck; every start at 15 mV came right; 12 mV is in between (some come right, some read 13 % too HIGH and noisy). The lower the bias, the harder the sensor is overdriven.
- **The resistance.** A 1 kΩ has never stuck, at any bias down to 0 mV. Everything from 2.2 kΩ up has. With four resistors each tried on two channels of one board at 8 mV (195 starts), whether a start stuck went with the resistor both times, never with the channel.
- **The channel, and the board,** decide how bad it is, not whether. The bias a resistor needs to start right differs by channel: one 4.7 kΩ needed 14 mV on one channel and came right at 12 mV on another. The value a stuck resistor reads differs by channel and board too (that 4.7 kΩ: 580 Ω on one channel, 1,055 Ω on the next).
- **The range at the moment of connection.** A 10 kΩ connected on the 1 µA range starts right, and stays right when moved to 10 µA afterwards. A range that fits the current does NOT prevent it: 2.2 kΩ and 4.7 kΩ stick on the 10 µA range, their fitting one.
- **Not the firmware version.** `v1.0.1` and `2.0.0` both show it, and a lab note of 2026-07-13 describes it on a board with the vendor's own firmware. `ChannelSetState` in `source/channel.c` writes the bias pot, then the range, then closes the relay, once; nothing in the firmware feeds the sensed voltage back, so whatever holds the voltage on its target is in the circuit.
- **Not the order of switch-on.** Connecting at 0 mV and raising the bias afterwards (in one step or in four) stuck exactly as a straight start did, 45 of 45.
- **Not the time the channel was off** (one board, `2.0.0`, 2026-11-30). After rests of 2 s, 20 s, 2 minutes and 10 minutes the resistors that stick stuck on 26 of 26 starts and the ones that start right were right on 26 of 26. A rest of hours was not tried.
- **Not a second channel switched on with it, on that board.** Two channels switched on back to back with no wait between the commands, which is how SPARC CS starts an experiment, 10 times in each order, and all four channels back to back 10 times: every channel did what it does alone. On a second board (`v1.0.1`) the same test gave one stuck start in 20: a 10 kΩ on the 1 µA range, switched on second, read 4,858 Ω for 40 s with its current at the top of the range. It was the first start after that board had been idle for two hours, so the cause may be the long idle and not the order; that has not been told apart.
- **The first second of a start is not a verdict.** A 1 kΩ's current reads about double for its first 0.7 s on two starts in three and then drops to the right value, alone or beside another channel. Judge a start from 3 s on.

## The jam: a second wrong state, from a range too small for the current

Measured on one board (`2.0.0`) on 2026-11-30, three tries of each case, all alike. No multimeter has been on a jammed channel.

- **What it looks like.** The current reads exactly the top of the range, which is 165 % of it (1.652 µA on the 1 µA range, 16.52 µA on the 10 µA range), and the resistance reads far too low: a 1 kΩ as 77 to 81 Ω, a 2.2 kΩ as 125 to 127 Ω. Unlike the stuck state, the sensed voltage sits far BELOW the bias (1.3 mV where 8 mV was asked).
- **What causes it.** A range the current does not fit: a 1 kΩ or a 2.2 kΩ at 8 mV on the 1 µA range. A quarter of a second there is enough.
- **It survives one step up.** Back on the 10 µA range, which fits, the channel is still jammed. Two steps up (100 µA) ends it. A 1 kΩ then reads right and stays right when brought back to 10 µA. A 2.2 kΩ leaves the jam for the stuck state instead.
- **A range change can cost a right state.** A 2.2 kΩ and a 4.7 kΩ that had been started right (15 mV first, then 8 mV on 10 µA) were both wrong after a quarter second on the 1 µA range, 6 of 6. A 4.7 kΩ reads right on the 1 µA range, which its 1.7 µA only just exceeds, and falls into the stuck state on the step up to 10 µA. A 10 kΩ, which fits the 1 µA range, kept its right state through every step from 1 µA to 1000 µA and back.

## What was tried against it

- **Connect at 15 mV, then lower the bias with the channel left on.** A `CH,<n>,on,<bias>,<range>` sent to a channel that is already on changes the bias and the range and leaves the relay alone, so this needs no new firmware. On one board (`2.0.0`) it came right on every start, on all four channels, with 1 kΩ to 10 kΩ, and stayed right at any lower bias down to 0 mV until the channel was switched off. One second at 15 mV was enough; 0.3 s was not (the bias takes about a second to rise). 14 mV was enough; 12 and 13 mV depended on the channel and the resistor.
- **It does not hold on every board.** On a second board (`v1.0.1`; the firmware handles the command the same way) a 10 kΩ read right at 15 mV and fell back into the stuck state when lowered: wrong at 11 mV, stuck at 10 mV. So this is NOT a cure to build into firmware or SPARC CS as it stands.
- **A visit to the 1 µA range** puts a stuck 10 kΩ right, but it jams a low resistance: a 1 kΩ at 8 mV sent to the 1 µA range for a quarter of a second read a constant 81 Ω back on 10 µA, until it was sent to 100 µA. That is the jam described above, and a 2.2 kΩ or a 4.7 kΩ ends such a visit stuck. So "start every channel at 1 µA and step up" is not safe either.

## Bench rules that follow

- Never judge a reading by its resistance alone, and never by the sensed voltage. Compare the CURRENT with `bias ÷ resistance`, and look at the scatter.
- A known-resistor check that reads several times too low on a real board is this fault before it is a wiring fault.
- For a resistor test that must read right, start at 15 mV (or, for 10 kΩ and above, on the 1 µA range), and confirm with the current.
- **Never ask a board for more than about 15 mV on a real sensor.** The sense amplifier cannot read past 15.8 mV; above that the circuit cannot see its own voltage.
- **Never put a channel on a range smaller than its current, even for a moment, and do not change the range of a channel that is reading right.** A current reading that sits exactly at 165 % of the range is a jam or a clipped reading, not a measurement.
- A reading on a range far too large for the current is off for a different reason: 0.8 µA on the 1000 µA range read 38 % too high. That is the range's resolution, not this fault.
- The vendor's own accuracy tests were run at 14 and 15 mV on 10 Ω and 120 Ω, which is why they never met this. Their list of improvements asks for a 47 pF capacitor across a part named U17; whether that part is in this circuit is not known without the schematic (`2733-002-01-SCH`).

## What is not known (as of 2026-11-30)

- The cause in the circuit, and whether the voltage in the stuck state is steady or swinging. No oscilloscope has been on it.
- Why two boards differ in whether the right state holds at a low bias.
- Anything above 10 kΩ, anything on a real sensor, a negative bias.
- On the `v1.0.1` board, whether a long idle or being switched on second made the one stuck start of its two-channel test. A count of starts after idles of ten minutes and more, alone and as second, would tell.
- What current really flows in a jammed channel: the reading is clipped at the top of the range.
- Whether a resistor's behaviour holds on all four channels: each has been on two.

## Where the evidence is

- The measurements, test by test with their numbers, are in the hub dev plan that carried this work (the firmware side's dated lines from 2026-11-23 to 2026-11-30) and on the FLEET release plan RMD Firmware: "Current Range Bug Diagnosis".
- The raw readings and the bench scripts that took them (`sweep.py`, `start_modes.py`, `trials.py`, `rest_times.py`, `bench_steps.py`, `all_off.py`) are in `SPARC_CS_DOCUMENTATION` under `tools/rmd_bench/`; its `README.md` lists each run and what it was.
- Background: `CSP_RMD_FIRMWARE_CONTROL_NOTES.md` (the jacks, the ±15.8 mV limit, the DMM jack whose pins 5 and 6 carry the sense amplifier's and the current amplifier's raw outputs) and `omnitech_report.md` (the vendor's tests) in `SPARC_CS_DOCUMENTATION`.
