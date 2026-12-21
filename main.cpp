#include <iostream>
#include <algorithm>
#include <cmath>
#include <iomanip>
#include <climits>
#include <utility>

using namespace std;

const  int MAXN= 1e5+5;
const long long INF=LLONG_MAX;


struct Point{
double x,y;

void inp(){
    cin >> x >> y;
}
bool operator<(Point other) {
        if (x == other.x)
            return (y < other.y);
        return (x < other.x);
    }
} a[MAXN], middleArea[MAXN];

bool ascendingY(Point p1, Point p2) {
    return make_pair(p1.y, p1.x) < make_pair(p2.y, p2.x);
}

double dist(Point p1, Point p2) {
    return hypot(1.0 * p1.x - p2.x, 1.0 * p1.y - p2.y);
}

//Tìm cặp điểm gần nhất trong các điểm thuộc middleAreaa
double nearestMiddle(int middleAreaSize, double d) {
    double ret = INT_MAX;
    for (int i = 1; i <= middleAreaSize; i++)
        for (int j = i + 1; j <= middleAreaSize; j++) {
            if (middleArea[j].y - middleArea[i].y >= d)
                break;
            ret = min(ret, dist(middleArea[i], middleArea[j]));
        }
    return ret;
}

//Tìm cặp điểm gần nhất trong các điểm thuộc mảng a độ dài n
double nearest(Point a[], int n) {
    if (n <= 3) {
        sort(a + 1, a + n + 1, ascendingY);
        double ret = INF;
        for (int i = 1; i <= n; i++)
            for (int j = i + 1; j <= n; j++)
                ret = min(ret, dist(a[i], a[j]));
        return ret;
    }

    int mid = n / 2;
    auto midPoint = a[mid];
    double dL = nearest(a, mid);
    double dR = nearest(a + mid, n - mid);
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






int main(){
    int n;
    cin >> n;
    for (int i = 1; i <= n; i++)
        a[i].inp();
    sort(a + 1, a + n + 1);
    cout << fixed << setprecision(3) << nearest(a, n);

    return 0;
}