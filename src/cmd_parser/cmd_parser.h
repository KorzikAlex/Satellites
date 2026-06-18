#pragma once

#include <QCommandLineParser>

class QCoreApplication;

class SatellitesCmdParser
{
public:
	explicit SatellitesCmdParser(const QCoreApplication& app);

	~SatellitesCmdParser() = default;

private:
	void addOptions();

	QCommandLineParser parser_;
};