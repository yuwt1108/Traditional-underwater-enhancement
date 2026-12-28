#pragma once
#include <opencv2/opencv.hpp>
#include <opencv2/imgproc/imgproc.hpp>
#include <opencv2/highgui.hpp>
// #include <opencv2/ximgproc.hpp>
#include <thread>
#include <vector>
#include <omp.h>
#include <time.h>

using namespace std;
using namespace cv;

#define MAX(a, b) (a>b?a:b)
#define MIN(a, b) (a<b?a:b)

/*
*   作者  ：李钢强
* 更新时间：2025.12.11
* 修改方向：总光强图像进行CLAHE处理，以及大气偏振角采用四叉树计算均值后计算结果
* 效率提升：
* 其他说明：经过RGB三个通道的拆分，成员函数会分别处理RGB三个通道。成员函数参数为了便于显示，不特别针对某个通道。
* 相较于2025.1.20的变化：
*     最重要的变化：
*		总光强图像进行CLAHE处理
        大气偏振角采用四叉树计算均值后计算结果
*     为了并行进行的妥协：
* 1、DOP的最大值选取逐通道的最大值，而非全局最大值
* 2、估计无穷远处的大气光强，三个通道选择的可能不是同一片区域
* 3、大气光强是三通道的，而非各通道的最大值（但其实，按照理论公式来说，确实应该是三通道的）
* 4、重建的无雾图像逐通道求解之后，再合并为三通道的图像
*/

// 区域内的统计信息，区域内三通道的均值和标准差信息
struct RegionStats{
	cv::Scalar mean;
	cv::Scalar stddev;
};


class PolarizedDehazing {
public:
/****************构造函数，为私有变量赋值****************
* 函数功能: 利用输入参数，为类的私有变量 
* 
* ****************输入****************
* img0   : 0°偏振角图像，Mat数据，uint8类型
* img45  : 45°偏振角图像，Mat数据，uint8类型
* img90  : 90°偏振角图像，Mat数据，uint8类型
* img135  : 135°偏振角图像，Mat数据，uint8类型
* scale   ：图像缩放尺度，float类型，一般小于1，可以设置0.5
* 
*/
	PolarizedDehazing(Mat img0, Mat img60, Mat img120, float scale);
	// PolarizedDehazing(Mat img0, Mat img45, Mat img90, Mat img135, float scale);

/****************析构函数****************
	函数功能:析构函数
*/
	~PolarizedDehazing();

/****************计算stokes矢量****************
* 函数功能: 计算stokes矢量，估计大气偏振角
* 
* ****************输入****************
* img0   : 0°偏振角图像，Mat数据，uint8类型
* img60  : 60°偏振角图像，Mat数据，uint8类型
* img120 : 120°偏振角图像，Mat数据，uint8类型
* 
* ****************计算的参数****************
* I     : stokes分量，总光强成分，Mat数据，float类型
* Q     : stokes分量，0°与60°、120°差值成分，Mat数据，float类型
* U     : stokes分量，60°与120°差值成分，Mat数据，float类型
* DOP   : 图像偏振度
* AOP   : 图像偏振角
* theta : 大气偏振角
* 
*/
	void GetStokesVector(
		//Mat& img0,
		//Mat& img60,
		//Mat& img120,
		//Mat& I, Mat& Q, Mat& U,
		//Mat& DOP, Mat& AOP,
		//vector<float>& theta
	);

/****************计算stokes矢量****************
* 函数功能: 利用输入参数，为类的私有变量
*
* ****************输入****************
* img0   : 0°偏振角图像，Mat数据，float类型
* img60  : 60°偏振角图像，Mat数据，float类型
* img120 : 120°偏振角图像，Mat数据，float类型
*
* ****************计算的参数****************
* I     : stokes分量，总光强成分，Mat数据，float类型
* Q     : stokes分量，0°与60°、120°差值成分，Mat数据，float类型
* U     : stokes分量，60°与120°差值成分，Mat数据，float类型
*
*/
	void calculateIQU(
		//Mat& img0,
		//Mat& img60,
		//Mat& img120,
		//Mat& I, Mat& Q, Mat& U
		int N
	);

/****************计算图像偏振度****************
* 函数功能: 计算图像偏振度
*
* ****************输入****************
* I     : stokes分量，总光强成分，Mat数据，float类型
* Q     : stokes分量，0°与60°、120°差值成分，Mat数据，float类型
* U     : stokes分量，60°与120°差值成分，Mat数据，float类型
*
* ****************计算的参数****************
* DOP   : 图像偏振度
*
*/
	void calculateDOP(
		//Mat I, Mat Q, Mat U,
		//Mat& DOP
		int N
	);

/****************估计大气偏振角****************
* 函数功能: 估计大气偏振角
*
* ****************输入****************
* Q     : stokes分量，0°与60°、120°差值成分，Mat数据，float类型
* U     : stokes分量，60°与120°差值成分，Mat数据，float类型
*
* ****************计算的参数****************
* theta : 大气偏振角
*
*/
	void GetAirPolarizationTheta(
		//Mat Q, Mat U,
		//float theta
		int N
	);

/****************计算大气光强****************
* 函数功能: 计算大气光强
*
* ****************输入****************
* img0  : 0°偏振角图像，Mat数据，float类型
* I     : stokes分量，总光强成分，Mat数据，float类型
* Q     : stokes分量，0°与60°、120°差值成分，Mat数据，float类型
* U     : stokes分量，60°与120°差值成分，Mat数据，float类型
* DOP   : 图像偏振度
* theta : 大气偏振角
*
* ****************计算的参数****************
* A     : 大气光强
*
*/
	void GetAirDistribution(
		//const Mat img0,
		//const Mat I, const Mat Q, const Mat U,
		//const Mat DOP,
		//vector<float>& theta,
		//Mat& A
		int N
	);

/****************计算大气光强偏振分量****************
* 函数功能: 计算大气光中具有偏振特性的部分的光强
*
* ****************输入****************
* img0  : 0°偏振角图像，Mat数据，float类型
* I     : stokes分量，总光强成分，Mat数据，float类型
* DOP   : 图像偏振度
* theta : 大气偏振角
*
* ****************计算的参数****************
* Ap    : 大气光中具有偏振特性的部分的光强
*
*/
	void calculateAp(
		//Mat img0, Mat I, Mat DOP,
		//Mat& Ap
		int N
	);

/****************计算无穷远处的大气光强****************
* 函数功能: 计算无穷远处的大气光强，按照通道分别计算R、G、B三通道无穷远处的大气光强
*
* ****************输入****************
* ID    : 缩放后的stokes分量，总光强成分S0，Mat数据，float类型
* QD    : 缩放后的stokes分量，总光强成分S1，Mat数据，float类型
* UD    : 缩放后的stokes分量，总光强成分S2，Mat数据，float类型

*
* ****************计算的参数****************
* AL    : 无穷远处的大气光强
*
*/
	void GetAirofLongDistance(
		const Mat ID,
		const Mat QD,
		const Mat UD,
		int N
	);


	// void GetAirofLongDistance(
	// 	const Mat ID, 
	// 	const Mat QD, 
	// 	const Mat UD, 
	// 	int N, 
    //     Mat* debugImage,  
    //     std::vector<cv::Rect>* debugRects,
    // 	int offsetX = 0, 
	// 	int offsetY = 0
	// );

/****************重建无雾场景下的图像****************
* 函数功能: 重建无雾场景下的图像
*
* ****************输入****************
* I     : stokes分量，总光强成分，Mat数据，float类型
* A     : 大气光强
* AL    : 无穷远处的大气光强
*
* ****************计算的参数****************
* J     : 重建无雾场景下的图像
*
*/
	void ReconstructImage(
		//Mat I,
		//Mat A,
		//vector<float> AL,
		//Mat& J
		int N
	);

/****************Matlab imadjust函数实现****************
* * 函数功能: 图像像素的前1%和后1%饱和处理，将饱和界限之间的像素值线性映射到 0 和 255
*
* ****************输入****************
* input     : 输入图像，单通道，范围在0到1之间
*
* ****************输出****************
* output    ：输出图像，单通道，重新映射后的图像，范围在0到255之间
* 
*/
	void imadjust(
		const Mat input,
		Mat& output
	);
	void imadjust_new(cv::Mat input, cv::Mat& output);

/****************计算stokes矢量****************
* 函数功能: 利用输入参数，为类的私有变量
*
* ****************输入****************
* img0   : 0°偏振角图像，Mat数据，float类型
* img60  : 60°偏振角图像，Mat数据，float类型
* img120 : 120°偏振角图像，Mat数据，float类型
*
* ****************计算的参数****************
* adjustJ: 重建的无雾图像，经过imadjust函数处理
*
*/
	void polarizationDehazeImage(
		//Mat img0,
		//Mat img60,
		//Mat img120,
		//Mat& adjustJ
	);

	void makeDepth32f(cv::Mat& source, cv::Mat& output);
	void mynorm(cv::Mat& source, cv::Mat& output);
	// void guide_filter_three_channels(cv::Mat& source, cv::Mat& guided_image, cv::Mat& output, int radius, double epsilon);
	// bilateral filter
	void bilateral_filter(cv::Mat& source, cv::Mat& output, int d = 15, double sigma_color = 100.0, double sigma_space = 100.0);
	bool my_guidedFilter_oneChannel(Mat& srcImg, Mat& guideImg, Mat& dstImg, int rad = 9, double eps = 0.01);
	// optimized_guidedFilter: use less time
	bool optimized_guidedFilter(Mat& srcImg, Mat& guideImg, Mat& dstImg, int rad, double eps);
	bool optimized_guidedFilter_yuv(Mat& srcImg, Mat& guideImg, Mat& dstImg, int rad, double eps);
	void polarizationGuidedEnhance();
	void applyGammaWithOpenCVLUT(Mat& mJr, Mat& mJg, Mat& mJb, float gamma = 0.7f);

	void redChannelCompensation(const cv::Mat& inputImage, cv::Mat& outputImage);

	void imadjust_common(cv::Mat input, cv::Mat& output);
	void get_Aop_freq(const cv::Mat Qimage, const cv::Mat Uimage, int N);

	Mat OutPutJ() {
		return mJ;
	}

	// 20251219
	RegionStats computeRegionStats(const cv::Mat& src, const cv::Rect& roi);
	float computeSmoothness(const cv::Mat& src, const cv::Rect& roi);
	float computeColorDifference(const cv::Mat& src, const cv::Rect& roi);
	void quadtreeSearchMinSmoothess(const cv::Mat& srcI, const cv::Mat& srcQ, const cv::Mat& srcU,
									cv::Rect& finalRoi, cv::Scalar& meanI, cv::Scalar& stddevI, 
									cv::Scalar& meanQ, cv::Scalar& meanU, int minSize=32);
	void quadtreeSearchMaxColorDiff(const cv::Mat& srcI, const cv::Mat& srcQ, const cv::Mat& srcU, 
									cv::Rect& finalRoi, cv::Scalar& meanI, cv::Scalar& stddevI, 
									cv::Scalar& meanQ, cv::Scalar& meanU, int minSize=32);
	void computeDepthMap(const cv::Mat& srcI, cv::Mat& depthMap);
	void getDepthMapStats(const cv::Mat& srcI, const cv::Mat& srcQ, const cv::Mat& srcU, 
						  cv::Scalar& meanI, cv::Scalar& stddevI, 
						  cv::Scalar& meanQ, cv::Scalar& meanU, cv::Mat& depth_map);
	float computeEdgeStrength(const cv::Mat& srcI);
	void visualizeResults(const cv::Mat& srcI, const cv::Rect& roi1, const cv::Rect& roi2, 
                     	const cv::Mat& depthMask, const cv::Scalar& B);
	cv::Mat processBQP(cv::Mat I_60);
	void GetAirofLongDistanceNew(const cv::Mat srcI, const cv::Mat srcQ, const cv::Mat srcU);
	void imadjust_no_clip(cv::Mat input, cv::Mat& output);
	void imadjust_rgb_via_luminance(cv::Mat input, cv::Mat& output);
	void gammaCorrectionLab(cv::Mat& image, double gamma);
	void claheEqualization(cv::Mat& image);
	void normalize_images(cv::Mat& mJr, cv::Mat& mJg, cv::Mat& mJb);
	void applyLaplacianFilter(const cv::Mat& input, cv::Mat& output);
	

private:
	float mScale; //图像放缩比例
	int mOriRows, mOriCols; // 图像原始尺寸
	int mRows, mCols, mChannels; // 图像resize后的尺寸
	float mAngler, mAngleg, mAngleb; // 大气光强偏振角
	float mALr, mALg, mALb; // 无穷远大气光强

	Mat mImageAngle0, mImageAngle60, mImageAngle120; // 输入原始图像
	// Mat mImageAngle0, mImageAngle45, mImageAngle90, mImageAngle135; // 输入原始图像

	Mat mIr, mIg, mIb, mQr, mQg, mQb, mUr, mUg, mUb; // IQU
	Mat mDOPr, mDOPg, mDOPb;
	Mat mAOPr, mAOPg, mAOPb;
	Mat mApr, mApg, mApb;
	Mat mAr, mAg, mAb;
	Mat mJr, mJg, mJb;
	Mat mJ;

	cv::Mat mDebugImage;  // 用于调试绘制的图像

	// 计算无穷远处大气光A的自适应权重
	float _s;
	float _sigma_m;
	float _sigma_n;

	// stokes矢量
	cv::Mat _srcI;
	cv::Mat _srcQ;
	cv::Mat _srcU;
};
