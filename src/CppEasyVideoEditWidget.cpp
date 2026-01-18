#include "CppEasyVideoEditWidget.h"
#include <opencv2/core.hpp>
#include <opencv2/imgcodecs.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc.hpp>
#include <iostream>
#include <QPainter>

using namespace cv;

CppEasyVideoEditWidget::CppEasyVideoEditWidget(QWidget *p):QOpenGLWidget(p)
{
}


CppEasyVideoEditWidget::~CppEasyVideoEditWidget()
{

}

void CppEasyVideoEditWidget::paintEvent(QPaintEvent * e)
{
	QPainter p;
	p.begin(this);
	p.drawImage(QPoint(0, 0), img);
	p.end();
}

void CppEasyVideoEditWidget::SetImage(cv::Mat mat)
{
	QImage::Format fmt = QImage::Format_RGB888;
	int pixSize = 3;

	//�Ҷ�ͼ
	if (img.isNull() || img.format() != fmt)
	{
		delete img.bits();
		uchar *buf = new uchar[width()*height() * pixSize];
		img = QImage(buf, width(), height(), fmt);
	}

	Mat des;
	//����ͼ���С
	cv::resize(mat, des, Size(img.size().width(), img.size().height()));

	//����ͼ����ɫ��ʽ
	if (pixSize>1){
		cv::cvtColor(des, des, COLOR_BGR2RGB);
	}

	//�����ڴ�ռ�
	memcpy(img.bits(), des.data, des.cols*des.rows*des.elemSize());
	update();
}
