# Algorithm - Bài toán Cặp điểm gần nhất (Closest Pair of Points)

So sánh 3 giải thuật tìm cặp điểm gần nhất trên mặt phẳng 2D bằng C++ và trực quan hóa số liệu thực nghiệm bằng Python:

1. **Vét cạn — `O(n²)`** (`nearest_BruteForce`): kiểm tra mọi cặp điểm.
2. **Chia để trị tối ưu — `O(n log n)`** (`nearest_Onlogn`): sắp xếp theo `x` một lần, duy trì thứ tự tăng dần theo `y` ở mỗi bước bằng `std::merge`.
3. **Chia để trị sắp xếp lại — `O(n log² n)`** (`nearest_Onlog2n`): sắp xếp lại dải ở giữa theo `y` ở mọi bước đệ quy bằng `std::sort`.

## Cấu trúc thư mục

| File | Mô tả |
| --- | --- |
| `main.cpp` | Chương trình chính cài đặt và in kết quả cả 3 giải thuật (nhập từ bàn phím hoặc chuyển hướng từ file test). |
| `test.cpp` | Sinh 16 bộ test `.txt` gồm dữ liệu ngẫu nhiên (`test_random_{n}.txt`) và trường hợp xấu nhất — dải dọc hẹp (`test_worst_{n}.txt`) với `n ∈ {50, 100, 200, 400, 800, 1200, 1600, 2000}`. |
| `so_lieu_tho.csv` | Dữ liệu thực nghiệm gồm thời gian chạy (`Thoi_gian_ms`) và số phép toán cơ bản (`So_phep_toan`). |
| `dothi.py` | Script Python đọc `so_lieu_tho.csv` và xuất 2 đồ thị PNG so sánh các giải thuật và đối chiếu đường lý thuyết. |
| `do_thi_so_sanh_chung.png` | Đồ thị so sánh thời gian và số phép toán giữa 3 giải thuật. |
| `do_thi_tung_giai_thuat.png` | Đồ thị từng giải thuật kèm đường lý thuyết tương ứng. |

## Yêu cầu môi trường

- **C++17** (`g++` / MinGW-w64 trên Windows).
- **Python 3** kèm các thư viện: `pandas`, `numpy`, `matplotlib`.

```powershell
pip install pandas numpy matplotlib
```

## Hướng dẫn chạy

### 1. Biên dịch và chạy `main.cpp`

**Windows (PowerShell):**
```powershell
g++ -std=c++17 -O2 main.cpp -o main.exe
.\main.exe
```

**Linux / macOS:**
```bash
g++ -std=c++17 -O2 main.cpp -o main
./main
```

Nhập số lượng điểm `n`, sau đó nhập `n` dòng gồm tọa độ `x y` cách nhau bởi dấu cách. Chương trình sẽ in:
```text
--- KET QUA KHOANG CACH NHO NHAT ---
Vet can O(n^2): <kết quả>
Chia de tri O(n log n): <kết quả>
Chia de tri O(n log^2 n): <kết quả>
```

> **Chạy nhanh bằng file test đã sinh:**
> - PowerShell: `Get-Content test_random_800.txt | .\main.exe`
> - Linux / macOS / CMD: `main.exe < test_random_800.txt` (hoặc `./main < test_random_800.txt`)

### 2. Biên dịch và chạy `test.cpp` (sinh 16 bộ test)

**Windows (PowerShell):**
```powershell
g++ -std=c++17 -O2 test.cpp -o test.exe
.\test.exe
```

**Linux / macOS:**
```bash
g++ -std=c++17 -O2 test.cpp -o test
./test
```

Sau khi chạy xong sẽ tạo 16 file:
- `test_random_{50, 100, 200, 400, 800, 1200, 1600, 2000}.txt`
- `test_worst_{50, 100, 200, 400, 800, 1200, 1600, 2000}.txt`

### 3. Chạy `dothi.py` (xuất đồ thị từ `so_lieu_tho.csv`)

Đảm bảo file `so_lieu_tho.csv` nằm cùng thư mục với `dothi.py`, sau đó chạy:

```powershell
python dothi.py
```

Kết quả sẽ xuất ra 2 ảnh đồ thị:
- `do_thi_so_sanh_chung.png`
- `do_thi_tung_giai_thuat.png`
