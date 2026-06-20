#include "satellites_application.h"

#include <QFile>

SatellitesApplication::SatellitesApplication(int& argc, char* argv[])
	: QApplication(argc, argv)
{
	this->setApplicationName("Satellites");
	this->setOrganizationName("KorzikAlex");
	this->loadQssStyle();
}

void SatellitesApplication::loadQssStyle()
{
	QFile file(":/style.qss");
	if (file.open(QIODevice::ReadOnly | QIODevice::Text)) {
		this->setStyleSheet(QString::fromUtf8(file.readAll()));
	}
}
