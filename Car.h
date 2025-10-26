#pragma once
#include <iostream>
#include <string>
using namespace std;

class Car
{
private:
	int carId;
	int year;
	string manufacturerName;
	int kilometer;
	int price;

public:
	Car(int carId, int year, const string manufacturerName, int kilometr, int price);//constractur
	friend ostream& operator<<(ostream& output, const Car& c);//print operator
	void depreciation(int percent);// A function that updates a price change
	void carSales(const string& fileName);// A functiom that update the car sales file

	//getters
	int getCarId() const;
	int getYear() const;
	string getManufacturerName() const;
	int getKilometr() const;
	int getPrice() const;




};

