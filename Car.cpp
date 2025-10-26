#include "Car.h"
#include <fstream>

Car::Car(int carId, int year, const string manufacturerName, int kilometer, int price):carId(carId),year(year),manufacturerName(manufacturerName), kilometer(kilometer), price(price) {}

void Car::depreciation(int percent)
{
	if (price * percent / 100 > 5000)
	{
		cout << "The depreciation percentage is too high\n" << endl;
	}
	else
		price = price * (100 - percent) / 100;
}

void Car::carSales(const string& fileName)
{
	ofstream soldCar(fileName, ios::app);
	if (!soldCar.is_open())
	{
		cout << "Error opening file" << endl;
		return;
	}
	soldCar << carId << " " << year << " " << manufacturerName << " " << kilometer << " " << price << endl;
}

int Car::getCarId() const
{
	return carId;
}

int Car::getYear() const
{
	return year;
}

string Car::getManufacturerName() const
{
	return manufacturerName;
}

int Car::getKilometr() const
{
	return kilometer;
}

int Car::getPrice() const
{
	return price;
}

ostream& operator<<(ostream& output, const Car& c)
{
output <<"License plate: " << c.carId << ", Year: " << c.year << ", Manufacturer: " << c.manufacturerName << ", Kilometers: " << c.kilometer << ", Price: " << c.price;
	return output;
}
