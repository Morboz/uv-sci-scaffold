# Pre-commit 代码质量管理设置指南

本项目已配置 pre-commit 来自动化 Python 和 C++ 代码质量检查。

## 快速开始

### 1. 安装依赖
```bash
uv sync --group dev
```

### 2. 安装 Git hooks
```bash
make install-hooks
```

### 3. 提交代码测试
现在当你提交代码时，pre-commit 会自动运行所有检查。

## 手动运行检查

### 运行所有检查
```bash
make pre-commit          # 在所有文件上运行 pre-commit hooks
make all                 # 运行所有代码质量检查和测试
```

### 单独运行检查
```bash
make format              # 格式化 Python 代码
make format-cpp          # 格式化 C++ 代码
make lint                # Python 代码检查
make lint-cpp            # C++ 代码检查
make test                # 运行测试
```

## 包含的代码质量工具

### Python
- **ruff**: 代码格式化和 linting
- **bandit**: 安全漏洞扫描
- **mypy**: 静态类型检查

### C++
- **clang-format**: 代码格式化 (遵循 .clang-format 配置)
- **clang-tidy**: 静态分析 (遵循 .clang-tidy 配置)

### 通用检查
- 文件末尾换行符检查
- 尾随空格检查
- YAML/JSON/TOML 语法检查
- 大文件检查
- 合并冲突检查

## 配置文件

- `.pre-commit-config.yaml`: Pre-commit hooks 配置
- `.clang-format`: C++ 代码格式化配置
- `.clang-tidy`: C++ 静态分析配置
- `.cmake-format`: CMake 文件格式化配置
- `pyproject.toml`: Python 工具配置 (ruff, mypy, bandit)

## 跳过检查 (不推荐)

如果需要跳过 pre-commit 检查：
```bash
git commit --no-verify -m "commit message"
```

## 故障排除

### Pre-commit 运行缓慢
首次运行时，pre-commit 需要下载和设置各种工具环境，这可能需要几分钟。后续运行会快很多。

### 某个 hook 失败
1. 查看错误信息了解失败原因
2. 手动运行对应的工具修复问题
3. 或者使用 `make pre-commit` 自动修复可修复的问题

### 更新 hooks
```bash
uv run pre-commit autoupdate
git add .pre-commit-config.yaml
git commit -m "Update pre-commit hooks"
```

## 自定义配置

可以通过修改以下文件来自定义代码质量规则：
- 修改 `pyproject.toml` 中的 `[tool.ruff]`、`[tool.mypy]`、`[tool.bandit]` 部分
- 修改 `.clang-format` 和 `.clang-tidy` 文件
- 修改 `.pre-commit-config.yaml` 添加或移除 hooks
