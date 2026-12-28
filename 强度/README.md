# 单图 RGB 增强

[返回首页](../README.md) · [单图入口](demo_images.cpp) · [增强实现](dehaze_old.cpp)

`demo_images` 读取一张彩色图，按原尺寸输出 PNG。它逐通道执行 SmoothCLAHE（限制值 16，64×64 像素块），再做归一化和带明暗保护的[联合百分位拉伸](../common/percentile_stretch.h)。当前流程未调用物理去雾或模型推理。

## Linux 单图示例

从仓库根目录执行。Windows 命令见[首页](../README.md)。

~~~sh
cmake -S . -B build/RGB -DCMAKE_BUILD_TYPE=Release
cmake --build build/RGB
./build/RGB/强度/demo_images input.jpg rgb.png
~~~

## 视频与可选模块

[视频示例](demo_video.cpp) 和[批处理备份](demo_TSA.cpp) 不参加默认构建。批处理备份全部为注释。

视频示例需单独链接 OpenCV、OpenMP、线程库和 LibTorch，并加入 demo_video.cpp、dehaze_old.cpp、smooth_clahe.cpp 和 lut_batch_processor.cpp。设置 input_video_path、out_folder 和 enhance_video_name，从 强度 目录运行。预览时按 Esc 退出。

| 可选功能 | 代码 | [模型与数据](exported_models/) |
| --- | --- | --- |
| 3D LUT 调色 | [lut_batch_processor.cpp](lut_batch_processor.cpp) | classifier_sRGB.pt 和 sRGB LUT 文件 |
| 自适应校准 | [adaptive_calibration_processor.cpp](adaptive_calibration_processor.cpp) | adaptive_calibration_exp001.ts.pt |

视频示例仍会初始化 LUT 模块，实际调色调用已注释，自适应校准未接入。视频与模型推理尚未做端到端验证。
