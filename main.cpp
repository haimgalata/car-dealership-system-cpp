#include <iostream>
using namespace std;
#include "Car.h"
#include "Employee.h"
#include <fstream>



template <typename T>
void sortArray(T** arr, int size)
{
	for (int i = 0; i < size; i++)
	{
		for (int j = i + 1; j < size; j++)
		{
			if (*arr[j] > *arr[i])//operator > he checks who is bigger (in this case its about numbers
			{
				T* temp = arr[i];
				arr[i] = arr[j];
				arr[j] = temp;
				break;
			}
		}
	}
}

template <typename T>
void printArray(T** arr, int size)
{
	for (int i = 0; i < size; i++)
		cout << *arr[i] << endl;
	cout << endl;
}


int main()
{
	string name;
	int numOfCars, numOfEmployees, kilometer, price, year, id, numOfSales;

	ofstream soldCars("Sold.txt", ios::app);
	ifstream carsFile("CarDealership.txt");
	ifstream employeeFile("Employee.txt");

	if (!carsFile.is_open() || !employeeFile.is_open())
	{
		cout << "Error opening file" << endl;
		return -1;
	}
	carsFile >> numOfCars;
	Car** cars = new Car * [numOfCars];
	for (int i = 0; i < numOfCars; i++)
	{
		carsFile >> id >> year >> name >> kilometer >> price;
		cars[i] = new Car(id, year, name, kilometer, price);
	}
	carsFile.close();

	employeeFile >> numOfEmployees;
	Employee** employees = new Employee * [numOfEmployees];
	for (int i = 0; i < numOfEmployees; i++)
	{
		employeeFile >> name >> id >> numOfSales;
		employees[i] = new Employee(name, id, numOfSales);
	}
	employeeFile.close();

	int choice = 0;
	while (choice != 5)
	{
		cout << "Choose an option:\n1.Employees list.\n2.Available cars list.\n3.Cars to sales.\n4.Adding a new car.\n5.Exit\n" << endl;
		cin >> choice;
		cout << endl;

		switch (choice)
		{
		case 1:
			cout << "Employees:\n";
			sortArray(employees, numOfEmployees);
			printArray(employees, numOfEmployees);
			break;

		case 2:
			cout << "Available cars:\n";
			printArray(cars, numOfCars);
			break;

		case 3:
		{
			int employeeIndex = 0;
			int carIndex = 0;
			bool temp = false;
			do
			{
				cout << "Employyes lise:\n";
				for (int i = 0; i < numOfEmployees; i++)
					cout << employees[i]->getName() << " " << employees[i]->getId() << endl;
				cout << endl;
				cout << "Choose a employee by Id: ";
				cin >> choice;
				for (int i = 0; i < numOfEmployees; i++)
				{
					if (employees[i]->getId() == choice)
					{
						temp = true;
						employeeIndex = i;
						break;
					}
				}
			} while (!temp);
			cout << endl;

			temp = false;

			do
			{
				cout << "Available cars list:\n";
				for (int i = 0; i < numOfCars; i++)
					cout << *cars[i] << endl;;
				cout << endl;
				cout << "Choose a car by his license plate:";
				cin >> choice;
				for (int i = 0; i < numOfCars; i++)
				{
					if (cars[i]->getCarId() == choice)
					{
						temp = true;
						carIndex = i;
						break;
					}
				}
			} while (!temp);
			cout << endl;

			employees[employeeIndex]->carSales("Sold.txt", *cars[carIndex]);
			int newCarIndex = 0;
			Car** newCarsArray = new Car * [numOfCars - 1];
			for (int i = 0; i < numOfCars; i++)
			{
				if (i != carIndex)
				{
					newCarsArray[newCarIndex] = cars[i];
					newCarIndex++;
				}
			}
			numOfCars--;
			delete[] cars;
			cars = newCarsArray;
			for (int i = 0; i < numOfCars; i++)
				cout << *cars[i] << endl;;
			cout << endl;
			break;
		}
		case 4:
		{
			cout << "Enter car details:" << endl;
			cout << "Car ID: ";
			cin >> id;
			cout << "Year: ";
			cin >> year;
			cout << "Manufacturer: ";
			cin >> name;
			cout << "Kilometers: ";
			cin >> kilometer;
			cout << "Price: ";
			cin >> price;

			Car** newCar = new Car * [numOfCars + 1];
			for (int i = 0; i < numOfCars; i++)
				newCar[i] = cars[i];
			newCar[numOfCars] = new Car(id, year, name, kilometer, price);
			numOfCars++;
			delete[] cars;
			cars = newCar;
			cout << "Car added successfully." << endl;
			break;
		}
		case 5:
		{
			ofstream newCarsFile("CarDealership.txt");
			newCarsFile << numOfCars << endl;
			for (int i = 0; i < numOfCars; i++)
				newCarsFile << cars[i]->getCarId() << " " << cars[i]->getYear() << " " << cars[i]->getManufacturerName() << " " << cars[i]->getKilometr() << " " << cars[i]->getPrice() << endl;

			ofstream newEmployeeFile("Employee.txt");
			newEmployeeFile << numOfEmployees << endl;
			for (int i = 0; i < numOfEmployees; i++)
				newEmployeeFile << employees[i]->getName() << " " << employees[i]->getId() << " " << employees[i]->getNumOfSales() << endl;

			newCarsFile.close();
			newEmployeeFile.close();
			soldCars.close();

			for (int i = 0; i < numOfCars; i++)
				delete cars[i];
			delete[] cars;

			for (int i = 0; i < numOfEmployees; i++)
				delete employees[i];
			delete[] employees;
		}

		}
	}

	return 0;
}