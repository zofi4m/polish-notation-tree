//Tree.h
#pragma once
#include "Node.h"
#include "Result.h"
#include "Error.h"
#include <vector>
#include <sstream>
#include <cctype>

static const std::string ERR_MISSING_VALUE = "Inserted missing value: 1\n",
MSG_FORMULA_CHANGED = "Fixed formula: ", MSG_INV_TOKEN = "Ommited token: ",
ERR_ROOT_NULL = "Tree empty\n", ERR_BUILD_FAIL = "Failed to build formula, reason: ";

class MyTree
{
private:
	Node* root;

	std::map<std::string, int> varMap;

public:
	MyTree();
	MyTree(const MyTree& other);
	MyTree(MyTree&& other) noexcept;
	~MyTree();
	
	MyTree& operator=(const MyTree& other);
	MyTree& operator=(MyTree&& other) noexcept;
	MyTree operator+(const MyTree& other) const &;	//tree joining
	MyTree operator+(MyTree&& other) const & noexcept;
	MyTree operator+(const MyTree& other) && noexcept;
	MyTree operator+(MyTree&& other) && noexcept;
	
	std::vector<std::string> build(const std::vector<std::string>& tokens);
	static Result<MyTree, Error> buildResult(const std::vector<std::string>& tokens);
	std::map<std::string, int> getVariables() const;
	int compute(const std::vector<int>& values);
	void printTree(std::ostream& os) const;

private:
	Node* cloneTree(const Node* root) const;

	void clear();
	bool replaceLeaf(Node* newLeaf);
	Node* buildRecursive(std::vector<std::string>::const_iterator& iter, const std::vector<std::string>::const_iterator end, std::ostringstream& errorLog);
	bool isBinaryOp(const std::string& token);
	bool isUnaryOp(const std::string& token);
	bool isNumber(const std::string& token);
	bool isVarName(const std::string& token);
	std::string fixToken(const std::string& token, std::ostringstream& errorLog);
};

