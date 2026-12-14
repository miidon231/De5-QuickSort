"""Vẽ đồ thị TRỰC TIẾP từ số liệu đo trong results/raw-time.csv và raw-count.csv.

Chạy từ thư mục gốc dự án:  python charts/make_charts.py
Đầu ra: charts/*.png và 3 bảng tổng hợp trong results/.
Cần: pip install matplotlib
"""
import sys
import csv
import math
import statistics as st
from collections import defaultdict
from pathlib import Path

import matplotlib

matplotlib.use("Agg")
import matplotlib.pyplot as plt

sys.stdout.reconfigure(encoding="utf-8", errors="replace")  # in tiếng Việt được trên mọi cửa sổ lệnh

ROOT = Path(__file__).resolve().parent.parent
RES, OUT = ROOT / "results", ROOT / "charts"

ALGOS = ["QS_co_dinh_Lomuto", "QS_ngau_nhien", "QS_median_of_3", "QS_Hoare", "QS_3_nhanh",
         "MergeSort", "HeapSort"]
NAME = {"QS_co_dinh_Lomuto": "QS chốt cố định", "QS_ngau_nhien": "QS chốt ngẫu nhiên",
        "QS_median_of_3": "QS median-of-3", "QS_Hoare": "QS Hoare", "QS_3_nhanh": "QS 3 nhánh",
        "MergeSort": "MergeSort", "HeapSort": "HeapSort"}
COLOR = dict(zip(ALGOS, ["#1557d6", "#e8710a", "#157f3b", "#c22f2f", "#7b3fe4", "#8a5a3b", "#d6336c"]))
MARK = dict(zip(ALGOS, "osDv^Px"))
DATA = ["random", "sorted", "reversed", "duplicates"]
DNAME = {"random": "Ngẫu nhiên", "sorted": "Đã sắp xếp", "reversed": "Sắp ngược", "duplicates": "Nhiều trùng"}
SIZES = [1000, 2000, 5000, 10000, 20000, 50000, 100000, 200000]


def load(name):
    groups = defaultdict(list)
    with open(RES / name, encoding="utf-8") as f:
        for r in csv.DictReader(f):
            groups[(r["algo"], r["data"], int(r["n"]))].append(r)
    return groups


T, C = load("raw-time.csv"), load("raw-count.csv")


def tms(a, d, n):
    return [int(r["time_us"]) / 1000 for r in T[(a, d, n)]]


def cnt(a, d, n, field):
    return st.mean(int(r[field]) for r in C[(a, d, n)])


def series(a, d, value):
    xs = [n for n in SIZES if (a, d, n) in T]
    return xs, [value(a, d, n) for n in xs]


def mean_time(a, d, n):
    """Trung vị 5 lượt: không bị một lượt chạy chậm bất thường kéo lệch."""
    return st.median(tms(a, d, n))


def harmonic(n):
    return sum(1 / k for k in range(1, n + 1)) if n < 1000 else math.log(n) + 0.5772156649 + 1 / (2 * n)


def avg_cmp(n):
    return 2 * (n + 1) * harmonic(n) - 4 * n


def nlogn(n):
    return n * math.log2(n)


def fit(xs, ys, f):
    """Hằng số c để c·f(n) sát điểm đo nhất (bình phương sai số tương đối nhỏ nhất)."""
    ratio = [f(x) / y for x, y in zip(xs, ys)]
    return sum(ratio) / sum(r * r for r in ratio)


plt.rcParams.update({"font.size": 10, "axes.grid": True, "grid.alpha": .3, "figure.dpi": 100})


def save(fig, name):
    fig.tight_layout()
    fig.savefig(OUT / name, dpi=200)
    plt.close(fig)


def line(ax, a, xs, ys, **kw):
    ax.plot(xs, ys, color=COLOR[a], marker=MARK[a], ms=4, lw=1.4, label=NAME[a], **kw)


def logn_axes(ax, ylabel, xlabel="Số phần tử n"):
    ax.set_xscale("log")
    ax.set_yscale("log")
    ax.set_xlabel(xlabel)
    ax.set_ylabel(ylabel)


# Hình 1: thời gian theo n, dữ liệu ngẫu nhiên, kèm đường lý thuyết c·n·log2 n
fig, ax = plt.subplots(figsize=(8, 5))
for a in ALGOS:
    line(ax, a, *series(a, "random", mean_time))
xs, ys = series("QS_ngau_nhien", "random", mean_time)
c = fit(xs, ys, nlogn)
ax.plot(xs, [c * nlogn(x) for x in xs], "k--", lw=1.2, label="Lý thuyết c·n·log₂n")
logn_axes(ax, "Thời gian (ms)")
ax.set_title("Thời gian theo n — dữ liệu ngẫu nhiên (thang log–log)")
ax.legend(fontsize=8)
save(fig, "fig1_time_random.png")

# Hình 2: mỗi giải thuật một ô, 4 loại dữ liệu + đường lý thuyết
fig, axes = plt.subplots(2, 4, figsize=(14, 7), sharex=True, sharey=True)
dstyle = {"random": ("#1557d6", "o"), "sorted": ("#157f3b", "s"), "reversed": ("#e8710a", "^"),
          "duplicates": ("#c22f2f", "D")}
for ax, a in zip(axes.flat, ALGOS):
    for d in DATA:
        xs, ys = series(a, d, mean_time)
        ax.plot(xs, ys, color=dstyle[d][0], marker=dstyle[d][1], ms=3.5, label=DNAME[d])
    xs, ys = series(a, "random", mean_time)
    c = fit(xs, ys, nlogn)
    ax.plot(SIZES, [c * nlogn(x) for x in SIZES], "k--", lw=1, label="c·n·log₂n")
    if a == "QS_co_dinh_Lomuto":
        xs2, ys2 = series(a, "sorted", mean_time)
        c2 = fit(xs2, ys2, lambda n: n * n)
        ax.plot(xs2, [c2 * x * x for x in xs2], "k:", lw=1.4, label="c·n²")
    ax.set_title(NAME[a])
    logn_axes(ax, "")
for ax in axes[:, 0]:
    ax.set_ylabel("Thời gian (ms)")
handles, labels = axes.flat[0].get_legend_handles_labels()
axes.flat[7].axis("off")
axes.flat[7].legend(handles, labels, loc="center", fontsize=10, title="Loại dữ liệu")
axes.flat[3].tick_params(labelbottom=True)
save(fig, "fig2_time_by_algorithm.png")

# Hình 3: số phép so sánh thực đo và lý thuyết
fig, (l, r) = plt.subplots(1, 2, figsize=(12, 4.6))
for a in ["QS_ngau_nhien", "QS_co_dinh_Lomuto", "MergeSort", "HeapSort"]:
    line(l, a, *series(a, "random", lambda a, d, n: cnt(a, d, n, "cmp")))
l.plot(SIZES, [avg_cmp(n) for n in SIZES], "k--", label="C(n) = 2(n+1)Hₙ − 4n")
l.plot(SIZES, [nlogn(n) for n in SIZES], "k:", label="n·log₂n")
logn_axes(l, "Số phép so sánh")
l.set_title("Dữ liệu ngẫu nhiên")
l.legend(fontsize=8)
line(r, "QS_co_dinh_Lomuto", *series("QS_co_dinh_Lomuto", "sorted", lambda a, d, n: cnt(a, d, n, "cmp")))
line(r, "QS_Hoare", *series("QS_Hoare", "sorted", lambda a, d, n: cnt(a, d, n, "cmp")))
r.plot(SIZES, [n * (n - 1) / 2 for n in SIZES], "k--", label="n(n−1)/2")
r.plot(SIZES, [nlogn(n) for n in SIZES], "k:", label="n·log₂n")
logn_axes(r, "Số phép so sánh")
r.set_title("Dữ liệu đã sắp xếp")
r.legend(fontsize=8)
save(fig, "fig3_comparisons_theory.png")

# Hình 4: n = 50.000 theo 4 loại dữ liệu (mức lớn nhất mà cả 7 giải thuật đều có số đo)
fig, ax = plt.subplots(figsize=(10, 4.8))
w = .12
for k, a in enumerate(ALGOS):
    ax.bar([i + (k - 3) * w for i in range(4)], [mean_time(a, d, 50000) for d in DATA], w,
           color=COLOR[a], label=NAME[a])
ax.set_xticks(range(4), [DNAME[d] for d in DATA])
ax.set_yscale("log")
ax.set_ylabel("Thời gian (ms)")
ax.set_title("n = 50.000 theo loại dữ liệu (thang log)")
ax.legend(fontsize=8, ncols=4)
save(fig, "fig4_time_50k.png")

# Hình 5: dữ liệu trùng lặp (100 giá trị)
fig, (l, r) = plt.subplots(1, 2, figsize=(12, 4.6))
for a in ALGOS:
    line(l, a, *series(a, "duplicates", lambda a, d, n: cnt(a, d, n, "cmp")))
    if a != "HeapSort":
        line(r, a, *series(a, "duplicates", lambda a, d, n: cnt(a, d, n, "calls")))
l.plot(SIZES, [n * n / 200 for n in SIZES], "k--", label="n²/(2·100)")
r.axhline(201, color="k", ls="--", label="2·100 + 1 = 201")
logn_axes(l, "Số phép so sánh")
logn_axes(r, "Số lời gọi đệ quy")
l.legend(fontsize=7)
r.legend(fontsize=7)
save(fig, "fig5_duplicates.png")

# Hình 6: hằng số ẩn T(n) / (n log2 n)
fig, ax = plt.subplots(figsize=(8, 4.8))
for a in ALGOS:
    xs, ys = series(a, "random", mean_time)
    line(ax, a, xs, [y * 1e6 / nlogn(x) for x, y in zip(xs, ys)])
ax.set_xscale("log")
ax.set_xlabel("Số phần tử n")
ax.set_ylabel("Thời gian / (n·log₂n)  (nanô giây)")
ax.set_title("Hằng số ẩn trên dữ liệu ngẫu nhiên")
ax.legend(fontsize=8)
save(fig, "fig6_hidden_constant.png")

# Hình 7: độ sâu đệ quy lớn nhất
fig, (l, r) = plt.subplots(1, 2, figsize=(12, 4.6))
for ax, d in ((l, "random"), (r, "sorted")):
    for a in ALGOS[:-1]:
        line(ax, a, *series(a, d, lambda a, d, n: cnt(a, d, n, "max_depth")))
    ax.plot(SIZES, [2 * math.log2(n) for n in SIZES], "k:", label="2·log₂n")
    logn_axes(ax, "Độ sâu đệ quy lớn nhất")
    ax.set_title(DNAME[d])
    ax.legend(fontsize=7)
save(fig, "fig7_recursion_depth.png")

# ---------------------------------------------------------------- bảng tổng hợp
def vn(x, nd=2):
    return f"{x:.{nd}f}".replace(".", ",")


with open(RES / "summary-metrics.csv", "w", encoding="utf-8-sig", newline="") as f:
    w_ = csv.writer(f)
    w_.writerow(["loai_du_lieu", "giai_thuat", "n", "thoi_gian_ms_trung_vi", "do_lech_chuan", "so_sanh",
                 "ghi_mang", "loi_goi", "do_sau"])
    for d in DATA:
        for a in ALGOS:
            n = 100000 if (a, d, 100000) in T else 50000
            ts = tms(a, d, n)
            w_.writerow([DNAME[d], NAME[a], n, vn(st.median(ts)), vn(st.stdev(ts))]
                        + [round(cnt(a, d, n, k)) for k in ("cmp", "wr", "calls", "max_depth")])

with open(RES / "time-random-by-size.csv", "w", encoding="utf-8-sig", newline="") as f:
    w_ = csv.writer(f)
    w_.writerow(["n"] + [NAME[a] for a in ALGOS])
    for n in SIZES:
        w_.writerow([n] + [vn(mean_time(a, "random", n)) for a in ALGOS])

with open(RES / "theory-quicksort.csv", "w", encoding="utf-8-sig", newline="") as f:
    w_ = csv.writer(f)
    w_.writerow(["n", "C(n)=2(n+1)Hn-4n", "do_duoc_chot_ngau_nhien", "lech_%", "n(n-1)/2", "n_log2_n"])
    for n in SIZES:
        m = cnt("QS_ngau_nhien", "random", n, "cmp")
        w_.writerow([n, round(avg_cmp(n)), round(m), vn((m - avg_cmp(n)) / avg_cmp(n) * 100),
                     n * (n - 1) // 2, round(nlogn(n))])

print("Đã vẽ 7 hình vào charts/ và ghi 3 bảng vào results/")
