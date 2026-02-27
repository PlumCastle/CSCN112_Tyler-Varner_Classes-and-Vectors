// Name: Tyler Varner
// Date: 2026-02-26
// Class: CSCN112
// Description: This is a C++ program that uses classes and
//				vectors to construct and manage patient data
//				for Health Care Options (HCO).

// Preprocessor directives
#pragma once
#include <iostream>
#include <string>
#include <vector>

// Define the PatientData class
class Patient {
private:
	// Class attributes
	int              id;
	std::string      name_first;
	std::string      name_last;
	std::string      address;
	int              age;
	float            height;
	float            weight;
	char             gender;
	bool             is_ambulatory;
	std::vector<int> bpm_readings;

public:
	// Constructors and destructor
	Patient();
	Patient(int, std::string, std::string, std::string, int, float, float, char, bool);
	~Patient();

	// Accessors (getters)
	int              getId() const;
	std::string      getFirstName() const;
	std::string      getLastName() const;
	std::string      getAddress() const;
	int              getAge() const;
	float            getHeight() const;
	float            getWeight() const;
	char             getGender() const;
	bool             getIsAmbulatory() const;
	std::vector<int> getBpmReadings() const;

	// Mutators (setters)
	void setId(int p_id);
	void setFirstName(std::string);
	void setLastName(std::string);
	void setAddress(std::string);
	bool setAge(int);
	bool setHeight(float);
	bool setWeight(float);
	bool setGender(char);
	void setIsAmbulatory(bool);

	// Heart rate functions
	bool   addHeartRate(const int&);
	int    returnHeartRate(const int&) const;
	int    returnHeartRateCount() const;
	void   sortHeartRates();
	int    getMinHeartRate() const;
	int    getMaxHeartRate() const;
	double getAverageHeartRate() const;

	// Print function
	void printPatientDetails(std::ostream&, const int&) const;
};