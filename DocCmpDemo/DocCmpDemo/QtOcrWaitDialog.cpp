#include "QtOcrWaitDialog.h"

QtOcrWaitDialog::QtOcrWaitDialog(QWidget *parent)
	: QDialog(parent)
{
	ui.setupUi(this);
	setWindowIcon(QIcon(":/QtBaseGui/image/LogoDY64.ico"));
	setWindowTitle(QStringLiteral("请等待..."));
}

QtOcrWaitDialog::~QtOcrWaitDialog()
{}

void QtOcrWaitDialog::setProgressBar(int progress)
{
	ui.progressBar->setValue(progress);
}

void QtOcrWaitDialog::resetProgressBar()
{
	ui.progressBar->setValue(0);
}

void QtOcrWaitDialog::resetProgressInfomation()
{
	ui.progressBar->setValue(100);
	ui.infomation->setText(QStringLiteral("正在提取(%1 - %2)").arg(1).arg(1));
}

void QtOcrWaitDialog::setProgressInfomation(int progress, QString info)
{
	//ui.progressBar->setValue(progress);
	ui.progressBar->setRange(0, 100);
	ui.progressBar->setValue(100);
	ui.infomation->setText(info);
}

void QtOcrWaitDialog::setProgressInfomation(int progress, QString title, QString first, QString second)
{
	ui.progressBar->setValue(100);
	ui.infomation->setText(QStringLiteral("%1(%2 - %3)").arg(title).arg(first).arg(second));
}
