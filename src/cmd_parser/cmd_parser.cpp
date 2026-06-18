#include "cmd_parser.h"

#include <QCoreApplication>

SatellitesCmdParser::SatellitesCmdParser(const QCoreApplication& app)
{
	this->addOptions();
	this->parser_.process(app);
}

void SatellitesCmdParser::addOptions()
{
	this->parser_.setApplicationDescription("Satellites Command Line Parser");
	this->parser_.addHelpOption();
	this->parser_.addVersionOption();

	this->parser_.addOptions({});
}
