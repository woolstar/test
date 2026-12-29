== Tools for serial stuff

==== scanser

Scans available serial devices and lists each COM number.

==== hpdac

Control for HP34970A
First card is a 34901A 20 channel mux
Second card is an 34907A 16 channel digital IO

arguments
-c n  - specify serial port
-i send init sequence first
-e n enable DIO line n (1-16)
-m n enable suitcase mux input
-s dc|ac  scan dc or ac lines

mux lines (101)
	 VCC3  1
	 VCC   2
	 VREF  8
	 RB1  13
	 RB2  14
	 RB3  15

dc lines
	 V_MUX    101
	 V_COMM   105
	 V_DC_SUP 106
	 I_DC_SUP 110

ac lines
	 V_LINE1  111
	 V_LINE2  112

dio lines (202)
	DC_ENABLE    1
	ALT_ENABLE   2
	GRID_ENABLE  3

	BOOT		 5
	RESET        6

* currently no good interface for doing boot or reset, srry.

== Tests

==== DCPowerSupply

With everything off,
`I_DC_SUP WITHIN_RANGE(-0.02, 0.02);`

Turn DC_ENABLE on,
wait 3s
`V_DC_SUP WITHIN_RANGE(140, 185);`
`I_DC_SUP WITHIN_RANGE(-0.02, 0.1);`

==== Inverter PowerSupplyCheck

Turn DC_ENABLE on,
`VCC WITHIN_RANGE(4.5, 5.5);`
`VCC3 WITHIN_RANGE(3.2, 3.4);`
`VREF WITHIN_RANGE(2.90, 3.10);`
`V_COMM WITHIN_RANGE(4.5, 6.1);`

==== Install BootLoaders
==== SkyBootLoader
==== UploadSetpoints

==== Calibration

Turn DC_ENABLE off, GRID_ENABLE on.
Wait 7s.
`V_LINE1 WITHIN_RANGE(100, 140);`
`V_LINE2 WITHIN_RANGE(100, 140);`

* measure through inverter, and calibrate v1, v2, v1+v2

==== Startup

Turn DC_ENABLE on,

* configure inverter for alternator input test

Turn ALT_ENABLE on,
`I_DC_SUP WITHIN_RANGE(-0.02, 0.2);`

* repeat measurements up to 8 seconds until it settles

`V_DC_SUP WITHIN_RANGE(140, 175);`
`I_DC_SUP WITHIN_RANGE(-0.02, 0.1);`
`VCC WITHIN_RANGE(4.5, 5.5);`
`VCC3 WITHIN_RANGE(3.2, 3.4);`
`V_COMM WITHIN_RANGE(4.5, 6.1);`

* check inverter readings
* Close grid relay on inverter; send power to 100+100 ohm load
* command inverter ac output

`I_DC_SUP WITHIN_RANGE(0, 1);`
`V_LINE1 WITHIN_RANGE(20, 50);`
`V_LINE2 WITHIN_RANGE(20, 50);`

* set boost

`I_DC_SUP WITHIN_RANGE(0, 1);`
`V_LINE1 WITHIN_RANGE(0, 100);`
`V_LINE2 WITHIN_RANGE(0, 100);`

==== GridTest

Turn GRID_ENABLE on.

`VCC WITHIN_RANGE(4.5, 5.5);`
`VCC3 WITHIN_RANGE(3.2, 3.4);`
`V_COMM WITHIN_RANGE(4.5, 6.1);`

* unlock brake relays

`RB1 WITHIN_RANGE(-0.02, 0.5);`
`RB2 WITHIN_RANGE(-0.02, 0.5);`
`RB3 WITHIN_RANGE(-0.02, 0.5);`
`V_LINE1 WITHIN_RANGE(100, 140);`
`V_LINE2 WITHIN_RANGE(100, 140);`

==== FinalSkyBootLoader
==== BurninSetpoints
==== EndTest


