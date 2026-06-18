#pragma once

#include <vector>
#include <string>

#include <domain/tle_record.h>

class ITleParser
{
public:
	virtual ~ITleParser() = default;

	virtual std::vector<TleRecord> parse(const std::string& tleString) = 0;
};
