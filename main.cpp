#include <iostream>
#include <algorithm>
#include <cmath>
#include <iomanip>
#include <utility>

using namespace std;

const int MAXN = 1e5 + 5;
const double INF = 1e18;

struct Point {
    double x, y;
    int id; // 1. Thêm biến nhớ chỉ số gốc (0, 1, 2...)

    void inp(int index) {
        cin >> x >> y;
        id = index;
    }
    bool operator<(const Point& other) const {
        if (x == other.x)
            return (y < other.y);
        return (x < other.x);
    }
} a[MAXN], b[MAXN], c[MAXN], middleArea[MAXN];

// 2. Biến toàn cục để lưu lại đáp án 
double bestDist = INF;
int id1 = -1, id2 = -1;

// Hàm so sánh tăng dần theo y
bool ascendingY(Point p1, Point p2) {
    return make_pair(p1.y, p1.x) < make_pair(p2.y, p2.x);
}

// Hàm tính khoảng cách Euclid và tự động lưu lại cặp chỉ số nếu nhỏ hơn bestDist
double dist(Point p1, Point p2) {
    double d = hypot(p1.x - p2.x, p1.y - p2.y);
    if (d < bestDist) {
        bestDist = d;
        id1 = min(p1.id, p2.id);
        id2 = max(p1.id, p2.id);
    }
    return d;
}

// CÁCH 1: Vét cạn -> O(n^2)
double nearest_BruteForce(Point a[], int n) {
    double ret = INF;
    for (int i = 1; i <= n; i++) {
        for (int j = i + 1; j <= n; j++) {
            ret = min(ret, dist(a[i], a[j]));
        }
    }
    return ret;
}

// Tìm cặp điểm gần nhất trong dải giữa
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

// CÁCH 2: Chia để trị O(n log n)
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
    merge(a + 1, a + mid + 1, a + mid + 1, a + n + 1, middleArea + 1, ascendingY);
    for (int i = 1; i <= n; i++) {
        a[i] = middleArea[i];
        if (abs(middleArea[i].x - midPoint.x) < d)
            middleArea[++middleAreaSize] = middleArea[i];
    }
    return min(d, nearestMiddle(middleAreaSize, d));
}

// CÁCH 3: Chia để trị O(n log^2 n)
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

    int middleAreaSize = 0;
    for (int i = 1; i <= n; i++) {
        if (abs(a[i].x - midPoint.x) < d)
            middleArea[++middleAreaSize] = a[i];
    }
    sort(middleArea + 1, middleArea + middleAreaSize + 1, ascendingY);

    return min(d, nearestMiddle(middleAreaSize, d));
}

int main() {
    // File test.exe (dùng để random số liệu)
    // freopen("test_random_50.txt", "r", stdin);

    // Nhập dữ liệu từ bàn phím (lưu ý: phải đóng freopen lại)
    int n;
    cin >> n;


    for (int i = 1; i <= n; i++) {
        a[i].inp(i - 1); // Gán chỉ số 0-based (điểm 1 là 0, điểm 2 là 1...)
    }

    sort(a + 1, a + n + 1);

    for (int i = 1; i <= n; i++) {
        b[i] = a[i];
        c[i] = a[i];
    }

    cout << "\n--- KET QUA CAP DIEM GAN NHAT ---\n";
    cout << fixed << setprecision(6);

    // Chạy Cách 1
    bestDist = INF;
    double d1 = nearest_BruteForce(a, n);
    cout << "Vet can O(n^2):           " << id1 << " " << id2 << " " << d1 << endl;

    // Chạy Cách 2 (reset lại bestDist trước khi chạy)
    bestDist = INF;
    double d2 = nearest_Onlogn(b, n);
    cout << "Chia de tri O(n log n):   " << id1 << " " << id2 << " " << d2 << endl;

    // Chạy Cách 3 (reset lại bestDist trước khi chạy)
    bestDist = INF;
    double d3 = nearest_Onlog2n(c, n);
    cout << "Chia de tri O(n log^2 n): " << id1 << " " << id2 << " " << d3 << endl;

    return 0;
}