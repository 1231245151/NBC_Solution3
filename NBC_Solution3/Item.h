#pragma once

#include <iostream>
#include <string>

using namespace std;

class Item
{
private:
	string name_;
	int price_;

public:
	string GetName() const { return name_; } 
	int GetPrice() const { return price_; }


public:
	void PrintInfo() const 
	{
		cout << "[이름: " << name_ << ", 가격: " << price_ << "G]" << endl;
	}

public:
	Item(string name = "None", int price = 0) : name_(name), price_(price) {}
};

