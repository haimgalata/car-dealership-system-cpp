#pragma once
#include <iostream>
#include <string>
using namespace std;

#include "Car.h"

class Employee
{
private:
	string name;
	int id;
	int numOfSales;

public:
	Employee(const string& name, int id, int numOfSales);//constrsctur
	Employee(const string& name, int id);//constrsctur

	int getSalary() const;// Salary calculation
	friend ostream& operator<<(ostream& output, const Employee e);// print operator
	bool operator>(const Employee& other) const;// Compare number of sales
	void carSales(const string& fileName, Car& car);// A functiom that update the car sales file

	//getters
	string getName() const;
	int getId() const;
	int getNumOfSales() const;
};

