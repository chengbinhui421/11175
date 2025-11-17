#include <iostream>
#include <cmath>
// 新增：引入max函数的标准库头文件（避免调用歧义）
#include <algorithm>
using namespace std;

class Triangle {
private:
    double a, b, c;
public:
    // 初始化函数
    void Init(double sideA, double sideB, double sideC) {
        a = sideA;
        b = sideB;
        c = sideC;
    }
    // 读函数
    double getSideA() { return a; }
    double getSideB() { return b; }
    double getSideC() { return c; }
    // 写函数
    void setSideA(double sideA) { a = sideA; }
    void setSideB(double sideB) { b = sideB; }
    void setSideC(double sideC) { c = sideC; }
    // 判断能否构成三角形
    bool isTriangle() {
        return (a + b > c) && (a + c > b) && (b + c > a);
    }
    // 计算周长
    double perimeter() {
        return isTriangle() ? (a + b + c) : 0;
    }
    // 计算面积（海伦公式）{insert\_element\_0\_}
    double area() {
        if (!isTriangle()) return 0;
        double p = perimeter() / 2;
        return sqrt(p * (p - a) * (p - b) * (p - c));
    }
    // 判断三角形类型（直角/锐角/钝角）{insert\_element\_1\_}
    int typeTriangle() {
        if (!isTriangle()) return 0;
        // 找出最长边：调用std::max明确指定标准库函数（避免歧义）
        double maxSide = std::max(std::max(a, b), c);
        double x, y;
        if (maxSide == a) { x = b; y = c; }
        else if (maxSide == b) { x = a; y = c; }
        else { x = a; y = b; }
        // 平方比较判断类型
        double x2y2 = x * x + y * y;
        double max2 = maxSide * maxSide;
        if (fabs(x2y2 - max2) < 1e-6) return 1; // 直角（避免浮点误差）
        else if (x2y2 > max2) return 2; // 锐角
        else return 3; // 钝角
    }
};

// 测试代码
int main() {
    Triangle t;
    t.Init(3, 4, 5);
    if (t.isTriangle()) {
        cout << "三角形边长：" << t.getSideA() << "," << t.getSideB() << "," << t.getSideC() << endl;
        cout << "周长：" << t.perimeter() << endl;
        cout << "面积：" << t.area() << endl;
        int type = t.typeTriangle();
        // 修复：字符串数组初始化需用大括号包裹，且第一个元素补空字符串（对应return 0）
        string typeStr[] = { "", "直角三角形", "锐角三角形", "钝角三角形" };
        cout << "类型：" << typeStr[type] << endl;
    } else {
        cout << "不能构成三角形" << endl;
    }
    return 0;
}
