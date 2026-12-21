"""Runs the original and the current firmware on the simulated board and compares their alerts.

    make -C tests firmware
    python3 tests/simulate.py            # writes tests/results.json and media/firmware-test.png
"""
import csv, json, math, os, random, subprocess, sys

HERE = os.path.dirname(os.path.abspath(__file__))
OUT = os.environ.get("OUT", os.path.join(HERE, "build"))
FIRST = "b53757d"  # commit with the original firmware
TEMP_ON, AIR_ON, LIGHT_ON = 300, 2285, 1200  # 30.0 C is the first value above the 29 C setting
LOOP_S = 3.52  # one pass of the firmware's main loop


def build_original():
    exe = os.path.join(OUT, "firmware_original")
    src = os.path.join(OUT, "original_main.c")
    code = subprocess.run(["git", "show", f"{FIRST}:ProjectFiles/main.c"], cwd=HERE + "/..", capture_output=True, check=True).stdout
    open(src, "wb").write(code)
    fake = os.path.join(HERE, "fake_board")
    subprocess.run(["gcc", "-std=gnu11", "-O2", "-w", "-U_FORTIFY_SOURCE", "-Dmain=firmware_main", "-Dprintf=firmware_printf", "-fno-builtin", "-I" + fake,
                    "-I" + fake + "/a/b", "-c", src, "-o", src + ".o"], check=True)
    subprocess.run(["gcc", "-O2", "-I" + fake, src + ".o", fake + "/fake_board.c", "-o", exe], check=True)
    return exe


def run(exe, rows):
    text = "".join("%d %d %d %d %d\n" % r for r in rows)
    out = subprocess.run([exe], input=text, capture_output=True, text=True, check=True).stdout
    return [tuple(map(int, line.split())) for line in out.splitlines()]


def greenhouse(days=7, seed=1):
    """A simple heat balance: sun heats the air, the walls lose heat, clouds pass. Returns (true values, sensor rows)."""
    rnd = random.Random(seed)
    temp, cloud, true, rows = 18.0, 0.3, [], []
    n = int(days * 86400 / LOOP_S)
    unplugged = range(int(n * 0.60), int(n * 0.60) + int(3 * 3600 / LOOP_S))
    for i in range(n):
        hour = i * LOOP_S / 3600 % 24
        sun = max(0.0, math.sin((hour - 6) / 12 * math.pi)) * (1 - 0.75 * cloud)
        cloud = min(1, max(0, cloud + rnd.gauss(0, 0.006) - 0.0008 * (cloud - 0.35)))
        outside = 17 + 7 * math.sin((hour - 9) / 24 * 2 * math.pi)
        temp += LOOP_S / 1500 * (outside + 15 * sun - temp)
        hum = min(95, max(25, 92 - 2.1 * (temp - 15)))
        air = 1900 + 500 * (1 - sun) + 60 * math.sin(i / 900)
        light = 150 + 3300 * sun
        true.append((temp * 10, hum * 10, air, light))
        spike = lambda v: 4095 if rnd.random() < 0.005 else min(4095, max(0, round(v)))
        fault = 2 if i in unplugged else 1 if rnd.random() < 0.02 else 0
        rows.append((round(temp * 10 + rnd.gauss(0, 1.0)), round(hum * 10 + rnd.gauss(0, 5)),
                     spike(air + rnd.gauss(0, 25)), spike(light + rnd.gauss(0, 25)), fault))
    return true, rows, unplugged


def score(led, truth):
    tp = sum(a and b for a, b in zip(led, truth)); fp = sum(a and not b for a, b in zip(led, truth)); fn = sum(b and not a for a, b in zip(led, truth))
    return {"precision": round(tp / max(1, tp + fp), 4), "recall": round(tp / max(1, tp + fn), 4), "f1": round(2 * tp / max(1, 2 * tp + fp + fn), 4),
            "switches": sum(a != b for a, b in zip(led, led[1:])), "ideal_switches": sum(a != b for a, b in zip(truth, truth[1:]))}


def main():
    exes = {"original": build_original(), "current": os.path.join(OUT, "firmware")}
    result = {}

    room = [(int(r["temp_tenths"]), int(r["humidity_tenths"]), 2000, 1000, 0) for r in csv.DictReader(open(HERE + "/data/room_climate.csv"))]
    refused = sum(((t >> 8) + (t & 255) + (h >> 8) + (h & 255)) > 255 for t, h, *_ in room)
    result["real_readings"] = {"count": len(room), "ignored_by_original": refused, "ignored_share": round(refused / len(room), 4)}
    for name, exe in exes.items():
        out = run(exe, room)
        # integer division drops the decimals, as the display does
        result["real_readings"][name + "_display_correct"] = sum(o[3] == r[0] // 10 and o[4] == r[1] // 10 for o, r in zip(out, room)) / len(out)

    true, rows, unplugged = greenhouse()
    sims = {}
    for name, exe in exes.items():
        out = sims[name] = run(exe, rows)
        ok = [i for i in range(len(out)) if i not in unplugged]
        result[name] = {
            "temperature": score([out[i][0] for i in ok], [true[i][0] >= TEMP_ON for i in ok]),
            "air": score([o[1] for o in out], [t[2] > AIR_ON for t in true]),
            "light": score([o[2] for o in out], [t[3] > LIGHT_ON for t in true]),
            "wrong_display_share": round(sum(abs(out[i][3] - true[i][0] / 10) > 2 for i in ok) / len(ok), 4),
        }
        on = next((k for k, i in enumerate(unplugged) if out[i][0]), None)
        result[name]["unplugged_sensor_alert_after_s"] = None if on is None else round((on + 1) * LOOP_S, 1)
    result["simulated_days"] = 7
    result["loops"] = len(rows)
    json.dump(result, open(HERE + "/results.json", "w"), indent=2)
    print(json.dumps(result, indent=2))
    json.dump({"true": [round(t[0] / 10, 2) for t in true[::20]], "original": [o[0] for o in sims["original"][::20]],
               "current": [o[0] for o in sims["current"][::20]], "step_s": LOOP_S * 20}, open(OUT + "/trace.json", "w"))


if __name__ == "__main__":
    main()
