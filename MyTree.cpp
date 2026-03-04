#include "MyTree.h"

MyTree::MyTree() { root = nullptr; }

MyTree::MyTree(const MyTree& other) : varMap(other.varMap)
{
	root = cloneTree(other.root);
	std::cout << "copy\n";
}

MyTree::MyTree(MyTree&& other) noexcept : root(other.root), varMap(std::move(other.varMap))
{
	other.root = nullptr;
	std::cout << "move\n";
}

MyTree::~MyTree()
{
	delete root;
}

MyTree& MyTree::operator=(const MyTree& other)
{
	if (this != &other && other.root != nullptr)
	{
		clear();
		if (other.root != nullptr)
		{
			root = cloneTree(other.root);
			varMap = other.varMap;
		}
	}
	return *this;
}

MyTree& MyTree::operator=(MyTree&& other) noexcept
{
	if (this != &other){
		clear();
		this->root = other.root;
		this->varMap = std::move(other.varMap);
		other.root = nullptr;
	}
	return *this;
}

MyTree MyTree::operator+(const MyTree& other) const &
{
	MyTree result(*this);
	if (result.root != nullptr && other.root != nullptr)
	{
		result.replaceLeaf(other.root->clone());
		result.varMap.clear();
		result.root->collectVariables(result.varMap);
		
	}
	return std::move(result);
}

MyTree MyTree::operator+(MyTree&& other) const & noexcept
{
	if (root == nullptr) {return std::move(other);}
	if (other.root == nullptr) { return *this; }
	
	Node* temp = other.root;
	other.root = this->root->clone();
	other.root->replaceLeaf(temp);
	other.varMap.clear();
	other.root->collectVariables(other.varMap);
	
	return std::move(other);
}

MyTree MyTree::operator+(const MyTree& other) && noexcept
{
	if (root == nullptr) { return other; }
	if (other.root == nullptr)	{return std::move(*this);}
	
	this->root->replaceLeaf(other.root->clone());
	this->varMap.clear();
	this->root->collectVariables(this->varMap);
	
	return std::move(*this);
}

MyTree MyTree::operator+(MyTree&& other) && noexcept
{
	if (root == nullptr)
	{
		return std::move(other);
	}
	if (other.root == nullptr)
	{
		return std::move(*this);
	}
	this->root->replaceLeaf(other.root);
	other.root = nullptr;
	this->varMap.clear();
	this->root->collectVariables(this->varMap);
	
	return std::move(*this);
}

std::vector<std::string> MyTree::build(const std::vector<std::string>& tokens)
{
	clear();
	std::vector<std::string>::const_iterator iter = tokens.begin();
	std::ostringstream errorLog;
	try
	{
		root = buildRecursive(iter, tokens.end(), errorLog);
	}
	catch (std::exception& e) {
		errorLog << ERR_BUILD_FAIL << e.what() << std::endl;
		if (root != nullptr)
		{
			clear();
		}
	}
	std::vector <std::string> lines;
	if (!errorLog.str().empty())	//if log != empty
	{
		std::istringstream iss(errorLog.str());
		std::string line;
		while (std::getline(iss, line))
		{
			lines.push_back(line);
		}
	}
	if (root != nullptr) {
		root->collectVariables(varMap);
	}
	return lines;
}

Result<MyTree, Error> MyTree::buildResult(const std::vector<std::string>& tokens)
{
	MyTree tree;
	std::vector<std::string> errLines = tree.build(tokens);
	if (!errLines.empty())
	{
		std::vector<Error*> errors;
		for (const auto& str : errLines)
		{
			errors.push_back(new Error(str));
		}
		return Result<MyTree, Error>::fail(errors);
	}
	return Result<MyTree, Error>::ok(tree);
}

std::map<std::string, int> MyTree::getVariables() const
{
	return varMap;
}

int MyTree::compute(const std::vector<int>& values)
{
	if (root == nullptr)
	{
		throw std::exception("Error: tree empty");
	}

	if (values.size() != varMap.size())
	{
		throw std::exception("Error: Insufficient number of variables");
	}

	std::map<std::string, int>::iterator iter = varMap.begin();
	int i = 0;
	while (iter != varMap.end())
	{
		varMap[iter->first] = values[i];
		iter++;
		i++;
	}

	return root->compute(varMap);
}

void MyTree::printTree(std::ostream& os) const
{
	if (root == nullptr)
	{
		os << ERR_ROOT_NULL;
		return;
	}
	root->print(os);
	os << std::endl;
}

Node* MyTree::cloneTree(const Node* node) const
{
	if (node != nullptr)
	{
		return node->clone();
	}
	throw std::exception("node = null");
}

void MyTree::clear()
{
	delete root;
	root = nullptr;
	varMap.clear();
}

bool MyTree::replaceLeaf(Node* newLeaf)
{
	if (root == nullptr)
	{
		root = newLeaf;
		return true;
	}

	if (newLeaf == nullptr)
	{
		return false;
	}

	if (root->isLeaf())
	{
		delete root;
		root = newLeaf;
		return true;
	}

	return root->replaceLeaf(newLeaf);
}

Node* MyTree::buildRecursive(std::vector<std::string>::const_iterator& iter, const std::vector<std::string>::const_iterator end, std::ostringstream& errorLog)
{
	if (iter == end)
	{
		errorLog << ERR_MISSING_VALUE;
		return new NumberNode(1);
	}

	std::string token = fixToken(*iter++, errorLog);
	while (token.empty() && iter != end)
	{
		token = fixToken(*iter++, errorLog);
	}

	if (token.empty())
	{
		errorLog << ERR_MISSING_VALUE;
		return new NumberNode(1);
	}

	if (isBinaryOp(token))
	{
		Node* left = buildRecursive(iter, end, errorLog);
		Node* right = buildRecursive(iter, end, errorLog);

		return new BinaryNode(left, token[0], right);
	}
	else if (isUnaryOp(token))
	{
		Node* child = buildRecursive(iter, end, errorLog);
		return new UnaryNode(token == SIN, child);
	}
	else if (isNumber(token))
	{
		return new NumberNode(std::stoi(token));
	}
	else if (isVarName(token))
	{
		return new VarNode(token);
	}
	else {
		errorLog << MSG_INV_TOKEN << token << std::endl;
		return new NumberNode(1);
	}

}

bool MyTree::isBinaryOp(const std::string& token)
{
	if (token.length() > 1)
	{
		return false;
	}
	return token[0] == ADDITION || token[0] == MULTIPLY || token[0] == SUBTRACT || token[0] == DIVISION;
}

bool MyTree::isUnaryOp(const std::string& token)
{
	return token == SIN || token == COS;
}

bool MyTree::isNumber(const std::string& token)
{
	for (char ch : token)
	{
		if (!isdigit(ch))
		{
			return false;
		}
	}
	return true;
}

bool MyTree::isVarName(const std::string& token)
{
	for (char c : token)
	{
		if (!std::isalpha(c))
			return false;
	}
	return true;
}

std::string MyTree::fixToken(const std::string& token, std::ostringstream& errorLog)
{
	std::string fixed;
	for (char ch : token)
	{
		if (std::isalnum(ch) || ch == ADDITION || ch == SUBTRACT || ch == MULTIPLY || ch == DIVISION) {
			fixed += ch;
		}
		else
		{
			errorLog << MSG_INV_TOKEN << ch << std::endl;
		}
	}
	return fixed;
}
