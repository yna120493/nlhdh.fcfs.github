#include <iostream>
#include <iomanip>
#include <algorithm>
#include <vector>

using namespace std;

struct Process {
    int id;             // Mã tiến trình (PID)
    int arrivalTime;    // Thời điểm đến
    int burstTime;      // Thời gian xử lý
    int completionTime; // Thời điểm hoàn thành (CT)
    int turnAroundTime; // Thời gian vòng đời (TAT)
    int waitingTime;    // Thời gian chờ (WT)
    bool isCompleted;   // Trạng thái đã xong chưa
};

int main() {
    int n;
    float avgWait = 0, avgTT = 0;

    cout << "Nhap so luong tien trinh: "; cin >> n;
    vector<Process> p(n);

    // Nhập dữ liệu Arrival và Burst từ bàn phím
    for (int i = 0; i < n; i++) {
        p[i].id = i + 1;
        cout << "Nhap arrival time cho tien trinh cua P[" << p[i].id << "]: ";
        cin >> p[i].arrivalTime ;
        cout << "Nhap burst time cho tien trinh cua P[" << p[i].id << "]: ";
        cin >> p[i].burstTime;
        cout << "-----------------------" << endl;
        p[i].isCompleted = false; // Ban đầu tất cả chưa hoàn thành
    }

    int completed = 0;   // Số tiến trình đã xong
    int currentTime = 0; // Đồng hồ hệ thống

    while (completed != n) {
        int idx = -1;
        int minBurst = 1e9; // Khởi tạo giá trị cực đại để tìm min

        // BƯỚC 1: Tìm tiến trình đã đến và có Burst Time ngắn nhất
        for (int i = 0; i < n; i++) {
            if (p[i].arrivalTime <= currentTime && !p[i].isCompleted) {
                if (p[i].burstTime < minBurst) {
                    minBurst = p[i].burstTime;
                    idx = i; // Lưu lại chỉ số tiến trình ngắn nhất
                }
                // Nếu Burst Time bằng nhau, ưu tiên tiến trình đến trước (FCFS)
                else if (p[i].burstTime == minBurst) {
                    if (p[i].arrivalTime < p[idx].arrivalTime) {
                        idx = i;
                    }
                }
            }
        }

        // BƯỚC 2: Thực thi tiến trình
        if (idx != -1) {
            // Tính toán các mốc thời gian
            // 1. Tính Complete Time: Thời điểm xong = Bắt đầu + Thời gian xử lý
            p[idx].completionTime = currentTime + p[idx].burstTime;
             // 2. Tính Turnaround Time: Tổng thời gian trong hệ thống = Xong - Đến
            p[idx].turnAroundTime = p[idx].completionTime - p[idx].arrivalTime;
            // 3. Tính Waiting Time: Thời gian chờ = Tổng thời gian - Thời gian xử lý
            p[idx].waitingTime = p[idx].turnAroundTime - p[idx].burstTime;

            // Cập nhật trạng thái
            currentTime = p[idx].completionTime; // Nhảy đồng hồ đến lúc xong
            p[idx].isCompleted = true;
            completed++;
        } else {
            // Nếu không có tiến trình nào đến tại thời điểm này, tăng đồng hồ
            currentTime++;
        }
    }

    // BƯỚC 3: In kết quả ra bảng
    cout << "\n" << left << setw(8) << "PID"
         << setw(12) << "Arrival"
         << setw(10) << "Burst"
         << setw(15) << "Completion"
         << setw(10) << "Wait"
         << "TurnAround" << endl;

    for (int i = 0; i < n; i++) {
        //4. Tính tổng thời gian chờ
        avgWait += p[i].waitingTime;
         // 5. Tổng thời gian hoàn hành
        avgTT += p[i].turnAroundTime;
        string pid_format = "P[" + to_string(p[i].id) + "]";
        cout << left<< setw(8)<<pid_format
             << setw(12) << p[i].arrivalTime
             << setw(10) << p[i].burstTime
             << setw(15) << p[i].completionTime
             << setw(10) << p[i].waitingTime
             << p[i].turnAroundTime << endl;
    }
    cout << string(69, '-') << endl;
    cout << fixed << setprecision(2);
    cout << "\nThoi gian cho trung binh (Avg Waiting Time): " << avgWait / n;
    cout << "\nThoi gian hoan thanh trung binh (Avg Turn Arround time): " << avgTT / n << endl;

    return 0;
}
