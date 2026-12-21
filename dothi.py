import pandas as pd
import numpy as np
import matplotlib.pyplot as plt

# Đọc số liệu thô từ file CSV
df = pd.read_csv("so_lieu_tho.csv")
summary = df.groupby(["Loai_du_lieu", "Thuat_toan", "Kich_thuoc_n"]).agg(
    time_mean=("Thoi_gian_ms", "mean"),
    ops_mean=("So_phep_toan", "mean")
).reset_index()

plt.rcParams['axes.grid'] = True
plt.rcParams['grid.alpha'] = 0.3

colors = {
    "Vet_can_O(n^2)": "#DC2626",
    "Chia_de_tri_O(n_log^2_n)": "#D97706",
    "Chia_de_tri_O(n_log_n)": "#059669"
}
labels = {
    "Vet_can_O(n^2)": "Vét cạn O(n²)",
    "Chia_de_tri_O(n_log^2_n)": "Chia để trị O(n log²n)",
    "Chia_de_tri_O(n_log_n)": "Chia để trị O(n log n)"
}

sub_rand = summary[summary["Loai_du_lieu"] == "Ngau_nhien"]

# 1. Đồ thị so sánh chung (Thời gian & Số phép toán)
fig, axes = plt.subplots(1, 2, figsize=(14, 5.5))
for alg in colors:
    d = sub_rand[sub_rand["Thuat_toan"] == alg]
    axes[0].plot(d["Kich_thuoc_n"], d["time_mean"], marker='o', linewidth=2, color=colors[alg], label=labels[alg])
    axes[1].plot(d["Kich_thuoc_n"], d["ops_mean"], marker='s', linewidth=2, color=colors[alg], label=labels[alg])

axes[0].set_title("So sánh Thời gian thực thi (Dữ liệu ngẫu nhiên)")
axes[0].set_xlabel("Kích thước đầu vào (n)")
axes[0].set_ylabel("Thời gian trung bình (ms)")
axes[0].legend()

axes[1].set_title("So sánh Số phép toán cơ bản (Dữ liệu ngẫu nhiên)")
axes[1].set_xlabel("Kích thước đầu vào (n)")
axes[1].set_ylabel("Số phép toán trung bình")
axes[1].legend()

plt.tight_layout()
plt.savefig("do_thi_so_sanh_chung.png", dpi=200)
plt.close()

# 2. Đồ thị từng giải thuật kèm đường lý thuyết
fig, axes = plt.subplots(1, 3, figsize=(16, 4.8))
for idx, alg in enumerate(colors):
    d = sub_rand[sub_rand["Thuat_toan"] == alg]
    n_vals = d["Kich_thuoc_n"].values
    t_vals = d["time_mean"].values
    axes[idx].plot(n_vals, t_vals, marker='o', linewidth=2, color=colors[alg], label="Thực nghiệm")

    if alg == "Vet_can_O(n^2)":
        theory = (t_vals[-1] / n_vals[-1]**2) * (n_vals**2)
        th_label = "Lý thuyết c·n²"
    elif alg == "Chia_de_tri_O(n_log^2_n)":
        theory = (t_vals[-1] / (n_vals[-1] * np.log2(n_vals[-1])**2)) * (n_vals * np.log2(n_vals)**2)
        th_label = "Lý thuyết c·n log²n"
    else:
        theory = (t_vals[-1] / (n_vals[-1] * np.log2(n_vals[-1]))) * (n_vals * np.log2(n_vals))
        th_label = "Lý thuyết c·n log n"

    axes[idx].plot(n_vals, theory, '--', color="#334155", label=th_label)
    axes[idx].set_title(labels[alg])
    axes[idx].set_xlabel("Kích thước (n)")
    axes[idx].set_ylabel("Thời gian (ms)")
    axes[idx].legend()

plt.tight_layout()
plt.savefig("do_thi_tung_giai_thuat.png", dpi=200)
plt.close()
print("Đã xuất xong 2 đồ thị PNG!")