# 第二届退役杯

第二届退役杯（endsky / flower / matrix / trans）标准程序、对拍暴力与数据生成器。

## 题面与题解

- 题面：[Markdown](<第二届 退役杯.md>) / [PDF](<第二届 退役杯.pdf>)
- 题解：[Markdown](<退役杯2 题解.md>) / [PDF](<退役杯2 题解.pdf>)

## 题目与文件

| 题目 | 标准程序 | 对拍暴力 | 数据生成器 |
| --- | --- | --- | --- |
| endsky | `endsky.cpp` | `endsky_f.cpp` | `endsky_m.cpp` |
| flower | `flower.cpp` | — | `flower_m.cpp` |
| matrix | `matrix.cpp` | — | — |
| trans | `trans.cpp` | — | — |

- `*_m.cpp` 为数据生成器，默认输出到标准输出。
- `endsky_f.cpp` 为小数据对拍用暴力程序。

## 编译与生成数据

```bash
g++ -std=c++17 -O2 -o endsky endsky.cpp
g++ -std=c++17 -O2 -o endsky_m endsky_m.cpp
./endsky_m > 1.in
./endsky < 1.in > 1.out
```

## 数据说明

本仓库不包含测试数据、选手提交源码及评测结果，仅保留数据生成器源码。

## License

GPL-3.0-only，详见 [LICENSE](LICENSE)。
