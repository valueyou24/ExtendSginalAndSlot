# ExtendSignalAndSlot

一个基于Qt 6的信号槽机制扩展演示项目，展示了Qt信号槽的多种高级用法和最佳实践。

## 项目概述

本项目通过"指挥官-士兵"的比喻，直观地演示了Qt信号槽机制的各种使用场景，包括信号重载、信号连接模式、断开连接等核心特性。

## 技术栈

- **框架**: Qt 6.8.3 (Core + Widgets)
- **构建工具**: CMake 3.19+
- **编译器**: MinGW 64-bit
- **开发环境**: Qt Creator

## 项目结构

```
ExtendSignalAndSlot/
├── main.cpp           # 应用程序入口
├── mywidget.h/cpp     # 主窗口类，包含信号槽演示逻辑
├── commander.h/cpp    # 指挥官类，定义信号
├── soldier.h/cpp      # 士兵类，定义槽函数
├── mywidget.ui        # Qt Designer UI文件
├── CMakeLists.txt     # CMake构建配置
└── build/             # 构建输出目录（自动生成）
```

## 核心类设计

### Commander（指挥官类）

继承自 `QObject`，负责发送命令信号：

| 信号 | 功能描述 |
|------|----------|
| `void go()` | 发送无参数的进攻命令 |
| `void go(QString s)` | 发送带参数的进攻命令 |
| `void move()` | 发送移动命令 |

### Soldier（士兵类）

继承自 `QObject`，负责响应命令执行动作：

| 槽函数 | 功能描述 |
|--------|----------|
| `void fight()` | 执行战斗动作 |
| `void fight(QString s)` | 执行带有目标的战斗动作 |
| `void escape()` | 执行逃跑动作 |

### MyWidget（主窗口类）

作为信号槽演示的控制中心，包含UI交互和各种信号槽连接示例。

## 信号槽演示内容

### 1. 信号槽重载处理

#### 方式一：SIGNAL/SLOT 宏（Qt 4风格）

```cpp
connect(commander, SIGNAL(go()), soldier, SLOT(fight()));
connect(commander, SIGNAL(go(QString)), soldier, SLOT(fight(QString)));
```

#### 方式二：函数指针（Qt 5+推荐）

```cpp
void (Commander::*pGo)() = &Commander::go;
void (Soldier::*pFight)() = &Soldier::fight;
connect(commander, pGo, soldier, pFight);
```

#### 方式三：QOverload/qOverload（Qt 5+精简写法）

```cpp
// QOverload 类模板
connect(commander, QOverload<>::of(&Commander::go), soldier, QOverload<>::of(&Soldier::fight));

// qOverload 函数模板（更简洁）
connect(commander, qOverload<>(&Commander::go), soldier, qOverload<>(&Soldier::fight));
```

### 2. 一个信号连接多个槽

```cpp
// 同一个信号触发不同的槽函数
connect(commander, qOverload<>(&Commander::go), soldier, qOverload<>(&Soldier::fight));
connect(commander, qOverload<>(&Commander::go), soldier2, qOverload<>(&Soldier::escape));
```

### 3. 多个信号连接一个槽

```cpp
// 不同信号触发同一个槽函数
connect(commander, qOverload<>(&Commander::go), soldier, qOverload<>(&Soldier::fight));
connect(commander, qOverload<>(&Commander::move), soldier, qOverload<>(&Soldier::fight));
```

### 4. 信号连接信号

```cpp
// 将按钮点击信号连接到指挥官的移动信号
connect(ui->btnAction, &QPushButton::clicked, commander, &Commander::move);
// 将指挥官的移动信号连接到士兵的逃跑槽
connect(commander, &Commander::move, soldier, &Soldier::escape);
```

### 5. 断开信号连接

```cpp
connect(commander, qOverload<>(&Commander::go), soldier, qOverload<>(&Soldier::fight));
emit commander->go();  // 正常触发
commander->disconnect();  // 断开所有连接
emit commander->go();  // 不再触发
```

### 6. 获取发送信号的对象

```cpp
void MyWidget::onBtnsClicked()
{
    QObject* sendObj = sender();  // 获取发送信号的对象
    QPushButton* button = qobject_cast<QPushButton*>(sendObj);
    if (button == ui->btnStart) {
        qDebug() << "clicked Start";
    }
}
```

## 构建与运行

### 环境要求

- Qt 6.5+（推荐 6.8.3）
- CMake 3.19+
- MinGW 64-bit 或 MSVC

### 构建步骤

```bash
# 进入项目目录
cd ExtendSignalAndSlot

# 创建构建目录
mkdir build && cd build

# 运行CMake配置
cmake .. -G "MinGW Makefiles"

# 编译项目
mingw32-make

# 运行程序
./ExtendSignalAndSlot.exe
```

### Qt Creator 构建

1. 打开 Qt Creator
2. 选择 `File` -> `Open File or Project`
3. 选择项目根目录的 `CMakeLists.txt`
4. 选择合适的构建套件（Qt 6.8.3 MinGW 64-bit）
5. 点击 `Build` -> `Build All`
6. 点击 `Run` 运行程序

## 信号槽机制核心要点

### 信号槽基础规则

1. **信号只需声明，无需实现**（由MOC自动生成）
2. **信号返回值必须为void**
3. **槽函数可以有返回值**（但通常返回void）
4. **信号参数个数可以多于槽参数**（多余参数会被忽略）
5. **信号参数类型必须与槽参数类型兼容**

### 连接方式对比

| 连接方式 | 优点 | 缺点 |
|----------|------|------|
| SIGNAL/SLOT 宏 | 兼容性好，运行时检查 | 编译期无类型检查，性能略低 |
| 函数指针 | 编译期类型检查，性能高 | 重载时语法繁琐 |
| QOverload/qOverload | 编译期检查，语法简洁 | 需要Qt 5.7+ |

### 连接类型

Qt支持五种连接类型（默认`AutoConnection`）：

- `Qt::AutoConnection` - 自动选择（跨线程时使用QueuedConnection）
- `Qt::DirectConnection` - 立即调用（同一线程）
- `Qt::QueuedConnection` - 队列调用（跨线程安全）
- `Qt::BlockingQueuedConnection` - 阻塞队列调用
- `Qt::UniqueConnection` - 防止重复连接

## 学习价值

本项目适合以下学习场景：

1. **Qt初学者**：理解信号槽机制的基本概念
2. **中级开发者**：掌握信号重载的处理技巧
3. **进阶学习**：学习信号槽的高级用法和最佳实践
4. **面试准备**：涵盖信号槽常见面试题

## 许可证

MIT License

## 作者

本项目作为Qt信号槽学习示例，欢迎学习和使用。

---

*提示：项目中的各种信号槽示例通过 `#if 0/#if 1` 注释控制，可取消注释查看不同的演示效果。*
