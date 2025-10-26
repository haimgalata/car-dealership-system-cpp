#include "Employee.h"

Employee::Employee(const string& name, int id, int numOfSales):name(name),id(id),numOfSales(numOfSales){}

Employee::Employee(const string& name, int id) : name(name), id(id), numOfSales(0){}

int Employee::getSalary() const
{
	return 6000 + 100*numOfSales;
}

ostream& operator<<(ostream& output, const Employee e)
{
	output << "Id: " << e.id << ", Name: " << e.name << ", Sales: " << e.numOfSales << ", Salary: " << e.getSalary();
	return output;
}

bool Employee::operator>(const Employee& other) const
{
	return this->numOfSales > other.numOfSales;
}

void Employee::carSales(const string& fileName, Car& car)
{
	car.carSales(fileName);
	numOfSales++;
}

string Employee::getName() const
{
	return name;
}

int Employee::getId() const
{
	return id;
}

int Employee::getNumOfSales() const
{
	return numOfSales;
}
