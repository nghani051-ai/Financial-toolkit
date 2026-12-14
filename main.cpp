// Generic Financial Data Analysis Toolkit
// Concepts: function templates, class templates, dynamic memory, exceptions,
//           I/O formatting.
#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <stdexcept>
using namespace std;

// ---------- Exceptions ----------
class EmptySeriesException : public runtime_error {
public:
    EmptySeriesException() : runtime_error("Series is empty") {}
};
class InvalidWindowException : public invalid_argument {
public:
    explicit InvalidWindowException(int w)
        : invalid_argument("Invalid moving-average window: " + to_string(w)) {}
};

// ---------- Function templates (FinanceUtils) ----------
template <typename T>
T maxOf(const T* a, int n) {
    if (n <= 0) throw EmptySeriesException();
    T m = a[0];
    for (int i = 1; i < n; i++) if (a[i] > m) m = a[i];
    return m;
}
template <typename T>
T minOf(const T* a, int n) {
    if (n <= 0) throw EmptySeriesException();
    T m = a[0];
    for (int i = 1; i < n; i++) if (a[i] < m) m = a[i];
    return m;
}
template <typename T>
double averageOf(const T* a, int n) {
    if (n <= 0) throw EmptySeriesException();
    double sum = 0;
    for (int i = 0; i < n; i++) sum += a[i];
    return sum / n;
}
template <typename T>
vector<double> movingAverage(const T* a, int n, int window = 3) {
    if (n <= 0) throw EmptySeriesException();
    if (window <= 0 || window > n) throw InvalidWindowException(window);
    vector<double> out;
    for (int i = 0; i + window <= n; i++) {
        double s = 0;
        for (int j = i; j < i + window; j++) s += a[j];
        out.push_back(s / window);
    }
    return out;
}

// ---------- Class template ----------
template <typename T>
class Series {
    T* data;
    int size, capacity;
    void grow() {
        capacity = capacity ? capacity * 2 : 4;
        T* bigger = new T[capacity];
        for (int i = 0; i < size; i++) bigger[i] = data[i];
        delete[] data;
        data = bigger;
    }
public:
    Series() : data(nullptr), size(0), capacity(0) {}
    Series(const Series& o) : data(new T[o.capacity ? o.capacity : 1]), size(o.size), capacity(o.capacity ? o.capacity : 1) {
        for (int i = 0; i < size; i++) data[i] = o.data[i];
    }
    Series& operator=(const Series& o) {
        if (this != &o) {
            T* copy = new T[o.capacity ? o.capacity : 1];
            for (int i = 0; i < o.size; i++) copy[i] = o.data[i];
            delete[] data;
            data = copy; size = o.size; capacity = o.capacity ? o.capacity : 1;
        }
        return *this;
    }
    ~Series() { delete[] data; }

    void add(T v) { if (size == capacity) grow(); data[size++] = v; }
    int count() const { return size; }
    T getMax() const { return maxOf(data, size); }
    T getMin() const { return minOf(data, size); }
    double average() const { return averageOf(data, size); }
    vector<double> movingAvg(int window = 3) const { return movingAverage(data, size, window); }
    void print(const string& label) const {
        cout << label << ": ";
        for (int i = 0; i < size; i++) cout << data[i] << (i + 1 < size ? ", " : "");
        cout << "\n";
    }
};

// ---------- Report helper ----------
template <typename T>
void analyse(const string& title, const Series<T>& s) {
    cout << "\n--- " << title << " ---\n";
    s.print("Data");
    cout << "Max: " << s.getMax() << "  Min: " << s.getMin()
         << "  Average: " << s.average() << "\n";
    vector<double> ma = s.movingAvg(3);
    cout << "3-point moving average: ";
    for (size_t i = 0; i < ma.size(); i++) cout << ma[i] << (i + 1 < ma.size() ? ", " : "");
    cout << "\n";
}

int main() {
    cout << fixed << setprecision(2);

    Series<int> units;        // daily units sold
    for (int v : {120, 135, 128, 150, 142, 160, 155}) units.add(v);

    Series<float> price;      // closing prices
    for (float v : {101.5f, 103.2f, 99.8f, 105.4f, 107.1f, 104.6f}) price.add(v);

    Series<double> turnover;  // daily turnover
    for (double v : {1250000.75, 1380000.50, 1195000.25, 1500000.00, 1425000.90}) turnover.add(v);

    analyse("Daily units (int)", units);
    analyse("Closing price (float)", price);
    analyse("Turnover (double)", turnover);

    // Comparison table
    cout << "\n=== Comparison table ===\n";
    cout << left << setw(18) << "Data set" << right << setw(16) << "Max"
         << setw(16) << "Min" << setw(16) << "Average" << "\n";
    cout << string(66, '-') << "\n";
    cout << left << setw(18) << "Units (int)" << right << setw(16) << units.getMax()
         << setw(16) << units.getMin() << setw(16) << units.average() << "\n";
    cout << left << setw(18) << "Price (float)" << right << setw(16) << price.getMax()
         << setw(16) << price.getMin() << setw(16) << price.average() << "\n";
    cout << left << setw(18) << "Turnover (double)" << right << setw(16) << turnover.getMax()
         << setw(16) << turnover.getMin() << setw(16) << turnover.average() << "\n";

    // Exception demos
    cout << "\n=== Exception handling ===\n";
    try {
        Series<int> empty;
        empty.getMax();
    } catch (const EmptySeriesException& e) {
        cout << "Caught: " << e.what() << "\n";
    }
    try {
        units.movingAvg(0);
    } catch (const InvalidWindowException& e) {
        cout << "Caught: " << e.what() << "\n";
    }
    try {
        price.movingAvg(10);
    } catch (const InvalidWindowException& e) {
        cout << "Caught: " << e.what() << "\n";
    }
    return 0;
}
