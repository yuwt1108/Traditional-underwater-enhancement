# 水下图像增强与偏振复原

根据输入选择程序。三种方法均可在 CPU 上运行，无需训练或下载权重。

| 手里的数据 | 选择 | 核心处理 |
| --- | --- | --- |
| 一张彩色图，或单独一张 0° 图 | [强度增强（RGB）](intensity/) | 分通道 SmoothCLAHE、归一化、明暗保护拉伸 |
| 同一场景的 3 张或 4 张偏振图 | [偏振 B](polarization/B/) | 标准 CLAHE + 偏振复原 |
| 同一组偏振图，想比较平滑增强效果 | [偏振 S4](polarization/S4/) | SmoothCLAHE + 偏振复原 |

## 实拍对比

每行是同一场景。强度增强只用左侧的 0° 图，偏振 B 和 S4 使用同组 0°、45°、90°、135° 四张图。点击图片可查看 1224 × 1024 大图。

| 处理前 · 0° | 强度增强 | 偏振 B | 偏振 S4 |
| :---: | :---: | :---: | :---: |
| [![target 0](examples/target-0.jpg)](examples/target-0.jpg) | [![target rgb](examples/target-rgb.jpg)](examples/target-rgb.jpg) | [![target B](examples/target-B.jpg)](examples/target-B.jpg) | [![target S4](examples/target-S4.jpg)](examples/target-S4.jpg) |
| [![low-light 0](examples/low-light-0.jpg)](examples/low-light-0.jpg) | [![low-light rgb](examples/low-light-rgb.jpg)](examples/low-light-rgb.jpg) | [![low-light B](examples/low-light-B.jpg)](examples/low-light-B.jpg) | [![low-light S4](examples/low-light-S4.jpg)](examples/low-light-S4.jpg) |
| [![bottom 0](examples/bottom-0.jpg)](examples/bottom-0.jpg) | [![bottom rgb](examples/bottom-rgb.jpg)](examples/bottom-rgb.jpg) | [![bottom B](examples/bottom-B.jpg)](examples/bottom-B.jpg) | [![bottom S4](examples/bottom-S4.jpg)](examples/bottom-S4.jpg) |
| [![rock 0](examples/rock-0.jpg)](examples/rock-0.jpg) | [![rock rgb](examples/rock-rgb.jpg)](examples/rock-rgb.jpg) | [![rock B](examples/rock-B.jpg)](examples/rock-B.jpg) | [![rock S4](examples/rock-S4.jpg)](examples/rock-S4.jpg) |

前两组可观察标靶线条和暗部噪声，后两组可观察水底纹理和颜色变化。示例取自 2_Light，展示图统一转为 JPEG。

## 快速开始

准备 CMake 3.16+、C++17 编译器、OpenCV 4 开发包和 OpenMP。以下命令从仓库根目录执行。

**普通彩色图**　以 Windows PowerShell 和 Visual Studio 为例。

~~~powershell
cmake -S . -B build/RGB
cmake --build build/RGB --config Release
.\build\RGB\intensity\Release\demo_images.exe input.jpg rgb.png
~~~

**偏振图**　按角度顺序传入同尺寸、已对齐的图像。三角度输入和 B、S4 对照方法见 [偏振指南](polarization/)。

~~~powershell
cmake -S polarization/S4 -B build/S4
cmake --build build/S4 --config Release
.\build\S4\Release\shen.exe 0.jpg 45.jpg 90.jpg 135.jpg s4.png
~~~

输出请使用新的 PNG 文件名。若 CMake 找不到 OpenCV，在配置命令后加上指向 OpenCVConfig.cmake 所在目录的参数，例如 `-DOpenCV_DIR=C:/opencv/build`。Windows 运行时还需将 OpenCV 的 DLL 目录加入 PATH。

[RGB 视频与可选模型](intensity/README.md) · [偏振版本差异与已知限制](polarization/README.md)
