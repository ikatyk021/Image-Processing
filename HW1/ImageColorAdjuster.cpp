#include "ImageColorAdjuster.h"
#include<iostream>
using namespace std;


cv::Mat ImageColorAdjuster::RemapColorCurve1(const cv::Mat& image)
{
	cv::Mat newImage = cv::Mat(image.size(), image.type());

	int width  = image.cols;
	int height = image.rows;
	for (int h = 0; h < height; ++h) {
		for (int w = 0; w < width; ++w) {
			// Get pixel color.
			cv::Vec3b orig_color = image.at<cv::Vec3b>(h, w);

			double orig_b = orig_color[0];
			double orig_g = orig_color[1];
			double orig_r = orig_color[2];
			// RGB to YCbCr 
			double Y = 0.299 * orig_r + 0.587 * orig_g + 0.114 * orig_b;
			double Cb = 0.568 * (orig_b - Y) + 128;
			double Cr = 0.713 * (orig_r - Y) + 128;

			//將Y標準化再做次方計算
			Y /= 255;
			Y = pow(Y, 0.85);
			Y *= 255;
			// YCbCr to RGB.
			double R = Y + 1.371 * (Cr - 128);
			double G = Y - 0.698 * (Cr - 128) - 0.336 * (Cb - 128);
			double B = Y + 1.732 * (Cb - 128);

			// Write the new color to newImage.
			newImage.at<cv::Vec3b>(h, w) = cv::Vec3d(B, G, R);
		}
	}
	return newImage;
}


cv::Mat ImageColorAdjuster::RemapColorCurve2(const cv::Mat& image)
{
	cv::Mat newImage = cv::Mat(image.size(), image.type());
	
	int width  = image.cols;
	int height = image.rows;
	for (int h = 0; h < height; ++h) {
		for (int w = 0; w < width; ++w) {
			cv::Vec3b orig_color = image.at<cv::Vec3b>(h, w);
			double orig_b = orig_color[0];
			double orig_g = orig_color[1];
			double orig_r = orig_color[2];
			double Y = 0.299 * orig_r + 0.587 * orig_g + 0.114 * orig_b;
			double Cb = 0.568 * (orig_b - Y) + 128;
			double Cr = 0.713 * (orig_r - Y) + 128;

			Y /= 255;
			Y = pow(Y, 1.50);
			Y *= 255;

			double R = Y + 1.371 * (Cr - 128);
			double G = Y - 0.698 * (Cr - 128) - 0.336 * (Cb - 128);
			double B = Y + 1.732 * (Cb - 128);

			newImage.at<cv::Vec3b>(h, w) = cv::Vec3d(B, G, R);
			// Add you implementation here.
			// ---------------------------------------------------------------.
			// Get pixel color.

			// RGB to YCbCr (please use the formula on slides).
			
			// Scale the luminance channel.
			// Y' = Y^{1.50}.
			
			// YCbCr to RGB.
			
			// Write the new color to newImage.
			
		}
	}
	return newImage;
}