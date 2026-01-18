#include "CppEasyVideoEditThread.h"
#include "CppEasyVideoEditFilter.h"
#include <opencv2/core.hpp>
#include <opencv2/imgcodecs.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc.hpp>
#include <iostream>
using namespace cv;


static VideoCapture cap1;
static VideoWriter vw;

static bool isexit = false;

CppEasyVideoEditThread::CppEasyVideoEditThread()
{
	start();
}


CppEasyVideoEditThread::~CppEasyVideoEditThread()
{
	mutex.lock();
	isexit = true;
	mutex.unlock();
	wait();
}

bool CppEasyVideoEditThread::Seek(double pos)
{
	double count = cap1.get(CAP_PROP_FRAME_COUNT);
	int frame = pos *count;
	return Seek(frame);
}

//��ת��Ƶ 
///@para frame int ֡λ��
bool CppEasyVideoEditThread::Seek(int frame)
{
	mutex.lock();
	if (!cap1.isOpened())
	{
		mutex.unlock();
		return  false;
	}
	int re = cap1.set(CAP_PROP_POS_FRAMES, frame);
	mutex.unlock();
	return re;
}

void CppEasyVideoEditThread::run()
{
	Mat mat1;
	//for (;;)
	while (!isexit)
	{
		mutex.lock();
		if (isexit)
		{
			mutex.unlock();
			break;
		}
		//�ж���Ƶ�Ƿ��
		if (!cap1.isOpened())
		{
			mutex.unlock();
			msleep(5);
			continue;
		}
		
		//if (!isPlay)
		//{
		//	mutex.unlock();
		//	msleep(5);
		//	continue;
		//}
		
		//��ȡһ֡��Ƶ�����벢��ɫת��
		if (!cap1.read(mat1) || mat1.empty())
		{
			mutex.unlock();
			//��������βλ�ã�ֹͣ����
			if (isWrite)
			{
				StopSave();
				SaveEnd();
			}

			msleep(5);
			continue;
		}

		//��ʾͼ��1
		if (!isWrite){
			ViewImage1(mat1);
		}

		//ͨ��������������Ƶ
		Mat des = CppEasyVideoEditFilter::Get()->Filter(mat1, Mat());

		//��ʾ���ɺ�ͼ��
		if (!isWrite){
			ViewDes(des);
		}

		int s = 0;
		s = 1000 / fps;
		if (isWrite)
		{
			s = 1;
			vw.write(des);
		}

		mutex.unlock();
		msleep(40);
	}
}

bool CppEasyVideoEditThread::Open(const std::string fileName)
{
	std::cout << "open :" << fileName << std::endl;
	bool re = cap1.open(".\\res\\test.avi");
	std::cout << re << std::endl;

	if (!re) {
		return re;
	}

	fps = cap1.get(CAP_PROP_FPS);
	if (fps <= 0) {
		fps = 25;
	}
	return true;
}

//���ص�ǰ���ŵ�λ��
double CppEasyVideoEditThread::GetPos()
{
	double pos = 0; 
	mutex.lock();
	if (!cap1.isOpened())
	{
		mutex.unlock();
		return pos;
	}
	double count = cap1.get(CAP_PROP_FRAME_COUNT);
	double cur = cap1.get(CAP_PROP_POS_FRAMES);
	if (count>0.001){
		pos = cur / count;
	}
	mutex.unlock();
	return pos;
}

//��ʼ������Ƶ
bool CppEasyVideoEditThread::StartSave(const std::string filename, int width, int height, bool isColor)
{
	std::cout << "��ʼ����" << std::endl;
	Seek(0);
	mutex.lock();
	if (!cap1.isOpened())
	{
		mutex.unlock();
		return false;
	}
	if (width <= 0){
		width = cap1.get(CAP_PROP_FRAME_WIDTH);
	}
	if (height <= 0) {
		height = cap1.get(CAP_PROP_FRAME_HEIGHT);
	}

	int codec = CV_FOURCC('X', '2', '6', '4');
	//int codec = CV_FOURCC('M', 'J', 'P', 'G');
	//int codec = VideoWriter::fourcc('X', '2', '6', '4');

	vw.open(filename,
		codec,
		this->fps,
		Size(width, height), isColor
		);
	if (!vw.isOpened())
	{
		mutex.unlock();
		std::cout << "start save failed!" << std::endl;
		return false;
	}
	this->isWrite = true;
	mutex.unlock();
	return true;
}

//ֹͣ������Ƶ��д����Ƶ֡������
void CppEasyVideoEditThread::StopSave()
{
	
	mutex.lock();
	vw.release();
	isWrite = false;
	mutex.unlock();
	std::cout << "ֹͣ����" << std::endl;
}
