# 水下偏振图像复原 · Shen S4 · SmoothCLAHE

S4 在 [原 B 版](../B/) 上替换了强度增强步骤。构建出的 shen 默认运行 S4。命令行入口 src/main.cpp 支持三角度实拍和四角度转换。算法在 CPU 上运行，无需模型权重、CUDA 或 TensorRT。

## 编译

以下命令在 Polarization/S4 目录中执行。[返回方法总览](../../README.md)

需要 C++17、CMake 3.16 以上、OpenCV 4 开发包和 omp.h。Windows 可使用 Visual Studio 2019 的 C++ 工作负载。按实际安装位置指定 OpenCV_DIR，将 OpenCV 的 DLL 目录加入 PATH。

~~~powershell
cmake -S . -B build -A x64 -DOpenCV_DIR=C:/opencv/build
cmake --build build --config Release
~~~

Linux 使用 GCC 和 OpenCV 开发包。

~~~bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
~~~

## 输入和输出

同组图片需来自同一场景、对齐且尺寸相同，宽高为偶数且至少 64 像素。最后一个参数为新的 PNG 文件名，请提前创建父目录。Linux 下将下列程序路径换为 ./build/shen。

~~~powershell
# 实拍 0°、60°、120°
.\build\Release\shen.exe 0.jpg 60.jpg 120.jpg result3.png

# 实拍 0°、45°、90°、135°
.\build\Release\shen.exe 0.jpg 45.jpg 90.jpg 135.jpg result4.png
~~~

四角度模式保留实拍 0°。对各颜色通道，令 M = (I0 + I45 + I90 + I135)/4 − (I0 − I90)/4，Δ = √3 × (I45 − I135)/4。将 M + Δ 和 M − Δ 分别转换为 8 位的 60° 和 120° 估计图。报告实验时应注明合成角度。

## 复原流程

1. 图像宽高缩至 50%，按颜色通道计算 Stokes 分量 I、Q、U。
2. calculateIQU 调用 src/smooth_clahe.cpp 中的 SmoothCLAHE，clipLimit 为 4.0，块大小为 32×32 像素，开启 LUT 空域平滑和双线性插值。强度 I 乘 128 转为 8 位，增强后除以 128 转回浮点。Q、U 不做 CLAHE。块数按工作图像尺寸向下取整。对于 612×512 工作图，最右 4 列不参与直方图统计，映射仍覆盖全图。
3. 用增强后的 I 计算 (Q² + U²)/I²，执行背景光搜索和散射光估计。散射光参数为 2.5，透射率下限为 0.1。
4. 逐通道反演、归一化并合并。入口将复原图放大回输入尺寸保存。没有附加 Gamma 校正或神经网络增强。

## 复现和限制

Windows MSVC 2019 + OpenCV 4.8.0 已编译测试。2_Light 的 14 组输出与 S4 实验结果的 SHA-256 全部一致，其中一组使用估算的 0° 输入。仓库不含实验图片。

为复现实验保留了原实现的已知问题。calculateIQU 在部分单通道矩阵使用 index + 1 和 index + 2，可能跨行或越界。偏振度计算的分母缺少零值保护，暗区可能出现非有限值。建议仅用于受控实验，正式部署前修正并重新评估。编译时可能提示 MIN、MAX 宏重定义。

原项目的 MIT 许可及版权声明见 LICENSE。
