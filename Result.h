//Result.h
#pragma once
#include <vector>
#include "Error.h"

template <typename T, typename E>
class Result
{
public:
	Result(const T& value);
	Result(E* ptError);
	Result(std::vector<E*>& errors);
	Result(const Result<T, E>& other);
	~Result();
	static Result<T, E> ok(const T& value);
	static Result<T, E> fail(E* ptError);
	static Result<T, E> fail(std::vector<E*>& errors);
	Result<T, E>& operator=(const Result<T, E>& other);
	bool isSuccess();
	T getValue();
	std::vector<E*>& getErrors();
private:
	T* ptValue;
	std::vector<E*> errors;

	void clearErrs();
};

template<typename T, typename E>
Result<T, E>::Result(const T& value) : ptValue(new T(value))
{}

template<typename T, typename E>
Result<T, E>::Result(E* ptError)
{
	errors.push_back(ptError);
}

template<typename T, typename E>
Result<T, E>::Result(std::vector<E*>& errors) : errors(errors) {}

template<typename T, typename E>
Result<T, E>::Result(const Result<T, E>& other) : ptValue(other.errors.empty() ? new T(*other.ptValue) : nullptr)
{
	for (int i = 0; i < other.errors.size(); i++)
	{
		this->errors.push_back(new E(*other.errors[i]));
	}
}

template<typename T, typename E>
Result<T, E>::~Result()
{
	delete ptValue;
	clearErrs();
}

template<typename T, typename E>
Result<T, E> Result<T, E>::ok(const T& value)
{
	return Result<T, E>(value);
}

template<typename T, typename E>
Result<T, E> Result<T, E>::fail(E* ptError)
{
	return Result<T, E>(ptError);
}

template<typename T, typename E>
Result<T, E> Result<T, E>::fail(std::vector<E*>& errors)
{
	return Result<T, E>(errors);
}

template<typename T, typename E>
Result<T, E>& Result<T, E>::operator=(const Result<T, E>& other)
{
	if (this != &other)
	{
		delete ptValue;
		clearErrs();

		if (other.isSuccess())
		{
			ptValue = new T(*other.ptValue);
		}
		else
		{
			for (auto otherErr : other.errors)
			{
				this->errors.push_back(new E(*otherErr));
			}
		}
	}
	return *this;
}

template<typename T, typename E>
bool Result<T, E>::isSuccess()
{
	return errors.empty();
}

template<typename T, typename E>
T Result<T, E>::getValue()
{
	if (!isSuccess())
	{
		//exception would be better
		return T();
	}
	return *ptValue;
}

template<typename T, typename E>
std::vector<E*>& Result<T, E>::getErrors()
{
	return errors;
}

template<typename T, typename E>
void Result<T, E>::clearErrs()
{
	for (auto& ptError : errors)
	{
		delete ptError;
	}
	errors.clear();
}

template<typename E>
class Result<void, E>;

//#include "ResultVoid.h"

//Result<double, Error> divide(double dDividend, double dDivisor)
//{
//	if (dDivisor == 0)
//	{
//		return Result<double, Error>::fail(new Error("cannot divide by zero"));
//	}
//	return Result<double, Error>::ok(dDividend / dDivisor);
//}