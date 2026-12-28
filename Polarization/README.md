# 偏振复原

[返回首页](../README.md) · [B 源码](B/src/) · [S4 源码](S4/src/)

| 版本 | 强度增强 | 参数 |
| --- | --- | --- |
| [B](B/) | OpenCV CLAHE | 限制值 3，8×8 个分区 |
| [S4](S4/) | SmoothCLAHE | 限制值 4，32×32 像素块，映射表平滑与双线性插值 |

两版都先将宽高缩至 50%，增强各通道的 Stokes 强度 I，再估计散射光与透射率，最后将复原图放大到输入尺寸。Q、U 不做 CLAHE。B 在复原后逐通道拉伸，两端各截约 2%。S4 合并三通道后调用与强度版共用的 [percentileStretch](../common/percentile_stretch.h)，取第 1 和第 99 百分位并保护明暗两端。两版均未启用输出 Gamma 校正。

## 用同一组图对比

从仓库根目录运行。输入须对齐、尺寸相同，宽高均为偶数且至少 64 像素。请使用已存在的输出目录和新的 PNG 文件名。

~~~powershell
foreach ($v in 'B','S4') {
    cmake -S "Polarization/$v" -B "build/$v"
    cmake --build "build/$v" --config Release
    & ".\build\$v\Release\shen.exe" 0.jpg 60.jpg 120.jpg "result_$v.png"
}
~~~

四角度输入时，将上面的三个输入文件换成 `0.jpg 45.jpg 90.jpg 135.jpg`。Linux 单配置构建可在配置时加 `-DCMAKE_BUILD_TYPE=Release`，运行 `./build/B/shen` 或 `./build/S4/shen`。

## 复现注意事项

- 四角度模式保留实拍 0°。令 M = (I₀ + I₄₅ + I₉₀ + I₁₃₅)/4 − (I₀ − I₉₀)/4，Δ = √3 × (I₄₅ − I₁₃₅)/4。M + Δ、M − Δ 分别是 60°、120° 的估算值。报告实验时请注明输入来源。
- 两版沿用实验源码。calculateIQU 中部分单通道索引可能越界，暗区偏振度计算缺少除零保护。正式部署前应修正并重新验证。
- S4 按整块统计直方图。例如 612×512 的工作图最右 4 列不参与统计，输出仍覆盖全图。

许可声明见 [B/LICENSE](B/LICENSE) 和 [S4/LICENSE](S4/LICENSE)。
