#include "satellites_application.h"

SatellitesApplication::SatellitesApplication(int& argc, char* argv[])
	: QApplication(argc, argv) 
{
	this->setApplicationName("Satellites");
	this->setOrganizationName("KorzikAlex");
}
