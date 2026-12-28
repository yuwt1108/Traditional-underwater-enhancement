#include "polarizedDehaze.h"

PolarizedDehazing::PolarizedDehazing(Mat img0, Mat img60, Mat img120, float scale) {
	mImageAngle0 = img0;
	mImageAngle60 = img60;
	mImageAngle120 = img120;
	mScale = scale;
	_s = 32.0f;
	_sigma_m = 0.5f;
	_sigma_n = 0.005f;
	// _bilater_LUT = MyBilateralLutTest();
}

PolarizedDehazing::~PolarizedDehazing() {

}


void PolarizedDehazing::GetStokesVector() {
	if (mImageAngle0.empty() || mImageAngle60.empty() || mImageAngle120.empty() )
	{
		return;
	}

	thread task11(std::bind(&PolarizedDehazing::calculateIQU, this, 0));
	thread task12(std::bind(&PolarizedDehazing::calculateIQU, this, 1));
	thread task13(std::bind(&PolarizedDehazing::calculateIQU, this, 2));
	thread task14(std::bind(&PolarizedDehazing::calculateIQU, this, 3));
	thread task15(std::bind(&PolarizedDehazing::calculateIQU, this, 4));
	thread task16(std::bind(&PolarizedDehazing::calculateIQU, this, 5));
	thread task17(std::bind(&PolarizedDehazing::calculateIQU, this, 6));
	thread task18(std::bind(&PolarizedDehazing::calculateIQU, this, 7));
	thread task19(std::bind(&PolarizedDehazing::calculateIQU, this, 8));
	task11.join();
	task12.join();
	task13.join();
	task14.join();
	task15.join();
	task16.join();
	task17.join();
	task18.join();
	task19.join();

	// thread to calculate DOP and air polarization theta
	thread task21(std::bind(&PolarizedDehazing::calculateDOP,this, 0));
	thread task22(std::bind(&PolarizedDehazing::calculateDOP, this, 1));
	thread task23(std::bind(&PolarizedDehazing::calculateDOP, this, 2));
	//thread task24(std::bind(&PolarizedDehazing::GetAirPolarizationTheta, this, 0));
	//thread task25(std::bind(&PolarizedDehazing::GetAirPolarizationTheta, this,1));
	//thread task26(std::bind(&PolarizedDehazing::GetAirPolarizationTheta, this, 2));
	task21.join();
	task22.join();
	task23.join();
	return;

}

void PolarizedDehazing::calculateIQU(int N) {
	// calculate IQU
	// int rIndex;
	int index;
	// float constCoeff1 = 1.0 / 2 / 255.0, constCoeff2 = 1.0 / 255.0;
	float constCoeff1 = 2.0 / 3 / 255.0, constCoeff2 = 2.0 / sqrt(3) / 255.0;
	Ptr<CLAHE> clahe = createCLAHE();
	clahe->setClipLimit(3);
	clahe->setTilesGridSize(Size(8, 8));
	switch (N)
	{
	case 0:
#pragma omp parallel for schedule(dynamic, 2) collapse(2)
		for (int i = 0; i < mRows; ++i) {
			// with resize
			uchar* data0 = mImageAngle0.ptr<uchar>(i);
			uchar* data60 = mImageAngle60.ptr<uchar>(i);
			uchar* data120 = mImageAngle120.ptr<uchar>(i);

			float* Idata = mIr.ptr<float>(i);
			for (int j = 0; j < mCols * mChannels; j += mChannels) {
				// with resize
				// calculate I
				index = j / mChannels;
				// Idata[index] = constCoeff1 * (float(data0[j]) + float(data45[j]) + float(data90[j]) + float(data135[j]));
				Idata[index] = constCoeff1 * (float(data0[j]) + float(data60[j]) + float(data120[j]));
			}
		}
		mIr.convertTo(mIr, CV_8U, 128.0);
		clahe->apply(mIr, mIr);
		mIr.convertTo(mIr, CV_32F, 1/128.0);
		break;

	case 1:
#pragma omp parallel for schedule(dynamic, 2) collapse(2)
		for (int i = 0; i < mRows; ++i) {
			// with resize
			uchar* data0 = mImageAngle0.ptr<uchar>(i);
			uchar* data60 = mImageAngle60.ptr<uchar>(i);
			uchar* data120 = mImageAngle120.ptr<uchar>(i);

			float* Idata = mIg.ptr<float>(i);
			for (int j = 0; j < mCols * mChannels; j += mChannels) {
				// with resize
				// calculate I
				index = j / mChannels;
				// Idata[index + 1] = constCoeff1 * (float(data0[j + 1]) + float(data45[j + 1]) + float(data90[j + 1]) + float(data135[j + 1]));
				Idata[index + 1] = constCoeff1 * (float(data0[j + 1]) + float(data60[j + 1]) + float(data120[j + 1]));
			}
		}
		mIg.convertTo(mIg, CV_8U, 128.0);
		clahe->apply(mIg, mIg);
		mIg.convertTo(mIg, CV_32F, 1 / 128.0);
		break;

	case 2:
#pragma omp parallel for schedule(dynamic, 2) collapse(2)
		for (int i = 0; i < mRows; ++i) {
			// with resize
			uchar* data0 = mImageAngle0.ptr<uchar>(i);
			uchar* data60 = mImageAngle60.ptr<uchar>(i);
			uchar* data120 = mImageAngle120.ptr<uchar>(i);
			float* Idata = mIb.ptr<float>(i);
			for (int j = 0; j < mCols * mChannels; j += mChannels) {
				// with resize
				// calculate I
				index = j / mChannels;
				// Idata[index + 2] = constCoeff1 * (float(data0[j + 2]) + float(data45[j + 2]) + float(data90[j + 2]) + float(data135[j + 2]));
				Idata[index + 2] = constCoeff1 * (float(data0[j + 2]) + float(data60[j + 2]) + float(data120[j + 2]));
			}
		}
		mIb.convertTo(mIb, CV_8U, 128.0);
		clahe->apply(mIb, mIb);
		mIb.convertTo(mIb, CV_32F, 1 / 128.0);
		break;
	case 3:
#pragma omp parallel for schedule(dynamic, 2) collapse(2)
		for (int i = 0; i < mRows; ++i) {
			// with resize
			uchar* data0 = mImageAngle0.ptr<uchar>(i);
			uchar* data60 = mImageAngle60.ptr<uchar>(i);
			uchar* data120 = mImageAngle120.ptr<uchar>(i);

			float* Udata = mUr.ptr<float>(i);
			for (int j = 0; j < mCols * mChannels; j += mChannels) {
				// calculate U
				index = j / mChannels;
				Udata[index] = constCoeff2 * (float(data60[j]) - float(data120[j]));
				// Udata[index] = constCoeff2 * (float(data45[j]) - float(data135[j]));
			}
		}
		break;
	case 4:
#pragma omp parallel for schedule(dynamic, 2) collapse(2)
		for (int i = 0; i < mRows; ++i) {
			// with resize
			uchar* data0 = mImageAngle0.ptr<uchar>(i);
			uchar* data60 = mImageAngle60.ptr<uchar>(i);
			uchar* data120 = mImageAngle120.ptr<uchar>(i);
			float* Udata = mUg.ptr<float>(i);
			for (int j = 0; j < mCols * mChannels; j += mChannels) {
				// calculate U
				index = j / mChannels;
				Udata[index + 1] = constCoeff2 * (float(data60[j + 1]) - float(data120[j + 1]));
				// Udata[index + 1] = constCoeff2 * (float(data45[j + 1]) - float(data135[j + 1]));
			}
		}
		break;
	case 5:
#pragma omp parallel for schedule(dynamic, 2) collapse(2)
		for (int i = 0; i < mRows; ++i) {
			uchar* data0 = mImageAngle0.ptr<uchar>(i);
			uchar* data60 = mImageAngle60.ptr<uchar>(i);
			uchar* data120 = mImageAngle120.ptr<uchar>(i);

			float* Udata = mUb.ptr<float>(i);
			for (int j = 0; j < mCols * mChannels; j += mChannels) {
				// calculate U
				index = j / mChannels;
				Udata[index + 2] = constCoeff2 * (float(data60[j + 2]) - float(data120[j + 2]));
				// Udata[index + 2] = constCoeff2 * (float(data45[j + 2]) - float(data135[j + 2]));
			}
		}
		break;
	case 6:
#pragma omp parallel for schedule(dynamic, 2) collapse(2)
		for (int i = 0; i < mRows; ++i) {
			// with resize
			uchar* data0 = mImageAngle0.ptr<uchar>(i);
			uchar* data60 = mImageAngle60.ptr<uchar>(i);
			uchar* data120 = mImageAngle120.ptr<uchar>(i);

			float* Qdata = mQr.ptr<float>(i);
			for (int j = 0; j < mCols * mChannels; j += mChannels) {
				// calculate Q
				index = j / mChannels;
				Qdata[index] = constCoeff1 * (2 * float(data0[j]) - float(data60[j]) - float(data120[j]));
				// Qdata[index] = constCoeff2 * (float(data0[j]) - float(data90[j]));
			}
		}
		break;
	case 7:
#pragma omp parallel for schedule(dynamic, 2) collapse(2)
		for (int i = 0; i < mRows; ++i) {
			// with resize
			uchar* data0 = mImageAngle0.ptr<uchar>(i);
			uchar* data60 = mImageAngle60.ptr<uchar>(i);
			uchar* data120 = mImageAngle120.ptr<uchar>(i);

			float* Qdata = mQg.ptr<float>(i);
			for (int j = 0; j < mCols * mChannels; j += mChannels) {
				// calculate Q
				index = j / mChannels;
				Qdata[index + 1] = constCoeff1 * (2 * float(data0[j + 1]) - float(data60[j + 1]) - float(data120[j + 1]));
				// Qdata[index + 1] = constCoeff2 * (float(data0[j + 1]) - float(data90[j + 1]));
			}
		}
		break;
	case 8:
#pragma omp parallel for schedule(dynamic, 2) collapse(2)
		for (int i = 0; i < mRows; ++i) {
			// with resize
			uchar* data0 = mImageAngle0.ptr<uchar>(i);
			uchar* data60 = mImageAngle60.ptr<uchar>(i);
			uchar* data120 = mImageAngle120.ptr<uchar>(i);

			float* Qdata = mQb.ptr<float>(i);
			for (int j = 0; j < mCols * mChannels; j += mChannels) {
				// calculate Q
				index = j / mChannels;
				Qdata[index + 2] = constCoeff1 * (2 * float(data0[j + 2]) - float(data60[j + 2]) - float(data120[j + 2]));
				// Qdata[index + 2] = constCoeff2 * (float(data0[j + 2]) - float(data90[j + 2]));
			}
		}
	default:
		break;
	}

}

void PolarizedDehazing::calculateDOP(int N) {
	switch (N)
	{
	case 0:
#pragma omp parallel for schedule(dynamic, 2) collapse(2)
		for (int i = 0; i < mRows; ++i) {
			float* Idata = mIr.ptr<float>(i);
			float* Udata = mUr.ptr<float>(i);
			float* Qdata = mQr.ptr<float>(i);
			float* DOPdata = mDOPr.ptr<float>(i);
			for (int j = 0; j < mCols; j++) {
				// calculate DOP
				DOPdata[j] = (Udata[j] * Udata[j] + Qdata[j] * Qdata[j]) / (Idata[j] * Idata[j]);
			}
		}
		break;
	case 1:
#pragma omp parallel for schedule(dynamic, 2) collapse(2)
		for (int i = 0; i < mRows; ++i) {
			float* Idata = mIg.ptr<float>(i);
			float* Udata = mUg.ptr<float>(i);
			float* Qdata = mQg.ptr<float>(i);
			float* DOPdata = mDOPg.ptr<float>(i);
			for (int j = 0; j < mCols; j++) {
				// calculate DOP
				DOPdata[j + 1] = (Udata[j + 1] * Udata[j + 1] + Qdata[j + 1] * Qdata[j + 1]) / (Idata[j + 1] * Idata[j + 1]);
			}
		}
		break;
	case 2:
#pragma omp parallel for schedule(dynamic, 2) collapse(2)
		for (int i = 0; i < mRows; ++i) {
			float* Idata = mIb.ptr<float>(i);
			float* Udata = mUb.ptr<float>(i);
			float* Qdata = mQb.ptr<float>(i);
			float* DOPdata = mDOPb.ptr<float>(i);
			for (int j = 0; j < mCols; j++) {
				// calculate DOP
				DOPdata[j + 2] = (Udata[j + 2] * Udata[j + 2] + Qdata[j + 2] * Qdata[j + 2]) / (Idata[j + 2] * Idata[j + 2]);
			}
		}
		break;
	default:
		break;
	}
}

//void PolarizedDehazing::GetAirPolarizationTheta(int N) {
//	int rows, cols, channels,ksize = 5;
//	float DS = 0.25;
//
//	clock_t t0, t1, t2, t3, t4, t5, t6;
//
//	const int histSize = 320, numPerDist = 200;
//	int BHist[histSize] = { 0 }, GHist[histSize] = { 0 }, RHist[histSize] = { 0 };
//	int BIndex, GIndex, RIndex;
//
//	float minAngle = -0.5 * histSize / numPerDist;
//	float dist = 1 / (double)(numPerDist);
//	int BCount = 0, GCount = 0, RCount = 0;
//
//	Mat QDr, QDg, QDb, UDr, UDg, UDb;
//	Mat AOPMean;
//	switch (N)
//	{
//	case 0:	
//		resize(mQr, QDr, Size(), DS, DS);
//		resize(mUr, UDr, Size(), DS, DS);
//		
//		t0 = clock();
//		rows = UDr.rows;
//		cols = UDr.cols;
//		mAOPr = Mat::zeros(UDr.size(), CV_32FC1);
//#pragma omp parallel for schedule(dynamic, 2) collapse(2)
//		for (int i = 0; i < rows; ++i) {
//			float* Udata = UDr.ptr<float>(i);
//			float* Qdata = QDr.ptr<float>(i);
//			float* AOPdata = mAOPr.ptr<float>(i);
//			for (int j = 0; j < cols; j++) {
//				AOPdata[j] = 0.5 * atan(Udata[j] / (Qdata[j] + 1e-6));
//			}
//		}
//
//
//		boxFilter(mAOPr, AOPMean, mAOPr.depth(), Size(ksize, ksize));
//
//		t1 = clock();
//		// 各通道的AOP的直方图
//
//#pragma omp parallel for schedule(dynamic, 2) collapse(2)
//		for (int i = 0; i < rows; ++i) {
//			float* AOPMeandata = AOPMean.ptr<float>(i);
//			for (int j = 0; j < cols; j++) {
//				RIndex = AOPMeandata[j] * numPerDist + histSize / 2;
//				RHist[RIndex]++;
//			}
//		}
//
//		// 查找各通道概率最大的角度
//		for (int i = 0; i < histSize; ++i) {
//			if (RHist[i] > RCount) {
//				RCount = RHist[i];
//				mAngler = minAngle + (i + 0.5) * dist;
//			}
//		}
//		break;
//
//	case 1:
//		resize(mQg, QDg, Size(), DS, DS);
//		resize(mUg, UDg, Size(), DS, DS);
//		t0 = clock();
//		rows = UDg.rows;
//		cols = UDg.cols;
//		channels = UDg.channels();
//		mAOPg = Mat::zeros(UDg.size(), CV_32FC1);
//#pragma omp parallel for schedule(dynamic, 2) collapse(2)
//		for (int i = 0; i < rows; ++i) {
//			float* Udata = UDg.ptr<float>(i);
//			float* Qdata = QDg.ptr<float>(i);
//			float* AOPdata = mAOPg.ptr<float>(i);
//			for (int j = 0; j < cols; j++) {
//				AOPdata[j] = 0.5 * atan(Udata[j] / (Qdata[j] + 1e-6));
//			}
//		}
//
//
//		boxFilter(mAOPg, AOPMean, mAOPg.depth(), Size(ksize, ksize));
//
//		t1 = clock();
//		// 各通道的AOP的直方图
//
//#pragma omp parallel for schedule(dynamic, 2) collapse(2)
//		for (int i = 0; i < rows; ++i) {
//			float* AOPMeandata = AOPMean.ptr<float>(i);
//			for (int j = 0; j < cols; j++) {
//				GIndex = AOPMeandata[j] * numPerDist + histSize / 2;
//				GHist[GIndex]++;
//			}
//		}
//
//		// 查找各通道概率最大的角度
//		for (int i = 0; i < histSize; ++i) {
//			if (GHist[i] > GCount) {
//				GCount = GHist[i];
//				mAngleg = minAngle + (i + 0.5) * dist;
//			}
//		}
//		break;
//
//	case 2:
//		resize(mQb, QDb, Size(), DS, DS);
//		resize(mUb, UDb, Size(), DS, DS);
//		t0 = clock();
//		rows = UDb.rows;
//		cols = UDb.cols;
//		mAOPb = Mat::zeros(UDb.size(), CV_32FC1);
//#pragma omp parallel for schedule(dynamic, 2) collapse(2)
//		for (int i = 0; i < rows; ++i) {
//			float* Udata = UDb.ptr<float>(i);
//			float* Qdata = QDb.ptr<float>(i);
//			float* AOPdata = mAOPb.ptr<float>(i);
//			for (int j = 0; j < cols; j++) {
//				AOPdata[j] = 0.5 * atan(Udata[j] / (Qdata[j] + 1e-6));
//			}
//		}
//
//
//		boxFilter(mAOPb, AOPMean, mAOPb.depth(), Size(ksize, ksize));
//
//		t1 = clock();
//		// 各通道的AOP的直方图
//
//#pragma omp parallel for schedule(dynamic, 2) collapse(2)
//		for (int i = 0; i < rows; ++i) {
//			float* AOPMeandata = AOPMean.ptr<float>(i);
//			for (int j = 0; j < cols; j++) {
//				BIndex = AOPMeandata[j] * numPerDist + histSize / 2;
//				BHist[BIndex]++;
//			}
//		}
//
//		// 查找各通道概率最大的角度
//		for (int i = 0; i < histSize; ++i) {
//			if (BHist[i] > BCount) {
//				BCount = BHist[i];
//				mAngleb = minAngle + (i + 0.5) * dist;
//			}
//		}
//		break;
//
//	default:
//		break;
//	}
//
//	return;
//}


void PolarizedDehazing::calculateAp(int N) {
	// int rIndex;
	// int index;
	float coeff1 = 1.0 / 255;
	switch (N)
	{
	case 0:
		for (int i = 0; i < mRows; ++i) {
			uchar* mImageAngle0data = mImageAngle0.ptr<uchar>(i);
			float* Idata = mIr.ptr<float>(i);
			float* DOPdata = mDOPr.ptr<float>(i);
			float* Apdata = mApr.ptr<float>(i);
			for (int j = 0; j < mCols; j++) {
				Apdata[j] = coeff1 * float(mImageAngle0data[j*mChannels]) - 0.5 * Idata[j] * (1 - DOPdata[j]);
			}
		}
		break;
		
	case 1:
		for (int i = 0; i < mRows; ++i) {
			uchar* mImageAngle0data = mImageAngle0.ptr<uchar>(i);
			float* Idata = mIg.ptr<float>(i);
			float* DOPdata = mDOPg.ptr<float>(i);
			float* Apdata = mApg.ptr<float>(i);
			for (int j = 0; j < mCols; j++) {
				Apdata[j + 1] = coeff1 * float(mImageAngle0data[j * mChannels + 1]) - 0.5 * Idata[j + 1] * (1 - DOPdata[j + 1]);
			}
		}
		break;

	case 2:
		for (int i = 0; i < mRows; ++i) {
			uchar* mImageAngle0data = mImageAngle0.ptr<uchar>(i);
			float* Idata = mIb.ptr<float>(i);
			float* DOPdata = mDOPb.ptr<float>(i);
			float* Apdata = mApb.ptr<float>(i);
			for (int j = 0; j < mCols; j++) {
				Apdata[j + 2] = coeff1 * float(mImageAngle0data[j * mChannels + 2]) - 0.5 * Idata[j + 2] * (1 - DOPdata[j + 2]);
			}
		}
		break;
	default:
		break;
	}

	return;
}


void PolarizedDehazing::GetAirDistribution(int N) {
	clock_t t0, t1, t2, t3, t4, t5, t6;
	t0 = clock();
	t1 = clock();

	int ksize = 11;
	float maxDOP = 0;
	// float maxDOP = 9999;
	// eps: A = Ap /（eps * Pa）
	float eps = 2.5;
	float epsMaxDopR;
	float cosThetaR0 = 1.0 / (cos(mAngler) * cos(mAngler) + 1e-6),
		cosThetaR1 = 1.0 / (cos(mAngleg) * cos(mAngleg) + 1e-6),
		cosThetaR2 = 1.0 / (cos(mAngleb) * cos(mAngleb) + 1e-6);
	float coeff0, coeff1, coeff2;
	switch (N)
	{
	case 0:
		// maxDOP: 偏振度P的最大值，作为大气偏振度PA
		calculateAp(0);
		for (int i = 0; i < mRows; ++i) {
			float* DOPdata = mDOPr.ptr<float>(i);
			for (int j = 0; j < mCols; j++) {
				maxDOP = MAX(maxDOP, DOPdata[j]);
			}
		}
		maxDOP = sqrt(maxDOP);

		// epsMaxDopR = 1 / (eps * maxDOP + 1e-6);
		epsMaxDopR = 1.0 / (eps * maxDOP + 1e-6);
		coeff0 = epsMaxDopR * cosThetaR0;
		//cout << coeff0 << endl;
		for (int i = 0; i < mRows; ++i) {
			float* Apdata = mApr.ptr<float>(i);
			float* Adata = mAr.ptr<float>(i);
			for (int j = 0; j < mCols; j++) {
				Adata[j] = Apdata[j] * coeff0;
			}
		}

		//boxFilter(mAr, mAr, -1, Size(ksize, ksize));
		break;

	case 1:
		calculateAp(1);
		for (int i = 0; i < mRows; ++i) {
			float* DOPdata = mDOPg.ptr<float>(i);
			for (int j = 0; j < mCols; j++) {
				maxDOP = MAX(maxDOP, DOPdata[j]);
			}
		}
		maxDOP = sqrt(maxDOP);

		// epsMaxDopR = 1 / (eps * maxDOP + 1e-6);
		epsMaxDopR = 1.0 / (eps * maxDOP + 1e-6);
		coeff1 = epsMaxDopR * cosThetaR1;
		for (int i = 0; i < mRows; ++i) {
			float* Apdata = mApg.ptr<float>(i);
			float* Adata = mAg.ptr<float>(i);
			for (int j = 0; j < mCols; j++) {
				Adata[j] = Apdata[j] * coeff1;
			}
		}

		
		//boxFilter(mAg, mAg, -1, Size(ksize, ksize));
		break;

	case 2:
		calculateAp(2);
		for (int i = 0; i < mRows; ++i) {
			float* DOPdata = mDOPb.ptr<float>(i);
			for (int j = 0; j < mCols; j++) {
				maxDOP = MAX(maxDOP, DOPdata[j]);
			}
		}
		maxDOP = sqrt(maxDOP);

		// epsMaxDopR = 1 / (eps * maxDOP + 1e-6);
		epsMaxDopR = 1.0 / (eps * maxDOP + 1e-6);
		coeff2 = epsMaxDopR * cosThetaR2;
		for (int i = 0; i < mRows; ++i) {
			float* Apdata = mApb.ptr<float>(i);
			float* Adata = mAb.ptr<float>(i);
			for (int j = 0; j < mCols; j++) {
				Adata[j] = Apdata[j] * coeff2;
			}
		}

		//boxFilter(mAb, mAb, -1, Size(ksize, ksize));
		break;

	default:
		break;
	}

	//cout << "AP: " << double(t1 - t0) / CLOCKS_PER_SEC << endl;
	//cout << "max DOP: " << double(t2 - t1) / CLOCKS_PER_SEC << endl;
	//cout << "A:" << double(t3 - t2) / CLOCKS_PER_SEC << endl;
	//cout << "box filter: " << double(t4 - t3) / CLOCKS_PER_SEC << endl;
	return;
}


void PolarizedDehazing::GetAirofLongDistance(const Mat ID, const Mat QD, const Mat UD, int N) {
	int nMinDistance = 65536;
	int nDistance;

	int nX, nY;

	int nMaxIndex = 0;
	double dpMean;
	double dpStds;
	// double dpMean[3];
    // double dpStds[3];
	double mQ, mU;

	float afMean[4] = { 0 };
	float afScore[4] = { 0 };
	float nMaxScore = 0;	
	// float nMaxScore = -9999.0;	

	int nWid = ID.cols;
	int nHei = ID.rows;

	// 4 sub-blocks
	cv::Mat iplUpperLeft = ID(cv::Rect(0, 0, nWid / 2, nHei / 2)).clone();
	cv::Mat iplUpperRight = ID(cv::Rect(nWid / 2 + nWid % 2, 0, nWid / 2, nHei / 2)).clone();
	cv::Mat iplLowerLeft = ID(cv::Rect(0, nHei / 2 + nHei % 2, nWid / 2, nHei / 2)).clone();
	cv::Mat iplLowerRight = ID(cv::Rect(nWid / 2 + nWid % 2, nHei / 2 + nHei % 2, nWid / 2, nHei / 2)).clone();

	cv::Mat QiplUpperLeft = QD(cv::Rect(0, 0, nWid / 2, nHei / 2)).clone();
	cv::Mat QiplUpperRight = QD(cv::Rect(nWid / 2 + nWid % 2, 0, nWid / 2, nHei / 2)).clone();
	cv::Mat QiplLowerLeft = QD(cv::Rect(0, nHei / 2 + nHei % 2, nWid / 2, nHei / 2)).clone();
	cv::Mat QiplLowerRight = QD(cv::Rect(nWid / 2 + nWid % 2, nHei / 2 + nHei % 2, nWid / 2, nHei / 2)).clone();

	cv::Mat UiplUpperLeft = UD(cv::Rect(0, 0, nWid / 2, nHei / 2)).clone();
	cv::Mat UiplUpperRight = UD(cv::Rect(nWid / 2 + nWid % 2, 0, nWid / 2, nHei / 2)).clone();
	cv::Mat UiplLowerLeft = UD(cv::Rect(0, nHei / 2 + nHei % 2, nWid / 2, nHei / 2)).clone();
	cv::Mat UiplLowerRight = UD(cv::Rect(nWid / 2 + nWid % 2, nHei / 2 + nHei % 2, nWid / 2, nHei / 2)).clone();

	// Split channels
    std::vector<cv::Mat> channels(3);
    cv::Mat iplR, iplG, iplB;

	// Lambda function to process each sub-block
	auto processSubBlock = [&](cv::Mat& block, cv::Mat& Qblock, cv::Mat& Ublock, float& score) -> bool {
		cv::Scalar mean, stddev;
		cv::meanStdDev(block, mean, stddev);
		dpMean = mean[0];
		dpStds = stddev[0];
		score = dpMean - dpStds;
		// score = -dpMean - dpStds;

		cv::meanStdDev(Qblock, mean, stddev);
		mQ = mean[0];
		cv::meanStdDev(Ublock, mean, stddev);
		mU = mean[0];

		return true;
	};

	// Process each sub-block and determine the one with the maximum score
	std::vector<cv::Mat> subBlocks = { iplUpperLeft, iplUpperRight, iplLowerLeft, iplLowerRight };
	std::vector<cv::Mat> QsubBlocks = { QiplUpperLeft, QiplUpperRight, QiplLowerLeft, QiplLowerRight };
	std::vector<cv::Mat> UsubBlocks = { UiplUpperLeft, UiplUpperRight, UiplLowerLeft, UiplLowerRight };
	for (int i = 0; i < subBlocks.size(); ++i)
	{
		processSubBlock(subBlocks[i], QsubBlocks[i], UsubBlocks[i], afScore[i]);
		if (afScore[i] > nMaxScore)
		{
			nMaxScore = afScore[i];
			nMaxIndex = i;
		}
	}

	// Recursive call if the condition is met
	if (nHei * nWid > 32 * 32)
	// if (nHei * nWid > 64 * 64)
	{
		GetAirofLongDistance(subBlocks[nMaxIndex], QsubBlocks[nMaxIndex], UsubBlocks[nMaxIndex], N);
		//cout << dpMean << endl;
	}
	else
	{
		switch (N)
		{
		case 0:
			mALr = dpMean;
			mAngler = 0.5 * atan(mU / (mQ + 1e-6));
			break;

		case 1:
			mALg = dpMean;
			mAngleg = 0.5 * atan(mU / (mQ + 1e-6));
			break;

		case 2:
			mALb = dpMean;
			mAngleb = 0.5 * atan(mU / (mQ + 1e-6));
			break;

		default:
			break;
		}
	}

}

// void PolarizedDehazing::GetAirofLongDistance(const Mat ID, const Mat QD, const Mat UD, int N, 
//                                           Mat* debugImage,  
//                                           std::vector<cv::Rect>* debugRects,
//                                           int offsetX, int offsetY) 
// {    
//     int width = ID.cols;
//     int height = ID.rows;
    
//     static int callCounter = 0;
//     callCounter++;
    
//     // 记录矩形
//     cv::Rect currentRect(offsetX, offsetY, width, height);
//     if (debugRects) {
//         debugRects->push_back(currentRect);
//     }
    
//     // 检查是否达到最小尺寸
//     // if (width * height <= 32 * 32) 
// 	if (width * height <= 16 * 16) 
// 	{
//         // 最终层
//         cv::Scalar mean, stddev;
//         cv::meanStdDev(ID, mean, stddev);
//         double dpMean = mean[0];
// 		// dpMean = dpMean / 10;
        
//         cv::meanStdDev(QD, mean, stddev);
//         double mQ = mean[0];
//         cv::meanStdDev(UD, mean, stddev);
//         double mU = mean[0];
        
//         // 绘制最终矩形
//         if (debugImage) {
//             cv::Rect finalRect(offsetX, offsetY, width, height);
            
//             // 确保矩形在图像范围内
//             if (finalRect.x < 0) finalRect.x = 0;
//             if (finalRect.y < 0) finalRect.y = 0;
//             if (finalRect.x + finalRect.width > debugImage->cols)
//                 finalRect.width = debugImage->cols - finalRect.x;
//             if (finalRect.y + finalRect.height > debugImage->rows)
//                 finalRect.height = debugImage->rows - finalRect.y;
            
//             if (finalRect.width > 0 && finalRect.height > 0) {
//                 cv::Scalar color;
//                 std::string channelName;
                
//                 if (N == 0) {
//                     color = cv::Scalar(0, 0, 255);  // 红色
//                     channelName = "R";
//                     std::cout << "  *** DRAWING RED FINAL RECTANGLE ***" << std::endl;
//                 } else if (N == 1) {
//                     color = cv::Scalar(0, 255, 0);  // 绿色
//                     channelName = "G";
//                 } else {
//                     color = cv::Scalar(255, 0, 0);  // 蓝色
//                     channelName = "B";
//                 }
                
//                 cv::rectangle(*debugImage, finalRect, color, 1);
                
//                 // // 添加文字
//                 // std::string text = channelName + ":" + std::to_string(dpMean).substr(0, 5);
//                 // cv::putText(*debugImage, text,
//                 //            cv::Point(finalRect.x + 5, finalRect.y + 15),
//                 //            cv::FONT_HERSHEY_SIMPLEX, 0.5, cv::Scalar(255, 255, 255), 2);
                
//                 // 强制保存
//                 std::string filename = "FINAL_" + channelName + "_CHANNEL.jpg";
//                 cv::imwrite(filename, *debugImage);
//                 std::cout << "  Saved to: " << filename << std::endl;
//             }
//         }
        
//         // 保存结果
//         switch (N) {
//         case 0:
//             mALr = dpMean;
//             mAngler = 0.5 * atan(mU / (mQ + 1e-6));
//             std::cout << "  RED Atmospheric Light: " << mALr << std::endl;
//             break;
//         case 1:
//             mALg = dpMean;
//             mAngleg = 0.5 * atan(mU / (mQ + 1e-6));
//             break;
//         case 2:
//             mALb = dpMean;
//             mAngleb = 0.5 * atan(mU / (mQ + 1e-6));
//             break;
//         }
        
//         return;
//     }
    
//     // 继续分割
//     int halfW = width / 2;
//     int halfH = height / 2;
    
//     // 四个子区域
//     std::vector<cv::Rect> regions = {
//         cv::Rect(0, 0, halfW, halfH),
//         cv::Rect(halfW, 0, width - halfW, halfH),
//         cv::Rect(0, halfH, halfW, height - halfH),
//         cv::Rect(halfW, halfH, width - halfW, height - halfH)
//     };
    
//     // 计算每个区域的分数
//     int bestIdx = 0;
//     float bestScore = -FLT_MAX;
//     double bestMean = 0, bestQ = 0, bestU = 0;
    
//     for (int i = 0; i < 4; i++) {
//         cv::Rect rect = regions[i];
//         if (rect.width > 0 && rect.height > 0) {
//             cv::Mat subID = ID(rect).clone();
//             cv::Mat subQ = QD(rect).clone();
//             cv::Mat subU = UD(rect).clone();
            
//             if (!subID.empty()) {
//                 cv::Scalar mean, stddev;
//                 cv::meanStdDev(subID, mean, stddev);
//                 float score = static_cast<float>(mean[0] - stddev[0]);
                
//                 if (score > bestScore) {
//                     bestScore = score;
//                     bestIdx = i;
//                     bestMean = mean[0];
                    
//                     cv::meanStdDev(subQ, mean, stddev);
//                     bestQ = mean[0];
//                     cv::meanStdDev(subU, mean, stddev);
//                     bestU = mean[0];
//                 }
//             }
//         }
//     }
    
//     std::cout << "  Selected region " << bestIdx << " score=" << bestScore << std::endl;
    
//     // 绘制当前选择
//     if (debugImage) {
//         cv::Rect localRect = regions[bestIdx];
//         cv::Rect absoluteRect(offsetX + localRect.x, offsetY + localRect.y, 
//                              localRect.width, localRect.height);
        
//         // 修正到图像边界
//         if (absoluteRect.x < 0) absoluteRect.x = 0;
//         if (absoluteRect.y < 0) absoluteRect.y = 0;
//         if (absoluteRect.x + absoluteRect.width > debugImage->cols)
//             absoluteRect.width = debugImage->cols - absoluteRect.x;
//         if (absoluteRect.y + absoluteRect.height > debugImage->rows)
//             absoluteRect.height = debugImage->rows - absoluteRect.y;
        
//         if (absoluteRect.width > 0 && absoluteRect.height > 0) {
//             cv::Scalar color = (N == 0) ? cv::Scalar(0, 0, 255) : 
//                               (N == 1) ? cv::Scalar(0, 255, 0) : 
//                                          cv::Scalar(255, 0, 0);
            
//             cv::rectangle(*debugImage, absoluteRect, color, 1);
            
//             // // 特别保存红色通道的中间结果
//             // if (N == 0) {
//             //     std::string redFile = "RED_STEP_" + std::to_string(callCounter) + ".jpg";
//             //     cv::imwrite(redFile, *debugImage);
//             //     std::cout << "  Saved red step: " << redFile << std::endl;
//             // }
//         }
//     }
    
//     // 递归处理选中的区域
//     cv::Rect selectedRect = regions[bestIdx];
//     int nextX = offsetX + selectedRect.x;
//     int nextY = offsetY + selectedRect.y;
    
//     cv::Mat nextID = ID(selectedRect).clone();
//     cv::Mat nextQ = QD(selectedRect).clone();
//     cv::Mat nextU = UD(selectedRect).clone();
    
//     if (!nextID.empty()) {
//         GetAirofLongDistance(nextID, nextQ, nextU, N, debugImage, debugRects, nextX, nextY);
//     }
// }


void PolarizedDehazing::ReconstructImage(int N) {
	// // CLAHE 
	// Ptr<CLAHE> clahe_final = createCLAHE();
	// clahe_final->setClipLimit(3);
	// // clahe->setClipLimit(10);
	// clahe_final->setTilesGridSize(Size(8, 8));
	float t0 = 0.1, rate = 0.95, maxJr = 0.0, maxJg = 0.0, maxJb = 0.0;
	// float t0 = 0.001, rate = 0.95, maxJr = 0.0, maxJg = 0.0, maxJb = 0.0;
	float Ar, Ag, Ab;
	float Tr, Tg, Tb;

	float AL0 = 1.0 / mALr,
		AL1 = 1.0 / mALg,
		AL2 = 1.0 / mALb;
	float mr, mg, mb;

	switch (N)
	{
	case 0:
#pragma omp parallel for schedule(dynamic, 2) collapse(2)
		for (int i = 0; i < mRows; ++i) {
			float* Idata = mIr.ptr<float>(i);
			float* Adata = mAr.ptr<float>(i);
			float* Jdata = mJr.ptr<float>(i);
			for (int j = 0; j < mCols; j++) {
				// 计算三个通道的A
				Ar = MIN(Adata[j], rate * Idata[j]);
				// 计算三个通道的t
				Tr = 1.0 - Ar * AL0;
				Tr = MAX(Tr, t0);

				// 重建J
				// Jdata[j] = (Idata[j] - Ar) / Tr;
				Jdata[j] = (Idata[j] - Ar) / Tr;

				// rgb各通道的最大值
				maxJr = MAX(Jdata[j], maxJr);
			}
		}

		// 归一化
		mr = 1.0 / maxJr;
#pragma omp parallel for schedule(dynamic, 2) collapse(2)
		for (int i = 0; i < mRows; ++i) {
			float* Jdata = mJr.ptr<float>(i);
			for (int j = 0; j < mCols; j++) {
				Jdata[j] = Jdata[j] * mr;
			}
		}

		mJr.convertTo(mJr, CV_8UC1, 255.0);
		imadjust_new(mJr, mJr);
		// // apply clahe, 20251223
		// clahe_final->apply(mJr, mJr);
		// imadjust(mJr, mJr);
		break;

	case 1:
#pragma omp parallel for schedule(dynamic, 2) collapse(2)
		for (int i = 0; i < mRows; ++i) {
			float* Idata = mIg.ptr<float>(i);
			float* Adata = mAg.ptr<float>(i);
			float* Jdata = mJg.ptr<float>(i);
			for (int j = 0; j < mCols; j++) {
				// 计算三个通道的A
				Ag = MIN(Adata[j], rate * Idata[j]);

				// 计算三个通道的t
				Tg = 1.0 - Ag * AL1;
				// std::cout << "Tg is: " << Tg << std::endl;
				Tg = MAX(Tg, t0);

				// 重建J
				// Jdata[j] = (Idata[j] - Ag) / Tg;
				Jdata[j] = (Idata[j] - Ag) / Tg;


				// rgb各通道的最大值
				maxJg = MAX(Jdata[j], maxJg);
			}
		}

		// 归一化
		mg = 1.0 / maxJg;
#pragma omp parallel for schedule(dynamic, 2) collapse(2)
		for (int i = 0; i < mRows; ++i) {
			float* Jdata = mJg.ptr<float>(i);
			for (int j = 0; j < mCols; j++) {
				Jdata[j] = Jdata[j] * mg;
			}
		}

		mJg.convertTo(mJg, CV_8UC1, 255.0);
		imadjust_new(mJg, mJg);
		// // apply clahe, 20251223
		// clahe_final->apply(mJg, mJg);
		// imadjust(mJg, mJg);
		break;

	case 2:
#pragma omp parallel for schedule(dynamic, 2) collapse(2)
		for (int i = 0; i < mRows; ++i) {
			float* Idata = mIb.ptr<float>(i);
			float* Adata = mAb.ptr<float>(i);
			float* Jdata = mJb.ptr<float>(i);
			for (int j = 0; j < mCols; j++) {
				// 计算三个通道的A
				Ab = MIN(Adata[j], rate * Idata[j]);

				// 计算三个通道的t
				Tb = 1.0 - Ab * AL2;
				Tb = MAX(Tb, t0);

				// 重建J
				// Jdata[j] = (Idata[j] - Ab) / Tb;
				Jdata[j] = (Idata[j] - Ab) / Tb;

				// rgb各通道的最大值
				maxJb = MAX(Jdata[j], maxJb);
			}
		}

		// 归一化
		mb = 1.0 / maxJb;
#pragma omp parallel for schedule(dynamic, 2) collapse(2)
		for (int i = 0; i < mRows; ++i) {
			float* Jdata = mJb.ptr<float>(i);
			for (int j = 0; j < mCols; j++) {
				Jdata[j] = Jdata[j] * mb;
			}
		}

		mJb.convertTo(mJb, CV_8UC1, 255.0);
		imadjust_new(mJb, mJb);
		// // apply clahe, 20251223
		// clahe_final->apply(mJb, mJb);
		// imadjust(mJb, mJb);
		break;

	default:
		break;
	}

}

void PolarizedDehazing::imadjust_new(cv::Mat input, cv::Mat& output) {
	// 步骤 1：计算直方图
	int hash[256] = { 0 };
	int totalPixels = input.rows * input.cols;

	// 统计直方图
	for (int i = 0; i < input.rows; i++) {
		const uchar* data = input.ptr<uchar>(i);
		for (int j = 0; j < input.cols; j++) {
			hash[data[j]]++;
		}
	}

	// 计算阈值
	int num = totalPixels / 100 * 2;  // 按照matlab显示需求，分别取 2% 的像素数量
	// int num = 0;  // 0% 的像素数量
	int minThd = 0, maxThd = 255;
	int minCnt = 0, maxCnt = 0;

	// 寻找前1%的最小阈值
	for (int i = 0; i < 256; i++) {
		minCnt += hash[i];
		if (minCnt >= num) {
			minThd = i;
			break;
		}
	}

	// 寻找后1%的最大阈值
	for (int i = 255; i >= 0; i--) {
		maxCnt += hash[i];
		if (maxCnt >= num) {
			maxThd = i;
			break;
		}
	}

	// 步骤 2：创建查找表
	cv::Mat lookupTable(1, 256, CV_8U);
	uchar* lut = lookupTable.ptr<uchar>();
	float scale = 255.0f / (maxThd - minThd);

	for (int i = 0; i < 256; i++) {
		if (i <= minThd) {
			lut[i] = 0;
		}
		else if (i >= maxThd) {
			lut[i] = 255;
		}
		else {
			lut[i] = cv::saturate_cast<uchar>(scale * (i - minThd));
		}
	}

	// 步骤 3：应用查找表
	cv::LUT(input, lookupTable, output);
}

void PolarizedDehazing::imadjust(
	Mat input,
	Mat& output
) {
	// step 1：寻找前1%像素和后1%像素的像素值
	int hash[256];
	memset(hash, 0, sizeof(hash));
	for (int i = 0; i < input.rows; i++)
	{
		uchar* data = input.ptr<uchar>(i);
		for (int j = 0; j < input.cols; j++)
		{
			hash[data[j]]++;
		}
	}

	int num = input.rows * input.cols / 100.0;
	int minCnt = 0, maxCnt = 0;
	int minThd=0, maxThd=255;
	bool flagMin = true, flagMax = true;
	for (int i = 0; i < 256; i++)
	{
		if (!(flagMin || flagMax)) {
			break;
		}
		minCnt += hash[i];
		maxCnt += hash[255 - i];
		if (flagMin && minCnt >= num)
		{
			minThd = i;
			flagMin = false;
		}
		if (flagMax && maxCnt >= num)
		{
			maxThd = 255 - i;
			flagMax = false;
		}
	}

	// step 2：前1%的像素值和后1%的像素值饱和，中间进行线性拉伸
	output = Mat(input.size(), input.depth(), input.type());
	for (int i = 0; i < input.rows; i++)
	{
		uchar* idata = input.ptr<uchar>(i);
		uchar* odata = output.ptr<uchar>(i);
		for (int j = 0; j < input.cols; j++)
		{
			if (idata[j] <= minThd) {
				odata[j] = 0;
			}
			else if (idata[j] >= maxThd) {
				odata[j] = 255;
			}
			else {
				odata[j] = 255*(((float)idata[j] - minThd) / (maxThd - minThd));
			}
		}
	}
}

// 使用查找表的方法，实现普通的直方图均衡化
void PolarizedDehazing::imadjust_common(cv::Mat input, cv::Mat& output){
	double minVal, maxVal;
	cv::minMaxLoc(input, &minVal, &maxVal);
	if(maxVal - minVal < 1e-6){
		output = input.clone();
		return ;
	}

	float scale = 255.0f / (maxVal - minVal);
	// 创建查找表
	cv::Mat lookupTable(1, 256, CV_8U);
	uchar* lut = lookupTable.ptr<uchar>();
	for(int i= 0; i < 256; ++i){
		float mapped = scale * (i - minVal);
		lut[i] = cv::saturate_cast<uchar>(mapped);
	}
	cv::LUT(input, lookupTable, output);
}

void PolarizedDehazing::polarizationDehazeImage() {
	clock_t start, end, t0, t1, t2, t3, t4, t5, t6;
	start = clock();
	mOriRows = mImageAngle0.rows;
	mOriCols = mImageAngle0.cols;
	mRows    = mImageAngle0.rows * mScale;
	mCols    = mImageAngle0.cols * mScale;
	mChannels= mImageAngle0.channels();

	resize(mImageAngle0, mImageAngle0, Size(), mScale, mScale);
	resize(mImageAngle60, mImageAngle60, Size(), mScale, mScale);
	resize(mImageAngle120, mImageAngle120, Size(), mScale, mScale);
	// resize(mImageAngle135, mImageAngle135, Size(), mScale, mScale);
	//cout << mImageAngle0.size() << endl;

	// // red channel compensation
	// cv::Mat mImageAngle0_compansate, mImageAngle45_compansate, mImageAngle90_compansate, mImageAngle135_compansate;
	// thread task31([&]() { this->redChannelCompensation(mImageAngle0, mImageAngle0_compansate); });
	// thread task32([&]() { this->redChannelCompensation(mImageAngle45, mImageAngle45_compansate); });
	// thread task33([&]() { this->redChannelCompensation(mImageAngle90, mImageAngle90_compansate); });
	// thread task34([&]() { this->redChannelCompensation(mImageAngle135, mImageAngle135_compansate); });

	// task31.join();
	// task32.join();
	// task33.join();
	// task34.join();
	// cv::imwrite("mImageAngle0.jpg", mImageAngle0);
	// cv::imwrite("mImageAngle0_compansate.jpg", mImageAngle0_compansate);
	// mImageAngle0 = mImageAngle0_compansate.clone();
	// mImageAngle45 = mImageAngle45_compansate.clone();
	// mImageAngle90 = mImageAngle90_compansate.clone();
	// mImageAngle135 = mImageAngle135_compansate.clone();

	// 20251217
	// cv::Mat mImageAngle0_resized;
	// // resize(mImageAngle0, mImageAngle0_resized, Size(), 0.25, 0.25);
	// resize(mImageAngle0, mImageAngle0_resized, Size(), 0.25, 0.25);
	// std::vector<cv::Rect> rects1, rects2, rects3;
	// cv::Mat debugImageR = mImageAngle0_resized.clone();
	// cv::Mat debugImageG = mImageAngle0_resized.clone();
	// cv::Mat debugImageB = mImageAngle0_resized.clone();

	t0 = clock();
	mIr = Mat(Size(mCols, mRows), CV_32FC1);
	mIg = Mat(Size(mCols, mRows), CV_32FC1);
	mIb = Mat(Size(mCols, mRows), CV_32FC1);
	mQr = Mat(Size(mCols, mRows), CV_32FC1);
	mQg = Mat(Size(mCols, mRows), CV_32FC1);
	mQb = Mat(Size(mCols, mRows), CV_32FC1);
	mUr = Mat(Size(mCols, mRows), CV_32FC1);
	mUg = Mat(Size(mCols, mRows), CV_32FC1);
	mUb = Mat(Size(mCols, mRows), CV_32FC1);
	mDOPr = Mat(Size(mCols, mRows), CV_32FC1);
	mDOPg = Mat(Size(mCols, mRows), CV_32FC1);
	mDOPb = Mat(Size(mCols, mRows), CV_32FC1);
	mApr = Mat(Size(mCols, mRows), CV_32FC1);
	mApg = Mat(Size(mCols, mRows), CV_32FC1);
	mApb = Mat(Size(mCols, mRows), CV_32FC1);
	mAr = Mat(Size(mCols, mRows), CV_32FC1);
	mAg = Mat(Size(mCols, mRows), CV_32FC1);
	mAb = Mat(Size(mCols, mRows), CV_32FC1);
	mJr = Mat(Size(mCols, mRows), CV_32FC1);
	mJg = Mat(Size(mCols, mRows), CV_32FC1);
	mJb = Mat(Size(mCols, mRows), CV_32FC1);
	mJ = Mat(Size(mCols, mRows), CV_32FC3);

	t1 = clock();

	GetStokesVector();
	//Mat ID;
	//resize(mI, ID, Size(), 0.25, 0.25);
	//GetAirofLongDistance(mI);
	Mat IDr, IDg, IDb;
	resize(mIr, IDr, Size(), 0.25, 0.25);
	resize(mIg, IDg, Size(), 0.25, 0.25);
	resize(mIb, IDb, Size(), 0.25, 0.25);
	Mat QDr, QDg, QDb;
	resize(mQr, QDr, Size(), 0.25, 0.25);
	resize(mQg, QDg, Size(), 0.25, 0.25);
	resize(mQb, QDb, Size(), 0.25, 0.25);
	Mat UDr, UDg, UDb;
	resize(mUr, UDr, Size(), 0.25, 0.25);
	resize(mUg, UDg, Size(), 0.25, 0.25);
	resize(mUb, UDb, Size(), 0.25, 0.25);

	thread task11(std::bind(&PolarizedDehazing::GetAirofLongDistance, this, IDr, QDr, UDr, 0));
	thread task12(std::bind(&PolarizedDehazing::GetAirofLongDistance, this, IDg, QDg, UDg, 1));
	thread task13(std::bind(&PolarizedDehazing::GetAirofLongDistance, this, IDb, QDb, UDb, 2));

	// thread task11(std::bind(&PolarizedDehazing::GetAirofLongDistance, this, IDr, QDr, UDr, 0, &debugImageR, &rects1, 0, 0));
	// thread task12(std::bind(&PolarizedDehazing::GetAirofLongDistance, this, IDg, QDg, UDg, 1, &debugImageG, &rects2, 0, 0));
	// thread task13(std::bind(&PolarizedDehazing::GetAirofLongDistance, this, IDb, QDb, UDb, 2, &debugImageB, &rects3, 0, 0));
	task11.join();
	task12.join();
	task13.join();

	// thread task111(std::bind(&PolarizedDehazing::get_Aop_freq, this, QDr, UDr, 0));
	// thread task112(std::bind(&PolarizedDehazing::get_Aop_freq, this, QDg, UDg, 1));
	// thread task113(std::bind(&PolarizedDehazing::get_Aop_freq, this, QDb, UDb, 2));
	// task111.join();
	// task112.join();
	// task113.join();

	// // 20251224
	// std::vector<cv::Mat> channelsI;
	// channelsI.push_back(IDr);
	// channelsI.push_back(IDg);
	// channelsI.push_back(IDb);
	// cv::merge(channelsI, _srcI);

	// std::vector<cv::Mat> channelsQ;
	// channelsQ.push_back(QDr);
	// channelsQ.push_back(QDg);
	// channelsQ.push_back(QDb);
	// cv::merge(channelsQ, _srcQ);

	// std::vector<cv::Mat> channelsU;
	// channelsU.push_back(UDr);
	// channelsU.push_back(UDg);
	// channelsU.push_back(UDb);
	// cv::merge(channelsU, _srcU);

	// PolarizedDehazing::GetAirofLongDistanceNew(_srcI, _srcQ, _srcU);
	// //cout << "AL:" << mALr << ", " << mALg << ", " << mALb << endl;

	//GetAirDistribution();
	thread task01(std::bind(&PolarizedDehazing::GetAirDistribution, this, 0));
	thread task02(std::bind(&PolarizedDehazing::GetAirDistribution, this, 1));
	thread task03(std::bind(&PolarizedDehazing::GetAirDistribution, this, 2));
	task01.join();
	task02.join();
	task03.join();
	//cout << "angle:" << mAngler << ", " << mAngleg << ", " << mAngleb << endl;

	//ReconstructImage();
	thread task21(std::bind(&PolarizedDehazing::ReconstructImage, this, 0));
	thread task22(std::bind(&PolarizedDehazing::ReconstructImage, this, 1));
	thread task23(std::bind(&PolarizedDehazing::ReconstructImage, this, 2));
	task21.join();
	task22.join();
	task23.join();

	vector<Mat> channelJ;
	cv::Mat mJ_ori;
	cv::Mat mJ_gaussian;

	// // 创建CLAHE对象
    // cv::Ptr<cv::CLAHE> clahe = cv::createCLAHE();
	// clahe->setClipLimit(2.5);      // 对比度限制
    // clahe->setTilesGridSize(cv::Size(8, 8));  // 网格大小
	// clahe->apply(mJr, mJr);
	// clahe->apply(mJg, mJg);
	// clahe->apply(mJb, mJb);
	// // gamma correction
	// applyGammaWithOpenCVLUT(mJr, mJg, mJb, 0.7);

	// original code 
	channelJ.push_back(mJr);
	channelJ.push_back(mJg);
	channelJ.push_back(mJb);
	cv::merge(channelJ, mJ);
	// normalize_images(mJr, mJg, mJb);

	// channelJ.push_back(mJb);
	// channelJ.push_back(mJg);
	// channelJ.push_back(mJr);
	// merge(channelJ, mJ);
	// claheEqualization(mJ);
	// // imadjust_rgb_via_luminance(mJ, mJ);
	// // gammaCorrectionLab(mJ, 1.4);
	
	// cv::cvtColor(mJ, mJ, cv::COLOR_BGR2RGB);

	// 2025_12_22, CLAHE
	// mJ = processBQP(mJ);

	// merge(channelJ, mJ_ori);
	// cv::GaussianBlur(mJ_ori, mJ_gaussian, cv::Size(9, 9), 3, 3);
	// optimized_guidedFilter_yuv(mJ_ori, mJ_ori, mJ, 15, 0.01);
	// bilateral_filter(mJ_ori, mJ, 13, 100.0, 100.0);
	// resize(mJ, mJ, Size(mOriCols, mOriRows), 0, 0);


	//cout << "That resize image in degree of 0/60/120 costs " << 1000*double(t0 - start) / CLOCKS_PER_SEC << "ms" << endl;
	//cout << "That initializes Mat variable costs " << 1000 * double(t1 - t0) / CLOCKS_PER_SEC << "ms" << endl;
	//cout << "That get stokes vector costs " << 1000 * double(t2 - t1) / CLOCKS_PER_SEC << "ms" << endl;
	//cout << "That get air distribution costs " << 1000 * double(t3 - t2) / CLOCKS_PER_SEC << "ms" << endl;
	//cout << "That get air of long distance costs " << 1000 * double(t4 - t3) / CLOCKS_PER_SEC << "ms" << endl;
	//cout << "That reconstruct image costs " << 1000 * double(t5 - t4) / CLOCKS_PER_SEC << "ms" << endl;
	//cout << "That resize constructed image costs " << 1000 * double(end - t5) / CLOCKS_PER_SEC << "ms" << endl;
	//cout << "dehaze method costs " << 1000 * double(end - start) / CLOCKS_PER_SEC << "ms" << endl;
}

void PolarizedDehazing::mynorm(Mat& source, Mat& output)
{
	for (int i = 0; i < source.rows; i++)
	{
		float* indata = source.ptr<float>(i);
		float* outdata = output.ptr<float>(i);
		for (int j = 0; j < source.cols * source.channels(); j++)
		{
			outdata[j] = indata[j] / 255.0;
		}
	}
}

void PolarizedDehazing::makeDepth32f(Mat& source, Mat& output)
{
	if (source.depth() != CV_32F)
		source.convertTo(output, CV_32F);
	else
		output = source;
}

bool PolarizedDehazing::optimized_guidedFilter(Mat& srcImg, Mat& guideImg, Mat& dstImg, int rad, double eps)
{
	Mat srcFloat, guideFloat;
	srcImg.convertTo(srcFloat, CV_32F, 1.0 / 255.0);
	guideImg.convertTo(guideFloat, CV_32F, 1.0 / 255.0);

	Mat mean_I, mean_p;
	cv::boxFilter(guideFloat, mean_I, CV_32F, cv::Size(rad, rad));
	cv::boxFilter(srcFloat, mean_p, CV_32F, cv::Size(rad, rad));

	Mat mean_II, mean_Ip;
	cv::boxFilter(guideFloat.mul(guideFloat), mean_II, CV_32F, cv::Size(rad, rad));
	cv::boxFilter(guideFloat.mul(srcFloat), mean_Ip, CV_32F, cv::Size(rad, rad));

	Mat var_I = mean_II - mean_I.mul(mean_I);
	Mat cov_Ip = mean_Ip - mean_I.mul(mean_p);

	Mat a = cov_Ip / (var_I + eps);
	Mat b = mean_p - a.mul(mean_I);

	Mat mean_a, mean_b;
	cv::boxFilter(a, mean_a, CV_32F, cv::Size(rad, rad));
	cv::boxFilter(b, mean_b, CV_32F, cv::Size(rad, rad));

	Mat dstFloat = mean_a.mul(guideFloat) + mean_b;
	dstFloat.convertTo(dstImg, CV_8U, 255.0);

	return true;
}

bool PolarizedDehazing::optimized_guidedFilter_yuv(Mat& srcImg, Mat& guideImg, Mat& dstImg, int rad, double eps)
{
	// 检查输入图像类型
	CV_Assert(srcImg.type() == CV_8UC3 || srcImg.type() == CV_8UC1);
	CV_Assert(guideImg.type() == CV_8UC3 || guideImg.type() == CV_8UC1);


	// 如果是彩色图像，转换为YUV并处理Y通道
	if (srcImg.channels() == 3) {
		Mat srcYUV, guideYUV;
		Mat filteredYUV;

		// 转换为YUV色彩空间
		cvtColor(srcImg, srcYUV, COLOR_BGR2YUV);
		cvtColor(guideImg, guideYUV, COLOR_BGR2YUV);

		// 分离通道
		vector<Mat> srcChannels, guideChannels;
		split(srcYUV, srcChannels);
		split(guideYUV, guideChannels);

		// 只对Y通道进行滤波
		Mat filteredY;
		optimized_guidedFilter_yuv(srcChannels[0], guideChannels[0], filteredY, rad, eps);

		// 合并通道并转换回BGR
		vector<Mat> filteredChannels = { filteredY, srcChannels[1], srcChannels[2] };
		merge(filteredChannels, filteredYUV);
		cvtColor(filteredYUV, dstImg, COLOR_YUV2BGR);
		return true;
	}

	// 单通道图像处理
	Mat srcFloat, guideFloat;
	srcImg.convertTo(srcFloat, CV_32F, 1.0 / 255.0);
	guideImg.convertTo(guideFloat, CV_32F, 1.0 / 255.0);

	Mat mean_I, mean_p;
	cv::boxFilter(guideFloat, mean_I, CV_32F, cv::Size(rad, rad));
	cv::boxFilter(srcFloat, mean_p, CV_32F, cv::Size(rad, rad));

	Mat mean_II, mean_Ip;
	cv::boxFilter(guideFloat.mul(guideFloat), mean_II, CV_32F, cv::Size(rad, rad));
	cv::boxFilter(guideFloat.mul(srcFloat), mean_Ip, CV_32F, cv::Size(rad, rad));

	Mat var_I = mean_II - mean_I.mul(mean_I);
	Mat cov_Ip = mean_Ip - mean_I.mul(mean_p);

	Mat a = cov_Ip / (var_I + eps);
	Mat b = mean_p - a.mul(mean_I);

	Mat mean_a, mean_b;
	cv::boxFilter(a, mean_a, CV_32F, cv::Size(rad, rad));
	cv::boxFilter(b, mean_b, CV_32F, cv::Size(rad, rad));

	Mat dstFloat = mean_a.mul(guideFloat) + mean_b;
	dstFloat.convertTo(dstImg, CV_8U, 255.0);

	return true;
}

void PolarizedDehazing::bilateral_filter(cv::Mat& source, cv::Mat& output, int d, double sigma_color, double sigma_space)
{
	cv::bilateralFilter(source, output, d, sigma_color, sigma_space);
	return;
}

//void PolarizedDehazing::guide_filter_three_channels(cv::Mat& source, cv::Mat& guided_image, cv::Mat& output, int radius, double epsilon)
//{
//	CV_Assert(radius >= 2 && epsilon > 0);
//	CV_Assert(source.data != NULL && source.channels() == 3);
//	CV_Assert(guided_image.data != NULL && guided_image.channels() == 3);
//	CV_Assert(source.rows == guided_image.rows && source.cols == guided_image.cols);
//
//	std::vector<Mat> src_vec, guide_vec;
//	//clock_t start_time, end_time;
//	//float timeCost, sumTime = 0.0;
//	
//	cv::split(source, src_vec);
//	cv::split(guided_image, guide_vec);
//
//	std::vector<Mat> dst_vec(3);
//	// start_time = clock();
//	#pragma omp parallel for
//	for (int i = 0; i < 3; ++i) {
//		cv::Mat temp_img;
//		// my_guidedFilter_oneChannel(src_vec[i], guide_vec[i], temp_img, radius, epsilon);
//		optimized_guidedFilter(src_vec[i], guide_vec[i], temp_img, radius, epsilon);
//		dst_vec[i] = temp_img;
//	}
//	/*end_time = clock();
//	timeCost = double(end_time - start_time) / CLOCKS_PER_SEC;
//	std::cout << "GuideFilter time cost: " << timeCost << std::endl;*/
//
//	cv::merge(dst_vec, output);
//	// output.convertTo(output, CV_8UC3);
//}

bool PolarizedDehazing::my_guidedFilter_oneChannel(Mat& srcImg, Mat& guideImg, Mat& dstImg, int rad, double eps)
{
	Mat srcFloat, guideFloat;
	srcImg.convertTo(srcFloat, CV_32F, 1.0 / 255.0);
	guideImg.convertTo(guideFloat, CV_32F, 1.0 / 255.0);

	Mat mean_I, mean_p;
	boxFilter(guideFloat, mean_I, CV_32F, Size(rad, rad));
	boxFilter(srcFloat, mean_p, CV_32F, Size(rad, rad));

	Mat I_sq = guideFloat.mul(guideFloat);
	Mat I_p = guideFloat.mul(srcFloat);

	Mat mean_I_sq, mean_I_p;
	boxFilter(I_sq, mean_I_sq, CV_32F, Size(rad, rad));
	boxFilter(I_p, mean_I_p, CV_32F, Size(rad, rad));

	Mat var_I = mean_I_sq - mean_I.mul(mean_I);
	Mat cov_Ip = mean_I_p - mean_I.mul(mean_p);

	Mat a = cov_Ip / (var_I + eps);
	Mat b = mean_p - a.mul(mean_I);

	Mat mean_a, mean_b;
	boxFilter(a, mean_a, CV_32F, Size(rad, rad));
	boxFilter(b, mean_b, CV_32F, Size(rad, rad));

	Mat dstFloat = mean_a.mul(guideFloat) + mean_b;
	dstFloat.convertTo(dstImg, CV_8UC1, 255.0);

	return true;
}

//void PolarizedDehazing::guide_filter_optimized(cv::Mat& source, cv::Mat& guided_image, cv::Mat& output,
//	int radius, double epsilon, bool useLuminanceOnly)
//{
//	CV_Assert(radius >= 2 && epsilon > 0);
//	CV_Assert(source.data && source.channels() == 3);
//	CV_Assert(guided_image.data && guided_image.channels() == 3);
//	CV_Assert(source.rows == guided_image.rows && source.cols == guided_image.cols);
//
//	// 转换为HSV空间提取亮度通道
//	cv::Mat hsv;
//	cv::cvtColor(guided_image, hsv, cv::COLOR_BGR2HSV);
//	std::vector<cv::Mat> hsv_channels;
//	cv::split(hsv, hsv_channels);
//	cv::Mat luminance = hsv_channels[2].clone();
//
//	// 分离源图像通道
//	std::vector<cv::Mat> src_channels;
//	cv::split(source, src_channels);
//
//	if (useLuminanceOnly) {
//		// 仅对亮度通道进行滤波
//		cv::Mat filtered_luminance;
//		my_guidedFilter_oneChannel(luminance, luminance, filtered_luminance, radius, epsilon);
//
//		// 应用滤波结果到所有通道
//		const double ratio = 0.7; // 亮度调整比例
//		for (int i = 0; i < 3; i++) {
//			cv::Mat diff = filtered_luminance - luminance;
//			cv::addWeighted(src_channels[i], 1.0, diff, ratio, 0, src_channels[i]);
//		}
//	}
//	else {
//		// 对所有通道进行滤波
//		#pragma omp parallel for
//		for (int i = 0; i < 3; i++) {
//			my_guidedFilter_oneChannel(src_channels[i], luminance, src_channels[i], radius, epsilon);
//		}
//	}
//
//	cv::merge(src_channels, output);
//}


void PolarizedDehazing::polarizationGuidedEnhance() {
    // 假设 mIr, mIg, mIb 是 CV_32F，值域约 [0, 1]（因为 constCoeff1 = 2/(3*255) * 3*255 ≈ 0.666...）
    // DOP 分量 mDOPr/g/b 也是 CV_32F，理想 [0,1]

    const float eps = 1e-6f;

    // 处理 R, G, B 三个通道
    std::vector<Mat> I_channels = {mIr, mIg, mIb};
    std::vector<Mat> DOP_channels = {mDOPr, mDOPg, mDOPb};

    for (int c = 0; c < 3; ++c) {
        Mat& I = I_channels[c];
        Mat& DOP = DOP_channels[c];

        // Step 1: Clamp DOP to [0, 1]
        cv::threshold(DOP, DOP, 1.0f, 1.0f, cv::THRESH_TRUNC); // >1 → 1
        cv::threshold(DOP, DOP, 0.0f, 0.0f, cv::THRESH_TOZERO); // <0 → 0

        // Step 2: 构建增强权重：DOP 越低，增强越强
        // weight = 1 - DOP （可加 gamma 调整敏感度）
        Mat weight;
        cv::subtract(1.0f, DOP, weight); // weight ∈ [0,1]

        // 可选：让增强更“非线性”，突出中低 DOP 区域
        cv::pow(weight, 0.7f, weight); // gamma=0.7，增强低 DOP 区域响应

        // Step 3: 对 I 做全局归一化到 [0,1]（如果尚未归一）
        double minVal, maxVal;
        cv::minMaxLoc(I, &minVal, &maxVal);
        Mat I_norm;
        if (maxVal - minVal < eps) {
            I_norm = Mat::zeros(I.size(), CV_32F);
        } else {
            I.convertTo(I_norm, CV_32F, 1.0 / (maxVal - minVal), -minVal / (maxVal - minVal));
            cv::threshold(I_norm, I_norm, 1.0f, 1.0f, cv::THRESH_TRUNC);
            cv::threshold(I_norm, I_norm, 0.0f, 0.0f, cv::THRESH_TOZERO);
        }

        // Step 4: 应用基础 CLAHE（作为最大增强参考）
        Mat I_8u, I_clahe_8u, I_clahe_f;
        I_norm.convertTo(I_8u, CV_8U, 255.0);
        Ptr<CLAHE> clahe = createCLAHE(3.0, Size(8, 8));
        clahe->apply(I_8u, I_clahe_8u);
        I_clahe_8u.convertTo(I_clahe_f, CV_32F, 1.0 / 255.0);

        // Step 5: DOP 引导融合：增强结果 = weight * I_clahe + (1 - weight) * I_norm
        Mat enhanced;
        cv::multiply(weight, I_clahe_f, enhanced);
        cv::multiply(1.0f - weight, I_norm, I_norm);
        cv::add(enhanced, I_norm, enhanced);

        // Step 6: 恢复原始强度尺度（可选）
        enhanced.convertTo(I, CV_32F, (maxVal - minVal), minVal);
    }

    // 写回
    mIr = I_channels[0];
    mIg = I_channels[1];
    mIb = I_channels[2];
}


void PolarizedDehazing::applyGammaWithOpenCVLUT(Mat& mJr, Mat& mJg, Mat& mJb, float gamma) {
    Mat lut(1, 256, CV_8U);
    uchar* p = lut.ptr();
    
    for (int i = 0; i < 256; i++) {
        p[i] = saturate_cast<uchar>(powf(i / 255.0f, gamma) * 255.0f);
    }
    
    // 使用OpenCV的LUT函数应用校正
    LUT(mJr, lut, mJr);
    LUT(mJg, lut, mJg);
    LUT(mJb, lut, mJb);
}


void PolarizedDehazing::redChannelCompensation(const cv::Mat& inputImage, cv::Mat& outputImage) {
    if (inputImage.empty() || inputImage.channels() != 3) {
        return;
    }

    // OpenCV读取的是BGR
    // channels[0]=B(当作R), channels[1]=G, channels[2]=R(当作B)
    // 论文补偿的是R通道，对应OpenCV的channels[2]
    
    cv::Mat processedImage = inputImage.clone();
    std::vector<cv::Mat> channels;
    cv::split(processedImage, channels);
    
    // 按照论文：R通道需要补偿，对应OpenCV BGR中的channels[2]
    cv::Mat& R = channels[2];  // 要补偿的红通道
    cv::Mat& G = channels[1];  // 绿通道
    cv::Mat& B = channels[0];  // 蓝通道

    int rows = inputImage.rows;
    int cols = inputImage.cols;

    // 滑动窗口大小：论文中使用5×5窗口
    const int windowSize = 5;
    const int halfWindow = windowSize / 2;

    // 对每个像素进行处理
    for (int y = 0; y < rows; ++y) {
        uchar* rPtr = R.ptr<uchar>(y);
        const uchar* gPtr = G.ptr<uchar>(y);
        const uchar* bPtr = B.ptr<uchar>(y);
        
        for (int x = 0; x < cols; ++x) {
            // 当前像素的R值
            float R_val = static_cast<float>(rPtr[x]);
            
            // 计算5×5窗口内G和B的平均值
            int x1 = std::max(0, x - halfWindow);
            int y1 = std::max(0, y - halfWindow);
            int x2 = std::min(cols - 1, x + halfWindow);
            int y2 = std::min(rows - 1, y + halfWindow);
            
            float sumG = 0.0f, sumB = 0.0f;
            int count = 0;
            
            for (int wy = y1; wy <= y2; ++wy) {
                const uchar* gWindowPtr = G.ptr<uchar>(wy);
                const uchar* bWindowPtr = B.ptr<uchar>(wy);
                for (int wx = x1; wx <= x2; ++wx) {
                    sumG += static_cast<float>(gWindowPtr[wx]);
                    sumB += static_cast<float>(bWindowPtr[wx]);
                    count++;
                }
            }
            
            float avgG = sumG / count;  // I_G
            float avgB = sumB / count;  // I_B
            
            // 计算补偿参数α
            // 当 I_G > I_B 时，α = 0.1（主要通过蓝通道补偿）
            // 当 I_G < I_B 时，α = 0.9（主要通过绿通道补偿）
            float alpha;
            if (avgG > avgB) {
                alpha = 0.1f;
            } else {
                alpha = 0.9f;
            }
            
            // 计算补偿项
            // V_temp1 = [α·I_G + (1-α)·I_B] / (I_R + I_G + I_B)
            // V_temp2 = [α·I_G + (1-α)·I_B] - I_R
            float numerator = alpha * avgG + (1.0f - alpha) * avgB;
            float denominator = R_val + avgG + avgB;
            
            if (denominator < 1e-6f) denominator = 1e-6f;
            
            float V_temp1 = numerator / denominator;
            float V_temp2 = std::abs(numerator - R_val);
            
            // 补偿公式：I_R' = I_R + V_temp1 × V_temp2
            float compensatedR = R_val + V_temp1 * V_temp2;
            
            // 限制在0-255范围内
            compensatedR = std::max(0.0f, std::min(255.0f, compensatedR));
            
            // 更新R通道
            rPtr[x] = static_cast<uchar>(compensatedR);
        }
    }
    
    // 重新合并通道
    cv::merge(channels, outputImage);
} 

// 计算矩形区域的统计信息，用于计算S1和S2及大气偏振角度
RegionStats PolarizedDehazing::computeRegionStats(const cv::Mat& src, const cv::Rect& roi){
	RegionStats stats;
	cv::Mat region = src(roi);
	std::vector<cv::Mat> channels;
	cv::split(region, channels);
	for(int i = 0; i < src.channels(); ++i){
		cv::Scalar channelMean, channelStddev;
		cv::meanStdDev(channels[i], channelMean, channelStddev);
		stats.mean[i] = channelMean[0];
		stats.stddev[i] = channelStddev[0];
	}
	return stats;
}

// 计算图像矩形区域内的灰度方差，作为平滑度
float PolarizedDehazing::computeSmoothness(const cv::Mat& src, const cv::Rect& roi){
	cv::Mat gray;
	cv::cvtColor(src(roi), gray, cv::COLOR_BGR2GRAY);
	cv::Scalar mean, stddev;
	cv::meanStdDev(gray, mean, stddev);
	return stddev[0] * stddev[0];
}

// 统计图像矩形区域内的色差信息（红-绿 + 红-蓝）
float PolarizedDehazing::computeColorDifference(const cv::Mat& src, const cv::Rect& roi){
	cv::Mat roi_region = src(roi);
	std::vector<cv::Mat> channels;
	cv::split(roi_region, channels);
	// R-G，BGR format
	cv::Mat diffRG = abs(channels[2] - channels[1]);
	// R-B，BGR format
	cv::Mat diffRB = abs(channels[2] - channels[0]);
	cv::Mat totalDiff = diffRG + diffRB;
	return cv::mean(totalDiff)[0];
}

// 使用四叉树搜索的方式，得到平滑度最小的区域
void PolarizedDehazing::quadtreeSearchMinSmoothess(const cv::Mat& srcI, const cv::Mat& srcQ, const cv::Mat& srcU,
									cv::Rect& finalRoi, cv::Scalar& meanI, cv::Scalar& stddevI, 
									cv::Scalar& meanQ, cv::Scalar& meanU, int minSize){
	// init state
	cv::Rect currentRoi(0, 0, srcI.cols, srcI.rows);
	int minArea = minSize * minSize;
	while(currentRoi.width* currentRoi.height > minArea){
		int w = currentRoi.width / 2;
		int h = currentRoi.height / 2;
		float minSmoothness = FLT_MAX;
		cv::Rect bestRoi = currentRoi;
		for(int i = 0; i < 2; ++i){
			for(int j = 0; j < 2; ++j){
				cv::Rect subRoi(currentRoi.x + i * w, currentRoi.y + j * h, w, h);
				float smoothness = computeSmoothness(srcI, subRoi);
				if(smoothness < minSmoothness){
					minSmoothness = smoothness;
					bestRoi = subRoi;
				}
			}
		}
		if(bestRoi.width * bestRoi.height < currentRoi.width * currentRoi.height){
			currentRoi = bestRoi;
		}
		else{
			break;
		}
	}

	finalRoi = currentRoi;
	RegionStats statsI, statsQ, statsU;
	statsI = computeRegionStats(srcI, finalRoi);
	meanI = statsI.mean;
	stddevI = statsI.stddev;
	statsQ = computeRegionStats(srcQ, finalRoi);
	meanQ = statsQ.mean;
	statsU = computeRegionStats(srcU, finalRoi);
	meanU = statsU.mean;
	// 最后统一计算mU、mQ、mAngler、mAngleg、mAngleb
	// RegionStats statsQ = computeRegionStats(srcQ, finalRoi);
	// RegionStats statsU = computeRegionStats(srcU, finalRoi);

}

// 使用四叉树搜索的方式，得到色差最大的区域
void PolarizedDehazing::quadtreeSearchMaxColorDiff(const cv::Mat& srcI, const cv::Mat& srcQ, const cv::Mat& srcU, 
									cv::Rect& finalRoi, cv::Scalar& meanI, cv::Scalar& stddevI, 
									cv::Scalar& meanQ, cv::Scalar& meanU, int minSize){
	// init state
	cv::Rect currentRoi(0, 0, srcI.cols, srcI.rows);
	int minArea = minSize * minSize;
	while(currentRoi.width * currentRoi.height > minArea){
		int w = currentRoi.width / 2;
		int h = currentRoi.height / 2;

		float maxColorDiff = -1.0;
		cv::Rect bestRoi = currentRoi;

		for(int i = 0; i < 2; ++i){
			for(int j= 0; j < 2; ++j){
				cv::Rect subRoi(currentRoi.x + i * w, currentRoi.y + j * h, w, h);
				float colorDiff = computeColorDifference(srcI, subRoi);
				if(colorDiff > maxColorDiff){
					maxColorDiff = colorDiff;
					bestRoi = subRoi;
				}
			}
		}
		if(bestRoi.width * bestRoi.height < currentRoi.width * currentRoi.height){
			currentRoi = bestRoi;
		}
		else{
			break;
		}
	}

	finalRoi = currentRoi;
	RegionStats statsI, statsQ, statsU;
	statsI = computeRegionStats(srcI, finalRoi);
	meanI = statsI.mean;
	stddevI = statsI.stddev;
	statsQ = computeRegionStats(srcQ, finalRoi);
	meanQ = statsQ.mean;
	statsU = computeRegionStats(srcU, finalRoi);
	meanU = statsU.mean;
}

// 统计输入图像的深度图：使用暗通道和亮通道的差值
void PolarizedDehazing::computeDepthMap(const cv::Mat& srcI, cv::Mat& depthMap){
	std::vector<cv::Mat> channels;
	cv::split(srcI, channels);

	cv::Mat maxChannel, minChannel;
	cv::max(channels[0], channels[1], maxChannel);
	cv::max(maxChannel, channels[2], maxChannel);
	cv::min(channels[0], channels[1], minChannel);
	cv::min(minChannel, channels[2], minChannel);
	
	depthMap = maxChannel - minChannel;
}

// 统计输入图像深度图的前0.1%像素的统计信息
void PolarizedDehazing::getDepthMapStats(const cv::Mat& srcI, const cv::Mat& srcQ, const cv::Mat& srcU, 
				cv::Scalar& meanI, cv::Scalar& stddevI, 
				cv::Scalar& meanQ, cv::Scalar& meanU, cv::Mat& depth_map){
	cv::Mat depth;
	computeDepthMap(srcI, depth);
	// double minVal, maxVal;
	// cv::minMaxLoc(depth, &minVal, &maxVal);
	// 计算直方图
	int histSize = 256;
	float range[] = {0, 1};
	const float* histRange = {range};
	cv::Mat hist;
	cv::calcHist(&depth, 1, 0, cv::Mat(), hist, 1, &histSize, &histRange);
	// 找到前0.1%
	float totalPixels = depth.total();
	float targetPixels = totalPixels * 0.001;
	float accum = 0;
	float threshold = 0;
	for(int i = histSize - 1; i >= 0; --i){
		accum += hist.at<float>(i);
		if(accum >= targetPixels){
			threshold = (i + 0.5) / histSize;
			break;
		}
	}

	depth_map = depth >= threshold;
	// 统计前0.1%像素的rgb值
	std::vector<cv::Mat> channelsI, channelsQ, channelsU;
	cv::split(srcI, channelsI);
	cv::split(srcQ, channelsQ);
	cv::split(srcU, channelsU);
	for(int i = 0; i < srcI.channels(); ++i){
		cv::Scalar channelMeanI, channelStddevI, channelMeanQ, channelStddevQ, channelMeanU, channelStddevU;
		cv::meanStdDev(channelsI[i], channelMeanI, channelStddevI, depth_map);
		meanI[i] = channelMeanI[0];
		stddevI[i] = channelStddevI[0];

		cv::meanStdDev(channelsQ[i], channelMeanQ, channelStddevQ, depth_map);
		meanQ[i] = channelMeanQ[0];

		cv::meanStdDev(channelsU[i], channelMeanU, channelStddevU, depth_map);
		meanU[i] = channelMeanU[0];
	}
	
}

// sobel梯度计算图像边缘强度值
float PolarizedDehazing::computeEdgeStrength(const cv::Mat& srcI){
	cv::Mat gray, gradX, gradY, grad;
	cv::cvtColor(srcI, gray, cv::COLOR_BGR2GRAY);
	cv::Sobel(gray, gradX, CV_32F, 1, 0, 3);
	cv::Sobel(gray, gradY, CV_32F, 0, 1, 3);
	cv::magnitude(gradX, gradY, grad);
	return mean(grad)[0];
}

// 可视化函数
void PolarizedDehazing::visualizeResults(const cv::Mat& src, const cv::Rect& roi1, const cv::Rect& roi2, 
                     				const cv::Mat& depthMask, const cv::Scalar& B) {
    // 创建可视化图像
    cv::Mat visImage = src.clone();
    
    // 绘制B1区域（最小平滑度） - 绿色框
    cv::rectangle(visImage, roi1, cv::Scalar(0, 255, 0), 3);
    cv::putText(visImage, "B1: Min Smoothness", cv::Point(roi1.x, roi1.y - 10), 
            cv::FONT_HERSHEY_SIMPLEX, 0.6, cv::Scalar(0, 255, 0), 2);
    
    // 绘制B2区域（最大色差） - 红色框
    cv::rectangle(visImage, roi2, cv::Scalar(0, 0, 255), 3);
    cv::putText(visImage, "B2: Max Color Diff", cv::Point(roi2.x, roi2.y - 10), 
            cv::FONT_HERSHEY_SIMPLEX, 0.6, cv::Scalar(0, 0, 255), 2);
    
    // 可视化B3区域（深度图前0.1%） - 黄色高亮
    cv::Mat b3Region;
    src.copyTo(b3Region, depthMask);
    
    // 创建B3区域的可视化（将B3区域标记为黄色）
    cv::Mat b3Vis = cv::Mat::zeros(src.size(), CV_8UC3);
    b3Vis.setTo(cv::Scalar(0, 255, 255), depthMask); // 黄色
    
    // 显示最终背景光颜色
    cv::Mat colorBar = cv::Mat::zeros(50, 200, CV_8UC3);
    cv::Scalar B_255 = B * 255;
    colorBar.setTo(cv::Scalar(B_255[0], B_255[1], B_255[2]));
    
    // 添加文本说明
    stringstream ss;
    ss << "B: (" << int(B_255[0]) << ", " << int(B_255[1]) << ", " << int(B_255[2]) << ")";
    cv::putText(colorBar, ss.str(), cv::Point(10, 30), cv::FONT_HERSHEY_SIMPLEX, 0.7, cv::Scalar(255, 255, 255), 2);
    
    // 创建组合图像
    Mat combinedVis;
    cv::hconcat(visImage, b3Vis, combinedVis);
    
    // 6. 调整大小以便显示
    const int maxWidth = 800;
    double scale = min(1.0, maxWidth / (double)combinedVis.cols);
    
    if (scale < 1.0) {
        int newWidth = combinedVis.cols * scale;
        int newHeight = combinedVis.rows * scale;
        cv::resize(combinedVis, combinedVis, cv::Size(newWidth, newHeight));
        cv::resize(colorBar, colorBar, cv::Size(newWidth, 50));
    }
    
    // 垂直拼接组合图像和颜色条
    cv::Mat finalVis = cv::Mat::zeros(combinedVis.rows + 50, combinedVis.cols, CV_8UC3);
    combinedVis.copyTo(finalVis(cv::Rect(0, 0, combinedVis.cols, combinedVis.rows)));
    colorBar.copyTo(finalVis(cv::Rect(0, combinedVis.rows, colorBar.cols, colorBar.rows)));
    
    // imshow("Background Light Estimation Results", finalVis);
	cv::imwrite("background_light_estimation.jpg", finalVis);
    
    std::cout << "\nVisualization Legend:" << std::endl;
    std::cout << "  Green rectangle: B1 region (min smoothness)" << std::endl;
    std::cout << "  Red rectangle: B2 region (max color difference)" << std::endl;
    std::cout << "  Yellow area: B3 region (top 0.1% depth pixels)" << std::endl;
    std::cout << "  Color bar at bottom: Final background light color" << std::endl;
}

cv::Mat PolarizedDehazing::processBQP(cv::Mat I_60)
{
    cv::Mat dst;

    cv::resize(I_60, I_60,cv::Size(), 0.5, 0.5);

    //自适应直方图增强
    Ptr<CLAHE> clahe = createCLAHE();
    clahe->setClipLimit(3.0);                   // 3.0为输入参数
    vector<Mat> channelsz;
    split(I_60, channelsz);
    for (size_t i = 0; i < channelsz.size(); ++i)
    {
        clahe->apply(channelsz[i], channelsz[i]);
    }

    merge(channelsz,dst);

    cv::resize(dst, dst, cv::Size(), 2, 2);


    return dst;
}

void PolarizedDehazing::GetAirofLongDistanceNew(const cv::Mat srcI, const cv::Mat srcQ, const cv::Mat srcU)
{
	// 计算最平滑区域，候选区域B1
	cv::Rect roi1;
	cv::Scalar meanI_1, stddevI_1, meanQ_1, meanU_1;
	quadtreeSearchMinSmoothess(srcI, srcQ, srcU, roi1, meanI_1, stddevI_1, meanQ_1, meanU_1);

	// 计算最大色差区域，候选区域B2
	cv::Rect roi2;
	cv::Scalar meanI_2, stddevI_2, meanQ_2, meanU_2;
	quadtreeSearchMaxColorDiff(srcI, srcQ, srcU, roi2, meanI_2, stddevI_2, meanQ_2, meanU_2);

	// 深度图前0.1%像素，候选区域B3
	cv::Mat depthMask;
	cv::Scalar meanI_3, stddevI_3, meanQ_3, meanU_3;
	getDepthMapStats(srcI, srcQ, srcU, meanI_3, stddevI_3, meanQ_3, meanU_3, depthMask);

	// 使用修正公式，计算自适应权重
	cv::Mat grayI;
	cv::cvtColor(srcI, grayI, cv::COLOR_BGR2GRAY);
	float Ag = mean(grayI)[0];
	float Ae = computeEdgeStrength(srcI);
	// 加权相关权重公式, 是 s * (Ag - sigma_m) 而不是 s * Ag - sigma_m
	float alpha = 1.0f / (1.0f + exp(-_s * (Ag - _sigma_m)));
	float beta = 1.0f / (1.0f + exp(-_s * (Ae - _sigma_n)));

	cv::Scalar B, s1_avg, s2_avg;
	B = alpha * meanI_3 + (1 - alpha) * ((1 - beta) * meanI_1 + beta * meanI_2);
	s1_avg = alpha * meanQ_3 + (1 - alpha) * ((1- beta) * meanQ_1 + beta * meanQ_2);
	s2_avg = alpha * meanU_3 + (1 - alpha) * ((1 - beta) * meanU_1 + beta * meanU_2);

	// mALb = B[0];
	// mALg = B[1];
	// mALr = B[2];

	// mAngleb = 0.5 * atan(s2_avg[0] / (s1_avg[0] + 1e-6));
	// mAngleg = 0.5 * atan(s2_avg[1] / (s1_avg[1] + 1e-6));
	// mAngler = 0.5 * atan(s2_avg[2] / (s1_avg[2] + 1e-6));
	mALb = B[2];
	mALg = B[1];
	mALr = B[0];

	mAngleb = 0.5 * atan(s2_avg[2] / (s1_avg[2] + 1e-6));
	mAngleg = 0.5 * atan(s2_avg[1] / (s1_avg[1] + 1e-6));
	mAngler = 0.5 * atan(s2_avg[0] / (s1_avg[0] + 1e-6));

}


// 无截断对比度拉伸
void PolarizedDehazing::imadjust_no_clip(cv::Mat input, cv::Mat& output) {
    double minVal, maxVal;
    cv::minMaxLoc(input, &minVal, &maxVal);
    
    float scale = 255.0f / (maxVal - minVal + 1e-5f);  // 防止除0
    
    cv::Mat lookupTable(1, 256, CV_8U);
    uchar* lut = lookupTable.ptr<uchar>();
    
    for (int i = 0; i < 256; i++) {
        int val = cv::saturate_cast<int>((i - minVal) * scale);
        lut[i] = cv::saturate_cast<uchar>(val);
    }
    
    cv::LUT(input, lookupTable, output);
}

// 亮度通道处理
void PolarizedDehazing::imadjust_rgb_via_luminance(cv::Mat input, cv::Mat& output) {
    CV_Assert(input.channels() == 3);
    
    // 转换到Lab或YUV空间，只处理亮度通道
    cv::Mat lab;
    cv::cvtColor(input, lab, cv::COLOR_BGR2Lab);
    
    std::vector<cv::Mat> lab_channels;
    cv::split(lab, lab_channels);
    
    // 只处理L通道（亮度）
    cv::Mat adjusted_L;
    imadjust_no_clip(lab_channels[0], adjusted_L);
    lab_channels[0] = adjusted_L;
    
    cv::merge(lab_channels, lab);
    cv::cvtColor(lab, output, cv::COLOR_Lab2BGR);
}


// 在Lab域只处理L通道
void PolarizedDehazing::gammaCorrectionLab(cv::Mat& image, double gamma) {
    cv::Mat lab;
    cv::cvtColor(image, lab, cv::COLOR_BGR2Lab);
    
    std::vector<cv::Mat> lab_channels;
    cv::split(lab, lab_channels);
    
    // 只对亮度通道(L)进行Gamma校正
    cv::Mat lookupTable(1, 256, CV_8U);
    uchar* lut = lookupTable.ptr<uchar>();
    double inv_gamma = 1.0 / gamma;
    
    for (int i = 0; i < 256; i++) {
        lut[i] = cv::saturate_cast<uchar>(pow(i / 255.0, inv_gamma) * 255.0);
    }
    
    cv::LUT(lab_channels[0], lookupTable, lab_channels[0]);
    
    cv::merge(lab_channels, lab);
    cv::cvtColor(lab, image, cv::COLOR_Lab2BGR);
}


// CLAHE可以更好地保持局部细节和颜色
void PolarizedDehazing::claheEqualization(cv::Mat& image) {
    cv::Mat lab;
    cv::cvtColor(image, lab, cv::COLOR_BGR2Lab);
    
    std::vector<cv::Mat> lab_channels;
    cv::split(lab, lab_channels);
    
    // 创建CLAHE对象
    cv::Ptr<cv::CLAHE> clahe = cv::createCLAHE();
	clahe->setClipLimit(3.0);      // 对比度限制
    clahe->setTilesGridSize(cv::Size(8, 8));  // 网格大小
    
    // 只对L通道应用CLAHE
    clahe->apply(lab_channels[0], lab_channels[0]);
	// clahe->apply(lab_channels[1], lab_channels[1]);
	// clahe->apply(lab_channels[2], lab_channels[2]);
    
    cv::merge(lab_channels, lab);
    cv::cvtColor(lab, image, cv::COLOR_Lab2BGR);
}


void PolarizedDehazing::get_Aop_freq(const cv::Mat Qimage, const cv::Mat Uimage, int N){
	int bins =256;
	cv::Mat image;
    image.create(Qimage.size(), CV_32F);
    const float* Q_ptr = Qimage.ptr<float>();
    const float* U_ptr = Uimage.ptr<float>();
    float* img_ptr = image.ptr<float>();
    
    int total = Qimage.rows * Qimage.cols;
    for (int i = 0; i < total; ++i) {
        float denominator = Q_ptr[i] + 1e-6f;
        float ratio = U_ptr[i] / denominator;
        img_ptr[i] = 0.5 * std::atan(ratio);  // 计算结果在[-π/2, π/2]范围内
    }
    
	cv::Mat smoothed;
	cv::blur(image, smoothed, cv::Size(5, 5));
	// 使用OpenCV统计直方图
	float minRange = -CV_PI/4.0f;  // -0.785398
    float maxRange = CV_PI/4.0f;   // 0.785398
	float range[] = {minRange, maxRange};	// 图像在0-1范围内
	const float* histRange = {range};
	cv::Mat hist;
	cv::calcHist(&smoothed, 1, 0, cv::Mat(), hist, 1, &bins, &histRange, true, false);
	// 找到最大的bin
	double maxVal;
	cv::Point maxLoc;
	cv::minMaxLoc(hist, nullptr, &maxVal, nullptr, &maxLoc);
	int maxBin = maxLoc.y;	
	// 计算bin中心值
	float binWidth = (range[1] - range[0]) / bins;
	float binCenter = range[0] + (maxBin + 0.5f) * binWidth;
	switch (N)
		{
		case 0:
			mAngler = binCenter;
			break;
		case 1:
			mAngleg = binCenter;
			break;
		case 2:
			mAngleb = binCenter;
			break;
		default:
			break;
		}
}

void PolarizedDehazing::normalize_images(cv::Mat& mJr, cv::Mat& mJg, cv::Mat& mJb){
    CV_Assert(mJr.type() == CV_32FC1);
    
    // 1. 先检查当前值范围
    double min_r, max_r, min_g, max_g, min_b, max_b;
    cv::minMaxLoc(mJr, &min_r, &max_r);
    cv::minMaxLoc(mJg, &min_g, &max_g);
    cv::minMaxLoc(mJb, &min_b, &max_b);
    // std::cout << "Input ranges - R: [" << min_r << ", " << max_r << "] "
    //           << "G: [" << min_g << ", " << max_g << "] "
    //           << "B: [" << min_b << ", " << max_b << "]" << std::endl;
    
    // 2. 找到三通道的全局最小最大值
    double min_all = std::min({min_r, min_g, min_b});
    double max_all = std::max({max_r, max_g, max_b});
    
    // std::cout << "Global range: [" << min_all << ", " << max_all << "]" << std::endl;
    
    // 3. 归一化到 0-255（直接一步到位）
    if (max_all > min_all) {
        // // 方法1：线性拉伸到 0-255
        mJr = (mJr - min_all) * (255.0 / (max_all - min_all));
        mJg = (mJg - min_all) * (255.0 / (max_all - min_all));
        mJb = (mJb - min_all) * (255.0 / (max_all - min_all));
		// mJr = (mJr - min_r) * (255.0 / (max_r - min_r));
        // mJg = (mJg - min_g) * (255.0 / (max_g - min_g));
        // mJb = (mJb - min_b) * (255.0 / (max_b - min_b));
		// //  转换到 CV_8U
        mJr.convertTo(mJr, CV_8UC1);
        mJg.convertTo(mJg, CV_8UC1);
        mJb.convertTo(mJb, CV_8UC1);
		// mJr = (mJr - min_r) * (255.0 / (max_r - min_r));
        // mJg = (mJg - min_g) * (255.0 / (max_g - min_g));
        // mJb = (mJb - min_b) * (255.0 / (max_b - min_b));
        
        // // 转换到 CV_8U
        // mJr.convertTo(mJr, CV_8UC1, 255.0);
        // mJg.convertTo(mJg, CV_8UC1, 255.0);
        // mJb.convertTo(mJb, CV_8UC1, 255.0);
    }
    
    // 4. 后续处理（imadjust等）
    imadjust_new(mJr, mJr);
    imadjust_new(mJg, mJg);
    imadjust_new(mJb, mJb);

	cv::minMaxLoc(mJr, &min_r, &max_r);
    cv::minMaxLoc(mJg, &min_g, &max_g);
    cv::minMaxLoc(mJb, &min_b, &max_b);
    std::cout << "Input ranges after imadjust - R: [" << min_r << ", " << max_r << "] "
              << "G: [" << min_g << ", " << max_g << "] "
              << "B: [" << min_b << ", " << max_b << "]" << std::endl;
    
    // 5. 拉普拉斯滤波
    cv::Mat mJb_temp = mJb.clone();
    applyLaplacianFilter(mJb_temp, mJb);
    cv::Mat mJg_temp = mJg.clone();
    applyLaplacianFilter(mJg_temp, mJg);
    cv::Mat mJr_temp = mJr.clone();
    applyLaplacianFilter(mJr_temp, mJr);
    
    // 6. 合并通道
    // std::vector<cv::Mat> channels_reconstruct = {mJb, mJg, mJr};
	std::vector<cv::Mat> channels_reconstruct = {mJr, mJg, mJb};
    cv::merge(channels_reconstruct, mJ);
}

// 创建拉普拉斯滤波器，提升图像边缘
void PolarizedDehazing::applyLaplacianFilter(const cv::Mat& input, cv::Mat& output){
	CV_Assert(input.type() == CV_8UC1);
    
    // 使用浮点数进行计算以获得更精确的结果
    cv::Mat input_float;
    input.convertTo(input_float, CV_32F, 1.0/255.0);  // 归一化到[0,1]
    
    // 使用与Matlab相同的拉普拉斯核
    cv::Mat kernel = (cv::Mat_<float>(3,3) << 
        0, 1, 0,
        1, -4, 1,
        0, 1, 0);
    
    // 使用filter2D进行卷积，边界处理为BORDER_REPLICATE
    cv::Mat laplacian_float;
    cv::filter2D(input_float, laplacian_float, CV_32F, kernel, 
                 cv::Point(-1,-1), 0, cv::BORDER_REPLICATE);
    
    // R1 = R - R_temp (使用浮点数计算)
    cv::Mat result_float = input_float - laplacian_float;
    
    // 将结果转换回0-255范围
    result_float.convertTo(output, CV_8U, 255.0);
}
