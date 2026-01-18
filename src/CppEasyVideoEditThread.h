#pragma once
#include <QThread>
#include <qmutex.h>
#include <opencv2\core.hpp>

class CppEasyVideoEditThread :
	public QThread
{
	Q_OBJECT
public:	
	static CppEasyVideoEditThread* Get()
	{
		static CppEasyVideoEditThread vt;
		return &vt;
	}

	virtual ~CppEasyVideoEditThread();

	void run() override;
public:
	bool Open(const std::string fileName);
	double GetPos();
	bool Seek(double pos);
	bool Seek(int frame);
	void StopSave();
	bool StartSave(const std::string filename, int width =0 , int height =0, bool isColor =false);
signals:
	//��ʾԭ��Ƶ1ͼ��
	void ViewImage1(cv::Mat mat);

	//��ʾ���ͼ��
	void ViewDes(cv::Mat mat);

	void SaveEnd();
protected:
	CppEasyVideoEditThread();
private:
	QMutex mutex;
	//�Ƿ�ʼд��Ƶ
	bool isWrite = false;
	bool isPlay = false;
	int fps = 0;
};

