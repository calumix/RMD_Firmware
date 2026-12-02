# A channel that starts in the wrong state (the "stuck start")

A fault of the RMD board's measuring circuit, not of the firmware. A channel that is switched on can settle in a wrong state in which the sensor is driven far too hard and the board reports a resistance several times too low, with every line looking healthy. This file says how to recognise it, what is known to decide it, what was tried against it, and the bench rules that follow. A second wrong state, the jam that a range too small for the current causes, has its own section. Everything here was measured on bench boards with plain resistors in 2026-11 (dates are given where a fact rests on one test). The likely cause in the circuit is in the section on the vendor's schematic; it is inferred, and nobody has seen it on an oscilloscope.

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
- **It does not hold on every board.** On a second board (`v1.0.1`; the firmware handles the command the same way) a 10 kΩ read right at 15 mV and fell back into the stuck state when lowered: wrong at 11 mV, stuck at 10 mV. So this is NOT a cure to build into firmware or SPARC CS as it stands: the next section says what a firmware start built on it has to add, and where it still stops.
- **A visit to the 1 µA range** puts a stuck 10 kΩ right, but it jams a low resistance: a 1 kΩ at 8 mV sent to the 1 µA range for a quarter of a second read a constant 81 Ω back on 10 µA, until it was sent to 100 µA. That is the jam described above, and a 2.2 kΩ or a 4.7 kΩ ends such a visit stuck. So "start every channel at 1 µA and step up" is not safe either.

## A start sequence in firmware: what it cures and what it cannot

Built and tested on 2026-11-30 and 12-01, and released as firmware `2.0.1` on 2026-12-01 (tag `v2.0.1` on commit `d73aab4`; how it works for a PC is in `POEI-COMMANDS-AND-VERSIONS.md` beside this file, "The start bias"). It was released as a quick fix for two boards that were to go to a customer the next day, with the rule in "What it cannot do" below, and not as the cure of the fault: that is in the circuit.

**The sequence.** A channel switched on below the start bias is (1) connected at the start bias, step 58 of the bias pot's 63, about 14.4 mV, on a range large enough for the current at that bias; (2) after 2 s its current is measured, and if it fits the range asked for, the channel is put on that range and its bias lowered a second later; (3) if it does not fit, the bias is lowered first and the range set a second later. Each piece was paid for:

- **Holding the start bias on the range asked for jams a sensor that sits high in its range.** At the start bias a sensor carries up to (start bias ÷ bias asked) times the current its range was chosen for. The first build did that: a 4.7 kΩ at 4 mV on the 1 µA range (86 % of that range) read 222 Ω and never recovered, and a 2.2 kΩ at 2 mV read 125 Ω, 6 of 6. So the start bias goes onto a larger range first.
- **Lowering the bias on a range ten times too large can take a channel through the stuck state.** On the second bench board a 10 kΩ whose bias was lowered on the 10 µA range fell into the stuck state within half a second, and after the step to its own 1 µA range it needed up to 5 s to leave it; firmware without any start sequence had started it cleanly. So when the measured current fits the range asked for, the range is set first and the bias comes down on it.
- **15 mV asked for as a voltage is too near the ceiling.** The bias formula turns it into pot step 60 or 61 depending on the channel, 0.5 to 1 mV under what the sense amplifier reads at a nominal 3.3 V supply, and that ceiling falls with the supply. A fixed pot step of 58 keeps about a millivolt each way: 13 mV is too low to start right.

**What it did** (plain resistors of 1 kΩ to 10 kΩ, `--settle 5`):

- First board, all four channels: no start in the stuck state in 65 across every range that carries the current (45 of 65 stuck without it); right 40 of 40 at 2 mV and 4 mV (30 of 30 stuck without it); two and four channels switched on back to back, every channel right, 80 of 80; all four on for 30 minutes, within 0.6 % throughout; right 12 of 12 at −8 mV.
- Second board, a 10 kΩ on its fitting 1 µA range and a 1 kΩ on 10 µA: right 29 of 29 and cleanly, also after 10 minutes idle and as the second of two channels.
- A command during a start (a new bias, a new range, a bias at or above the start bias, off, the same command again) ends where it should, 27 of 27.
- The same three steps sent from a PC to firmware that does not do them started every resistor right, 21 of 21, so SPARC CS could send them itself.
- After a pause of 2 s or 20 s between off and on (first board, all four channels, 8 mV on fitting ranges): right 44 of 44.
- Below 1 kΩ: a 219.9 Ω on the 100 µA range at 8 mV, which holds about 65 µA on the 1000 µA range during the start: right, reading 218.7 Ω, and 218.8 Ω at 15 mV. No jam.
- On the second board a 1 kΩ and a 2.2 kΩ start right at 8 mV on the 100 µA range, one and two ranges above the one that fits (22 of 22; the 1 kΩ also at 4 mV, 5 of 5), and the 1 kΩ on 1000 µA too (3 of 3). There the too-large range bites the 10 kΩ, not these.
- A third board, new from the box, with a 10 kΩ: right at 8 mV on its fitting 1 µA range (9,972 Ω), and stuck 2 of 2 at 8 mV on 10 µA (899 Ω), exactly as the second board.

**At 15 mV the sequence does not run** (a bias at or above the start bias is connected directly, as before `2.0.1`), and that is the setting of the first sensors the boards were sent out for: 0.2 to 2 kΩ at 15 mV on the 100 µA range. Measured there on 2026-12-01, on the two boards chosen to go, with resistors of 219.9 Ω to 10 kΩ on all eight channels:

- every start right, alone and with three channels switched on back to back, after pauses of 2 s and 20 s, and through holds of 15 minutes (resistors of the sensors' size stayed within 0.03 %);
- an asked 15 mV is sensed as 14.78 to 15.03 mV depending on the channel, under the 15.8 mV limit, and each resistor of the sensors' size reads the same at 15 mV as at 8 mV to within 0.2 %: nothing clips;
- a board reads the same on a direct micro-USB to USB-A cable as on a hub with its own supply (30 starts, the same readings to 0.02 %);
- an unattended evening before the release, in cycles of starts alone and together, starts at 8 mV, pauses and half-hour holds: 316 starts on the two boards, none in the wrong state, and six holds in which resistors of the sensors' size stayed within 0.03 %.

**What it cannot do.**

- **A range too large on a board whose loop swings by itself.** The second board's 10 kΩ on the 10 µA and 100 µA ranges stayed stuck 10 of 10, with every order of the steps (also sent from a PC), and the third board's 10 kΩ did the same on 10 µA; the first board's does not. Only the smallest range that fits the sensor reads right there. So the fix needs the rule: **always the smallest range that carries the sensor's current.**
- **The jam.** A range too small for the current, commanded outright, still jams the channel.
- **A fast start.** Readings are steady from about 5 s after the command, not 3.

**Not tested** (as of 2026-12-01): a sensor of tens of ohms (the lowest resistor on the bench was 219.9 Ω; the vendor's own sample sensor read about 31 Ω, and its manual says the driver cannot hold 15 mV on less than 11 Ω); a 4.7 kΩ on the second board; more than three boards. SPARC CS was run against real sensors on the third board from that day on; what they showed is not recorded here.

## The first second after any switch-on reads low

Not this fault, and not new in `2.0.1`: on every firmware and at every bias the sensor voltage takes about a second to rise after the relay closes, and the readings taken meanwhile are too low.

- A 1 kΩ at 15 mV on `2.0.1` read 179 Ω at 0.19 s, 835 Ω at 0.37 s, 925 Ω at 0.55 s, 977 Ω at 0.92 s and 989 Ω at 1.28 s. A 2.2 kΩ at 15 mV on `2.0.0` read 144 Ω at 0.18 s, 1,174 Ω at 0.36 s, 2,033 Ω at 0.55 s and 2,178 Ω at 1.27 s.
- SPARC CS stores those readings as ordinary data, and when it thins a finished run it keeps the run's first reading. So the first row of every run reads low. Dropping or marking the first 1.5 s after a start (5.5 s below the start bias on `2.0.1`) is a SPARC CS change.
- One more reading can be wrong at a switch-off that also changes the range: the reading in flight is scaled by the new range (a 10 kΩ read 1,010 Ω in the one line after `CH,1,off,0,1000`).

## What the vendor's schematic says about the cause

From a review of Omnitech's hardware documents on 2026-11-30 (the schematic `2733-003-02`, the parts list, the assembly drawing and the manual, in `SPARC_CS_DOCUMENTATION` under `RMD_Firmware_DOCUMENTATION/Omnitech_RMD_Hardware_2733-02-vA`). Read from the schematic unless marked inferred. Nobody has put an oscilloscope on a stuck channel.

- **Each channel holds the sensor voltage with an analog loop, and firmware has no part in it.** An integrator (U11B, with R34 100 kΩ and C49 10 nF) drives the sensor through R29, 1 kΩ. The sense amplifier (U14, an INA317 at a gain of 101) measures the sensor voltage and is the loop's feedback. The current amplifier (U17) holds the sensor's return point at 1.65 V and measures the current through the range resistor (1 MΩ, 100 kΩ, 10 kΩ, 1 kΩ).
- **The loop was sized for sensors of tens of ohms** (inferred). Its speed goes with `sensor ÷ (sensor + 1 kΩ)`: about 50 to 90 times faster at 1 kΩ to 10 kΩ than at the 10 Ω, 31 Ω and 120 Ω the vendor tested, and faster than its own sense amplifier can follow.
- **The stuck state is most likely that loop swinging** at roughly 1 to 3 kHz, with the integrator holding only the AVERAGE of a sense amplifier that clips at about ±16 mV (inferred). That would explain a sensed voltage exactly on target with several times as much really on the sensor, the noise, and why a start near the top of the sense amplifier's range comes right: there the swing cannot keep going. It does not explain why a 1 kΩ never sticks.
- **The jam is the integrator at its limit** (inferred, and its arithmetic matches the bench to about 5 %). On a range too small the current amplifier runs out, the return point rises toward 3.3 V and the sense amplifier can no longer report. A range carries about 2.8 times its name at 8 mV and 2.5 times at 15 mV before that happens; the current READING stops at 1.65 times, which is the current amplifier's own limit.
- **While a channel is off the integrator drifts to its limit** (inferred), so every switch-on gives the sensor a pulse of up to about 1.4 V for about a millisecond, whatever the firmware does. Writing the pot just before the relay closes, as the firmware does, keeps it shortest. This pulse is the likely kick that drops a channel into the swing.
- **The 47 pF "across U17" of the vendor's list of improvements is not the cure.** It is C67, on the current amplifier, and this revision's parts list already has it fitted.
- **The hardware change the circuit points to** is a slower loop: C49 about ten times larger, one capacitor for each channel. Inferred, and for Omnitech to confirm.
- **Lowering R29**, which the vendor's list offers, would make the stuck start worse (inferred).

## Bench rules that follow

- Never judge a reading by its resistance alone, and never by the sensed voltage. Compare the CURRENT with `bias ÷ resistance`, and look at the scatter.
- A known-resistor check that reads several times too low on a real board is this fault before it is a wiring fault.
- For a resistor test that must read right, start at 15 mV (or, for 10 kΩ and above, on the 1 µA range), and confirm with the current.
- **Never ask a board for more than about 15 mV on a real sensor.** The sense amplifier cannot read past 15.8 mV; above that the circuit cannot see its own voltage.
- **Always the smallest range that carries the sensor's current.** A range too large is where a board's loop can swing by itself, and no start sequence cures that.
- **Never put a channel on a range smaller than its current, even for a moment, and do not change the range of a channel that is reading right.** A current reading that sits exactly at 165 % of the range is a jam or a clipped reading, not a measurement.
- A reading on a range far too large for the current is off for a different reason: 0.8 µA on the 1000 µA range read 38 % too high. That is the range's resolution, not this fault.
- The vendor's own accuracy tests were run at 14 and 15 mV on 10 Ω and 120 Ω, which is why they never met this. Their list of improvements asks for a 47 pF capacitor across a part named U17; whether that part is in this circuit is not known without the schematic (`2733-002-01-SCH`).

## What is not known (as of 2026-12-01)

- Whether the stuck state really is the loop swinging: it is inferred from the schematic. No oscilloscope has been on it. A multimeter on a channel's labelled test pads (the integrator's output with the channel off; the return point in a jam) would settle parts of it.
- Why boards differ in whether the right state holds at a low bias on a range too large (two of three stick with a 10 kΩ). Their 3.3 V supplies, which set the sense amplifier's ceiling, have not been measured.
- Anything above 10 kΩ, and anything measured by us on a real sensor.
- Why a 10 kΩ at 15 mV on the 100 µA range is noisy on the second board: its sensed voltage scatters by 3 to 12 µV where every other resistor on both boards scatters by 0.1 to 0.3 µV, and it wandered over 0.4 % in a 15 minute hold. The noise moved with the resistor from one channel to another, so it belongs to that resistance on that board, not to a channel. It reads right.
- On the `v1.0.1` board, whether a long idle or being switched on second made the one stuck start of its two-channel test. A count of starts after idles of ten minutes and more, alone and as second, would tell.
- What current really flows in a jammed channel: the reading is clipped at the top of the range.
- Whether a resistor's behaviour holds on all four channels: each has been on two.

## Where the evidence is

- The measurements, test by test with their numbers, are in the hub dev plan that carried this work (the firmware side's dated lines from 2026-11-23 to 2026-11-30) and on the FLEET release plan RMD Firmware: "Current Range Bug Diagnosis".
- The raw readings and the bench scripts that took them (`sweep.py`, `start_modes.py`, `trials.py`, `rest_times.py`, `bench_steps.py`, `all_off.py`, `run_overnight_ali.sh`) are in `SPARC_CS_DOCUMENTATION` under `tools/rmd_bench/`; its `README.md` lists each run and what it was, the runs at 15 mV on the 100 µA range in its section for 2026-12-01.
- Background: `CSP_RMD_FIRMWARE_CONTROL_NOTES.md` (the jacks, the ±15.8 mV limit, the DMM jack whose pins 5 and 6 carry the sense amplifier's and the current amplifier's raw outputs) and `omnitech_report.md` (the vendor's tests) in `SPARC_CS_DOCUMENTATION`.
