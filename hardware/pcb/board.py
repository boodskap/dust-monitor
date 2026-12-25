"""Dust monitor board for the shared solar case. x and y are the case's own (middle of the base = 0, 0)."""
from boardkit import Board, run
# An L beside the bought 5 V step-up board, which keeps its place on the tray (x -30 to 5, y -13.4 to 4.6)
b = Board("dust_monitor", "Dust monitor board",
          outline=[(5.8, -20), (34, -20, 4.5), (34, 20, 4.5), (-34, 20, 4.5), (-34, 6.4), (5.8, 6.4, 0)],
          texts=[("SOLAR", -6.6, 8.6), ("DUST", -25.9, 17.6)],
          notes=["Pins as in dust_monitor.ino: D6 sensor power (HIGH = on), D7 the sensor's data. D0 stays open.",
                 "The dust sensor is fed from the battery through the step-up board, not from 3V3: it takes about 170 mA."])
# The radio boards' pins and J5 keep clear of the tray's steel screw heads at (31, 15.5), (31, -15.5) and (-31, 15.5)
b.core(xiao=(20.3, 9.6), wio=(20.3, -9.0), rot=-90, d0=None, d6="SENSOR_ON", d7="SENSOR_TX")
b.battery(plug=(-15.3, 14.0), fet=(13.9, 10.4), res=(3.2, 8.2))
b.solar(panel=(-7.8, 13.9), switch=(0.6, 13.9), zener=(16.5, -6.4), schottky=(20.1, -6.4), zener_rot=90, schottky_rot=90)
B = "Power switch for the dust sensor: D6 HIGH = on"
b.add("Q2", "Transistor_BJT:SS8550", "Package_TO_SOT_SMD:SOT-23", "SS8550", {1: "Q2_B", 2: "BAT+", 3: "FAN_PWR"}, (21.1, -12.4), 0, "SS8550", "PNP transistor, SOT-23, pins 1 B, 2 E, 3 C", B)
b.res("R2", "10k", {1: "BAT+", 2: "Q2_B"}, (27.1, -12.4), 90, block=B)
b.res("R3", "330", {1: "Q3_C", 2: "Q2_B"}, (24.5, -12.4), 90, block=B)
b.add("Q3", "Transistor_BJT:MMBT3904", "Package_TO_SOT_SMD:SOT-23", "MMBT3904", {1: "Q3_B", 2: "GND", 3: "Q3_C"}, (16.9, -12.4), 0, "MMBT3904", "NPN transistor, SOT-23, pins 1 B, 2 E, 3 C", B)
b.res("R4", "1k", {1: "SENSOR_ON", 2: "Q3_B"}, (13.6, -12.4), 270, block=B)
b.res("R5", "100k", {1: "Q3_B", 2: "GND"}, (11.1, -12.4), 90, block=B)
b.cap("C3", "47uF", {1: "BAT+", 2: "GND"}, (24.4, -4.2), 0, "1206", "X5R 10 V", B)
S = "Dust sensor and its 5 V step-up board"
b.wires("J4", 3, "STEP-UP", {1: "FAN_PWR", 2: "GND", 3: "SENSOR_PWR"}, (7.8, -2.0), 0, {1: "IN", 2: "G", 3: "OUT"}, S)
b.jst("J5", "XH", 4, "DUST", {1: "SENSOR_PWR", 2: "GND", 3: "SENSOR_TX", 4: None}, (-29.6, 10.0), 0, {1: "5V", 2: "G", 3: "TX"}, S)
b.radio_caps(c10u=(28.3, -5.0), c100n=(24.4, -9.2), rot10=90)
run(b)
