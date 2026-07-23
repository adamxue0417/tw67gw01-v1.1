#!/usr/bin/env python3
"""Record one round of project edits and generate a Markdown impact report."""

from __future__ import annotations

import argparse
import base64
import datetime as dt
import difflib
import gzip
import hashlib
import json
import os
import re
import subprocess
import sys
import zipfile
from pathlib import Path
from typing import Iterable


TEXT_EXTENSIONS = {
    ".c", ".h", ".cpp", ".hpp", ".s", ".asm",
    ".py", ".ps1", ".bat", ".cmd", ".sh",
    ".md", ".txt", ".rst",
    ".json", ".jsonc", ".yaml", ".yml", ".toml", ".ini", ".cfg", ".conf",
    ".xml", ".uvprojx", ".uvoptx", ".uvguix", ".ld", ".map",
}
IGNORED_DIRS = {
    ".git", ".change_audit", "__pycache__", ".pytest_cache", ".mypy_cache",
    ".idea", ".vscode", "node_modules", "tmp",
    "objects", "listings", "output", "outputs", "build", "dist",
}
MAX_FILE_BYTES = 2 * 1024 * 1024
STATE_DIR = ".change_audit"
BASELINE_NAME = "baseline.json.gz"


def sha256(data: bytes) -> str:
    return hashlib.sha256(data).hexdigest()


def is_text_file(path: Path) -> bool:
    return path.suffix.lower() in TEXT_EXTENSIONS or path.name.lower() in {
        "makefile", "cmakelists.txt", "readme", "license",
    }


def normalize_paths(root: Path, requested: list[str] | None) -> list[Path]:
    if not requested:
        return [root]
    paths: list[Path] = []
    for raw in requested:
        candidate = (root / raw).resolve()
        try:
            candidate.relative_to(root)
        except ValueError as exc:
            raise ValueError(f"审计路径不能超出项目目录: {raw}") from exc
        if not candidate.exists():
            raise ValueError(f"审计路径不存在: {raw}")
        paths.append(candidate)
    return paths


def iter_files(root: Path, requested: list[str] | None) -> Iterable[Path]:
    seen: set[Path] = set()
    for target in normalize_paths(root, requested):
        candidates = [target] if target.is_file() else target.rglob("*")
        for path in candidates:
            if not path.is_file() or path.is_symlink():
                continue
            rel = path.relative_to(root)
            if any(part.lower() in IGNORED_DIRS for part in rel.parts[:-1]):
                continue
            if not is_text_file(path):
                continue
            if path in seen:
                continue
            seen.add(path)
            yield path


def decode_text(data: bytes) -> tuple[str, str]:
    for encoding in ("utf-8-sig", "gb18030"):
        try:
            return data.decode(encoding), encoding
        except UnicodeDecodeError:
            pass
    return data.decode("utf-8", errors="replace"), "utf-8-replace"


def capture(root: Path, requested: list[str] | None) -> dict[str, dict[str, object]]:
    files: dict[str, dict[str, object]] = {}
    for path in iter_files(root, requested):
        data = path.read_bytes()
        rel = path.relative_to(root).as_posix()
        entry: dict[str, object] = {
            "sha256": sha256(data),
            "size": len(data),
        }
        if len(data) <= MAX_FILE_BYTES:
            entry["content_b64"] = base64.b64encode(data).decode("ascii")
        files[rel] = entry
    return files


def load_bytes(entry: dict[str, object] | None) -> bytes | None:
    if not entry or "content_b64" not in entry:
        return None
    return base64.b64decode(str(entry["content_b64"]))


def state_path(root: Path) -> Path:
    return root / STATE_DIR / BASELINE_NAME


def save_json_gz(path: Path, value: dict[str, object]) -> None:
    path.parent.mkdir(parents=True, exist_ok=True)
    with gzip.open(path, "wt", encoding="utf-8") as handle:
        json.dump(value, handle, ensure_ascii=False, indent=2)


def load_json_gz(path: Path) -> dict[str, object]:
    with gzip.open(path, "rt", encoding="utf-8") as handle:
        value = json.load(handle)
    if not isinstance(value, dict):
        raise ValueError("基线文件格式错误")
    return value


def impact_for(path: str, status: str, diff_text: str) -> list[str]:
    lower_path = path.lower()
    lower_diff = diff_text.lower()
    ext = Path(path).suffix.lower()
    impacts: list[str] = []

    if status == "删除":
        impacts.append("文件被删除；若仍被工程、头文件或脚本引用，构建或运行会失败。")
    elif status == "新增":
        impacts.append("新增文件只有被工程配置、构建脚本或现有代码引用后才会进入程序。")

    if ext in {".md", ".rst", ".txt"}:
        impacts.append("属于说明文档，通常不改变固件运行结果，但会改变维护者对行为或协议的理解。")
    elif ext in {".h", ".hpp"}:
        impacts.append("头文件变化可能影响多个编译单元；宏、结构体、声明或接口变化需要完整重编译。")
    elif ext in {".c", ".cpp", ".s", ".asm"}:
        impacts.append("实现代码发生变化，重新编译并烧录后可能直接改变固件行为。")
    elif ext in {".uvprojx", ".uvoptx", ".ld", ".map", ".xml"}:
        impacts.append("工程或链接配置变化可能改变参与编译的文件、宏、内存布局或产物。")
    elif ext in {".json", ".yaml", ".yml", ".toml", ".ini", ".cfg", ".conf"}:
        impacts.append("配置变化会在读取该配置的工具或程序下次运行时生效。")
    elif ext in {".py", ".ps1", ".bat", ".cmd", ".sh"}:
        impacts.append("脚本逻辑变化会影响后续自动化操作，但不会自动改变已烧录的固件。")

    rules = [
        (("#define", "#if", "#ifdef"), "编译宏或条件编译发生变化，可能启用/关闭功能或改变常量。"),
        (("irq", "interrupt", "nvic", "isr"), "涉及中断处理，需关注执行时序、共享变量和竞态。"),
        (("uart", "spi", "i2c", "crc", "checksum"), "涉及通信链路或校验，需核对帧格式、时序和两端兼容性。"),
        (("eeprom", "flash", "save", "write"), "涉及非易失存储，需关注地址兼容、写入寿命和掉电一致性。"),
        (("temp", "heat", "warning", "alarm", "shutdown"), "涉及温控、告警或关机逻辑，建议做边界值和故障状态测试。"),
        (("delay", "timer", "bftm", "gptm", "systick"), "涉及定时或延时，可能改变响应速度、周期任务或通信时序。"),
        (("malloc", "free", "memcpy", "memset", "buffer", "array"), "涉及内存或缓冲区，需检查长度、越界、栈/堆占用。"),
    ]
    for needles, message in rules:
        if any(needle in lower_path or needle in lower_diff for needle in needles):
            impacts.append(message)

    if not impacts:
        impacts.append("未命中特定风险规则；仍需结合调用关系和测试结果确认实际影响。")
    return list(dict.fromkeys(impacts))


def make_diff(path: str, old: bytes | None, new: bytes | None, max_lines: int) -> tuple[str, int, int]:
    if old is None and new is None:
        return "文件超过 2 MiB，只记录了哈希和大小，无法展示逐行差异。", 0, 0
    old_text, _ = decode_text(old or b"")
    new_text, _ = decode_text(new or b"")
    lines = list(difflib.unified_diff(
        old_text.splitlines(),
        new_text.splitlines(),
        fromfile=f"a/{path}",
        tofile=f"b/{path}",
        lineterm="",
    ))
    added = sum(1 for line in lines if line.startswith("+") and not line.startswith("+++"))
    deleted = sum(1 for line in lines if line.startswith("-") and not line.startswith("---"))
    if len(lines) > max_lines:
        omitted = len(lines) - max_lines
        lines = lines[:max_lines] + [f"... 已省略 {omitted} 行差异，可增大 --max-diff-lines 查看。"]
    return "\n".join(lines) or "内容哈希变化，但没有可显示的文本行差异。", added, deleted


def start(args: argparse.Namespace) -> int:
    root = Path(args.root).resolve()
    baseline = state_path(root)
    if baseline.exists() and not args.force:
        print(f"已有未完成基线: {baseline}")
        print("请先运行 finish，或确认不再需要后使用 start --force。")
        return 2
    now = dt.datetime.now().astimezone()
    snapshot = capture(root, args.paths)
    state: dict[str, object] = {
        "version": 1,
        "root": str(root),
        "started_at": now.isoformat(timespec="seconds"),
        "question": args.question,
        "paths": args.paths,
        "files": snapshot,
    }
    save_json_gz(baseline, state)
    print(f"已记录修改前基线：{len(snapshot)} 个文本文件")
    print(f"基线位置：{baseline}")
    return 0


def finish(args: argparse.Namespace) -> int:
    root = Path(args.root).resolve()
    baseline = state_path(root)
    if not baseline.exists():
        print("没有找到基线。请先运行 start。")
        return 2
    state = load_json_gz(baseline)
    if Path(str(state.get("root", ""))).resolve() != root:
        print("基线所属项目与当前 --root 不一致。")
        return 2

    old_files = state.get("files")
    if not isinstance(old_files, dict):
        print("基线文件缺少 files 字段。")
        return 2
    requested = state.get("paths")
    if requested is not None and not isinstance(requested, list):
        print("基线文件的 paths 字段格式错误。")
        return 2
    new_files = capture(root, requested)
    changed_paths = sorted(
        path for path in set(old_files) | set(new_files)
        if old_files.get(path, {}).get("sha256") != new_files.get(path, {}).get("sha256")
    )

    total_added = 0
    total_deleted = 0
    sections: list[str] = []
    status_counts = {"新增": 0, "修改": 0, "删除": 0}
    for path in changed_paths:
        old_entry = old_files.get(path)
        new_entry = new_files.get(path)
        status = "新增" if old_entry is None else "删除" if new_entry is None else "修改"
        status_counts[status] += 1
        diff_text, added, deleted = make_diff(
            path,
            load_bytes(old_entry),
            load_bytes(new_entry),
            args.max_diff_lines,
        )
        total_added += added
        total_deleted += deleted
        impacts = impact_for(path, status, diff_text)
        sections.append(
            f"## {status}：`{path}`\n\n"
            f"- 行数变化：+{added} / -{deleted}\n"
            f"- 可能结果：{' '.join(impacts)}\n\n"
            f"```diff\n{diff_text}\n```\n"
        )

    finished = dt.datetime.now().astimezone()
    reports_dir = root / STATE_DIR / "reports"
    reports_dir.mkdir(parents=True, exist_ok=True)
    stamp = finished.strftime("%Y%m%d_%H%M%S")
    report_path = reports_dir / f"{stamp}_change_report.md"
    question = str(state.get("question") or "（未填写）")
    scope = ", ".join(requested) if requested else "整个项目（常见文本源码、配置和文档）"
    summary = (
        "# 修改审计报告\n\n"
        f"- 本轮问题：{question}\n"
        f"- 开始时间：{state.get('started_at')}\n"
        f"- 完成时间：{finished.isoformat(timespec='seconds')}\n"
        f"- 审计范围：{scope}\n"
        f"- 文件变化：新增 {status_counts['新增']}，修改 {status_counts['修改']}，"
        f"删除 {status_counts['删除']}\n"
        f"- 文本行变化：+{total_added} / -{total_deleted}\n\n"
    )
    if changed_paths:
        report = summary + "\n".join(sections)
    else:
        report = summary + "本轮未检测到文件内容变化。\n"
    report_path.write_text(report, encoding="utf-8")
    baseline.unlink()
    print(f"报告已生成：{report_path}")
    print(
        f"共 {len(changed_paths)} 个文件变化："
        f"新增 {status_counts['新增']}，修改 {status_counts['修改']}，删除 {status_counts['删除']}；"
        f"文本行 +{total_added}/-{total_deleted}"
    )
    return 0


def status(args: argparse.Namespace) -> int:
    root = Path(args.root).resolve()
    baseline = state_path(root)
    if not baseline.exists():
        print("当前没有进行中的修改审计。")
        return 0
    state = load_json_gz(baseline)
    print(f"进行中：{state.get('question') or '（未填写问题）'}")
    print(f"开始时间：{state.get('started_at')}")
    print(f"基线文件数：{len(state.get('files', {}))}")
    return 0


def run_git(
    root: Path,
    *arguments: str,
    check: bool = True,
    echo: bool = True,
) -> subprocess.CompletedProcess[str]:
    command = ["git", "-C", str(root), *arguments]
    result = subprocess.run(
        command,
        text=True,
        encoding="utf-8",
        errors="replace",
        capture_output=True,
        check=False,
    )
    if echo and result.stdout.strip():
        print(result.stdout.strip())
    if echo and result.stderr.strip():
        print(result.stderr.strip(), file=sys.stderr)
    if check and result.returncode != 0:
        raise OSError(f"Git 命令失败（退出码 {result.returncode}）：git {' '.join(arguments)}")
    return result


def run_git_bytes(root: Path, *arguments: str) -> bytes:
    result = subprocess.run(
        ["git", "-C", str(root), *arguments],
        capture_output=True,
        check=False,
    )
    if result.returncode != 0:
        message = result.stderr.decode("utf-8", errors="replace").strip()
        raise OSError(
            f"Git 命令失败（退出码 {result.returncode}）：git {' '.join(arguments)}"
            + (f"\n{message}" if message else "")
        )
    return result.stdout


def project_repo_top(root: Path) -> Path | None:
    result = run_git(root, "rev-parse", "--show-toplevel", check=False, echo=False)
    if result.returncode != 0 or not result.stdout.strip():
        return None
    return Path(result.stdout.strip()).resolve()


def ensure_project_repo(root: Path) -> None:
    top_level = project_repo_top(root)
    if top_level == root:
        return
    if any((root / ".git").iterdir()) if (root / ".git").is_dir() else False:
        raise ValueError(
            f"{root / '.git'} 已有内容，但当前目录不是独立仓库；请先人工确认仓库结构。"
        )
    print("当前项目还不是独立 Git 仓库，正在初始化 main 分支……")
    run_git(root, "init", "-b", "main")


def require_project_repo(root: Path) -> None:
    top_level = project_repo_top(root)
    if top_level != root:
        raise ValueError(
            "当前目录还不是独立 Git 仓库。请先完成一次 release，再生成版本对比附件。"
        )


def extract_question(report: str) -> str:
    match = re.search(r"^- 本轮问题：(.+)$", report, flags=re.MULTILINE)
    return match.group(1).strip() if match else "项目修改"


def release(args: argparse.Namespace) -> int:
    root = Path(args.root).resolve()
    if not re.fullmatch(r"v\d+(?:\.\d+){1,3}(?:[-+][0-9A-Za-z.-]+)?", args.version):
        raise ValueError("版本号格式应类似 v0.1、v1.1.0 或 v1.2.0-beta.1")
    if not state_path(root).exists():
        print("没有本轮修改基线。请先运行 start，再运行 release。")
        return 2

    ensure_project_repo(root)
    existing_tag = run_git(
        root, "tag", "--list", args.version, echo=False,
    ).stdout.strip()
    if existing_tag:
        raise ValueError(f"Git 标签 {args.version} 已存在，请使用新的版本号")

    finish_args = argparse.Namespace(root=str(root), max_diff_lines=args.max_diff_lines)
    result = finish(finish_args)
    if result != 0:
        return result

    reports_dir = root / STATE_DIR / "reports"
    reports = sorted(reports_dir.glob("*_change_report.md"), key=lambda path: path.stat().st_mtime)
    if not reports:
        raise OSError("审计完成，但没有找到生成的报告")
    report_path = reports[-1]
    report_text = report_path.read_text(encoding="utf-8")
    report_details = report_text.removeprefix("# 修改审计报告\n\n")
    question = extract_question(report_text)
    date_text = dt.date.today().isoformat()

    versions_dir = root / "versions"
    versions_dir.mkdir(parents=True, exist_ok=True)
    version_path = versions_dir / f"{args.version}_{date_text}.md"
    if version_path.exists() and not args.force:
        raise ValueError(f"版本说明已存在：{version_path}；如需覆盖请加 --force")
    version_text = (
        f"# {args.version} 修改说明（{date_text}）\n\n"
        f"- 版本：{args.version}\n"
        f"- 日期：{date_text}\n"
        f"- 修改目标：{question}\n"
        f"- 完整审计报告：[`{report_path.name}`]"
        f"(../{STATE_DIR}/reports/{report_path.name})\n\n"
        "## 本次修改详情\n\n"
        f"{report_details}"
    )
    version_path.write_text(version_text, encoding="utf-8")
    print(f"版本说明已生成：{version_path}")

    run_git(root, "add", "-A", "--", ".")
    staged = run_git(root, "diff", "--cached", "--name-only", echo=False).stdout.strip()
    if not staged:
        print("没有可提交的项目变化。")
        return 2
    commit_message = args.message or f"{args.version}: {question}"
    run_git(root, "commit", "-m", commit_message)
    run_git(root, "tag", "-a", args.version, "-m", commit_message)
    print(f"已创建提交和标签：{args.version}")

    if args.no_push:
        print("已按 --no-push 保留在本地，尚未上传 GitHub。")
        return 0
    remotes = run_git(root, "remote", echo=False).stdout.split()
    if "origin" not in remotes:
        print("本地版本已完成，但还没有 origin 远程地址，因此未上传 GitHub。")
        print("配置方法：git remote add origin <你的 GitHub 仓库地址>")
        print(f"然后运行：git push -u origin main && git push origin {args.version}")
        return 0
    branch = run_git(root, "branch", "--show-current", echo=False).stdout.strip() or "main"
    run_git(root, "push", "-u", "origin", branch)
    run_git(root, "push", "origin", args.version)
    print(f"已上传 GitHub：分支 {branch}，标签 {args.version}")
    return 0


def safe_ref_name(ref: str) -> str:
    cleaned = re.sub(r"[^0-9A-Za-z._-]+", "_", ref).strip("._-")
    return cleaned or "version"


def compare(args: argparse.Namespace) -> int:
    root = Path(args.root).resolve()
    require_project_repo(root)
    base = args.version
    target = args.to
    for ref in [base] + ([] if target == "WORKTREE" else [target]):
        verified = run_git(
            root, "rev-parse", "--verify", f"{ref}^{{commit}}",
            check=False, echo=False,
        )
        if verified.returncode != 0:
            raise ValueError(f"找不到 Git 版本或提交：{ref}")

    diff_refs = [base] if target == "WORKTREE" else [base, target]
    name_status = run_git(
        root, "diff", "--name-status", "--find-renames", *diff_refs, "--", ".",
        echo=False,
    ).stdout
    stat = run_git(
        root, "diff", "--stat", *diff_refs, "--", ".", echo=False,
    ).stdout.strip()
    patch_bytes = run_git_bytes(root, "diff", "--binary", *diff_refs, "--", ".")

    stamp = dt.datetime.now().astimezone().strftime("%Y%m%d_%H%M%S")
    target_name = "working" if target == "WORKTREE" else safe_ref_name(target)
    package_name = f"{safe_ref_name(base)}_to_{target_name}_{stamp}"
    comparisons_dir = root / STATE_DIR / "comparisons"
    package_dir = comparisons_dir / package_name
    base_files_dir = package_dir / f"{safe_ref_name(base)}_files"
    package_dir.mkdir(parents=True, exist_ok=False)
    (package_dir / "changes.patch").write_bytes(patch_bytes)

    status_names = {
        "A": "当前版本新增",
        "M": "内容修改",
        "D": "当前版本删除",
        "R": "重命名",
        "C": "复制",
        "T": "文件类型变化",
    }
    rows: list[str] = []
    extracted = 0
    for line in name_status.splitlines():
        columns = line.split("\t")
        if len(columns) < 2:
            continue
        code = columns[0]
        kind = code[0]
        paths = columns[1:]
        display_path = " → ".join(f"`{path}`" for path in paths)
        rows.append(f"| {status_names.get(kind, code)} | {display_path} |")

        old_path = paths[0]
        if kind == "A":
            continue
        relative = Path(old_path)
        if relative.is_absolute() or ".." in relative.parts:
            continue
        old_content = run_git_bytes(root, "show", f"{base}:{old_path}")
        destination = base_files_dir / relative
        destination.parent.mkdir(parents=True, exist_ok=True)
        destination.write_bytes(old_content)
        extracted += 1

    base_info = run_git(
        root, "show", "-s", "--format=%h | %cs | %s", base, echo=False,
    ).stdout.strip()
    if target == "WORKTREE":
        target_info = "当前工作目录（包含已跟踪文件的未提交修改）"
    else:
        target_info = run_git(
            root, "show", "-s", "--format=%h | %cs | %s", target, echo=False,
        ).stdout.strip()
    rows_text = "\n".join(rows) if rows else "| 无变化 | — |"
    report = (
        "# 版本回滚对比附件\n\n"
        "> 本附件只用于检查和人工选择，不会修改、覆盖或回滚主程序。\n\n"
        f"- 对比起点：`{base}` — {base_info}\n"
        f"- 对比终点：`{target}` — {target_info}\n"
        f"- 旧版本文件附件数：{extracted}\n\n"
        "## 文件变化\n\n"
        "| 状态 | 文件 |\n"
        "| --- | --- |\n"
        f"{rows_text}\n\n"
        "## 变化统计\n\n"
        f"```text\n{stat or '没有检测到差异'}\n```\n\n"
        "## 附件内容\n\n"
        f"- `{safe_ref_name(base)}_files/`：发生变化的文件在旧版本中的原始内容；\n"
        "- `changes.patch`：机器可读的完整 Git 差异补丁；\n"
        "- `comparison.md`：本说明文件。\n\n"
        "如需恢复，请先人工对比旧版本文件和当前文件，再明确选择需要恢复的文件。"
        "本命令不会自动执行补丁，也不会调用 `git reset`。\n"
    )
    report_path = package_dir / "comparison.md"
    report_path.write_text(report, encoding="utf-8")

    zip_path = comparisons_dir / f"{package_name}.zip"
    with zipfile.ZipFile(zip_path, "w", compression=zipfile.ZIP_DEFLATED) as archive:
        for path in package_dir.rglob("*"):
            if path.is_file():
                archive.write(path, path.relative_to(package_dir))
    print(f"只读版本对比已完成，共 {len(rows)} 个文件变化。")
    print(f"对比说明：{report_path}")
    print(f"回滚附件包：{zip_path}")
    print("主程序没有被修改。")
    return 0


def build_parser() -> argparse.ArgumentParser:
    parser = argparse.ArgumentParser(
        description="对一次修改建立前后快照，并生成逐文件差异与影响分析报告。",
    )
    parser.add_argument("--root", default=".", help="项目根目录，默认是当前目录")
    subparsers = parser.add_subparsers(dest="command", required=True)

    start_parser = subparsers.add_parser("start", help="提问或修改前建立基线")
    start_parser.add_argument("--question", "-q", required=True, help="本轮问题或修改目标")
    start_parser.add_argument(
        "--paths", nargs="+",
        help="只审计指定的项目内文件或目录；默认扫描整个项目",
    )
    start_parser.add_argument("--force", action="store_true", help="覆盖尚未完成的基线")
    start_parser.set_defaults(func=start)

    finish_parser = subparsers.add_parser("finish", help="修改后生成报告")
    finish_parser.add_argument(
        "--max-diff-lines", type=int, default=400,
        help="每个文件最多写入报告的 diff 行数，默认 400",
    )
    finish_parser.set_defaults(func=finish)

    status_parser = subparsers.add_parser("status", help="查看是否有进行中的审计")
    status_parser.set_defaults(func=status)

    release_parser = subparsers.add_parser(
        "release",
        help="生成版本说明，自动提交、打标签，并在已配置 origin 时推送",
    )
    release_parser.add_argument("version", help="版本号，例如 v0.1 或 v1.1.0")
    release_parser.add_argument("-m", "--message", help="自定义 Git 提交说明")
    release_parser.add_argument(
        "--max-diff-lines", type=int, default=400,
        help="每个文件最多写入报告的 diff 行数，默认 400",
    )
    release_parser.add_argument("--no-push", action="store_true", help="只提交和打标签，不推送")
    release_parser.add_argument("--force", action="store_true", help="覆盖同名版本说明文件")
    release_parser.set_defaults(func=release)

    compare_parser = subparsers.add_parser(
        "compare",
        help="生成只读版本对比和回滚附件 ZIP，不修改主程序",
    )
    compare_parser.add_argument("version", help="要取出并对比的旧版本，例如 v0.1")
    compare_parser.add_argument(
        "--to", default="WORKTREE",
        help="对比终点，默认是当前工作目录；也可指定另一个版本，例如 v0.2",
    )
    compare_parser.set_defaults(func=compare)
    return parser


def main() -> int:
    parser = build_parser()
    args = parser.parse_args()
    try:
        return int(args.func(args))
    except (OSError, ValueError, json.JSONDecodeError) as exc:
        print(f"错误：{exc}", file=sys.stderr)
        return 1


if __name__ == "__main__":
    sys.exit(main())
