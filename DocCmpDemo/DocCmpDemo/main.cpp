#include "QtBaseGui.h"
#include <QtWidgets/QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
	const QString key = "Document_Compare_Tool_SingleInstance";
	// 防止异常退出导致的死锁
	QSystemSemaphore semaphore(key + "_sem", 1);
	semaphore.acquire();

	QSharedMemory sharedMemory(key);
	bool alreadyRunning = !sharedMemory.create(1);

	semaphore.release();

	if (alreadyRunning) {
		QMessageBox::information(
			nullptr,
			QObject::tr("Warn"),
			QObject::tr("The conversion software is already running.")
		);
		return 0;
	}

    QtBaseGui w;
	a.setWindowIcon(QIcon(":/QtBaseGui/image/LogoDY64.ico"));
    w.show();
    return a.exec();
}
