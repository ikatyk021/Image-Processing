#include "ImageFilter.h"


cv::Mat GaussianFilter::Filter(const cv::Mat& img)
{
	int radius = (int)ceil(2 * spatialSigma);
	
	cv::Mat fltImg = cv::Mat(img.size(), img.type());
	
	//用二維vector將filter先算好存起來
	std::vector<std::vector<double>> filter;	
	for (int i = -radius; i <= radius; i++) {
		std::vector<double> f;
		for (int j = -radius; j <= radius; j++) {
			double weight = exp(-1 * ((pow(i, 2) + pow(j, 2)) / (2 * pow(spatialSigma, 2))));
			f.push_back(weight);
		}
		filter.push_back(f);
	}

	for (int h = 0; h < img.rows; h++) {
		for (int w = 0; w < img.cols; w++) {
			double weightsum = 0;
			cv::Vec3d colorsum = cv::Vec3d(0.0, 0.0, 0.0);
			//開始跑filter
			for (int i = -radius; i <= radius; i++) {
				for (int j = -radius; j <= radius; j++) {
					int x = w + i;
					int y = h + j;
					//判斷是否超出邊界
					if (x < 0 || x >= img.cols || y < 0 || y >= img.rows) {
						continue;
					}
					//將顏色乘上該格的權重
					colorsum += img.at<cv::Vec3b>(y, x) * filter[i + radius][j + radius];
					weightsum += filter[i + radius][j + radius];
				}
			}
			colorsum /= weightsum;	//最後除上權重和
			fltImg.at<cv::Vec3b>(h, w) = colorsum;
		}
	}
	/// Add your implementation for Gaussian filtering here.
	// -----------------------------------------------------------------------.
	// These lines use OpenCV's built-in function.
	// Please comment or remove them when you start to implement.
	int kernelSize = 2 * radius + 1;
	//cv::GaussianBlur(img, fltImg, cv::Size(kernelSize, kernelSize), spatialSigma);
	

	return fltImg;
}


cv::Mat BilateralFilter::Filter(const cv::Mat& img)
{
	int radius = (int)ceil(2 * spatialSigma);
	
	cv::Mat fltImg = cv::Mat(img.size(), img.type());
	
	for (int h = 0; h < img.rows; h++) {
		for (int w = 0; w < img.cols; w++) {
			double weightsum = 0;
			cv::Vec3d colorsum = cv::Vec3d(0.0, 0.0, 0.0);
			cv::Vec3b orig_c = img.at<cv::Vec3b>(h, w);
			//開始跑filter
			for (int i = -radius; i <= radius; i++) {
				for (int j = -radius; j <= radius; j++) {
					int x = w + i;
					int y = h + j;
					//判斷是否超出邊界
					if (x < 0 || x >= img.cols || y < 0 || y >= img.rows) {
						continue;
					}
					cv::Vec3b c = img.at<cv::Vec3b>(y, x);
					double pos_weight = exp(-1 * ((pow(i, 2) + pow(j, 2)) / (2 * pow(spatialSigma, 2))));
					double color_weight = exp(-1 * ((pow(c[0] - orig_c[0], 2) + pow(c[1] - orig_c[1], 2) + pow(c[2] - orig_c[2], 2)) / (2 * pow(rangeSigma, 2))));
					//總權重是顏色差的權重乘上位置差的權重
					double weight = pos_weight * color_weight;
					//將顏色乘上該格的權重
					weightsum += weight;
					colorsum += img.at<cv::Vec3b>(y, x) * weight;
				}
			}
			colorsum /= weightsum;	//最後除上權重和
			fltImg.at<cv::Vec3b>(h, w) = colorsum;
		}
	}
	/// Add your implementation for bilateral filtering here.
	// -----------------------------------------------------------------------.
	// This line copies the original image to the destination.
	// Please comment or remove it when you start to implement.
	//fltImg = img.clone();
	
	return fltImg;
}

