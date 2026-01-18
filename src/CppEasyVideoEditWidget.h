#pragma once
#include <qopenglwidget.h>
#include <opencv2\core.hpp>
#include <QImage>

class CppEasyVideoEditWidget :
	public QOpenGLWidget
{
	Q_OBJECT
public:
	CppEasyVideoEditWidget(QWidget *p);
	virtual ~CppEasyVideoEditWidget();
	void paintEvent(QPaintEvent *e) override;
public slots:
	//��ʾԭ��Ƶ1ͼ��
	void SetImage(cv::Mat mat);
protected:
	QImage img;
};

