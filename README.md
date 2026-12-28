# 水下图像增强与偏振复原

根据输入选择程序。三种方法均可在 CPU 上运行，无需训练或下载权重。

| 手里的数据 | 选择 | 核心处理 |
| --- | --- | --- |
| 一张彩色图，或单独一张 0° 图 | [RGB 增强](Demo/) | 分通道 SmoothCLAHE、归一化、明暗保护拉伸 |
| 同一场景的 3 张或 4 张偏振图 | [偏振 B](Polarization/B/) | 标准 CLAHE + 偏振复原 |
| 同一组偏振图，想比较平滑增强效果 | [偏振 S4](Polarization/S4/) | SmoothCLAHE + 偏振复原 |

## 快速开始

准备 CMake 3.16+、C++17 编译器、OpenCV 4 开发包和 OpenMP。以下命令从仓库根目录执行。

**普通彩色图**　以 Windows PowerShell 和 Visual Studio 为例。

~~~powershell
cmake -S . -B build/RGB
cmake --build build/RGB --config Release
.\build\RGB\Demo\Release\demo_images.exe input.jpg rgb.png
~~~

**偏振图**　按角度顺序传入同尺寸、已对齐的图像。三角度输入和 B、S4 对照方法见 [偏振指南](Polarization/)。

~~~powershell
cmake -S Polarization/S4 -B build/S4
cmake --build build/S4 --config Release
.\build\S4\Release\shen.exe 0.jpg 45.jpg 90.jpg 135.jpg s4.png
~~~

输出请使用新的 PNG 文件名。若 CMake 找不到 OpenCV，在配置命令后加上指向 OpenCVConfig.cmake 所在目录的参数，例如 `-DOpenCV_DIR=C:/opencv/build`。Windows 运行时还需将 OpenCV 的 DLL 目录加入 PATH。

[RGB 视频与可选模型](Demo/README.md) · [偏振版本差异与已知限制](Polarization/README.md)
