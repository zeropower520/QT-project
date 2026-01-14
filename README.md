# 社区医疗信息管理系统

一个完整的社区医疗信息管理系统，使用 Qt6 框架开发，实现了病人管理、医生管理、就诊记录、药品管理、预约管理和统计报表等功能。

## 技术栈

- **GUI**: Qt6 Widgets (QMainWindow, QTabWidget, QTableView, QDialog 等)
- **MV**: Qt Model/View 框架 (QAbstractTableModel)
- **DB**: SQLite 数据库 (QSqlDatabase, QSqlQuery)
- **NET**: 网络通信 (QNetworkAccessManager, QTcpServer, QTcpSocket)
- **THR**: 多线程 (QThread, QRunnable)
- **FILE**: 文件操作 (QFile, QTextStream, QJsonDocument, QXmlStreamWriter)

## 项目结构

```
d:\QTproject\
├── CMakeLists.txt              # CMake 构建配置文件
├── main.cpp                    # 程序入口
├── src\
│   ├── database\               # 数据库模块
│   │   ├── DatabaseManager.h
│   │   └── DatabaseManager.cpp
│   ├── models\                 # Model/View 模块
│   │   ├── PatientModel.h/cpp
│   │   ├── DoctorModel.h/cpp
│   │   ├── DepartmentModel.h/cpp
│   │   ├── MedicalRecordModel.h/cpp
│   │   ├── MedicineModel.h/cpp
│   │   └── AppointmentModel.h/cpp
│   ├── managers\               # 业务逻辑管理器
│   │   ├── PatientManager.h/cpp
│   │   ├── DoctorManager.h/cpp
│   │   ├── MedicalRecordManager.h/cpp
│   │   ├── MedicineManager.h/cpp
│   │   └── AppointmentManager.h/cpp
│   ├── workers\                # 后台线程模块
│   │   ├── StatisticsWorker.h
│   │   └── StatisticsWorker.cpp
│   ├── network\                # 网络通信模块
│   │   ├── NetworkManager.h
│   │   └── NetworkManager.cpp
│   ├── utils\                  # 工具类模块
│   │   ├── FileExporter.h
│   │   └── FileExporter.cpp
│   └── ui\                     # 用户界面模块
│       ├── MainWindow.h/cpp
│       ├── PatientWidget.h/cpp
│       ├── DoctorWidget.h/cpp
│       ├── MedicalRecordWidget.h/cpp
│       ├── MedicineWidget.h/cpp
│       ├── AppointmentWidget.h/cpp
│       └── StatisticsWidget.h/cpp
```

## 功能模块

### 1. 病人管理 (PatientWidget)
- 添加、编辑、删除病人信息
- 搜索病人（按姓名、电话、身份证号）
- 导入/导出病人数据（CSV、JSON、XML 格式）

### 2. 医生管理 (DoctorWidget)
- 添加、编辑、删除医生信息
- 关联科室信息
- 搜索医生（按姓名、职称、电话）
- 导出医生数据

### 3. 就诊记录管理 (MedicalRecordWidget)
- 添加、编辑、删除就诊记录
- 关联病人和医生信息
- 记录诊断、症状、费用等信息
- 导出就诊记录数据

### 4. 药品管理 (MedicineWidget)
- 添加、编辑、删除药品信息
- 管理药品库存
- 搜索药品（按名称、规格、生产厂家）
- 导入/导出药品数据

### 5. 预约管理 (AppointmentWidget)
- 添加、编辑、删除预约
- 关联病人和医生信息
- 管理预约状态（待确认、已确认、已完成、已取消）
- 导出预约数据

### 6. 统计报表 (StatisticsWidget)
- 基本统计信息（病人、医生、科室、就诊记录、药品、预约数量）
- 生成多种报表（日报表、周报表、月报表、科室报表、药品报表、医生报表）
- 导出报表数据

### 7. 数据库管理
- SQLite 数据库存储
- 数据库备份和恢复
- 8 张数据表：
  - departments (科室)
  - patients (病人)
  - doctors (医生)
  - medicines (药品)
  - medical_records (就诊记录)
  - prescriptions (处方)
  - appointments (预约)
  - schedules (排班)

### 8. 网络通信 (NetworkManager)
- HTTP 请求（GET/POST）
- TCP 服务器和客户端
- 数据备份上传/下载
- 药品数据同步

### 9. 文件操作 (FileExporter)
- 导出数据到 CSV、JSON、XML 格式
- 从 CSV、JSON 格式导入数据
- 支持所有主要数据表的导入导出

## 数据库表结构

### departments (科室表)
- id: 主键
- name: 科室名称
- description: 描述
- created_at: 创建时间

### patients (病人表)
- id: 主键
- name: 姓名
- gender: 性别
- birth_date: 出生日期
- phone: 电话
- address: 地址
- id_card: 身份证号
- created_at: 创建时间

### doctors (医生表)
- id: 主键
- name: 姓名
- gender: 性别
- title: 职称
- phone: 电话
- department_id: 科室ID（外键）
- created_at: 创建时间

### medicines (药品表)
- id: 主键
- name: 药品名称
- specification: 规格
- manufacturer: 生产厂家
- price: 价格
- stock: 库存
- unit: 单位
- created_at: 创建时间

### medical_records (就诊记录表)
- id: 主键
- patient_id: 病人ID（外键）
- doctor_id: 医生ID（外键）
- diagnosis: 诊断
- symptoms: 症状
- visit_date: 就诊日期
- cost: 费用
- created_at: 创建时间

### prescriptions (处方表)
- id: 主键
- medical_record_id: 就诊记录ID（外键）
- medicine_id: 药品ID（外键）
- quantity: 数量
- usage: 用法
- created_at: 创建时间

### appointments (预约表)
- id: 主键
- patient_id: 病人ID（外键）
- doctor_id: 医生ID（外键）
- appointment_time: 预约时间
- status: 状态
- notes: 备注
- created_at: 创建时间

### schedules (排班表)
- id: 主键
- doctor_id: 医生ID（外键）
- date: 日期
- time_slot: 时间段
- is_available: 是否可用
- created_at: 创建时间

## 构建和运行

### 前置要求
- Qt 6.8 或更高版本
- CMake 3.16 或更高版本
- C++17 或更高版本的编译器

### 构建步骤

1. 创建构建目录：
```bash
mkdir build
cd build
```

2. 配置 CMake：
```bash
cmake ..
```

3. 编译项目：
```bash
cmake --build . --config Release
```

4. 运行程序：
```bash
./appMedicalSystem  # Linux/Mac
appMedicalSystem.exe  # Windows
```

## 使用说明

### 首次运行
程序首次运行时会自动创建 SQLite 数据库文件 `medical_system.db` 并初始化所有数据表。

### 基本操作
1. **添加数据**：点击"添加"按钮，填写信息后确认
2. **编辑数据**：选择一行数据，点击"编辑"按钮
3. **删除数据**：选择一行数据，点击"删除"按钮
4. **搜索数据**：在搜索框中输入关键词，按回车或点击"搜索"按钮
5. **导出数据**：菜单栏 -> 文件 -> 导出数据
6. **导入数据**：菜单栏 -> 文件 -> 导入数据
7. **备份数据库**：菜单栏 -> 文件 -> 备份数据库
8. **恢复数据库**：菜单栏 -> 文件 -> 恢复数据库

### 统计报表
1. 切换到"统计报表"标签页
2. 点击"刷新统计"按钮更新基本统计信息
3. 选择报表类型和日期范围
4. 点击"生成报表"按钮生成报表
5. 点击"导出报表"按钮导出报表数据

## 技术特点

### 1. Model/View 架构
- 使用 QAbstractTableModel 实现数据模型
- 数据与界面分离，便于维护和扩展
- 支持数据的动态更新和显示

### 2. 单例模式
- DatabaseManager 使用单例模式确保数据库连接唯一
- 便于全局访问数据库操作

### 3. 信号与槽机制
- 使用 Qt 的信号与槽机制实现组件间通信
- 管理器类通过信号通知数据变更
- 界面组件通过槽函数响应数据变更

### 4. 多线程
- StatisticsWorker 在独立线程中执行统计和报表生成
- 避免阻塞主线程，提高用户体验

### 5. 网络通信
- 支持 HTTP 请求和 TCP 通信
- 可用于数据备份、远程同步等功能

### 6. 文件操作
- 支持多种文件格式（CSV、JSON、XML）
- 便于数据导入导出和备份

## 扩展功能建议

1. **用户权限管理**：添加用户登录和权限控制
2. **数据可视化**：使用图表库展示统计数据
3. **打印功能**：支持打印报表和处方
4. **提醒功能**：预约提醒、库存预警等
5. **移动端支持**：开发移动端应用
6. **云同步**：支持云端数据同步
7. **AI 辅助诊断**：集成 AI 模型辅助诊断

## 许可证

本项目仅供学习和参考使用。

## 作者

社区医疗信息管理系统开发团队

## 更新日志

### Version 1.0 (2026-01-14)
- 初始版本发布
- 实现基本的病人、医生、就诊记录、药品、预约管理功能
- 实现统计报表功能
- 实现数据库备份和恢复功能
- 实现数据导入导出功能
- 实现网络通信功能
