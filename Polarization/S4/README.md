# S4 · SmoothCLAHE

[编译与输入格式](../README.md) · [命令行入口](src/main.cpp) · [复原代码](src/polarizedDehaze.cpp) · [许可](LICENSE)

S4 在 [B](../B/) 的强度增强阶段使用 [SmoothCLAHE](src/smooth_clahe.cpp)。限制值为 4，块大小为 32×32 像素，开启映射表空间平滑和双线性插值。
