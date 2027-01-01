from pathlib import Path

import matplotlib.pyplot as plt
import pandas as pd

FOLDER = Path(__file__).parent
DATA_FILE = FOLDER / "ball_position.csv"
OUTPUT_FILE = FOLDER.parent / "media" / "recovery_graph.png"
LIMIT = 10  # mm

data = pd.read_csv(DATA_FILE)
time = data["time_s"]
position = data["ball_mm_from_rest"]


# Time from leaving the 10 mm range to getting back in it
def recovery_time(start, end):
    in_window = (time >= start) & (time < end)
    outside = time[in_window & (position.abs() > LIMIT)]
    return outside.max() - outside.min()


push_1 = recovery_time(1.5, 8.2)
push_2 = recovery_time(8.2, 15.8)
print(f"Push 1 Recovery Time: {push_1:.1f} s")
print(f"Push 2 Recovery Time: {push_2:.1f} s")

fig, ax = plt.subplots(figsize=(11, 5.5))

ax.axhspan(-LIMIT, LIMIT, color="lightgray", alpha=0.5, label="Within 10 mm of Rest Position")
ax.axhline(0, color="gray", linewidth=1)
ax.plot(time, position, color="tab:blue", linewidth=2, label="Ball Position")

# Labels
ax.text(2.85, -52, "Push 1", ha="center", weight="bold")
ax.text(9.40, -87, "Push 2", ha="center", weight="bold")
ax.text(17.50, 34, "Push 3", ha="center", weight="bold")
ax.text(4.2, -34, f"Back Within 10 mm\nin {push_1:.1f} s")
ax.text(11.0, -49, f"Back Within 10 mm\nin {push_2:.1f} s")
ax.text(16.7, -28, "Hand Covers\nBall", ha="center", color="dimgray")

ax.set_title("Ball Position After Each Push (Tracked From Demo Video)", fontsize=14, weight="bold")
ax.set_xlabel("Time (s)")
ax.set_ylabel("Ball Position From Rest (mm)\nPositive = Toward Sensor")
ax.set_xlim(0, time.max())
ax.set_ylim(-95, 50)
ax.grid(alpha=0.3)
ax.legend(loc="lower right")

fig.tight_layout()
fig.savefig(OUTPUT_FILE, dpi=200)
plt.show()
