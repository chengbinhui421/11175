#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

// 一卡通类（存储单个用户信息）
class Card {
private:
    string cardId;   // 账户ID
    string userName; // 用户名
    double balance;  // 余额
public:
    // 初始化账户信息
    void Init(string id, string name, double bal) {
        cardId = id;
        userName = name;
        balance = bal;
    }
    // 读函数（获取私有成员）
    string getCardId() { return cardId; }
    string getUserName() { return userName; }
    double getBalance() { return balance; }
    // 充值功能（仅正数有效）
    void recharge(double money) {
        if (money > 0) balance += money;
    }
    // 消费功能（余额充足且金额为正数时成功）
    bool consume(double money) {
        if (money > 0 && balance >= money) {
            balance -= money;
            return true;
        }
        return false;
    }
    // 显示单个账户详情
    void display() {
        cout << "账户ID：" << cardId 
             << "  用户名：" << userName 
             << "  余额：" << fixed << setprecision(2) << balance << "元" << endl;
    }
};

// 系统管理类（动态数组管理多个Card对象）
class CardSystem {
private:
    Card* users;     // 动态数组：存储所有用户
    int userCount;   // 用户总数（数组长度）
public:
    // 构造函数：初始化动态数组
    CardSystem(int count) {
        userCount = count;
        users = new Card[count]; // 分配count个Card对象的内存
    }
    // 析构函数：自动释放动态内存（修复原代码内存泄漏隐患）
    ~CardSystem() {
        if (users != NULL) {  // 第56行修改
    delete[] users;
    users = NULL;    // 第58行修改
    userCount = 0;
}
        }
    // 添加用户到指定索引（避免数组越界）
    void addUser(int index, string id, string name, double bal) {
        if (index >= 0 && index < userCount) {
            users[index].Init(id, name, bal);
        } else {
            cout << "添加失败：索引超出用户数量范围！" << endl;
        }
    }
    // 根据账户ID查找用户索引（未找到返回-1）
    int findUser(string id) {
        for (int i = 0; i < userCount; i++) {
            if (users[i].getCardId() == id) return i;
        }
        return -1;
    }
    // 充值接口（调用Card类的recharge）
    void recharge(string id, double money) {
        int idx = findUser(id);
        if (idx != -1) {
            if (money <= 0) {
                cout << "充值失败：金额必须为正数！" << endl;
                return;
            }
            users[idx].recharge(money);
            cout << "充值成功！当前余额：" << fixed << setprecision(2) << users[idx].getBalance() << "元" << endl;
        } else {
            cout << "充值失败：未找到账户ID为【" << id << "】的用户！" << endl;
        }
    }
    // 消费接口（调用Card类的consume）
    void consume(string id, double money) {
        int idx = findUser(id);
        if (idx != -1) {
            if (money <= 0) {
                cout << "消费失败：金额必须为正数！" << endl;
                return;
            }
            if (users[idx].consume(money)) {
                cout << "消费成功！当前余额：" << fixed << setprecision(2) << users[idx].getBalance() << "元" << endl;
            } else {
                cout << "消费失败：余额不足（当前余额：" << fixed << setprecision(2) << users[idx].getBalance() << "元）！" << endl;
            }
        } else {
            cout << "消费失败：未找到账户ID为【" << id << "】的用户！" << endl;
        }
    }
    // 单个用户查询
    void queryUser(string id) {
        int idx = findUser(id);
        if (idx != -1) {
            cout << "\n查询结果：" << endl;
            users[idx].display();
        } else {
            cout << "查询失败：未找到账户ID为【" << id << "】的用户！" << endl;
        }
    }
    // 所有用户报表输出
    void printReport() {
        cout << "\n===== 校园一卡通账户报表 =====" << endl;
        bool hasUser = false;
        for (int i = 0; i < userCount; i++) {
            // 过滤未初始化的空账户（避免显示空ID）
            if (!users[i].getCardId().empty()) {
                users[i].display();
                hasUser = true;
            }
        }
        if (!hasUser) {
            cout << "当前系统暂无已初始化的用户！" << endl;
        }
        cout << "==============================" << endl;
    }
    // 移除原destroyCards函数（由析构函数自动管理内存，避免重复释放）
};

// 主函数：系统入口（菜单交互）
int main() {
    // 修复：将对象名"system"改为"cardSystem"，避免与标准库冲突
    CardSystem cardSystem(5); // 初始化系统：支持最多5个用户

    // 初始化3个测试用户（索引0、1、2）
    cardSystem.addUser(0, "11150", "张三", 100.0);
    cardSystem.addUser(1, "11151", "李四", 200.0);
    cardSystem.addUser(2, "11152", "王五", 150.5);

    int choice;          // 菜单选择
    string inputId;      // 输入的账户ID
    double inputMoney;   // 输入的金额（充值/消费）

    // 循环菜单（直到选择退出）
    while (true) {
        cout << "\n===== 校园一卡通消费管理系统 =====" << endl;
        cout << "1. 账户充值  2. 账户消费  3. 单个查询  4. 报表输出  5. 退出系统" << endl;
        cout << "==================================" << endl;
        cout << "请输入功能编号（1-5）：";
        // 处理输入非数字的情况（避免死循环）
        if (!(cin >> choice)) {
            cin.clear(); // 清除输入错误标记
            cin.ignore(1000, '\n'); // 忽略缓冲区残留字符
            cout << "输入错误！请输入1-5之间的数字。" << endl;
            continue;
        }

        // 功能分支
        switch (choice) {
            case 1: // 充值
                cout << "请输入账户ID：";
                cin >> inputId;
                cout << "请输入充值金额（元）：";
                if (!(cin >> inputMoney)) {
                    cin.clear();
                    cin.ignore(1000, '\n');
                    cout << "金额输入错误！请输入数字。" << endl;
                    break;
                }
                cardSystem.recharge(inputId, inputMoney);
                break;

            case 2: // 消费
                cout << "请输入账户ID：";
                cin >> inputId;
                cout << "请输入消费金额（元）：";
                if (!(cin >> inputMoney)) {
                    cin.clear();
                    cin.ignore(1000, '\n');
                    cout << "金额输入错误！请输入数字。" << endl;
                    break;
                }
                cardSystem.consume(inputId, inputMoney);
                break;

            case 3: // 单个查询
                cout << "请输入账户ID：";
                cin >> inputId;
                cardSystem.queryUser(inputId);
                break;

            case 4: // 报表输出
                cardSystem.printReport();
                break;

            case 5: // 退出系统
                cout << "\n系统正在退出...感谢使用！" << endl;
                return 0; // 主函数返回，析构函数自动释放内存

            default: // 无效编号
                cout << "输入错误！请输入1-5之间的数字。" << endl;
                break;
        
    }}}

