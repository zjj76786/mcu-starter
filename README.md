# mcu-starter

嵌入式 C 项目的最小可运行骨架，用来把 GitHub 的完整协作流程（分支、Issue、PR、CI）跑通一遍。

## 项目结构

```
src/            业务代码
  ring_buffer.c  环形缓冲区（典型 MCU 收发缓冲）
  main.c         本地可运行的演示程序
tests/          单元测试（PC 上跑，不依赖硬件）
.github/
  workflows/    GitHub Actions：每次 push/PR 自动编译 + 跑测试
  ISSUE_TEMPLATE/  Issue 模板
  PULL_REQUEST_TEMPLATE.md
```

## 本地构建

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build
./build/demo            # 演示程序
ctest --test-dir build --output-on-failure   # 单元测试
```

Windows（CMake + MinGW/MSVC）：

```powershell
cmake -S . -B build
cmake --build build --config Debug
ctest --test-dir build -C Debug --output-on-failure
```

## 工作流约定

- `main` 分支受保护，只能通过 PR 合入，禁止直接 push。
- 分支命名：`feat/xxx`、`fix/xxx`、`chore/xxx`。
- 提交信息用 Conventional Commits：`feat: 增加环形缓冲复位接口`。
- 合入前必须：CI 全绿 + 至少 1 人 review。

## 许可证

内部学习用途，未设许可证。
