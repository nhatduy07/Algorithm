#include <iostream>
#include <algorithm>
#include <cmath>
#include <iomanip>
#include <climits> 
#include <utility>

using namespace std;

const int MAXN = 1e5 + 5;
const double INF = 1e18; // Dùng 1e18 cho kiểu double thay vì LLONG_MAX

struct Point {
    double x, y;

    void inp() {
        cin >> x >> y;
    }
    bool operator<(const Point& other) const {
        if (x == other.x)
            return (y < other.y);
        return (x < other.x);
    }
} a[MAXN], b[MAXN], middleArea[MAXN];

// Hàm so sánh tăng dần theo y
bool ascendingY(Point p1, Point p2) {
    return make_pair(p1.y, p1.x) < make_pair(p2.y, p2.x);
}

// Hàm tính khoảng cách Euclid
double dist(Point p1, Point p2) {
    return hypot(p1.x - p2.x, p1.y - p2.y);
}

// CÁCH 1: Vét cạn -> Độ phức tạp O(n^2)
double nearest_BruteForce(Point a[], int n) {
    double ret = INF;
    for (int i = 1; i <= n; i++) {
        for (int j = i + 1; j <= n; j++) {
            ret = min(ret, dist(a[i], a[j]));
        }
    }
    return ret;
}

// Tìm cặp điểm gần nhất trong dải giữa (dùng chung cho cả 2 cách chia để trị)
double nearestMiddle(int middleAreaSize, double d) {
    double ret = d;
    for (int i = 1; i <= middleAreaSize; i++) {
        for (int j = i + 1; j <= middleAreaSize; j++) {
            if (middleArea[j].y - middleArea[i].y >= ret)
                break;
            ret = min(ret, dist(middleArea[i], middleArea[j]));
        }
    }
    return ret;
}

// CÁCH 2: Sắp xếp/Trộn trước theo y -> Độ phức tạp O(n log n)
double nearest_Onlogn(Point a[], int n) {
    if (n <= 3) {
        sort(a + 1, a + n + 1, ascendingY);
        double ret = INF;
        for (int i = 1; i <= n; i++)
            for (int j = i + 1; j <= n; j++)
                ret = min(ret, dist(a[i], a[j]));
        return ret;
    }

    int mid = n / 2;
    Point midPoint = a[mid];
    double dL = nearest_Onlogn(a, mid);
    double dR = nearest_Onlogn(a + mid, n - mid);
    double d = min(dL, dR);

    int middleAreaSize = 0;
    // Trộn 2 nửa đã xếp theo y thành 1 mảng xếp theo y trong O(n)
    merge(a + 1, a + mid + 1, a + mid + 1, a + n + 1, middleArea + 1, ascendingY);
    for (int i = 1; i <= n; i++) {
        a[i] = middleArea[i];
        if (abs(middleArea[i].x - midPoint.x) < d)
            middleArea[++middleAreaSize] = middleArea[i];
    }
    return min(d, nearestMiddle(middleAreaSize, d));
}

// CÁCH 3: Sắp xếp lại theo y ở mọi bước đệ quy -> Độ phức tạp O(n log^2 n)
double nearest_Onlog2n(Point a[], int n) {
    if (n <= 3) {
        double ret = INF;
        for (int i = 1; i <= n; i++)
            for (int j = i + 1; j <= n; j++)
                ret = min(ret, dist(a[i], a[j]));
        return ret;
    }

    int mid = n / 2;
    Point midPoint = a[mid];
    double dL = nearest_Onlog2n(a, mid);
    double dR = nearest_Onlog2n(a + mid, n - mid);
    double d = min(dL, dR);

    // 1. Gom các điểm thuộc dải giữa vào middleArea
    int middleAreaSize = 0;
    for (int i = 1; i <= n; i++) {
        if (abs(a[i].x - midPoint.x) < d)
            middleArea[++middleAreaSize] = a[i];
    }

    // 2. Sắp xếp lại dải giữa theo tọa độ y -> bước này tốn O(n log n)
    sort(middleArea + 1, middleArea + middleAreaSize + 1, ascendingY);

    // 3. Duyệt dải giữa tìm khoảng cách nhỏ nhất
    return min(d, nearestMiddle(middleAreaSize, d));
}

int main() {
    int n;
    cout << "Nhap so luong diem n: ";
    cin >> n;

    cout << "Nhap toa do (x y) cho " << n << " diem:\n";
    for (int i = 1; i <= n; i++) {
        cout << "Diem thu " << i << ": ";
        a[i].inp();
    }

    // Sắp xếp toàn bộ điểm theo tọa độ x tăng dần (chỉ làm 1 lần ở đầu)
    sort(a + 1, a + n + 1);

    // Copy mảng a sang mảng b để chạy test cả 2 cách chia để trị mà không bị ghi đè dữ liệu
    for (int i = 1; i <= n; i++) {
        b[i] = a[i];
    }

    cout << "\n--- KET QUA KHOANG CACH NHO NHAT ---\n";
    cout << fixed << setprecision(3);
    cout << "Vet can O(n^2): " << nearest_BruteForce(a, n) << endl;
    cout << "Chia de tri O(n log n): " << nearest_Onlogn(a, n) << endl;
    cout << "Chia de tri O(n log^2 n): " << nearest_Onlog2n(b, n) << endl;

    return 0;
}