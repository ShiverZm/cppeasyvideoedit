#include "CppEasyVideoEditUI.h"
#include "CppEasyVideoEditThread.h"
#include "CppEasyVideoEditFilter.h"
#include <QFileDialog>
#include <QMessageBox>
#include <string>
#include <QObject>

static bool isExport = false;
static bool isColor = true;
static bool isMark = false;

CppEasyVideoEditUI::CppEasyVideoEditUI(QWidget *parent)
    : QWidget(parent),
	pressSlider(false)
{
    ui.setupUi(this);
	//setWindowFlags(Qt::FramelessWindowHint);
	qRegisterMetaType<cv::Mat>("cv::Mat");

	//ԭʼ��Ƶ ��ʾ�ź�
	QObject::connect(
				CppEasyVideoEditThread::Get(),
				SIGNAL(ViewImage1(cv::Mat)),
				ui.src1Video,
				SLOT(SetImage(cv::Mat))
	);

	//ԭʼ��Ƶ ��ʾ�ź�
	QObject::connect(
		CppEasyVideoEditThread::Get(),
		SIGNAL(ViewDes(cv::Mat)),
		ui.des,
		SLOT(SetImage(cv::Mat))
		);

	//������Ƶ����
	QObject::connect(CppEasyVideoEditThread::Get(),
		SIGNAL(SaveEnd()),
		this,
		SLOT(ExportEnd())
		);

	startTimer(40);

}

void CppEasyVideoEditUI::Open()
{
	QString name = QFileDialog::getOpenFileName(this, QString::fromLocal8Bit("��ѡ����Ƶ�ļ�"));
	if (name.isEmpty())return;
	std::string file = name.toLocal8Bit().data();

	if (!CppEasyVideoEditThread::Get()->Open(file))
	{
		QMessageBox::information(this, "error", name + " open failed!");
		return;
	}
}

CppEasyVideoEditUI::~CppEasyVideoEditUI()
{
}

void CppEasyVideoEditUI::timerEvent(QTimerEvent * e)
{
	if (pressSlider) {
		return;
	}

	double pos = CppEasyVideoEditThread::Get()->GetPos();
	ui.playSlider->setValue(pos * 1000);
}

void CppEasyVideoEditUI::SliderPress()
{
	pressSlider = true;
}

void CppEasyVideoEditUI::SliderRelease()
{
	pressSlider = false;
}

void CppEasyVideoEditUI::SetPos(int pos)
{
	CppEasyVideoEditThread::Get()->Seek((double)pos / 1000);
}

//���ù�����
void CppEasyVideoEditUI::Set()
{
	CppEasyVideoEditFilter::Get()->Clear();
	
	//�ԱȶȺ�����
	if (ui.bright->value() > 0 ||
		ui.contrast->value()>1)
	{
		CppEasyVideoEditFilter::Get()->Add(XTask{ XTASK_GAIN,
		{ (double)ui.bright->value(), ui.contrast->value() }
		});
	}

}

//��������
void CppEasyVideoEditUI::ExportEnd()
{
	isExport = false;
	ui.exportButton->setText("Start Export");

}
//������Ƶ
void CppEasyVideoEditUI::Export()
{

	if (isExport)
	{
		//ֹͣ����
		CppEasyVideoEditThread::Get()->StopSave();
		isExport = false;
		ui.exportButton->setText("Start Export");
		return;
	}
	//��ʼ����
	QString name = QFileDialog::getSaveFileName(
		this, "save", "./res/out1.avi");
	if (name.isEmpty()) {
		return;
	}
	std::string filename = name.toLocal8Bit().data();
	//int w = ui.width->value();
	//int h = ui.height->value();
	if (CppEasyVideoEditThread::Get()->StartSave(filename/*, w, h, isColor*/))
	{
		isExport = true;
		ui.exportButton->setText("Stop Export");
	}


}
