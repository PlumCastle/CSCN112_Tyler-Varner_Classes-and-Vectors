// Name: Tyler Varner
// Date: 2026-02-26
// Class: CSCN112
// Description: This is a C++ program that uses classes and
//				vectors to construct and manage patient data
//				for Health Care Options (HCO).

// Preprocessor directives
#include "patient.h"
#include <cctype>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <limits>
#include <string>
#include <vector>

// Declare namespace
using namespace std;

// Define colors
#define RESET "\033[0m"
#define GRAY  "\033[90m"

// Declare constants
const int    MAX_PATIENTS{ 50 },
             F_WIDTH{ 80 },
             H_WIDTH{ 40 },
             Q_WIDTH{ 20 },
             I_WIDTH{ 8 };
const string INDENT{ string(I_WIDTH, ' ') };

// Declare menu option enumeration
enum MenuOptions { ADD = 1, READ, DELETE, PRINT, SAVE, EXIT };

// Function definition: Clear the input buffer
void clearBuff() {
	// Escape a potential fail state and clear the buffer
	if (cin.rdbuf()->in_avail() > 0) {
		cin.clear();
		cin.ignore(numeric_limits<streamsize>::max(), '\n');
	}
}

// Function definition: Wait for user input to continue
void wait() {
	// Declare local variable(s)
	char input;

	// Clear the buffer and prompt the user to pres Enter
	clearBuff();
	cout << endl << INDENT << "Press Enter to continue . . . ";
	cin.get(input);
}

// Function definition: Notify the user when the maximum number of patients has been reached
void patientLimitReached() {
	// Clear the screen and display the message
	system("cls");
	cout << INDENT << "Heaalth Care Options, Inc. is not accepting new patients at this time." << endl;
	wait();
}

// Function definition: Get a char input from the user
void getChar(char& input, const string prompt) {
	// Clear the buffer and prompt the user for input
	clearBuff();
	cout << INDENT << prompt;
	cin >> input; // Only read the first character of the input
}

// Function definition: Get a string input from the user
void getStr(string& input, const string prompt) {
	// Clear the buffer and prompt the user for input
	clearBuff();
	cout << INDENT << prompt;
	getline(cin, input);
}

// Function definition: Get a valid numeric input from the user
template<typename T>
void getNum(T& input, const string prompt) {
	// Ensure valid numeric input
	do {
		// Clear the buffer and prompt the user
		clearBuff();
		cout << INDENT << prompt;
		cin >> input;

		// Check for failures
		if (!cin) {
			// Invalid type: Notify the user
			cout << INDENT << "ERROR: Invalid input. Please enter a numeric value." << endl;
		}
		else if (input < 0) {
			// Negative value: Notify the user
			cout << INDENT << "ERROR: Negative input. Please enter a positive value." << endl;
		}
		else {
			// Valid input: Exit
		}
	} while (!cin || input < 0);
}

// Function definition: Get a valid heart rate
template<typename T>
void getRate(T& input, const string prompt) {
	// Ensure valid numeric input
	do {
		// Clear the buffer and prompt the user
		clearBuff();
		cout << INDENT << prompt;
		cin >> input;

		// Check for failures
		if (!cin) {
			// Invalid type: Notify the user
			cout << INDENT << "ERROR: Invalid input. Please enter a numeric value." << endl;
		}
		else if (input < -1) {
			// Value out of range: Notify the user
			cout << INDENT << "ERROR: input out of range. Please enter a value greater than -1." << endl;
		}
		else {
			// Valid input: Exit
		}
	} while (!cin || input < -1);
}

// Function definition: Get a valid boolean input from the user
void getBool(bool& var, const string prompt) {
	// Declare local variable(s)
	char input;

	// Get a character from the user and ensure that it is either Y or N
	getChar(input, prompt);
	while (toupper(input) != 'Y' && toupper(input) != 'N') {
		// Notify the user if the input is invalid and re-attempt input
		cout << INDENT << "ERROR: Invalid input. Please enter Y or N." << endl;
		getChar(input, prompt);
	}

	// Set the value of var based on the input
	var = ((toupper(input) == 'Y') ? true : false);
}

// Function definition: Construct a text block (header / footer)
string textBlock(const vector<string>& title) {
	// Declare local variable(s)
	string text_out = "";
	int    text_buffer = 0;

	// Construct a formatted block with centered text using iteration
	text_out += string(F_WIDTH, '*') + '\n';
	for (const auto& line : title) {
		// Format each line using a text buffer to center the text
		text_buffer = (F_WIDTH - 2 - line.length()) / 2;
		text_out += "*" + string(text_buffer, ' ') + line + string(text_buffer + line.length() % 2, ' ') + "*\n";
	}
	text_out += string(F_WIDTH, '*') + '\n';

	// Return the formatted block
	return text_out;
}

// Function definition: Display an option menu
int optionMenu(const bool& patient_exists) {
	// Declare local variable(s)
	int input = 0;

	// Clear the screen and dispaly header
	system("cls");
	cout << textBlock(vector<string>{"Health Care Options, Inc.", "Patient Management"});

	// Display menu options (fade out the print and save options until at least one patient has been entered)
	cout << endl << INDENT << "1. Add new patient manually";
	cout << endl << INDENT << "2. Read patient data from file";
	cout << endl << INDENT << (patient_exists ? RESET : GRAY) << "3. Delete existing patient" << RESET;
	cout << endl << INDENT << (patient_exists ? RESET : GRAY) << "4. Print patients to screen" << RESET;
	cout << endl << INDENT << (patient_exists ? RESET : GRAY) << "5. Save patients to screen" << RESET;
	cout << endl << INDENT << "6. Exit" << endl << endl;

	// Get and validate user input
	getNum(input, "Enter selection (number only): ");
	while (input < 1 || input > 6 || ((input == 4 || input == 5) && !patient_exists)) {
		if ((input == 4 || input == 5) && !patient_exists) {
			// Warn the user if they select a print or save option before entering any patient information
			cout << INDENT << "ERROR: No patients have been added. Please add a patient first." << endl;
		}
		else {
			// Warn the user if the value is out of range
			cout << INDENT << "ERROR: Input out of range. Please enter a number between 1 and 5." << endl;
		}

		// Re-attempt input
		getNum(input, "Enter selection (number only): ");
	}
	cout << endl; // Extra line after input

	// Return valid user input
	return input;
}

// Function definition: Get patient data from manual input
void getPatientData(vector<Patient>& patients) {
	// Before doing anything, ensure that the maximum number of patients has not been reached
	if (patients.size() >= MAX_PATIENTS) {
		patientLimitReached();
		return;
	}

	// Clear the screen and dispaly header
	system("cls");
	cout << textBlock(vector<string>{"Patient Information"}) << endl;

	// Declare local variable(s)
	int    patient_id = rand() % 100 + 1; // Random ID between 1 and 100
	string patient_name_first,
		   patient_name_last,
		   patient_address;
	int    patient_age;
	float  patient_height,
		   patient_weight;
	char   patient_gender;
	bool   patient_is_ambulatory;
	int    rate{ 0 };

	// Get patient data from user input
	getStr(patient_name_first, "First name: ");
	getStr(patient_name_last, "Last name: ");
	getStr(patient_address, "Street address: ");

	do { // Ensure that age is a reasonable value that is non-negative
		getNum(patient_age, "Age (full years): ");
		if (patient_age < 0) { cout << INDENT << "ERROR: Age cannot be negative.\n"; }
		else if (patient_age < 1 || patient_age > 120) { cout << INDENT << "ERROR: Age must be between 1 and 120.\n"; }
	} while (patient_age < 1 || patient_age > 120);

	do { // Ensure that heigh is a reasonable value that is non-negative
		getNum(patient_height, "Height (inches): ");
		if (patient_height < 0) { cout << INDENT << "ERROR: Height cannot be negative.\n"; }
		else if (patient_height < 10.0 || patient_height > 100.0) { cout << INDENT << "ERROR: Height must be between 10.0 and 100.0 inches.\n"; }
	} while (patient_height < 10.0 || patient_height > 100.0);

	do { // Ensure that weight is a reasonable value that is non-negative
		getNum(patient_weight, "Weight (lbs): ");
		if (patient_weight < 0) { cout << INDENT << "ERROR: Weight cannot be negative.\n"; }
		else if (patient_weight < 1.0 || patient_weight > 1000.0) { cout << INDENT << "ERROR: Weight must be between 1.0 and 1000.0 punds.\n"; }
	} while (patient_weight < 1.0 || patient_weight > 1000.0);

	do { // Ensure that the gender is M or F
		getChar(patient_gender, "Gender (M or F): ");
		toupper(patient_gender);
		if (patient_gender != 'M' && patient_gender != 'F') { cout << INDENT << "ERROR: Invalid entry. Please enter M or F.\n"; }
	} while (patient_gender != 'M' && patient_gender != 'F');

	getBool(patient_is_ambulatory, "Is patient ambulatory (Y or N): ");

	// Create the patient object
	Patient p(patient_id,
		      patient_name_first,
		      patient_name_last,
		      patient_address,
		      patient_age,
		      patient_height,
		      patient_weight,
		      patient_gender,
		      patient_is_ambulatory);

	// Get the heart rate readings
	do {
		getRate(rate, "Please enter a heart rate (-1 to end entry): ");
	} while (p.addHeartRate(rate));

	// Update the patient vector
	patients.push_back(p);
}

// Function definition: Import patient data from file
void importPatientData(vector<Patient>& patients) {
	// Before doing anything, ensure that the maximum number of patients has not been reached
	if (patients.size() >= MAX_PATIENTS) {
		patientLimitReached();
		return;
	}

	// Clear the screen and dispaly header
	system("cls");
	cout << textBlock(vector<string>{"Patient Information"}) << endl;

	// Declare local variable(s)
	ifstream file_in;
	string   file_name;
	int      patient_id = rand() % 100 + 1; // Random ID between 1 and 100
	string   patient_name_first,
		     patient_name_last,
		     patient_address;
	int      patient_age;
	float    patient_height,
		     patient_weight;
	char     patient_gender,
		     patient_is_ambulatory_char;
	bool     patient_is_ambulatory;
	int      rate{ -1 };

	do {
		// Get the file name from the user
		getStr(file_name, "Enter the name of the input file: ");
		file_in.open(file_name);

		// Notify the user if the specified file failed to open
		if (!file_in) { cout << INDENT << "ERROR: Failed to open file. Please check the file name and try again." << endl; }
	} while (!file_in);

	// Import the patient data from the input file and close the file
	getline(file_in, patient_name_first);
	getline(file_in, patient_name_last);
	getline(file_in, patient_address);
	file_in >> patient_age;
	file_in >> patient_height;
	file_in >> patient_weight;
	file_in >> patient_gender;
	file_in >> patient_is_ambulatory_char;
	if (toupper(patient_is_ambulatory_char) == 'Y') {
		patient_is_ambulatory = true;
	}
	else {
		patient_is_ambulatory = false;
	}

	// Create the patient object
	Patient p(patient_id,
		      patient_name_first,
		      patient_name_last,
		      patient_address,
		      patient_age,
		      patient_height,
		      patient_weight,
		      patient_gender,
	          patient_is_ambulatory);

	// Import heart rate data
	while (!file_in.eof()) {
		file_in >> rate;
		p.addHeartRate(rate);
	}

	// Close the file
	file_in.close();

	// Update the patient vector
	patients.push_back(p);

	// Notify the user if the data loaded successfully and wait for the user to continue
	cout << endl << INDENT << "Patient data loaded successfully." << endl;
	wait();
}

// Function definition: Delete existing patient data
void deletePatientData(vector<Patient>& patients) {
	// Declare local variable(s)
	int  patient_id;
	bool remove_patient = false;

	// Clear the screen and dispaly header
	system("cls");
	cout << textBlock(vector<string>{"Patient Removal"}) << endl;

	// Get the patient ID from the user
	getNum(patient_id, "Please enter the ID of the patient to be removed (1-100): ");
	while (patient_id < 1 || patient_id > 100) { // Ensure that the entered ID is valid
		cout << INDENT << "ERROR: Input out of range. Please enter a valid ID." << endl;
		getNum(patient_id, "Please enter the ID of the patient to be removed (1-100): ");
	}

	// Search for the patient ID in the patient vector
	for (size_t i = 0; i < patients.size(); ++i) {
		// If a patient ID matches, continue with the deletion process
		if (patients[i].getId() == patient_id) {
			// Dispaly header and patient details
			cout << endl << textBlock(vector<string>{"Patient Data"});
			patients[i].printPatientDetails(cout, Q_WIDTH);
			cout << endl << string(F_WIDTH, '*') << endl << endl;

			// Confirm if the user wants to delete the patient data
			getBool(remove_patient, "Do you wish to proceed in deleting this patient (Y or N): ");

			// If true, remove the patient
			if (remove_patient == true) {
				patients.erase(patients.begin() + i);
				cout << INDENT << "Patient removed." << endl;
			}
			// Otherwise, notify the user of the cancelation
			else {
				cout << INDENT << "Deletion canceled." << endl;
			}

			// Wait for the user then return to exit
			wait();
			return;
		}
	}

	// If no matching patient ID was found, notify the user and wait to exit
	cout << INDENT << "ERROR: Patient ID not found." << endl;
	wait();
}

// Function definition: Build a list all of the patient data
void buildPatientList(ostream& output, const vector<Patient>& patients) {
	// Declare local variable(s)
	bool first = true;

	// Dispaly header
	output << textBlock(vector<string>{"Patient List"});

	// Iterate through the patient vector and output the data for each patient
	for (const auto& patient : patients) {
		if (!first) { output << string(F_WIDTH, '*') << endl; } // Divider between patients
		first = false;
		patient.printPatientDetails(output, Q_WIDTH);
		output << endl;
	}

	// Display footer
	output << textBlock(vector<string>{"End of Report"});
}

// Function definition: Print patient data to the screen
void printPatients(const vector<Patient>& patients) {
	// Clear the screen and print the patient list to the screen and wait for the user to continue
	system("cls");
	buildPatientList(cout, patients);
	wait();
}

// Function definition: Export patient data to a file
void savePatients(const vector<Patient>& patients) {
	// Clear the screen and dispaly header
	system("cls");
	cout << textBlock(vector<string>{"Patient List"}) << endl << endl;

	// Get the output file name from the user
	string file_name = "";
	getStr(file_name, "Enter the name of the output file: ");
	ofstream file_out(file_name);

	// Export the patient list to the specified file and wait for the user to continue
	buildPatientList(file_out, patients);
	file_out.close();
	wait();
}

// Function definition: Display an exit message
void exit() {
	// Clear the screen, display the message, and wait for the user to press Enter
	system("cls");
	cout << textBlock(vector<string>{"Thank you for using the Patient Management System."});
	wait();
}

// Main function
int main() {
	// Declare local variable(s)
	vector<Patient> patients;
	int             patient_count{ 0 },
		            user_selection{ 0 };
	bool            patient_exists{ false };

	// Seed the random number generator
	srand(1000);

	// Main program loop
	do {
		// Display the option menu and get user selection
		if (patients.size() > 0) { patient_exists = true; }
		else { patient_exists = false; }
		user_selection = optionMenu(patient_exists);

		// Display the appropriate sub-menu based on what the user selected
		switch (user_selection) {
		case ADD:
			// Get patient data from manual input
			getPatientData(patients);
			break;
		case READ:
			// Import patient data from file input
			importPatientData(patients);
			break;
		case DELETE:
			// Delete existing patient
			deletePatientData(patients);
			break;
		case PRINT:
			// Output patient data to the screen
			printPatients(patients);
			break;
		case SAVE:
			// Export patient data to a file
			savePatients(patients);
			break;
		case EXIT:
			// Exit the program
			exit();
			break;
		}
	} while (user_selection != EXIT);

	// Exit the program
	return 0;
}