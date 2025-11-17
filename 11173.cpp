#include <iostream>
using namespace std;

class Date {
private:
    int year, month, date;
public:
    // 初始化函数
    void Init(int y, int m, int d) {
        year = y;
        month = m;
        date = d;
    }
    // 读函数
    int getYear() { return year; }
    int getMonth() { return month; }
    int getDate() { return date; }
    // 写函数
    void setYear(int y) { year = y; }
    void setMonth(int m) { month = m; }
    void setDate(int d) { date = d; }
    // 显示日期
    void display() {
        cout << year << "年" << month << "月" << date << "日";
    }
    // 计算星期几（基姆拉尔森公式）
    int calWeekday() {
        int y = year, m = month, d = date;
        // 1、2月转为上一年的13、14月
        if (m == 1 || m == 2) {
            y--;
            m += 12;
        }
        int weekday = (d + 2 * m + 3 * (m + 1) / 5 + y + y / 4 - y / 100 + y / 400 + 1) % 7;
        return weekday; // 0=周日，1=周一...6=周六
    }
};

// 测试代码
int main() {
    Date d;
    d.Init(2025, 11, 17);
    cout << "日期：";
    d.display();
    int week = d.calWeekday();
    string weekStr[] = {"星期日", "星期一", "星期二", "星期三", "星期四", "星期五", "星期六"};
    cout << " 是 " << weekStr[week] << endl;
    return 0;
}
