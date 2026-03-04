//Error.cpp
#include "Error.h"

Error::Error(const std::string& description) : description(description)
{}

Error::Error(const Error& other) : description(other.description)
{}

const std::string& Error::getDescription() const
{
	return description;
}

