#include <iostream>
#include <fstream>
#include <vector>
#include <random>
#include <iomanip>
#include <string>

using namespace std;

// Hàm sinh bộ test ngẫu nhiên (phân bố đều trên mặt phẳng)
void generateRandomTest(const string& filename, int n, mt19937& rng) {
    ofstream out(filename);
    uniform_real_distribution<double> dist(-10000.0, 10000.0);

    out << n << "\n";
    out << fixed << setprecision(3);
    for (int i = 0; i < n; ++i) {
        out << dist(rng) << " " << dist(rng) << "\n";
    }
    out.close();
}

// Hàm sinh bộ test trường hợp xấu nhất (tất cả điểm nằm trên dải dọc hẹp)
void generateWorstCaseTest(const string& filename, int n, mt19937& rng) {
    ofstream out(filename);
    uniform_real_distribution<double> distX(-0.001, 0.001); // x rất sát 0
    uniform_real_distribution<double> distY(-10000.0, 10000.0);

    out << n << "\n";
    out << fixed << setprecision(3);
    for (int i = 0; i < n; ++i) {
        out << distX(rng) << " " << distY(rng) << "\n";
    }
    out.close();
}

int main() {
    // Seed cố định để dễ tái lập kết quả thực nghiệm
    mt19937 rng(42);

    // 8 mức kích thước đầu vào
    vector<int> sizes = {50, 100, 200, 400, 800, 1200, 1600, 2000};

    cout << "Dang sinh 16 file test .txt...\n";
    for (int n : sizes) {
        string randFile = "test_random_" + to_string(n) + ".txt";
        string worstFile = "test_worst_" + to_string(n) + ".txt";

        generateRandomTest(randFile, n, rng);
        generateWorstCaseTest(worstFile, n, rng);

        cout << " -> Da tao: " << randFile << " va " << worstFile << "\n";
    }
    cout << "Hoan tat!\n";

    return 0;
}