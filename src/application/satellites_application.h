#pragma once

#include <QApplication>

class SatellitesApplication
	: public QApplication
{
	Q_OBJECT

public:
	explicit SatellitesApplication(int& argc, char* argv[]);
	~SatellitesApplication() override = default;

private:
	void loadQssStyle();
};
