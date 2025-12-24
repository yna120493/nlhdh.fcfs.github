#include <iostream>
#include <vector>
#include <iomanip>
#include <algorithm>
#include <string>

using namespace std;

struct Process {
    int pid;        // ID tiến trình
    int arrival;    // Thời điểm đến
    int burst;      // Thời gian xử lý
    int complete;   // Thời điểm hoàn thành (CT)
    int turnaround; // Thời gian vòng đời (TAT)
    int waiting;    // Thời gian chờ (WT)
};

// Sắp xếp theo Arrival Time để đúng quy tắc First Come First Served
bool compareArrival(Process a, Process b) {
    if (a.arrival == b.arrival) return a.pid < b.pid;
    return a.arrival < b.arrival;
}

int main() {
    int n;
    cout << "Nhap so luong tien trinh: ";
    cin >> n;

    vector<Process> p(n);

    // Nhập dữ liệu Arrival và Burst từ bàn phím
    for (int i = 0; i < n; i++) {
        p[i].pid = i + 1;
        cout << "Nhap Arrival Time cho P" << p[i].pid << ": ";
        cin >> p[i].arrival;
        cout << "Nhap Burst Time cho P" << p[i].pid << ": ";
        cin >> p[i].burst;
        cout << "-----------------------" << endl;
    }

    // Bước 1: Sắp xếp các tiến trình theo thời gian đến
    sort(p.begin(), p.end(), compareArrival);

    // Bước 2: Tính toán logic FCFS cho 6 thông số
    int currentTime = 0;
    float totalWT = 0;
    float totalTAT = 0;

    for (int i = 0; i < n; i++) {
        // Nếu CPU rảnh, đợi đến khi tiến trình tiếp theo tới
        if (currentTime < p[i].arrival) {
            currentTime = p[i].arrival;
        }
        // 1. Tính Complete Time: Thời điểm xong = Bắt đầu + Thời gian xử lý
        p[i].complete = currentTime + p[i].burst;
        // 2. Tính Turnaround Time: Tổng thời gian trong hệ thống = Xong - Đến
        p[i].turnaround = p[i].complete - p[i].arrival;
        // 3. Tính Waiting Time: Thời gian chờ = Tổng thời gian - Thời gian xử lý
        p[i].waiting = p[i].turnaround - p[i].burst;
        //4. Tính tổng thời gian chờchờ
        totalWT += p[i].waiting;
        // 5. Tổng thời gian hoàn hànhtt
        totalTAT += p[i].turnaround;
        // Cập nhật mốc thời gian hiện tại của hệ thống
        currentTime = p[i].complete;
    }

    // Bước 3: In bảng kết quả 6 cột
    cout <<"\nKET QUA DIEU PHOI FCFS:\n";
    cout << left << setw(8) << "PID"
         << setw(11) << "Arrival"
         << setw(9) << "Burst"
         << setw(12) << "Complete"
         << setw(15) << "Turn around"
         << setw(10) << "Waiting" << endl;
    cout << string(69, '-') << endl;

    for (int i = 0; i < n; i++) {
        // Tạo chuỗi định dạng P[1], P[2]...
        string pid_format = "P[" + to_string(p[i].pid) + "]";
        cout << left<< setw(8)<<pid_format
             << setw(12) << p[i].arrival
             << setw(11) << p[i].burst
             << setw(13) << p[i].complete
             << setw(16) << p[i].turnaround
             << setw(10) << p[i].waiting << endl;
    }
    cout << string(69, '=') << endl;

    // Bước 4: In giá trị trung bình
    cout << fixed << setprecision(2);
    cout << "\nThoi gian cho trung binh (Avg Waiting Time): " << totalWT/n ;
    cout << "\nThoi gian hoan thanh trung binh (Avg Turn around Time): " << totalTAT/n <<endl;
    return 0;
}
