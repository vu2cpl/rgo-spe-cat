# DJ4WD's patched Hamlib for the RGO ONE (reference copy)

Patched Hamlib 4.7.1 by Joerg DJ4WD, from the RGO-ONE groups.io files section.
It adds native backends: model 43001 "RGO ONE V6" and 43002 "RGO ONE V1-V5",
manufacturer "LZ2JR". Patch here: backend version **20261222.0**
([announcement](https://groups.io/g/RGO-ONE/topic/122917943)). He plans to submit
it to the official Hamlib project next.

## What is here

| File | Source | What it is |
| --- | --- | --- |
| `rgo-one-hamlib.patch` | patch-only zip `rgo-one-hamlib-20261222.zip` | Patch for Hamlib tag 4.7.1: backends in `rigs/rgo/`, their READMEs (DE/EN), and small core changes (`rig.c`, `rig.h`, `riglist.h`, `register.c`, `configure.ac`) |
| `README-source.txt` | patch-only zip (its `README.txt`) | Build steps for Linux / Pi (apply patch, autotools) and the test script options |
| `testscripte/` | **older** source zip `hamlib-4.7.1-rgo-one-patch-20261007.zip` | Not updated: the patch-only zip has no scripts. DJ4WD's test scripts (`test_rgo_one.py` etc.). `--ptt` and `--tune` transmit |
| `README-windows.txt` | Windows zip (2026-10-09) | Install notes for the prebuilt WSJT-X / JTDX DLLs |
| `rgo-one-*.png` | Windows zip | WSJT-X settings screenshots (renamed) |

Not copied: the Windows DLLs and `.exe` files (~60 MB), and the source zip's
`hamlib-4.7.1/` folder, which holds the same changes as the patch in full-file form.

Build on a Pi or Mac (not done here):

```bash
git clone https://github.com/Hamlib/Hamlib.git && cd Hamlib && git checkout tags/4.7.1
patch -p1 < /path/to/rgo-one-hamlib.patch
autoreconf -fi && ./configure && make
```

## What changed from 20261007.0 to 20261222.0

Read from the two patches; not built or run here.

- **V1-V5 PTT: unchanged.** Same logic, now one function shared with the V6
  (`rgo_one_set_ptt`): read `MD;`, refuse TX without a valid mode, then `TX0;` / `RX;`.
- **RIT read fixed** (both models): the text buffer was terminated one byte too
  far along, so the value could be wrong. This was a bug in his code, not the radio.
- V1-V5 is otherwise a cleanup: code shared with the V6 moved out (new `rgo.h`).
- V6 only: split (`FR`/`FT`) and filter width (`BW`) with firmware 1.11,
  `stop_morse`, a check on meter replies.

## Why this project does not use it

- Our radio is a **V1-V5** (FT232R). DJ4WD has only a V6; the V1-V5 backend is
  built from Don WB8YQJ's command list (firmware 2.51a). A user tested
  20261007.0 on a V4 (2.51a) without problems. For 20261222.0 the sources
  disagree: the README in the patch says not yet tested on V1-V5, the groups.io
  post says tested on a V4. Neither says whether CAT PTT gave RF.
- Its TX check needs a mode digit from `MD;`, but our radio answers a bare `MD;`.
  Connected directly, it would probably refuse to transmit (from the code, not tried).
- V1-V5 PTT is `TX0;` / `RX;` only (no `TX2`). On our radio `TX0;` gives
  display-only TX: no RF, amp not keyed (2026-11-15). RTS PTT stays.
- The S3 already presents a TS-480 on TCP 4533, so stock Hamlib model 2028 works.
- His README confirms our menu 33 gotcha: with RTS-as-PTT on, opening the
  serial port on Linux asserts RTS and keys the radio. Our S3 firmware drives
  RTS low right after enumeration.
