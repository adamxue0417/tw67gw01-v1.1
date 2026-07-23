# 每轮修改审计脚本

`tools/change_audit.py` 用独立的“修改前/修改后”快照记录一轮工作，不要求文件已经被 Git 跟踪。

## 基本用法

在向 Codex 提问、开始修改之前运行：

```powershell
python tools/change_audit.py start -q "修复温控告警逻辑"
```

修改结束后运行：

```powershell
python tools/change_audit.py finish
```

报告会写入 `.change_audit/reports/时间_change_report.md`，内容包括：

- 新增、修改、删除了哪些文件；
- 每个文本文件的逐行差异；
- 每个文件增加和删除的行数；
- 对固件、通信、定时、中断、存储、温控和构建配置的可能影响。

查看当前是否存在尚未完成的审计：

```powershell
python tools/change_audit.py status
```

## 限定审计范围

只观察 MCU1 和协议文档：

```powershell
python tools/change_audit.py start `
  -q "修改屏幕通信命令" `
  --paths HT32F52253_LQFP64_1 屏幕通信协议_当前固件.md
```

默认扫描常见源码、脚本、配置和说明文档，并跳过 `.git`、`tmp`、构建输出及
`.change_audit` 自身。单个文件超过 2 MiB 时只比较哈希和大小，避免基线无限增大。

## 建议的每轮工作方式

1. 用户提问后，先执行 `start`，把问题原文写入 `-q`。
2. 修改项目并完成必要的编译或测试。
3. 执行 `finish`，把生成的报告路径连同测试结果一起回复用户。

“可能结果”采用规则分析，是排查和测试提示，不等同于编译、烧录或硬件验证结果。

## 一条命令完成 Git 版本发布

如果本轮修改要成为一个正式版本，不用先执行 `finish`，直接运行：

```powershell
python tools/change_audit.py release v0.1
```

它会依次完成：

1. 结束本轮审计并生成完整差异报告；
2. 生成 `versions/v0.1_2026-07-23.md` 形式的版本说明；
3. 在当前项目尚无独立仓库时初始化 `main` 分支；
4. 执行项目范围内的 `git add` 和 `git commit`；
5. 创建带说明的 Git 标签 `v0.1`；
6. 如果已经配置 `origin`，自动推送当前分支和版本标签到 GitHub。

只想先保存在本机：

```powershell
python tools/change_audit.py release v0.1 --no-push
```

首次连接 GitHub 仓库：

```powershell
git remote add origin https://github.com/你的用户名/你的仓库名.git
git push -u origin main
```

以后每轮只需要：

```powershell
python tools/change_audit.py start -q "这次准备修改什么"
# 让 Codex 修改、编译和测试
python tools/change_audit.py release v0.2
```

脚本不会使用上级目录的仓库；如果当前项目不是独立仓库，它只在当前项目目录内初始化，
避免把旁边的其他工程一并提交。

## 只生成回滚对比附件，不修改主程序

对比旧版本 `v0.1` 和当前工作目录：

```powershell
python tools/change_audit.py compare v0.1
```

对比两个已经发布的版本：

```powershell
python tools/change_audit.py compare v0.1 --to v0.2
```

输出位于 `.change_audit/comparisons/`，其中 ZIP 附件包含：

- `comparison.md`：变化文件清单和统计；
- `changes.patch`：完整 Git 差异；
- `v0.1_files/`：发生变化的文件在 `v0.1` 中的原始内容。

`compare` 是只读命令，不执行 `git reset`、不应用补丁，也不覆盖当前源码。检查附件后，
再决定是否恢复某个文件。
