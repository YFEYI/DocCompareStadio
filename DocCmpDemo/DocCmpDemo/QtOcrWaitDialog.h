#pragma once

#include <QDialog>
#include <QIcon>
#include "ui_QtOcrWaitDialog.h"

class QtOcrWaitDialog : public QDialog
{
	Q_OBJECT

public:
	QtOcrWaitDialog(QWidget *parent = nullptr);
	~QtOcrWaitDialog();

	void setProgressBar(int progress);
	void resetProgressBar();
	void resetProgressInfomation();
	void setProgressInfomation(int progress, QString info);
	void setProgressInfomation(int progress, QString title, QString first, QString second);

private:
	Ui::QtOcrWaitDialogClass ui;

};
