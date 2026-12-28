# B · 标准 CLAHE

[编译与输入格式](../README.md) · [命令行入口](src/main.cpp) · [复原代码](src/polarizedDehaze.cpp) · [许可](LICENSE)

作为偏振对照组，B 对每个颜色通道的强度 I 调用 OpenCV CLAHE，限制值为 3，网格为 8×8。使用同一组图片可与 [S4](../S4/) 比较。
