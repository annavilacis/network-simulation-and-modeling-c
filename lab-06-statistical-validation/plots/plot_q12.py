from pathlib import Path

import matplotlib

matplotlib.use("Agg")
import matplotlib.pyplot as plt

folder = Path(__file__).resolve().parent
lines = (folder / "StatsTable_iter2.txt").read_text().splitlines()
stations_10 = [row for line in lines if (row := line.split()) and row[0] == "10"]
# The second six-row block is the 2500 ms run with a 200 ms warm-up.
rows = stations_10[6:12]
assert [row[1] for row in rows] == ["0.005", "0.100", "0.200", "0.300", "0.330", "0.340"]
assert rows[0][12:] == ["1417", "78"] and rows[-1][12] == "0"
measured = [row for row in rows if int(row[12]) > 0]
assert len(measured) == 5
assert all(float(row[11]) <= 2 and int(row[12]) >= int(row[13]) for row in measured)

figure, axes = plt.subplots(figsize=(7.1, 3.36), layout="constrained")
axes.errorbar(
    [float(row[3]) for row in measured],
    [float(row[5]) for row in measured],
    yerr=[float(row[10]) for row in measured],
    fmt="o-",
    color="#174799",
    ecolor="#174799",
    capsize=4,
    lw=1.7,
    label="Mean access delay ± 95% CI",
)
axes.set(
    xlabel="Channel utilization (fraction of slots)",
    ylabel="Mean access delay (slots)",
    xlim=(-0.007, 0.35),
    ylim=(0, 17.5),
)
axes.set_xticks([0, 0.05, 0.1, 0.15, 0.2, 0.25, 0.3, 0.35])
axes.grid(axis="y", color="#dbe1e9")
axes.spines[["top", "right"]].set_visible(False)
axes.legend(loc="upper left", frameon=False)
figure.savefig(folder / "q12-delay.png", dpi=230)
