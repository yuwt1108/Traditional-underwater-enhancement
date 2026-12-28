# S4 · SmoothCLAHE

[编译与输入格式](../README.md) · [命令行入口](src/main.cpp) · [复原代码](src/polarizedDehaze.cpp) · [许可](LICENSE)

S4 在 [B](../B/) 的强度增强阶段使用 [SmoothCLAHE](src/smooth_clahe.cpp)。限制值为 4，块大小为 32×32 像素，开启映射表空间平滑和双线性插值。

复原后的三个通道先各自归一化，再合并为 8 位彩色图，调用与[强度版](../../强度/)共用的 [percentileStretch](../../common/percentile_stretch.h)。三通道共用直方图和一条映射曲线，参数为 `1.0, 99.0, true, true`。这一步替换原来的逐通道拉伸，未叠加 Gamma 校正。

从仓库根目录构建时请保留 `common/`。
