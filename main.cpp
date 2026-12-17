// 自习室计费单 —— 第六章扩展任务
// 编译: g++ -std=c++17 main.cpp -o study_room
#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <memory>

// ============ 时间类（第四章原有） ============
class Time {
private:
    int hour_;
    int minute_;
public:
    Time(int h = 0, int m = 0) : hour_(h), minute_(m) {}

    int hour() const { return hour_; }
    int minute() const { return minute_; }
    int minutesSinceMidnight() const { return hour_ * 60 + minute_; }

    std::string toString() const {
        std::string h = (hour_ < 10 ? "0" : "") + std::to_string(hour_);
        std::string m = (minute_ < 10 ? "0" : "") + std::to_string(minute_);
        return h + ":" + m;
    }
};

// ============ 座位类型 ============
enum class SeatType { Standard, Quiet };

// ============ 自习记录类 ============
class StudySession {
private:
    int id_;
    std::string name_;          // 新增：姓名，允许含空格
    SeatType seatType_;
    Time startTime_;
    Time endTime_;
    bool finished_;

public:
    // 构造函数：编号、座位类型、开始时间、姓名
    StudySession(int id, SeatType type, Time startTime, const std::string& name)
        : id_(id), name_(name), seatType_(type),
          startTime_(startTime), endTime_(), finished_(false) {}

    int getId() const { return id_; }
    std::string getName() const { return name_; }
    void setName(const std::string& name) { name_ = name; }

    SeatType getSeatType() const { return seatType_; }
    std::string getSeatTypeName() const {
        return seatType_ == SeatType::Standard ? "标准座" : "安静座";
    }
    Time getStartTime() const { return startTime_; }
    Time getEndTime() const { return endTime_; }
    bool isFinished() const { return finished_; }

    // 每30分钟单价
    static int pricePerHalfHour(SeatType t) {
        return t == SeatType::Standard ? 2 : 3;
    }

    // 使用时长（分钟），未结束返回 0
    int durationMinutes() const {
        if (!finished_) return 0;
        return endTime_.minutesSinceMidnight() - startTime_.minutesSinceMidnight();
    }

    // 费用：不足30分钟按一个时段计
    int feeYuan() const {
        if (!finished_) return 0;
        int d = durationMinutes();
        if (d <= 0) return 0;
        int segments = (d + 29) / 30;   // 向上取整
        return segments * pricePerHalfHour(seatType_);
    }

    // 结束并结算：成功返回 true
    bool finish(const Time& endTime) {
        if (finished_) return false;                                   // 重复结算
        if (endTime.minutesSinceMidnight() <= startTime_.minutesSinceMidnight())
            return false;                                              // 结束时间不晚于开始
        endTime_ = endTime;
        finished_ = true;
        return true;
    }

    void show() const {
        std::cout << "编号: " << id_
                  << " | 姓名: " << name_
                  << " | 座位: " << getSeatTypeName()
                  << " | 开始: " << startTime_.toString();
        if (finished_) {
            std::cout << " | 结束: " << endTime_.toString()
                      << " | 时长: " << durationMinutes() << " 分钟"
                      << " | 费用: " << feeYuan() << " 元";
        } else {
            std::cout << " | 结束: --  | 状态: 使用中 | 费用: 0 元";
        }
        std::cout << std::endl;
    }
};

// ============ 三个工具函数 ============

// 按编号查找，找到返回对象地址，找不到返回 nullptr
StudySession* findById(StudySession* a, int n, int id) {
    if (a == nullptr || n <= 0) return nullptr;
    for (int i = 0; i < n; ++i) {
        if (a[i].getId() == id) return &a[i];
    }
    return nullptr;
}

// 统计已结束记录条数（只读）
int countFinished(const StudySession* a, int n) {
    if (a == nullptr || n <= 0) return 0;
    int cnt = 0;
    for (int i = 0; i < n; ++i) {
        if (a[i].isFinished()) ++cnt;
    }
    return cnt;
}

// 统计总费用（只读）
int totalFee(const StudySession* a, int n) {
    if (a == nullptr || n <= 0) return 0;
    int sum = 0;
    for (int i = 0; i < n; ++i) {
        sum += a[i].feeYuan();
    }
    return sum;
}

// 批量输出
void showAll(const StudySession* a, int n) {
    for (int i = 0; i < n; ++i) a[i].show();
}

// ============ 拓展 B：二维数组模拟座位图 ============
void showSeatMap() {
    int seats[2][3] = { {1, 1, 0},
                        {0, 1, 1} };   // 0 空闲 1 占用
    int freeCount = 0;
    std::cout << "\n[座位图] 第0行=标准座区, 第1行=安静座区" << std::endl;
    for (int r = 0; r < 2; ++r) {
        for (int c = 0; c < 3; ++c) {
            std::cout << (seats[r][c] == 0 ? "[空闲]" : "[占用]");
            if (seats[r][c] == 0) ++freeCount;
        }
        std::cout << std::endl;
    }
    std::cout << "空闲座位数: " << freeCount << std::endl;
}

// ============ 拓展 C：浅拷贝 vs 深拷贝 / unique_ptr ============
void demoCopy() {
    std::cout << "\n[C-1] 浅拷贝：两个指针指向同一块内存" << std::endl;
    StudySession* p = new StudySession(901, SeatType::Standard, Time(14, 0), "浅拷贝对象");
    StudySession* shallow = p;              // 浅拷贝：只复制地址
    std::cout << "p=" << p << ", shallow=" << shallow
              << " (地址相同，delete 一次即失效)" << std::endl;

    std::cout << "[C-2] 深拷贝：对象成员内容各自独立" << std::endl;
    StudySession deep = *p;                 // 深拷贝：复制内容
    deep.setName("深拷贝对象");
    std::cout << "原对象姓名: " << p->getName()
              << " | 副本姓名: " << deep.getName() << std::endl;
    delete p;

    std::cout << "[C-3] unique_ptr 自动释放" << std::endl;
    {
        std::unique_ptr<StudySession> up =
            std::make_unique<StudySession>(902, SeatType::Quiet, Time(15, 0), "智能指针对象");
        std::cout << "作用域内: " << up->getName() << std::endl;
    }   // 离开作用域自动 delete
    std::cout << "作用域外已自动释放" << std::endl;
}

// ============ 拓展 A：vector 版本 ============
void demoVector() {
    std::cout << "\n[A] vector<StudySession> 版本" << std::endl;
    std::vector<StudySession> v;
    v.emplace_back(101, SeatType::Standard, Time(8, 10), "张同学");
    v.emplace_back(202, SeatType::Quiet,    Time(9, 0),  "李同学");
    v.emplace_back(303, SeatType::Standard, Time(10, 0), "Chen Ming");

    v[0].finish(Time(9, 5));
    v[1].finish(Time(10, 31));
    // 新增第 4 条
    v.emplace_back(404, SeatType::Quiet, Time(11, 0), "Wang Xiao Ming");

    int fin = 0, money = 0;
    for (const auto& s : v) { if (s.isFinished()) ++fin; money += s.feeYuan(); }
    for (const auto& s : v) s.show();
    std::cout << "记录总数: " << v.size() << " | 已结束: " << fin
              << " | 总费用: " << money << " 元" << std::endl;
}

int main() {
    std::cout << "===== 自习室计费单（第六章扩展任务）=====\n" << std::endl;

    // ---- 测试 1：计时转换 ----
    Time t1(8, 10), t2(9, 5);
    std::cout << "[测试1] 时间转换: " << t1.toString() << "=" << t1.minutesSinceMidnight()
              << "分, " << t2.toString() << "=" << t2.minutesSinceMidnight() << "分" << std::endl;

    // ---- 核心：对象数组，至少 3 条记录 ----
    StudySession sessions[3] = {
        StudySession(101, SeatType::Standard, Time(8, 10), "张同学"),
        StudySession(202, SeatType::Quiet,    Time(9, 0),  "李同学"),
        StudySession(303, SeatType::Standard, Time(10, 0), "Chen Ming")   // 姓名含空格
    };

    std::cout << "\n[测试2] 未结束记录时长/费用: "
              << sessions[2].durationMinutes() << " 分钟, "
              << sessions[2].feeYuan() << " 元" << std::endl;

    // ---- 结算前两条 ----
    bool ok1 = sessions[0].finish(Time(9, 5));
    bool ok2 = sessions[1].finish(Time(10, 31));
    std::cout << "[测试3] 结算结果: " << std::boolalpha << ok1 << ", " << ok2 << std::endl;
    std::cout << "[测试4] 101 时长 " << sessions[0].durationMinutes()
              << " 分钟 -> " << sessions[0].feeYuan() << " 元（55分钟=2时段×2元）" << std::endl;
    std::cout << "[测试5] 202 时长 " << sessions[1].durationMinutes()
              << " 分钟 -> " << sessions[1].feeYuan() << " 元（91分钟=4时段×3元）" << std::endl;

    // ---- 测试 6：重复结算应失败 ----
    std::cout << "[测试6] 重复 finish(101): "
              << sessions[0].finish(Time(9, 30))
              << " （期望 false，状态不变）" << std::endl;

    // ---- 测试 7：非法结束时间 ----
    StudySession bad(888, SeatType::Quiet, Time(13, 0), "非法测试");
    std::cout << "[测试7] 结束时间早于开始 finish: " << bad.finish(Time(12, 30))
              << " （期望 false）" << std::endl;

    // ---- 测试 8 / 9：指针查找 ----
    StudySession* p = findById(sessions, 3, 101);
    std::cout << "[测试8] findById(101) 命中: " << (p ? p->getName() : "nullptr") << std::endl;

    StudySession* none = findById(sessions, 3, 999);
    std::cout << "[测试9] findById(999) 结果: "
              << (none == nullptr ? "nullptr" : "非空") << std::endl;

    // ---- 测试 10：通过指针修改数组元素 ----
    StudySession* p303 = findById(sessions, 3, 303);
    if (p303 != nullptr) {
        bool ok = p303->finish(Time(11, 5));
        std::cout << "[测试10] 通过指针结算 303: " << ok
                  << " -> " << p303->durationMinutes() << " 分钟, "
                  << p303->feeYuan() << " 元" << std::endl;
    }

    // ---- 测试 11：n = 0 边界 ----
    std::cout << "[测试11] n=0: 已结束数=" << countFinished(sessions, 0)
              << ", 总费用=" << totalFee(sessions, 0) << std::endl;

    // ---- 测试 12：对象拷贝 ----
    StudySession backup = sessions[0];
    backup.setName("备份对象");
    std::cout << "[测试12] 拷贝后原对象姓名: " << sessions[0].getName()
              << " | 副本姓名: " << backup.getName() << " （互不影响）" << std::endl;

    // ---- 批量输出汇总 ----
    std::cout << "\n===== 全部记录 =====\n";
    showAll(sessions, 3);
    std::cout << "\n已结束记录: " << countFinished(sessions, 3) << " 条"
              << " | 总费用: " << totalFee(sessions, 3) << " 元" << std::endl;

    showSeatMap();
    demoVector();
    demoCopy();

    std::cout << "\n===== 程序结束 =====" << std::endl;
    return 0;
}
//（注：内容由AI生成）
