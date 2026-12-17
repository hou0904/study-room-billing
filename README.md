# 自习室计费单（第六章扩展任务）

## 一、基本信息

| 项目 | 内容 |
| --- | --- |
| 姓名 | 侯轶哲 |
| 学号 | 202614870116 |
| 班级 | 数科1 |
| 课程 | C++ 程序设计 |
| 章节 | 第六章 扩展任务 |
| 仓库地址 | https://github.com/hou0904/study-room-billing |
| 提交版本 | v1.0（首次提交） |

## 二、功能说明

本项目在第四章 `Time`、`StudySession` 类的基础上扩展，实现自习室多条使用记录的计费管理。

1. **计费规则**
   - 标准座 Standard：2 元 / 每 30 分钟
   - 安静座 Quiet：3 元 / 每 30 分钟
   - 不足 30 分钟按一个时段计费，费用 = 时段数 × 单价
2. **`Time` 类**
   - 24 小时制，提供 `minutesSinceMidnight()` 与 `toString()`。
3. **`StudySession` 类**
   - 成员：编号 `id`、姓名 `name`（新增，可含空格）、座位类型、开始时间、结束时间、是否结束
   - 接口：`getId()` / `getName()` / `setName()` / `isFinished()` / `finish()` / `durationMinutes()` / `feeYuan()` / `show()`
   - `finish()`：结束时间晚于开始时间才成功；重复调用或时间非法返回 `false`，状态不变
   - 初始状态为"使用中"，时长与费用均为 0
4. **工具函数**
   - `StudySession* findById(StudySession* a, int n, int id)`：按编号查找，找到返回对象地址，否则返回 `nullptr`
   - `int countFinished(const StudySession* a, int n)`：统计已结束记录数（只读）
   - `int totalFee(const StudySession* a, int n)`：统计总费用（只读）
5. **拓展任务（A + B + C 全部完成）**
   - A：`vector<StudySession>` 版本，`push_back` 新增第 4 条记录后统计
   - B：二维数组 `int seats[2][3]` 模拟座位图，打印占用/空闲并统计空位
   - C：`new[]/delete[]` 演示浅拷贝（复制地址）与深拷贝（复制内容），并用 `std::unique_ptr` 演示自动释放

## 三、编译与运行

环境要求：C++17，g++ 或 MSVC。

```bash
g++ -std=c++17 main.cpp -o study_room
./study_room
```

Windows 下可用 MinGW：

```bash
g++ -std=c++17 main.cpp -o study_room.exe
study_room.exe
```

## 四、测试摘要

| 编号 | 测试内容 | 期望结果 | 实际结果 |
| --- | --- | --- | --- |
| 1 | `Time` 分钟转换 | 08:10→490，09:05→545 | 通过 |
| 2 | 未结束记录时长/费用 | 0 分钟 / 0 元 | 通过 |
| 3 | 正常结算 101、202 | 均返回 true | 通过 |
| 4 | 标准座 55 分钟计费 | 2 时段 × 2 元 = 4 元 | 通过 |
| 5 | 安静座 91 分钟计费 | 4 时段 × 3 元 = 12 元 | 通过 |
| 6 | 重复 `finish(101)` | 返回 false，状态不变 | 通过 |
| 7 | 结束时间早于开始时间 | 返回 false | 通过 |
| 8 | `findById(101)` | 返回对象地址 | 通过 |
| 9 | `findById(999)` | 返回 `nullptr` | 通过 |
| 10 | 通过指针结算 303 | 65 分钟 / 6 元 | 通过 |
| 11 | `n = 0` 边界 | 已结束数 0、总费用 0 | 通过 |
| 12 | 对象拷贝 `backup` | 修改副本不影响原对象 | 通过 |

汇总输出：3 条记录全部结算后，已结束 3 条，总费用 22 元。

## 五、指针与对象关系说明

- `sessions` 是一个长度为 3 的 `StudySession` 对象数组，3 个对象在栈上连续存放。
- `findById` 返回的是**数组内部某个元素的地址**，不是副本；因此 `p->finish(...)` 通过解引用直接修改数组里那个对象。
- `StudySession backup = sessions[0];` 是**深拷贝**，`backup` 是独立对象，成员各自一份，改 `backup` 不影响 `sessions[0]`。
- `StudySession* shallow = p;` 是**浅拷贝**，两个指针指向同一块堆内存，`delete` 一次后另一个即成悬空指针。

## 六、姓名含空格的处理

姓名用 `std::string` 存储，并使用 `std::getline(std::cin, name)` 读入整行，或直接以字符串字面量 "Chen Ming" 初始化，空格会被完整保留，不会像 `scanf("%s")` 那样被截断。

## 七、提交记录

- v1.0：完成基础功能（对象数组、姓名字段、指针查找、统计汇总）与拓展任务 A/B/C

## 八、目录结构

```
study-room-billing/
├── main.cpp      # 主程序（含拓展源代码）
├── README.md     # 项目说明
└── design.pdf    # 对象-指针关系图与简答题（1 页）
```

> （注：部分内容由豆包 AI 生成）
