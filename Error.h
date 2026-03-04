//Error.h
#pragma once
#include <string>
class Error
{
public:
	Error(const std::string& description);
	Error(const Error& other);
	const std::string& getDescription() const;

private:
	std::string description;
};

