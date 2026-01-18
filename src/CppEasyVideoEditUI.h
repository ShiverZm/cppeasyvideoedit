#pragma once

#include <QtWidgets/QWidget>
#include "ui_CppEasyVideoEditUI.h"

class CppEasyVideoEditUI : public QWidget
{
    Q_OBJECT

public:
    CppEasyVideoEditUI(QWidget *parent = Q_NULLPTR);
	virtual ~CppEasyVideoEditUI();
	void timerEvent(QTimerEvent *e)override;

public slots:
	void Open();	
	void SliderPress();
	void SliderRelease();
	//�������϶�
	void SetPos(int);
	void Set();
	void Export();
	//��������
	void ExportEnd();
private:
    Ui::CppEasyVideoEditUIClass ui; 
	bool pressSlider;
};
