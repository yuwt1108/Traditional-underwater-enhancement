# 水下图像与视频增强

按手里的数据选择程序。普通相机的单张彩色照片或视频走 RGB 路线。同一场景、同一时刻的多角度偏振图像走偏振路线。

| 输入 | 方法与入口 | 处理方式 | 模型权重 |
| --- | --- | --- | --- |
| 单张 RGB 图或视频帧 | [非偏振增强](RGB.md) · [Demo](Demo/) | 逐通道 SmoothCLAHE、归一化和带明暗保护的拉伸 | 传统增强无需权重 |
| 多角度偏振图 | [偏振 B](Polarization/B/) | 标准 CLAHE，限制值 3，8×8 分区，然后估计散射光与透射率 | 无需权重 |
| 多角度偏振图 | [偏振 S4](Polarization/S4/) | SmoothCLAHE，限制值 4，32×32 像素块，开启映射表平滑及双线性插值 | 无需权重 |

## 01　非偏振 RGB

原有源码、示例和模型仍在 [Demo](Demo/)，根目录 CMake 仍构建该项目。模型辅助的 3D LUT 调色和自适应校准使用 [exported_models](Demo/exported_models/) 中的文件。编译依赖、视频处理流程和验证范围见 [RGB 使用指南](RGB.md)。

## 02　偏振复原

[B](Polarization/B/README.md) 和 [S4](Polarization/S4/README.md) 各自独立构建。两者均可输入 0°、60°、120° 三张实拍图，或从 0°、45°、90°、135° 四张实拍图估算所需角度。只有一张 0° 照片时请选择上面的 RGB 路线。

以下示例在仓库根目录执行，需安装 OpenCV 4 开发包、CMake 和 C++17 编译器。两个程序都叫 shen，使用不同构建目录可避免混淆。

~~~sh
cmake -S Polarization/B -B build/B -DCMAKE_BUILD_TYPE=Release
cmake --build build/B --config Release
cmake -S Polarization/S4 -B build/S4 -DCMAKE_BUILD_TYPE=Release
cmake --build build/S4 --config Release
~~~

使用同一组已对齐的图像进行对照。在 Windows 的 Visual Studio 生成器下，程序位于各构建目录的 Release 子目录。

~~~powershell
.\build\B\Release\shen.exe 0.jpg 45.jpg 90.jpg 135.jpg result_B.png
.\build\S4\Release\shen.exe 0.jpg 45.jpg 90.jpg 135.jpg result_S4.png
~~~

偏振版本保留实验实现中的索引越界和暗区除零风险。请先阅读各目录的复现限制。许可声明分别保留在 [B/LICENSE](Polarization/B/LICENSE) 和 [S4/LICENSE](Polarization/S4/LICENSE)。
