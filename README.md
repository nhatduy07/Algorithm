# Algorithm - Bài toán Cặp điểm gần nhất (Closest Pair of Points)

So sánh 3 giải thuật tìm cặp điểm gần nhất trên mặt phẳng 2D bằng C++ và trực quan hóa số liệu thực nghiệm bằng Python:

1. **Vét cạn — `O(n²)`** (`nearest_BruteForce`): kiểm tra mọi cặp điểm.
2. **Chia để trị tối ưu — `O(n log n)`** (`nearest_Onlogn`): sắp xếp theo `x` một lần, duy trì thứ tự tăng dần theo `y` ở mỗi bước bằng `std::merge`.
3. **Chia để trị sắp xếp lại — `O(n log² n)`** (`nearest_Onlog2n`): sắp xếp lại dải ở giữa theo `y` ở mọi bước đệ quy bằng `std::sort`.

## Cấu trúc thư mục

| File | Mô tả |
| --- | --- |
| `main.cpp` | Chương trình chính cài đặt cả 3 giải thuật và in chỉ số cặp điểm gần nhất (`id1`, `id2`, 0-based) kèm khoảng cách (6 chữ số thập phân). |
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

> **Lưu ý:** Mặc định dòng `126` trong `main.cpp` đang bật:
> ```cpp
> freopen("test_random_50.txt", "r", stdin);
> ```
> Hãy đảm bảo file `test_random_50.txt` đã tồn tại (chạy `test.cpp` trước nếu chưa có).

**Windows (PowerShell):**
```powershell
chcp 65001
g++ -std=c++17 -O2 main.cpp -o main.exe
.\main.exe
```
*(Lệnh `chcp 65001` giúp hiển thị đúng tiếng Việt UTF-8 trên terminal Windows.)*

**Linux / macOS:**
```bash
g++ -std=c++17 -O2 main.cpp -o main
./main
```

Kết quả in ra theo định dạng `<id1> <id2> <khoảng cách>` (chỉ số 0-based của 2 điểm gần nhất và khoảng cách Euclid làm tròn 6 chữ số thập phân):
```text
--- KET QUA CAP ĐIEM GAN NHAT ---
Vet can O(n^2):           <id1> <id2> <khoảng cách>
Chia de tri O(n log n):   <id1> <id2> <khoảng cách>
Chia de tri O(n log^2 n): <id1> <id2> <khoảng cách>
```

**Đổi bộ test hoặc nhập tay từ bàn phím:**
- **Đổi file test:** Sửa tên file ở dòng `126` trong `main.cpp` (ví dụ đổi `"test_random_50.txt"` thành `"test_worst_800.txt"`), sau đó biên dịch và chạy lại.
- **Nhập từ bàn phím:** Comment (thêm `//`) dòng `freopen(...)` ở dòng `126`, biên dịch lại, chạy `.\main.exe` rồi nhập số điểm `n` và `n` dòng tọa độ `x y`.
  - Hoặc chuyển hướng file nhanh khi đã đóng `freopen`:
    - PowerShell: `Get-Content test_random_800.txt | .\main.exe`
    - Linux / macOS / CMD: `./main < test_random_800.txt` (hoặc `main.exe < test_random_800.txt`)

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
