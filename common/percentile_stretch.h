#pragma once
#include <opencv2/core.hpp>

// One histogram and one tone curve for all three channels.
inline void percentileStretch(const cv::Mat& src, cv::Mat& dst,
                              double lo_percent = 1.0, double hi_percent = 99.0,
                              bool protectHighlights = true, bool protectShadows = true)
{
    CV_Assert(src.type() == CV_8UC3);
    const int N = src.rows * src.cols;

    // 三通道合并直方图（共用一套阈值的关键：单条 LUT 作用于全部通道）
    int hist[256] = { 0 };
    for (int i = 0; i < N; ++i)
    {
        const cv::Vec3b& v = src.at<cv::Vec3b>(i);
        hist[v[0]]++;
        hist[v[1]]++;
        hist[v[2]]++;
    }

    // 分位数阈值：lo 取累计 ≤ lo_percent 的最后一个 bin，hi 取累计 ≥ hi_percent 的第一个 bin
    const long total = (long)N * 3;
    const long targetLo = (long)(total * lo_percent / 100.0);
    const long targetHi = (long)(total * hi_percent / 100.0);
    int lo = 0, hi = 255;
    long cum = 0;
    for (int b = 0; b < 256; ++b)
    {
        cum += hist[b];
        if (cum <= targetLo) lo = b;
        if (cum >= targetHi) { hi = b; break; }
    }
    if (hi <= lo) { dst = src.clone(); return; }   // 退化情况（分布无跨度），原样返回

    // 高光保护时 hi 映射到 hi_out 而非 255，留出 5 级灰度给高光区软过渡，保证曲线单调不回折
    const double hi_out = 250.0;
    const double lo_out = 15.0;                                  // 暗部保护：lo 映射到 15 而非 0
    const double scale = (hi_out - lo_out) / (double)(hi - lo);
    uchar lutArr[256];
    if (protectShadows && lo > 0)
    {
        // 暗部软保护：v ∈ [0, lo] 线性 0→lo_out，纯保暗部层次；与拉伸段在 lo 处连续
        for (int v = 0; v <= lo; ++v) lutArr[v] = (uchar)(lo_out * v / (double)lo + 0.5);
    }
    else
    {
        for (int v = 0; v <= lo; ++v) lutArr[v] = 0;                              // 低分位以下压到 0
    }
    for (int v = lo + 1; v <= hi; ++v) lutArr[v] = (uchar)(lo_out + (v - lo) * scale + 0.5); // lo~hi 线性拉伸
    if (protectHighlights && hi < 255)
    {
        const double ramp = (255.0 - hi_out) / (255 - hi);                        // 高光区线性过渡到 255
        for (int v = hi + 1; v <= 255; ++v) lutArr[v] = (uchar)(hi_out + (v - hi) * ramp + 0.5);
    }
    else
    {
        for (int v = hi + 1; v <= 255; ++v) lutArr[v] = 255;                      // 纯百分比拉伸：高光截断
    }

    cv::Mat lut(1, 256, CV_8UC1, lutArr);
    cv::LUT(src, lut, dst);
}
