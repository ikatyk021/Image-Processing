#include "ImageScaler.h"

#include <iostream>
using namespace std;


cv::Mat ImageScaler::Resize(const cv::Mat &origImg, const int newWidth, const int newHeight)
{
	cv::Size newSize(newWidth, newHeight);
	cv::Mat editImg = cv::Mat(newSize, origImg.type());
	double differ_height = (double)newHeight / origImg.rows;
	double differ_width = (double)newWidth / origImg.cols;
	for (double h = 0; h < newHeight; h++) {
		for (double w = 0; w < newWidth; w++) {
			double orig_h = h / differ_height;	//算height跟width差幾倍
			double orig_w = w / differ_width;
			double a = orig_w - (int)orig_w;
			double b = orig_h - (int)orig_h;	//取小數部分
			cv::Vec3b color_leftup;
			cv::Vec3b color_leftdown;
			cv::Vec3b color_rightdown;
			cv::Vec3b color_rightup;
			//判斷是否為邊邊的格子，並取他周遭格子的顏色
			if (orig_h > 0 && orig_h < origImg.rows - 1 && orig_w > 0 && orig_w < origImg.cols - 1) {
				color_leftup = origImg.at<cv::Vec3b>((int)orig_h, (int)orig_w);
				color_leftdown = origImg.at<cv::Vec3b>((int)orig_h + 1, (int)orig_w);
				color_rightup = origImg.at<cv::Vec3b>((int)orig_h, (int)orig_w + 1);
				color_rightdown = origImg.at<cv::Vec3b>((int)orig_h + 1, (int)orig_w + 1);
			}
			else if (orig_h == origImg.rows - 1) {
				if (orig_w == origImg.cols - 1) {
					color_leftup = origImg.at<cv::Vec3b>((int)orig_h, (int)orig_w);
					color_leftdown = cv::Vec3b(0, 0, 0);
					color_rightup = cv::Vec3b(0, 0, 0);
					color_rightdown = cv::Vec3b(0, 0, 0);
				}
				color_leftup = origImg.at<cv::Vec3b>((int)orig_h, (int)orig_w);
				color_leftdown = cv::Vec3b(0, 0, 0);
				color_rightup = origImg.at<cv::Vec3b>((int)orig_h, (int)orig_w + 1);
				color_rightdown = cv::Vec3b(0, 0, 0);
			}
			else if (orig_w == origImg.cols - 1) {
				color_leftup = origImg.at<cv::Vec3b>((int)orig_h, (int)orig_w);
				color_leftdown = origImg.at<cv::Vec3b>((int)orig_h + 1, (int)orig_w);
				color_rightup = cv::Vec3b(0, 0, 0);
				color_rightdown = cv::Vec3b(0, 0, 0);
			}
			//用取到的顏色計算bilinear 
			editImg.at<cv::Vec3b>(h, w) = (1 - a) * (1 - b) * color_leftup + (1 - a) * b * color_leftdown + a * (1 - b) * color_rightup + a * b * color_rightdown;
		}
	}
	// Add your implementation for image scaling here.
	// -----------------------------------------------------------------------.
	// This line uses OpenCV's built-in function.
	// Please comment or remove it when you start to implement.
	//cv::resize(origImg, editImg, newSize);
	return editImg;
}

