//Node.h
#pragma once
#include <map>
#include <string>
#include <iostream>

static const std::string SIN = "sin", COS = "cos", SPACE = " ";
static const char ADDITION = '+', MULTIPLY = '*', SUBTRACT = '-', DIVISION = '/';

class Node
{
public:
	static const char ADDITION = '+', MULTIPLY = '*', SUBTRACT = '-', DIVISION = '/';
	virtual ~Node() {}
	virtual Node* clone() const = 0;
	virtual int compute(const std::map<std::string, int>& varMap) const = 0;
	virtual void collectVariables(std::map<std::string, int>& varMap) = 0;
	virtual void print(std::ostream& os) = 0;
	virtual bool isLeaf() = 0;
	virtual bool replaceLeaf(Node* newLeaf) = 0;
};

class VarNode : public Node
{
private:
	std::string name;
public:
	VarNode(std::string name);
	int compute(const std::map<std::string, int>& varMap) const override;
	void collectVariables(std::map<std::string, int>& varMap) override;
	void print(std::ostream& os) override;
	Node* clone() const override;
	bool isLeaf() override;
	bool replaceLeaf(Node* newLeaf) override;
};

class NumberNode : public Node
{
private:
	int value;
public:
	NumberNode(int number);
	int compute(const std::map<std::string, int>& varMap) const override;
	void collectVariables(std::map<std::string, int>& varMap) override;
	void print(std::ostream& os) override;
	Node* clone() const override;
	bool isLeaf() override;
	bool replaceLeaf(Node* newLeaf) override;
};

class BinaryNode : public Node
{
private:
	char oper;
	Node* leftPt;
	Node* rightPt;
public:
	BinaryNode(Node* left, char op, Node* right);
	~BinaryNode();
	int compute(const std::map<std::string, int>& varMap) const override;
	void collectVariables(std::map<std::string, int>& varMap) override;
	void print(std::ostream& os) override;
	Node* clone() const override;
	bool isLeaf() override;
	bool replaceLeaf(Node* newLeaf) override;
};

class UnaryNode : public Node
{
private:
	bool isSine;
	Node* argPt;
public:
	UnaryNode(bool isSine, Node* arg);
	~UnaryNode();
	int compute(const std::map<std::string, int>& varMap) const override;
	void collectVariables(std::map<std::string, int>& varMap) override;
	void print(std::ostream& os) override;
	Node* clone() const override;
	bool isLeaf() override;
	bool replaceLeaf(Node* newLeaf) override;
};

