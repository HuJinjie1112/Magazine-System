#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <iomanip>
#include <ctime>
#include <algorithm>

using namespace std;

// 订户结构体
struct Subscriber {
    int id;           // 编号
    string name;      // 姓名
    char gender;      // 性别（M/F）
    string phone;     // 电话号码
    string company;   // 单位
    int quantity;     // 订阅数
    int year;         // 订阅年份
    int month;        // 订阅月份

    // 构造函数
    Subscriber(int i = 0, string n = "", char g = 'M', string p = "",
        string c = "", int q = 0, int y = 2024, int m = 12)
        : id(i), name(n), gender(g), phone(p), company(c),
        quantity(q), year(y), month(m) {
    }

    // 显示订户信息
    void display() const {
        cout << left << setw(6) << id
            << setw(10) << name
            << setw(6) << gender
            << setw(15) << phone
            << setw(15) << company
            << setw(8) << quantity
            << setw(4) << year << "年"
            << setw(2) << month << "月" << endl;
    }

    // 判断是否到期（与当前日期比较）
    bool isExpired() const {
        time_t now = time(0);
        tm* currentTime = localtime(&now);
        int currentYear = 1900 + currentTime->tm_year;
        int currentMonth = 1 + currentTime->tm_mon;

        // 比较年月
        if (year < currentYear) return true;
        if (year == currentYear && month < currentMonth) return true;
        return false;
    }

    // 将数据转换为字符串（用于文件存储）
    string toString() const {
        return to_string(id) + "," + name + "," + gender + "," +
            phone + "," + company + "," +
            to_string(quantity) + "," +
            to_string(year) + "," + to_string(month);
    }

    // 从字符串解析数据
    void fromString(const string& data) {
        size_t pos = 0;
        size_t nextPos;

        // 解析ID
        nextPos = data.find(',', pos);
        id = stoi(data.substr(pos, nextPos - pos));
        pos = nextPos + 1;

        // 解析姓名
        nextPos = data.find(',', pos);
        name = data.substr(pos, nextPos - pos);
        pos = nextPos + 1;

        // 解析性别
        nextPos = data.find(',', pos);
        gender = data.substr(pos, nextPos - pos)[0];
        pos = nextPos + 1;

        // 解析电话
        nextPos = data.find(',', pos);
        phone = data.substr(pos, nextPos - pos);
        pos = nextPos + 1;

        // 解析单位
        nextPos = data.find(',', pos);
        company = data.substr(pos, nextPos - pos);
        pos = nextPos + 1;

        // 解析订阅数
        nextPos = data.find(',', pos);
        quantity = stoi(data.substr(pos, nextPos - pos));
        pos = nextPos + 1;

        // 解析年份
        nextPos = data.find(',', pos);
        year = stoi(data.substr(pos, nextPos - pos));
        pos = nextPos + 1;

        // 解析月份
        month = stoi(data.substr(pos));
    }
};

// 杂志管理系统类
class MagazineManager {
private:
    vector<Subscriber> subscribers;  // 存储订户
    const string filename = "subscribers.dat";  // 数据文件名
    int nextId = 1;  // 下一个可用的ID

public:
    // 构造函数：从文件加载数据
    MagazineManager() {
        loadFromFile();
        if (!subscribers.empty()) {
            // 找到最大的ID
            int maxId = 0;
            for (const auto& sub : subscribers) {
                if (sub.id > maxId) maxId = sub.id;
            }
            nextId = maxId + 1;
        }
    }

    // 显示菜单
    void showMenu() {
        cout << "\n===== 杂志订阅管理系统 =====\n";
        cout << "1. 增加新订户\n";
        cout << "2. 查询订户信息\n";
        cout << "3. 显示所有订户\n";
        cout << "4. 编辑订户信息\n";
        cout << "5. 删除到期订户\n";
        cout << "6. 统计功能\n";
        cout << "7. 保存数据到文件\n";
        cout << "8. 从文件读取数据\n";
        cout << "9. 生成统计报表\n";
        cout << "0. 退出系统\n";
        cout << "=============================\n";
        cout << "请选择操作: ";
    }

    // 增加新订户
    void addSubscriber() {
        cout << "\n--- 增加新订户 ---\n";

        Subscriber sub;
        sub.id = nextId++;

        cout << "姓名: ";
        cin >> sub.name;

        cout << "性别(M/F): ";
        cin >> sub.gender;
        sub.gender = toupper(sub.gender);

        cout << "电话号码: ";
        cin >> sub.phone;

        cout << "单位: ";
        cin.ignore();
        getline(cin, sub.company);

        cout << "订阅数: ";
        cin >> sub.quantity;

        cout << "订阅年份(如2024): ";
        cin >> sub.year;

        cout << "订阅月份(1-12): ";
        cin >> sub.month;

        // 验证月份
        if (sub.month < 1 || sub.month > 12) {
            cout << "月份输入错误，设为12月\n";
            sub.month = 12;
        }

        subscribers.push_back(sub);
        cout << "订户添加成功！ID为: " << sub.id << endl;
    }

    // 查询功能
    void searchSubscriber() {
        cout << "\n--- 查询订户信息 ---\n";
        cout << "1. 按姓名查询\n";
        cout << "2. 按性别查询\n";
        cout << "3. 按单位查询\n";
        cout << "请选择查询方式: ";

        int choice;
        cin >> choice;

        switch (choice) {
        case 1: searchByName(); break;
        case 2: searchByGender(); break;
        case 3: searchByCompany(); break;
        default: cout << "无效选择！\n";
        }
    }

    // 按姓名查询
    void searchByName() {
        string name;
        cout << "请输入姓名: ";
        cin >> name;

        bool found = false;
        cout << "\n查询结果:\n";
        printHeader();

        for (const auto& sub : subscribers) {
            if (sub.name == name) {
                sub.display();
                found = true;
            }
        }

        if (!found) {
            cout << "未找到姓名为 \"" << name << "\" 的订户！\n";
        }
    }

    // 按性别查询
    void searchByGender() {
        char gender;
        cout << "请输入性别(M/F): ";
        cin >> gender;
        gender = toupper(gender);

        if (gender != 'M' && gender != 'F') {
            cout << "性别输入错误！\n";
            return;
        }

        bool found = false;
        cout << "\n查询结果:\n";
        printHeader();

        for (const auto& sub : subscribers) {
            if (sub.gender == gender) {
                sub.display();
                found = true;
            }
        }

        if (!found) {
            cout << "未找到性别为 \"" << gender << "\" 的订户！\n";
        }
    }

    // 按单位查询
    void searchByCompany() {
        string company;
        cout << "请输入单位: ";
        cin.ignore();
        getline(cin, company);

        bool found = false;
        cout << "\n查询结果:\n";
        printHeader();

        for (const auto& sub : subscribers) {
            if (sub.company == company) {
                sub.display();
                found = true;
            }
        }

        if (!found) {
            cout << "未找到单位为 \"" << company << "\" 的订户！\n";
        }
    }

    // 显示所有订户
    void displayAll() {
        if (subscribers.empty()) {
            cout << "\n系统中暂无订户记录！\n";
            return;
        }

        cout << "\n--- 所有订户信息 ---\n";
        printHeader();

        for (const auto& sub : subscribers) {
            sub.display();
        }

        cout << "共 " << subscribers.size() << " 条记录\n";
    }

    // 编辑订户信息
    void editSubscriber() {
        int id;
        cout << "\n--- 编辑订户信息 ---\n";
        cout << "请输入要编辑的订户ID: ";
        cin >> id;

        for (auto& sub : subscribers) {
            if (sub.id == id) {
                cout << "找到订户，当前信息:\n";
                printHeader();
                sub.display();

                cout << "\n请输入新信息（直接回车保留原值）:\n";

                string input;
                cin.ignore();

                cout << "姓名(" << sub.name << "): ";
                getline(cin, input);
                if (!input.empty()) sub.name = input;

                cout << "性别(" << sub.gender << "): ";
                getline(cin, input);
                if (!input.empty()) sub.gender = toupper(input[0]);

                cout << "电话(" << sub.phone << "): ";
                getline(cin, input);
                if (!input.empty()) sub.phone = input;

                cout << "单位(" << sub.company << "): ";
                getline(cin, input);
                if (!input.empty()) sub.company = input;

                cout << "订阅数(" << sub.quantity << "): ";
                getline(cin, input);
                if (!input.empty()) sub.quantity = stoi(input);

                cout << "订阅年份(" << sub.year << "): ";
                getline(cin, input);
                if (!input.empty()) sub.year = stoi(input);

                cout << "订阅月份(" << sub.month << "): ";
                getline(cin, input);
                if (!input.empty()) {
                    int m = stoi(input);
                    if (m >= 1 && m <= 12) sub.month = m;
                }

                cout << "订户信息更新成功！\n";
                return;
            }
        }

        cout << "未找到ID为 " << id << " 的订户！\n";
    }

    // 删除到期订户
    void deleteExpired() {
        cout << "\n--- 删除到期订户 ---\n";

        vector<Subscriber> expired;
        for (const auto& sub : subscribers) {
            if (sub.isExpired()) {
                expired.push_back(sub);
            }
        }

        if (expired.empty()) {
            cout << "没有到期订户！\n";
            return;
        }

        cout << "找到 " << expired.size() << " 个到期订户:\n";
        printHeader();
        for (const auto& sub : expired) {
            sub.display();
        }

        cout << "\n确定要删除这些订户吗？(y/n): ";
        char confirm;
        cin >> confirm;

        if (confirm == 'y' || confirm == 'Y') {
            // 删除到期订户
            subscribers.erase(
                remove_if(subscribers.begin(), subscribers.end(),
                    [](const Subscriber& sub) { return sub.isExpired(); }),
                subscribers.end()
            );
            cout << "已删除 " << expired.size() << " 个到期订户！\n";
        }
        else {
            cout << "已取消删除操作！\n";
        }
    }

    // 统计功能
    void statistics() {
        cout << "\n--- 统计功能 ---\n";
        cout << "1. 按性别统计\n";
        cout << "2. 按订阅数统计\n";
        cout << "3. 按订阅期限统计\n";
        cout << "请选择统计方式: ";

        int choice;
        cin >> choice;

        switch (choice) {
        case 1: countByGender(); break;
        case 2: countByQuantity(); break;
        case 3: countByExpiry(); break;
        default: cout << "无效选择！\n";
        }
    }

    // 按性别统计
    void countByGender() {
        int maleCount = 0, femaleCount = 0;

        for (const auto& sub : subscribers) {
            if (sub.gender == 'M') maleCount++;
            else if (sub.gender == 'F') femaleCount++;
        }

        cout << "\n性别统计结果:\n";
        cout << "男性订户: " << maleCount << " 人\n";
        cout << "女性订户: " << femaleCount << " 人\n";
        cout << "总订户数: " << subscribers.size() << " 人\n";

        if (subscribers.size() > 0) {
            cout << fixed << setprecision(1);
            cout << "男性比例: " << (maleCount * 100.0 / subscribers.size()) << "%\n";
            cout << "女性比例: " << (femaleCount * 100.0 / subscribers.size()) << "%\n";
        }
    }

    // 按订阅数统计
    void countByQuantity() {
        int totalQuantity = 0;
        int maxQuantity = 0, minQuantity = INT_MAX;

        if (subscribers.empty()) {
            cout << "暂无订户记录！\n";
            return;
        }

        for (const auto& sub : subscribers) {
            totalQuantity += sub.quantity;
            if (sub.quantity > maxQuantity) maxQuantity = sub.quantity;
            if (sub.quantity < minQuantity) minQuantity = sub.quantity;
        }

        cout << "\n订阅数统计结果:\n";
        cout << "总订阅数: " << totalQuantity << " 本\n";
        cout << "平均订阅数: " << (totalQuantity * 1.0 / subscribers.size()) << " 本/人\n";
        cout << "最大订阅数: " << maxQuantity << " 本\n";
        cout << "最小订阅数: " << minQuantity << " 本\n";
    }

    // 按订阅期限统计
    void countByExpiry() {
        int expiredCount = 0;
        int currentMonth = 0, nextMonth = 0;

        time_t now = time(0);
        tm* currentTime = localtime(&now);
        int currentYear = 1900 + currentTime->tm_year;
        int currentMonthNum = 1 + currentTime->tm_mon;

        for (const auto& sub : subscribers) {
            if (sub.isExpired()) {
                expiredCount++;
            }
            else if (sub.year == currentYear && sub.month == currentMonthNum) {
                currentMonth++;
            }
            else if (sub.year == currentYear && sub.month == currentMonthNum + 1) {
                nextMonth++;
            }
            else if (sub.year == currentYear + 1 && currentMonthNum == 12 && sub.month == 1) {
                nextMonth++;
            }
        }

        cout << "\n订阅期限统计结果:\n";
        cout << "已到期订户: " << expiredCount << " 人\n";
        cout << "本月到期: " << currentMonth << " 人\n";
        cout << "下月到期: " << nextMonth << " 人\n";
        cout << "长期有效: " << (subscribers.size() - expiredCount - currentMonth - nextMonth) << " 人\n";
    }

    // 生成统计报表
    void generateReport() {
        cout << "\n--- 杂志订阅统计报表 ---\n";
        cout << "生成时间: " << getCurrentTime() << endl;
        cout << "========================================\n";
        cout << "| 姓名   | 订阅数 | 单价 | 金额 |\n";
        cout << "========================================\n";

        const double unitPrice = 5.5;  // 假设每本5.5元
        double totalAmount = 0;
        int totalQuantity = 0;

        for (const auto& sub : subscribers) {
            if (!sub.isExpired()) {  // 只统计未到期的
                double amount = sub.quantity * unitPrice;
                cout << "| " << left << setw(7) << sub.name
                    << "| " << setw(7) << sub.quantity
                    << "| " << setw(6) << unitPrice
                    << "| " << setw(6) << fixed << setprecision(1) << amount << " |\n";
                totalQuantity += sub.quantity;
                totalAmount += amount;
            }
        }

        cout << "========================================\n";
        cout << "| 合计   | " << setw(7) << totalQuantity
            << "| " << setw(6) << unitPrice
            << "| " << setw(6) << totalAmount << " |\n";
        cout << "========================================\n";
    }

    // 保存数据到文件
    void saveToFile() {
        ofstream outFile(filename);

        if (!outFile) {
            cout << "无法打开文件进行保存！\n";
            return;
        }

        for (const auto& sub : subscribers) {
            outFile << sub.toString() << endl;
        }

        outFile.close();
        cout << "数据已保存到文件 " << filename << "，共 " << subscribers.size() << " 条记录\n";
    }

    // 从文件读取数据
    void loadFromFile() {
        ifstream inFile(filename);

        if (!inFile) {
            cout << "数据文件不存在，将创建新文件\n";
            return;
        }

        subscribers.clear();
        string line;

        while (getline(inFile, line)) {
            if (!line.empty()) {
                Subscriber sub;
                sub.fromString(line);
                subscribers.push_back(sub);
            }
        }

        inFile.close();
        cout << "从文件加载了 " << subscribers.size() << " 条记录\n";
    }

    // 运行系统
    void run() {
        int choice;

        do {
            showMenu();
            cin >> choice;

            switch (choice) {
            case 1: addSubscriber(); break;
            case 2: searchSubscriber(); break;
            case 3: displayAll(); break;
            case 4: editSubscriber(); break;
            case 5: deleteExpired(); break;
            case 6: statistics(); break;
            case 7: saveToFile(); break;
            case 8: loadFromFile(); break;
            case 9: generateReport(); break;
            case 0:
                cout << "感谢使用，再见！\n";
                saveToFile();  // 退出前自动保存
                break;
            default:
                cout << "无效选择，请重新输入！\n";
            }

            cout << endl;

        } while (choice != 0);
    }

private:
    // 打印表头
    void printHeader() const {
        cout << left << setw(6) << "ID"
            << setw(10) << "姓名"
            << setw(6) << "性别"
            << setw(15) << "电话"
            << setw(15) << "单位"
            << setw(8) << "订阅数"
            << setw(10) << "订阅期限" << endl;
        cout << string(70, '-') << endl;
    }

    // 获取当前时间字符串
    string getCurrentTime() {
        time_t now = time(0);
        char buffer[80];
        strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", localtime(&now));
        return string(buffer);
    }
};

// 主函数
int main() {
    // 设置控制台编码为UTF-8，确保中文正常显示（Windows）
#ifdef _WIN32
    system("chcp 65001 > nul");
#endif

    cout << "欢迎使用杂志订阅管理系统！\n";
    cout << "开发者：胡进杰 - 东北大学秦皇岛分校\n";
    cout << "系统初始化中...\n";

    MagazineManager manager;
    manager.run();

    return 0;
}