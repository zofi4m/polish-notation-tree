#include "Node.h"
#include <sstream>

//name: letters (at least one), digits, symbols ignored with message !!
VarNode::VarNode(std::string name) : name(name) {}
int VarNode::compute(const std::map<std::string, int>& varMap) const
{
	return varMap.at(name);
}
void VarNode::collectVariables(std::map<std::string, int>& varMap)
{
	varMap[name] = 1;
}
void VarNode::print(std::ostream& os) { os << name; }

Node* VarNode::clone() const
{
	return new VarNode(name);
}

bool VarNode::isLeaf()
{
	return true;
}

bool VarNode::replaceLeaf(Node* newLeaf)
{
	return true;
}

//positive integers only
NumberNode::NumberNode(int number) : value(number) {}
int NumberNode::compute(const std::map<std::string, int>& varMap) const { return value; }
void NumberNode::collectVariables(std::map<std::string, int>& varMap) {}
void NumberNode::print(std::ostream& os) { os << value; }

Node* NumberNode::clone() const
{
	return new NumberNode(value);
}

bool NumberNode::isLeaf()
{
	return true;
}

bool NumberNode::replaceLeaf(Node* newLeaf)
{
	return true;
}

BinaryNode::BinaryNode(Node* left, char op, Node* right) : leftPt(left), oper(op), rightPt(right) {}

BinaryNode::~BinaryNode()
{
	delete leftPt;
	delete rightPt;
}

int BinaryNode::compute(const std::map<std::string, int>& varMap) const
{
	int leftVal = leftPt->compute(varMap);
	int rightVal = rightPt->compute(varMap);
	switch (oper) {
	case ADDITION: return leftVal + rightVal;
	case SUBTRACT: return leftVal - rightVal;
	case MULTIPLY: return leftVal * rightVal;
	case DIVISION:
		if (rightVal == 0)
		{
			std::ostringstream os;
			rightPt->print(os);
			throw std::runtime_error("right side of division equal 0: " + os.str());
		}
		return leftVal / rightVal;
	}
	throw std::exception("unknown operator");
}

void BinaryNode::collectVariables(std::map<std::string, int>& varMap)
{
	leftPt->collectVariables(varMap);
	rightPt->collectVariables(varMap);
}

void BinaryNode::print(std::ostream& os)
{
	os << oper << SPACE;
	leftPt->print(os);
	os << SPACE;
	rightPt->print(os);
}

Node* BinaryNode::clone() const
{
	return new BinaryNode(leftPt->clone(), oper, rightPt->clone());
}

bool BinaryNode::isLeaf()
{
	return false;
}

bool BinaryNode::replaceLeaf(Node* newLeaf)
{
	if (leftPt->isLeaf()) {
		delete leftPt;
		leftPt = newLeaf;
		return true;
	}
	if (rightPt->isLeaf()) {
		delete rightPt;
		rightPt = newLeaf;
		return true;
	}
	return (leftPt->replaceLeaf(newLeaf)) || (rightPt->replaceLeaf(newLeaf));
}

UnaryNode::UnaryNode(bool sin, Node* arg) : isSine(sin), argPt(arg) {}

UnaryNode::~UnaryNode()
{
	delete argPt;
}

int UnaryNode::compute(const std::map<std::string, int>& varMap) const
{
	return (isSine) ? sin(argPt->compute(varMap)) : cos(argPt->compute(varMap));
}

void UnaryNode::collectVariables(std::map<std::string, int>& varMap) { argPt->collectVariables(varMap); }

void UnaryNode::print(std::ostream& os)
{
	os << ((isSine) ? SIN : COS) << SPACE;
	argPt->print(os);
}

Node* UnaryNode::clone() const
{
	return new UnaryNode(isSine, argPt->clone());
}

bool UnaryNode::isLeaf()
{
	return false;
}

bool UnaryNode::replaceLeaf(Node* newLeaf)
{
	if (argPt->isLeaf())
	{
		delete argPt;
		argPt = newLeaf;
		return true;
	}
	return argPt->replaceLeaf(newLeaf);
}
