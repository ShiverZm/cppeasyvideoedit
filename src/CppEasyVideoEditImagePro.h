#pragma once

#include <opencv2/core.hpp>
#include <opencv2/imgcodecs.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc.hpp>
#include <iostream>

class CppEasyVideoEditImagePro
{
public:
	CppEasyVideoEditImagePro();
	~CppEasyVideoEditImagePro();

	void Set(cv::Mat mat1, cv::Mat mat2);
	cv::Mat Get() { return des; }

	//�������ȺͶԱȶ�
	///@para bright double ���� 0~100
	///@para contrast int �Աȶ� 1.0 ~ 3.0
	void Gain(double bright, double contrast);

	//ͼ����
	void FlipX();
	void FlipY();
	void FlipXY();
private:
	//ԭͼ
	cv::Mat src1;
	cv::Mat src2;

	//Ŀ��ͼ
	cv::Mat des;
};

