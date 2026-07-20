# DahuaMoxiang(大话墨香)

大话墨香源码目录，包含客户端、服务端、监控与GM工具。

希望喜欢墨香的朋友们能参考借鉴做出好玩的东西。

---
运行所需的最终产物（`Mx_Client` / `Mx_Server` / `Mx_Monitoring` / `Mx_Tools`）与数据库文件在 Release 包。

当前状态：
- 登录 / 建角 / 进图链路已打通，可以正常运行
- DLL已改为从当前目录加载，不需要单独注册
- 增加游戏内调整分辨率功能

---

## 开发环境

| 工具/依赖 | 版本/说明 |
|-----------|-----------|
| Visual Studio | Visual Studio 2022，安装“使用 C++ 的桌面开发”工作负载 |
| MSVC 平台工具集 | v145 |
| Windows SDK | Windows 10 SDK（`10.0`，项目统一使用 `WindowsTargetPlatformVersion=10.0`） |
| MSBuild | 与 VS 2022 配套的 `Current` 版本 |
| SQL Server | SQL Server 2019+ 或 SQL Server Express（建议 `\.\SQLEXPRESS`） |
| sqlcmd | 随 SQL Server 命令行工具安装，用于执行 `.sql` 与 `.bat` 注册脚本 |

### 典型构建命令

```powershell
$msbuild = 'C:\Program Files\Microsoft Visual Studio\18\Community\MSBuild\Current\Bin\MSBuild.exe'

# 1. 先编译静态库 YHLibrary
& $msbuild '.\[Lib]YHLibrary\YHLibrary.vcxproj' `
  /t:Rebuild /p:Configuration=Release /p:Platform=Win32 /m /v:q

# 2. 再编译服务端/客户端/工具（可并行）
& $msbuild '.\[Server]Agent\AgentServer.vcxproj' `
  /p:Configuration=Release /p:Platform=Win32 /m /v:q
& $msbuild '.\[Client]MH\MHClient.vcxproj' `
  /p:Configuration=Release /p:Platform=Win32 /m /v:q
```
---

## 本地运行要点

### 1. 数据库准备

Release中提供了空的 SQL Server 数据文件模板，在 SQL Server 中附加（Attach）这三个数据库：

- `MHcmember.mdf` / `MHcmember.ldf` —— 账号/会员数据库
- `MHgame.mdf` / `MHgame.ldf` —— 游戏数据数据库
- `MHLog.MDF` / `MHLog.LDF` —— 日志数据库

### 2. 数据库连接配置

在运行目录 `Mx_Server\DBConnectionInfo.txt` 中配置：

```text
LoginDBName=MHCMember
LoginDBUser=GameSrv
LoginDBPassword=password
LogDBName=MHLog
LogDBUser=GameSrv
LogDBPassword=password
```

字段说明：
- `LoginDBName`：账号数据库名（默认 `MHCMember`）
- `LoginDBUser` / `LoginDBPassword`：访问账号库的 SQL Server 登录账号密码
- `LogDBName`：日志数据库名（默认 `MHLog`）
- `LogDBUser` / `LogDBPassword`：访问日志库的 SQL Server 登录账号密码

> 生产环境请务必将默认密码 `password` 替换为强密码，并在 SQL Server 中创建对应登录名并授权。

### 3. 安全运行配置

在运行目录 `Mx_Server\RuntimeSecurityInfo.txt` 中配置：

```text
# mode=dev 会跳过旧版防火墙检查，仅用于开发/单机测试。
# mode=prod 会启用旧版防火墙，仅允许 allow 列表中的 IP。
mode dev
allow 127.0.0.1
allow 10.0.0.1
```

字段说明：
- `mode dev|prod`：运行模式
- `allow <IP>`：防火墙白名单（`prod` 模式下必填，可多条）

> 部署到外网时必须使用 `mode prod` 并仅放行可信 IP。

---

## 数据库脚本：管理员账号与游戏账号

### 游戏账号注册

- 脚本位置：`Mx_Server\register_account.sql`
- 辅助脚本：`Mx_Server\register_account.bat`
- 作用：在 `MHCMember` 库的 `chr_log_info` 等表中创建普通游戏账号

#### 命令行用法

```batch
register_account.bat <LoginID> <Password> <SecurityCode(4位数字)>
```

示例：

```batch
register_account.bat test001 123456 2468
```

#### 直接使用 sqlcmd

```batch
sqlcmd -S .\SQLEXPRESS -d MHCMember -U GameSrv -P "你的密码" `
  -i register_account.sql `
  -v LOGINID="test001" PASSWD="123456" SECPASS="2468"
```

注册成功后会返回 `REGISTER_OK` 及账号的 `PropID`。

### 管理员/运营账号（Operator）

- 服务端使用存储过程管理：
  - `RP_InsertOperator @id, @name, @pwd, @power`
  - `RP_DeleteOperator @idx`
  - `RP_OperatorInfo @startIdx, @myIdx`
  - `RP_OperatorLoginCheck @id, @pwd, @ip`
- 常规入口：`DS_RMTool` → `Admin Mode` 页面，登录后可新增/删除/查看运营账号（对应权限等级 `wOperPower`）。
- 若无前端工具，可直接在 SQL Server 中执行：

```sql
USE MHCMember;
EXEC RP_InsertOperator 'admin', '管理员', '你的密码', 1;
```

> 权限等级含义需参考 `DS_RMTool` 源码中的 `GetOperPowerName`（Master / Monitor / Patroller / Auditor 等）。

### 其他辅助脚本

- `Mx_Server\reset_password.sql` + `reset_password.bat`：重置游戏账号密码
- `Mx_Server\reset_security_code.sql` + `reset_security_code.bat`：重置二级安全码

---

## 迁移到其他环境时需要修改的服务器 IP

以下文件中的 IP 地址需要根据目标环境替换为实际服务器地址（或 `127.0.0.1` / 内网 IP）。

### 服务端侧

| 文件 | 说明 |
|------|------|
| `Mx_Server\ServerSet\1\serverlist.msl.txt` | 内网/局域网服务器列表（客户端连接 DS 用） |
| `Mx_Server\ServerSet\1\serverlist.lan.msl.txt` | LAN 模式列表 |
| `Mx_Server\ServerSet\1\serverlist.single.msl.txt` | 单机模式列表 |
| `Mx_Server\ServerSet\1\serverlist.public.msl.txt` | 公网服务器列表 |

这些文件格式相同，每行一条服务记录，典型格式：

```text
<type> <subid> <ip> <port> <ip2> <port2> 0 0
```

例如：

```text
1 0 10.0.0.1 16001 10.0.0.1 14400 0 0   # AgentServer
2 0 10.0.0.1 17001 10.0.0.1 14600 0 0   # DistributeServer
3 1 10.0.0.1 18001 0.0.0.0 0 0 0         # MapServer 1
```

迁移时把 `10.0.0.1`全局替换为新服务器 IP。

### 客户端侧

| 文件 | 说明 |
|------|------|
| `Mx_Client\INI\ServerList.bin` | 客户端主区服列表（二进制，由 `PackingConvert` 生成） |
| `Mx_Client\INI\ServerList.single.bin` | 单机模式区服列表 |
| `Mx_Client\INI\ServerList.lan.bin` | LAN 模式区服列表 |
| `Mx_Client\INI\ServerList.txt` / `ServerList.single.txt` / `ServerList.lan.txt` | 明文源文件（修改后重新打包成 `.bin`） |

修改流程：

1. 编辑 `Mx_Client\INI\ServerList.txt`（或 `.single.txt` / `.lan.txt`）中的 IP。
2. 使用 `Mx_Tools\PackingConvert.exe` 重新打包：

```batch
PackingConvert.exe ServerList.txt ServerList.bin 0 19
```

> `PackingConvert` 命令行参数：`<input> <output> <oldEncrypt> <newEncrypt>`。客户端兼容的加密级别为 `19`。

### 监控/工具侧

| 文件 | 说明 |
|------|------|
| `Mx_Tools\Data\MASList.ini` | DS_RMTool / ServerTool 读取的服务器列表索引 |

内容示例：

```ini
2
..\..\Mx_Server\ServerSet\1\serverlist.msl Set1
..\..\Mx_Server\ServerSet\1\serverlist.monitoring_test.msl Set1-Minimal
```

迁移时确保路径正确，并同步修改 `serverlist.msl` 中的 IP。

### 防火墙白名单

| 文件 | 说明 |
|------|------|
| `Mx_Server\RuntimeSecurityInfo.txt` | 增加/替换 `allow <IP>` 条目 |

---