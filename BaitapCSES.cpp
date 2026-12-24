#include <iostream>
#include <algorithm>
#include <cmath>
#include <climits>

using namespace std;

const int MAXN = 2e5 + 5;
const long long INF = 8e18; // Max dist^2 có thể lên tới 2 * (2e9)^2 = 8e18

struct Point {
    long long x, y;
    bool operator<(const Point& other) const {
        if (x == other.x)
            return y < other.y;
        return x < other.x;
    }
} a[MAXN], temp[MAXN], middleArea[MAXN];

bool ascendingY(const Point& p1, const Point& p2) {
    if (p1.y == p2.y)
        return p1.x < p2.x;
    return p1.y < p2.y;
}

long long distSq(const Point& p1, const Point& p2) {
    long long dx = p1.x - p2.x;
    long long dy = p1.y - p2.y;
    return dx * dx + dy * dy;
}

long long nearestMiddle(int middleAreaSize, long long d) {
    long long ret = d;
    for (int i = 1; i <= middleAreaSize; i++) {
        for (int j = i + 1; j <= middleAreaSize; j++) {
            long long dy = middleArea[j].y - middleArea[i].y;
            if (dy * dy >= ret)
                break;
            ret = min(ret, distSq(middleArea[i], middleArea[j]));
        }
    }
    return ret;
}

long long nearest_Onlogn(Point a[], int n) {
    if (n <= 3) {
        sort(a + 1, a + n + 1, ascendingY);
        long long ret = INF;
        for (int i = 1; i <= n; i++)
            for (int j = i + 1; j <= n; j++)
                ret = min(ret, distSq(a[i], a[j]));
        return ret;
    }

    int mid = n / 2;
    long long midX = a[mid].x;

    long long dL = nearest_Onlogn(a, mid);
    long long dR = nearest_Onlogn(a + mid, n - mid);
    long long d = min(dL, dR);

    merge(a + 1, a + mid + 1, a + mid + 1, a + n + 1, temp + 1, ascendingY);

    int middleAreaSize = 0;
    for (int i = 1; i <= n; i++) {
        a[i] = temp[i];
        long long dx = a[i].x - midX;
        if (dx * dx < d) {
            middleArea[++middleAreaSize] = a[i];
        }
    }

    return min(d, nearestMiddle(middleAreaSize, d));
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n;
    if (!(cin >> n)) return 0;

    for (int i = 1; i <= n; i++) {
        cin >> a[i].x >> a[i].y;
    }

    sort(a + 1, a + n + 1);
    cout << nearest_Onlogn(a, n) << "\n";

    return 0;
}