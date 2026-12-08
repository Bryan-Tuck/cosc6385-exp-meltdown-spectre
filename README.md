# Meltdown and Spectre experiment

COSC 6385 Computer Architecture. Bryan E. Tuck, University of Houston, Fall 2026 (Prof. Weidong Shi).
Repository: https://github.com/Bryan-Tuck/cosc6385-exp-meltdown-spectre

I ran the Meltdown demo ([IAIK/meltdown](https://github.com/IAIK/meltdown)) and the Spectre
demo ([flxwu/spectre-attack-demo](https://github.com/flxwu/spectre-attack-demo)) in an
Ubuntu 16.04.3 virtual machine with kernel 4.4.0-103 (December 2017, no Meltdown or Spectre
patches) on an AMD Ryzen 9 9950X3D.

## Result

- Spectre works. After a small change to the probe order, the demo reads all 100 bytes
  it targets, including both secret strings.
- Meltdown does not work. With a working cache channel, the demos recover nothing from
  kernel addresses (`reliability` reports 0.00% with the shuffled probe order). The result is the same on a patched
  kernel (4.4.0-210), with its default settings and with `nopti`. This agrees with AMD's
  statement that its processors do not have the flaw, so the old kernel alone is not enough.

The report explains both attacks, the setup, the problems and the fixes:
[report/report.pdf](report/report.pdf).

## Files

| Path | Content |
|---|---|
| `report/report.pdf`, `report/report.tex` | The report and its LaTeX source |
| `results/screenshots/` | Terminal screenshots used as the report's figures (7 December run; Figure 1 retaken 8 December) |
| `results/env.txt` | Guest kernel, processor, compiler |
| `results/spectre_original.txt` | Spectre demo output, unmodified source |
| `results/spectre_shuffled.txt` | Spectre demo output, shuffled probe order |
| `results/spectre_shuffled.c`, `results/spectre_shuffled_probe.patch` | Modified Spectre source and its diff |
| `results/meltdown_test.txt`, `results/meltdown_reliability_kaslr.txt`, `results/meltdown_physical_reader.txt` | Meltdown demo output, unmodified library and shuffled probe order |
| `results/meltdown_second_kernel_default.txt`, `results/meltdown_second_kernel.txt` | Meltdown demo output on kernel 4.4.0-210, default boot and booted with `nopti` |
| `results/probe_order_check.c`, `results/probe_order_check.txt` | Test that counts reads at or under the timing threshold after a flush, for each probe order, and its output |
| `results/libkdump_shuffled_probe.patch` | The change to `libkdump/libkdump.c` |
