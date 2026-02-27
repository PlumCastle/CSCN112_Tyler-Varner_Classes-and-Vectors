// Name: Tyler Varner
// Date: 2026-02-26
// Class: CSCN112
// Description: This is a C++ program that uses classes and
//				vectors to construct and manage patient data
//				for Health Care Options (HCO).

// Preprocessor directives
#include "patient.h"
#include <algorithm>
#include <iomanip>
#include <iostream>

// Declare constants
const int         I_WIDTH{ 8 };
const std::string INDENT{ std::string(I_WIDTH, ' ') };

// Constructor (default)
Patient::Patient()
	: id(0),
	name_first(""),
	name_last(""),
	address(""),
	age(0),
	height(0.0),
	weight(0.0),
	gender('M'),
	is_ambulatory(false) {
}

// Constructor (parameterized)
Patient::Patient(int p_id, std::string p_name_first, std::string p_name_last, std::string p_address, int p_age, float p_height, float p_weight, char p_gender, bool p_is_ambulatory)
	: id(p_id),
	name_first(p_name_first),
	name_last(p_name_last),
	address(p_address),
	age(p_age),
	height(p_height),
	weight(p_weight),
	gender(p_gender),
	is_ambulatory(p_is_ambulatory) {
}

// Destructor
Patient::~Patient() {}

// Accessors (getters)
int              Patient::getId()           const { return id; }
std::string      Patient::getFirstName()    const { return name_first; }
std::string      Patient::getLastName()     const { return name_last; }
std::string      Patient::getAddress()      const { return address; }
int              Patient::getAge()          const { return age; }
float            Patient::getHeight()       const { return height; }
float            Patient::getWeight()       const { return weight; }
char             Patient::getGender()       const { return gender; }
bool             Patient::getIsAmbulatory() const { return is_ambulatory; }
std::vector<int> Patient::getBpmReadings()  const { return bpm_readings; }

// Mutators (setters)

// Patient ID, first name, last name, and address
void Patient::setId(int p_id) { id = p_id; }
void Patient::setFirstName(std::string p_name_first) { name_first = p_name_first; }
void Patient::setLastName(std::string p_name_last)   { name_last = p_name_last; }
void Patient::setAddress(std::string p_address)      { address = p_address; }

// Patient age
bool Patient::setAge(int p_age) {
	// Ensure that age is a reasonable value that is non-negative
	if (p_age < 1 || p_age > 120) {
		if (p_age < 0) { std::cout << INDENT << "ERROR: Age cannot be negative.\n"; return false; }
		else { std::cout << INDENT << "ERROR: Age must be between 1 and 120.\n"; return false; }
	}
	else { age = p_age; return true; }
}

// Patient height
bool Patient::setHeight(float p_height) {
	// Ensure that heigh is a reasonable value that is non-negative
	if (p_height < 10.0 || p_height > 100.0) {
		if (p_height < 0) { std::cout << INDENT << "ERROR: Height cannot be negative.\n"; return false; }
		else { std::cout << INDENT << "ERROR: Height must be between 10.0 and 100.0 inches.\n"; return false; }
	}
	else { height = p_height; return true; }
}

// Patient weight
bool Patient::setWeight(float p_weight) {
	// Ensure that weight is a reasonable value that is non-negative
	if (p_weight < 1.0 || p_weight > 1000.0) {
		if (p_weight < 0) { std::cout << INDENT << "ERROR: Weight cannot be negative.\n"; return false; }
		else { std::cout << INDENT << "ERROR: Weight must be between 1.0 and 1000.0 punds.\n"; return false; }
	}
	else { weight = p_weight; return true; }
}

// Patient gender
bool Patient::setGender(char p_gender) {
	// Ensure that the gender is M or F
	if (p_gender != 'M' && p_gender != 'F') {
		std::cout << INDENT << "ERROR: Invalid entry. Please enter M or F.\n";
		return false;
	}
	else { gender = p_gender; return true; }
}

// Patient ambulatory status
void Patient::setIsAmbulatory(bool p_is_ambulatory) { is_ambulatory = p_is_ambulatory; }

// Function definition: Add heart rate to bpm vector
bool Patient::addHeartRate(const int& bpm) {
	// If the user enters -1 return false and do nothing
	if (bpm == -1) {
		return false;
	}
	// For all other cases, add the heart rate to the bpm vector
	else {
		bpm_readings.push_back(bpm);
		return true;
	}
}

// Function definition: Return a single heart rate reading from the bpm vector
int Patient::returnHeartRate(const int& idx) const {
	// Check if the index exceeds the size of the array and, if so, notify the user
	if (idx >= bpm_readings.size()) {
		throw std::out_of_range("Invalid index");
	}
	return bpm_readings[idx];
}

// Function definition: Return the heart rate count (length of the bpm vector)
int Patient::returnHeartRateCount() const {
	return bpm_readings.size();
}

// Function definition: Sort the bpm vector
void Patient::sortHeartRates() {
	// Only sort if the vector contains (2) or more items
	if (bpm_readings.size() < 2) {
		sort(bpm_readings.begin(), bpm_readings.end());
	}
}

// Function definition: Determine and return the minimum heart rate in the bpm vector
int Patient::getMinHeartRate() const {
	// Only operate if the vector contains (2) or more items
	if (bpm_readings.size() > 1) {
		// Declare local variable(s)
		int rate_min = bpm_readings[0];

		// Iterate over the bpm array
		for (const auto& rate : bpm_readings) {
			// Check if the current rate is less than the minimum rate and, if so, update the value of rate_min
			if (rate < rate_min) {
				rate_min = rate;
			}
		}

		// Return the minimum rate
		return rate_min;
	}
	// Return the first bpm reading if the vector contains exactally (1) item
	else if (bpm_readings.size() == 1) { return bpm_readings[0]; }
	// Return 0 if the vector contains no elements
	else { return 0; }
}

// Function definition: Determine and return the maximum heart rate in the bpm vector
int Patient::getMaxHeartRate() const {
	// Only operate if the vector contains (2) or more items
	if (bpm_readings.size() > 1) {
		// Declare local variable(s)
		int reate_max = bpm_readings[0];

		// Iterate over the bpm array
		for (const auto& rate : bpm_readings) {
			// Check if the current rate is greater than the maximum rate and, if so, update the value of reate_max
			if (rate > reate_max) {
				reate_max = rate;
			}
		}

		// Return the maximum rate
		return reate_max;
	}
	// Return the first bpm reading if the vector contains exactally (1) item
	else if (bpm_readings.size() == 1) { return bpm_readings[0]; }
	// Return 0 if the vector contains no elements
	else { return 0; }
}

// Function definition: Calculate and return the average heart rate of the bpm vector
double Patient::getAverageHeartRate() const {
	// Only operate if the vector contains (1) or more items
	if (bpm_readings.size() > 0) {
		// Declare local variable(s)
		double rate_av = 0.0;

		// Iterate over the vector, adding each rate to rate_av
		for (const auto& rate : bpm_readings) {
			rate_av += rate;
		}

		// Divide rate_av by the size of the vector to get the average and return that value
		rate_av = rate_av / bpm_readings.size();
		return rate_av;
	}
	// Return 0.0 if the vector contains no elements
	else { return 0.0; }
}

// Function definition: Print patient details
void Patient::printPatientDetails(std::ostream& output, const int& w) const {
	// Declare variables and set decimal precision
	std::string PADDING = std::string(w, ' ');
	std::cout << std::fixed << std::setprecision(1);

	// Output formatted patient data
	output << "\n" << PADDING << std::setw(w) << std::left << "Patient ID:" << std::setw(w) << std::left << id;
	output << "\n" << PADDING << std::setw(w) << std::left << "Name:" << std::setw(w) << std::left << name_first + " " + name_last;
	output << "\n" << PADDING << std::setw(w) << std::left << "Address:" << std::setw(w) << std::left << address;
	output << "\n" << PADDING << std::setw(w) << std::left << "Age (full years):" << std::setw(w) << std::left << age;
	output << "\n" << PADDING << std::setw(w) << std::left << "Height (inches):" << std::setw(w) << std::left << height;
	output << "\n" << PADDING << std::setw(w) << std::left << "Weight (pounds):" << std::setw(w) << std::left << weight;
	output << "\n" << PADDING << std::setw(w) << std::left << "Gender:" << std::setw(w) << std::left << gender;
	output << "\n\n" << PADDING << std::setw(w) << (is_ambulatory ? "********* Patient is ambulatory *********" : "******** Patient is not ambulatory ********") << "\n";
	output << "\n\n" << PADDING << "Heart rate (bpm) readings:\n";
	output << PADDING;
	for (const auto& rate : bpm_readings) {
		output << rate << " ";
	}
	output << "\n\n" << PADDING << "           Patient statistics";
	output << "\n\n" << PADDING << std::setw(30) << std::left << "Number of bpm readings:" << std::setw(10) << std::left << returnHeartRateCount();
	output << "\n" << PADDING << std::setw(30) << std::left << "Average heart rate (bpm):" << std::setw(10) << std::left << getAverageHeartRate();
	output << "\n" << PADDING << std::setw(30) << std::left << "Minimum heart rate (bpm):" << std::setw(10) << std::left << getMinHeartRate();
	output << "\n" << PADDING << std::setw(30) << std::left << "Maximum heart rate (bpm):" << std::setw(10) << std::left << getMaxHeartRate();
	output << "\n\n";
}