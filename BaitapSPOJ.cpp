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
} a[MAXN], middleArea[MAXN], temp[MAXN];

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
    merge(a + 1, a + mid + 1, a + mid + 1, a + n + 1, temp + 1, ascendingY);
    for (int i = 1; i <= n; i++) {
        a[i] = temp[i];
        if (abs(temp[i].x - midPoint.x) < d)
            middleArea[++middleAreaSize] = temp[i];
    }
    return min(d, nearestMiddle(middleAreaSize, d));
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n;
    if (!(cin >> n)) return 0;

    for (int i = 1; i <= n; i++) {
        a[i].inp(i - 1); // Gán chỉ số 0-based (điểm 1 là 0, điểm 2 là 1...)
    }

    sort(a + 1, a + n + 1);

    bestDist = INF;
    double d2 = nearest_Onlogn(a, n);

    cout << fixed << setprecision(6);
    cout << id1 << " " << id2 << " " << d2 << "\n";

    return 0;
}