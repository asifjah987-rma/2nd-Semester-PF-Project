#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
using namespace std;
struct Patient
{
    int patientId;
    string name;
    int age;
    string gender;
    string contact;
    double balance;
};
struct Doctor
{
    int doc_id;
    string name;
    string specialty;
    int experience;
};
struct Appointment
{
    int patientId;
    int doctorId;
    char date[11];
    char time[10];
};
struct Treatment
{
    int patientId;
    string description;
    double cost;
    bool paid;
};
struct Bill
{
    int patientId;
    double cost;
    string status;
};
// Global arrays
Patient* patients = NULL;
Doctor* doctors = NULL;
Appointment* appointments = NULL;
Treatment* treatments = NULL;
Bill* bills = NULL;
// Record counters
int patientCount = 0;
int doctorCount = 0;
int appointmentCount = 0;
int treatmentCount = 0;
int billCount = 0;
// Login constants
const int EMPLOYEE_ID = 6606;
const string EMPLOYEE_PASSWORD = "6570";
// Appointment slots
const int SLOT_COUNT = 6;
string weeklySlots[SLOT_COUNT] = {"09:00 AM", "10:00 AM", "11:00 AM", "01:00 PM", "02:00 PM", "03:00 PM"};
// Basic validation helpers
string trim(string text)
{
    int start = 0;
    int end = text.length() - 1;
    while (start < text.length() && (text[start] == ' ' || text[start] == '\t' || text[start] == '\n' || text[start] == '\r'))
    {
        start++;
    }
    while (end >= start && (text[end] == ' ' || text[end] == '\t' || text[end] == '\n' || text[end] == '\r'))
    {
        end--;
    }
    if (start > end)
    {
        return "";
    }
    return text.substr(start, end - start + 1);
}
bool isDigitChar(char ch)
{
    return ch >= '0' && ch <= '9';
}
bool isAlphaChar(char ch)
{
    return (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
}
bool hasAlphabet(string text)
{
    for (int i = 0; i < text.length(); i++)
    {
        if (isAlphaChar(text[i]))
        {
            return true;
        }
    }
    return false;
}
bool isWholeNumber(string text)
{
    text = trim(text);
    if (text == "")
    {
        return false;
    }
    for (int i = 0; i < text.length(); i++)
    {
        if (!isDigitChar(text[i]))
        {
            return false;
        }
    }
    return true;
}
bool isDecimalNumber(string text)
{
    text = trim(text);
    int dotCount = 0;
    if (text == "")
    {
        return false;
    }
    for (int i = 0; i < text.length(); i++)
    {
        if (text[i] == '.')
        {
            dotCount++;
        }
        else if (!isDigitChar(text[i]))
        {
            return false;
        }
    }
    if (dotCount > 1)
    {
        return false;
    }
    return true;
}
int stringToInt(string text)
{
    int number = 0;
    text = trim(text);
    for (int i = 0; i < text.length(); i++)
    {
        number = number * 10 + (text[i] - '0');
    }
    return number;
}
double stringToDouble(string text)
{
    double number = 0;
    double factor = 0.1;
    bool decimal = false;
    text = trim(text);
    for (int i = 0; i < text.length(); i++)
    {
        if (text[i] == '.')
        {
            decimal = true;
        }
        else if (!decimal)
        {
            number = number * 10 + (text[i] - '0');
        }
        else
        {
            number = number + (text[i] - '0') * factor;
            factor = factor / 10;
        }
    }
    return number;
}
string intToString(int number)
{
    string result = "";
    if (number == 0)
    {
        return "0";
    }
    while (number > 0)
    {
        char digit = char((number % 10) + '0');
        result = digit + result;
        number = number / 10;
    }
    return result;
}
string doubleToString(double number)
{
    int whole = (int)number;
    int decimal = (int)((number - whole) * 100 + 0.5);
    string result = intToString(whole);
    result = result + ".";
    if (decimal < 10)
    {
        result = result + "0";
    }
    result = result + intToString(decimal);
    return result;
}
string twoDigit(int number)
{
    if (number < 10)
    {
        return "0" + intToString(number);
    }
    return intToString(number);
}
string toUpperText(string text)
{
    for (int i = 0; i < text.length(); i++)
    {
        if (text[i] >= 'a' && text[i] <= 'z')
        {
            text[i] = text[i] - 32;
        }
    }
    return text;
}
int splitLine(string line, string parts[], int maxParts)
{
    int count = 0;
    string current = "";
    for (int i = 0; i < line.length(); i++)
    {
        if (line[i] == '#')
        {
            if (count < maxParts)
            {
                parts[count] = trim(current);
                count++;
            }
            current = "";
        }
        else
        {
            current = current + line[i];
        }
    }
    if (count < maxParts)
    {
        parts[count] = trim(current);
        count++;
    }
    return count;
}
void copyToCharArray(char arr[], string text, int size)
{
    int i = 0;
    for (i = 0; i < size - 1 && i < text.length(); i++)
    {
        arr[i] = text[i];
    }
    arr[i] = '\0';
}
string fixGender(string gender)
{
    gender = toUpperText(trim(gender));
    if (gender == "M" || gender == "MALE")
    {
        return "Male";
    }
    if (gender == "F" || gender == "FEMALE")
    {
        return "Female";
    }
    return "";
}
bool isValidPhone(string phone)
{
    phone = trim(phone);
    if (phone.length() != 11)
    {
        return false;
    }
    for (int i = 0; i < phone.length(); i++)
    {
        if (!isDigitChar(phone[i]))
        {
            return false;
        }
    }
    return true;
}
// Date and time helpers
bool isLeapYear(int year)
{
    if (year % 400 == 0)
    {
        return true;
    }
    if (year % 100 == 0)
    {
        return false;
    }
    if (year % 4 == 0)
    {
        return true;
    }
    return false;
}
int daysInMonth(int month, int year)
{
    if (month == 1 || month == 3 || month == 5 || month == 7 || month == 8 || month == 10 || month == 12)
    {
        return 31;
    }
    if (month == 4 || month == 6 || month == 9 || month == 11)
    {
        return 30;
    }
    if (month == 2 && isLeapYear(year))
    {
        return 29;
    }
    if (month == 2)
    {
        return 28;
    }
    return 0;
}
bool isValidDateParts(int day, int month, int year)
{
    if (year < 1900 || year > 2100)
    {
        return false;
    }
    if (month < 1 || month > 12)
    {
        return false;
    }
    if (day < 1 || day > daysInMonth(month, year))
    {
        return false;
    }
    return true;
}
int splitDate(string date, string parts[])
{
    int count = 0;
    string current = "";
    for (int i = 0; i < date.length(); i++)
    {
        if (date[i] == '-')
        {
            if (count < 3)
            {
                parts[count] = trim(current);
                count++;
            }
            current = "";
        }
        else
        {
            current = current + date[i];
        }
    }
    if (count < 3)
    {
        parts[count] = trim(current);
        count++;
    }
    return count;
}
string fixDate(string date)
{
    date = trim(date);
    string parts[3];
    int count = splitDate(date, parts);
    if (count != 3)
    {
        return "";
    }
    if (!isWholeNumber(parts[0]) || !isWholeNumber(parts[1]) || !isWholeNumber(parts[2]))
    {
        return "";
    }
    int first = stringToInt(parts[0]);
    int second = stringToInt(parts[1]);
    int third = stringToInt(parts[2]);
    int day = 0;
    int month = 0;
    int year = 0;
    if (parts[0].length() == 4)
    {
        year = first;
        month = second;
        day = third;
    }
    else
    {
        day = first;
        month = second;
        year = third;
    }
    if (!isValidDateParts(day, month, year))
    {
        return "";
    }
    return twoDigit(day) + "-" + twoDigit(month) + "-" + intToString(year);
}
string fixTime(string time)
{
    time = trim(time);
    string upper = toUpperText(time);
    string suffix = "";
    string clean = "";
    if (upper.find("AM") != string::npos)
    {
        suffix = "AM";
    }
    if (upper.find("PM") != string::npos)
    {
        suffix = "PM";
    }
    for (int i = 0; i < upper.length(); i++)
    {
        if (isDigitChar(upper[i]) || upper[i] == ':')
        {
            clean = clean + upper[i];
        }
    }
    if (clean == "")
    {
        return "";
    }
    string hourText = "";
    string minuteText = "0";
    int colonIndex = -1;
    for (int i = 0; i < clean.length(); i++)
    {
        if (clean[i] == ':')
        {
            colonIndex = i;
        }
    }
    if (colonIndex == -1)
    {
        hourText = clean;
        minuteText = "0";
    }
    else
    {
        hourText = clean.substr(0, colonIndex);
        minuteText = clean.substr(colonIndex + 1);
    }
    if (!isWholeNumber(hourText) || !isWholeNumber(minuteText))
    {
        return "";
    }
    int hour = stringToInt(hourText);
    int minute = stringToInt(minuteText);
    if (minute < 0 || minute > 59)
    {
        return "";
    }
    if (suffix == "")
    {
        if (hour < 0 || hour > 23)
        {
            return "";
        }
        suffix = hour >= 12 ? "PM" : "AM";
        if (hour == 0)
        {
            hour = 12;
        }
        else if (hour > 12)
        {
            hour = hour - 12;
        }
    }
    else
    {
        if (hour < 1 || hour > 12)
        {
            return "";
        }
    }
    return twoDigit(hour) + ":" + twoDigit(minute) + " " + suffix;
}
string addOneDay(string date)
{
    string parts[3];
    splitDate(date, parts);
    int day = stringToInt(parts[0]);
    int month = stringToInt(parts[1]);
    int year = stringToInt(parts[2]);
    day++;
    if (day > daysInMonth(month, year))
    {
        day = 1;
        month++;
    }
    if (month > 12)
    {
        month = 1;
        year++;
    }
    return twoDigit(day) + "-" + twoDigit(month) + "-" + intToString(year);
}
// User input helper
bool askYesNo(string message)
{
    char choice;
    cout << message;
    cin >> choice;
    if (choice == 'Y' || choice == 'y')
    {
        return true;
    }
    return false;
}
// Search helpers
bool patientExists(int patientId)
{
    for (int i = 0; i < patientCount; i++)
    {
        if (patients[i].patientId == patientId)
        {
            return true;
        }
    }
    return false;
}
bool doctorExists(int doctorId)
{
    for (int i = 0; i < doctorCount; i++)
    {
        if (doctors[i].doc_id == doctorId)
        {
            return true;
        }
    }
    return false;
}
int findPatientIndex(int patientId)
{
    for (int i = 0; i < patientCount; i++)
    {
        if (patients[i].patientId == patientId)
        {
            return i;
        }
    }
    return -1;
}
int findDoctorIndex(int doctorId)
{
    for (int i = 0; i < doctorCount; i++)
    {
        if (doctors[i].doc_id == doctorId)
        {
            return i;
        }
    }
    return -1;
}
bool hasPendingBill(int patientId)
{
    for (int i = 0; i < billCount; i++)
    {
        if (bills[i].patientId == patientId && bills[i].status == "Unpaid")
        {
            return true;
        }
    }
    return false;
}
bool isSlotBooked(int doctorId, string date, string time)
{
    date = fixDate(date);
    time = fixTime(time);
    for (int i = 0; i < appointmentCount; i++)
    {
        if (appointments[i].doctorId == doctorId && string(appointments[i].date) == date && string(appointments[i].time) == time)
        {
            return true;
        }
    }
    return false;
}
// Recursive slot search
bool findLaterSlotSameDay(int doctorId, string date, int slotIndex, string& foundDate, string& foundTime)
{
    if (slotIndex >= SLOT_COUNT)
    {
        return false;
    }
    if (!isSlotBooked(doctorId, date, weeklySlots[slotIndex]))
    {
        cout << weeklySlots[slotIndex] << " is available on " << date << ". ";
        if (askYesNo("Do you want to book this slot? (Y/N): "))
        {
            foundDate = date;
            foundTime = weeklySlots[slotIndex];
            return true;
        }
    }
    return findLaterSlotSameDay(doctorId, date, slotIndex + 1, foundDate, foundTime);
}
bool findSameSlotNextDays(int doctorId, string date, string requestedTime, int dayCount, string& foundDate, string& foundTime)
{
    if (dayCount >= 6)
    {
        return false;
    }
    string nextDate = addOneDay(date);
    if (!isSlotBooked(doctorId, nextDate, requestedTime))
    {
        cout << requestedTime << " is available on " << nextDate << ". ";
        if (askYesNo("Do you want to book this slot? (Y/N): "))
        {
            foundDate = nextDate;
            foundTime = requestedTime;
            return true;
        }
    }
    return findSameSlotNextDays(doctorId, nextDate, requestedTime, dayCount + 1, foundDate, foundTime);
}
// Save functions
void savePatients()
{
    ofstream fout("patients.txt");
    for (int i = 0; i < patientCount; i++)
    {
        fout << patients[i].patientId << "#" << patients[i].name << "#" << patients[i].age << "#" << patients[i].gender << "#" << patients[i].contact << "#" << doubleToString(patients[i].balance) << endl;
    }
    fout.close();
}
void saveDoctors()
{
    ofstream fout("doctors.txt");
    for (int i = 0; i < doctorCount; i++)
    {
        fout << doctors[i].doc_id << "#" << doctors[i].name << "#" << doctors[i].specialty << "#" << doctors[i].experience << endl;
    }
    fout.close();
}
void saveAppointments()
{
    ofstream fout("appointments.txt");
    for (int i = 0; i < appointmentCount; i++)
    {
        fout << appointments[i].patientId << "#" << appointments[i].doctorId << "#" << appointments[i].date << "#" << appointments[i].time << endl;
    }
    fout.close();
}
void saveTreatments()
{
    ofstream fout("treatments.txt");
    for (int i = 0; i < treatmentCount; i++)
    {
        fout << treatments[i].patientId << "#" << treatments[i].description << "#" << doubleToString(treatments[i].cost) << "#" << (treatments[i].paid ? "true" : "false") << endl;
    }
    fout.close();
}
void saveBills()
{
    ofstream fout("bills.txt");
    for (int i = 0; i < billCount; i++)
    {
        fout << bills[i].patientId << "#" << doubleToString(bills[i].cost) << "#" << bills[i].status << endl;
    }
    fout.close();
}
// Dynamic append helpers
void appendTempPatient(Patient*& arr, int& count, Patient p)
{
    Patient* newArr = new Patient[count + 1];
    for (int i = 0; i < count; i++)
    {
        newArr[i] = arr[i];
    }
    newArr[count] = p;
    delete[] arr;
    arr = newArr;
    count++;
}
void appendTempDoctor(Doctor*& arr, int& count, Doctor d)
{
    Doctor* newArr = new Doctor[count + 1];
    for (int i = 0; i < count; i++)
    {
        newArr[i] = arr[i];
    }
    newArr[count] = d;
    delete[] arr;
    arr = newArr;
    count++;
}
void appendTempAppointment(Appointment*& arr, int& count, Appointment a)
{
    Appointment* newArr = new Appointment[count + 1];
    for (int i = 0; i < count; i++)
    {
        newArr[i] = arr[i];
    }
    newArr[count] = a;
    delete[] arr;
    arr = newArr;
    count++;
}
void appendTempTreatment(Treatment*& arr, int& count, Treatment t)
{
    Treatment* newArr = new Treatment[count + 1];
    for (int i = 0; i < count; i++)
    {
        newArr[i] = arr[i];
    }
    newArr[count] = t;
    delete[] arr;
    arr = newArr;
    count++;
}
void appendTempBill(Bill*& arr, int& count, Bill b)
{
    Bill* newArr = new Bill[count + 1];
    for (int i = 0; i < count; i++)
    {
        newArr[i] = arr[i];
    }
    newArr[count] = b;
    delete[] arr;
    arr = newArr;
    count++;
}
// File cleaning functions
void cleanPatientsFile()
{
    ifstream fin("patients.txt");
    Patient* temp = NULL;
    int tempCount = 0;
    string line;
    while (getline(fin, line))
    {
        line = trim(line);
        if (line == "")
        {
            continue;
        }
        string f[10];
        int count = splitLine(line, f, 10);
        if (count == 6 && isWholeNumber(f[0]) && f[1] != "" && hasAlphabet(f[1]) && isWholeNumber(f[2]) && fixGender(f[3]) != "" && isValidPhone(f[4]) && isDecimalNumber(f[5]))
        {
            Patient p;
            p.patientId = stringToInt(f[0]);
            p.name = f[1];
            p.age = stringToInt(f[2]);
            p.gender = fixGender(f[3]);
            p.contact = f[4];
            p.balance = stringToDouble(f[5]);
            if (p.patientId > 0 && p.age > 0 && p.balance >= 0)
            {
                appendTempPatient(temp, tempCount, p);
            }
        }
    }
    fin.close();
    ofstream fout("patients.txt");
    for (int i = 0; i < tempCount; i++)
    {
        int sameId = 0;
        for (int j = 0; j < tempCount; j++)
        {
            if (temp[i].patientId == temp[j].patientId)
            {
                sameId++;
            }
        }
        if (sameId == 1)
        {
            fout << temp[i].patientId << "#" << temp[i].name << "#" << temp[i].age << "#" << temp[i].gender << "#" << temp[i].contact << "#" << doubleToString(temp[i].balance) << endl;
        }
    }
    fout.close();
    delete[] temp;
}
void cleanDoctorsFile()
{
    ifstream fin("doctors.txt");
    Doctor* temp = NULL;
    int tempCount = 0;
    string line;
    while (getline(fin, line))
    {
        line = trim(line);
        if (line == "")
        {
            continue;
        }
        string f[10];
        int count = splitLine(line, f, 10);
        if (count == 4 && isWholeNumber(f[0]) && f[1] != "" && f[2] != "" && isWholeNumber(f[3]))
        {
            Doctor d;
            d.doc_id = stringToInt(f[0]);
            d.name = f[1];
            d.specialty = f[2];
            d.experience = stringToInt(f[3]);
            if (d.doc_id > 0 && d.experience >= 0)
            {
                appendTempDoctor(temp, tempCount, d);
            }
        }
    }
    fin.close();
    ofstream fout("doctors.txt");
    for (int i = 0; i < tempCount; i++)
    {
        int sameId = 0;
        for (int j = 0; j < tempCount; j++)
        {
            if (temp[i].doc_id == temp[j].doc_id)
            {
                sameId++;
            }
        }
        if (sameId == 1)
        {
            fout << temp[i].doc_id << "#" << temp[i].name << "#" << temp[i].specialty << "#" << temp[i].experience << endl;
        }
    }
    fout.close();
    delete[] temp;
}
// File loading helpers
int countPatientLines()
{
    ifstream fin("patients.txt");
    int count = 0;
    string line;
    while (getline(fin, line))
    {
        string f[10];
        if (splitLine(line, f, 10) == 6)
        {
            count++;
        }
    }
    fin.close();
    return count;
}
void loadPatients()
{
    delete[] patients;
    patients = NULL;
    patientCount = countPatientLines();
    if (patientCount == 0)
    {
        return;
    }
    patients = new Patient[patientCount];
    ifstream fin("patients.txt");
    string line;
    int index = 0;
    while (getline(fin, line) && index < patientCount)
    {
        string f[10];
        if (splitLine(line, f, 10) == 6)
        {
            patients[index].patientId = stringToInt(f[0]);
            patients[index].name = f[1];
            patients[index].age = stringToInt(f[2]);
            patients[index].gender = f[3];
            patients[index].contact = f[4];
            patients[index].balance = stringToDouble(f[5]);
            index++;
        }
    }
    patientCount = index;
    fin.close();
}
int countDoctorLines()
{
    ifstream fin("doctors.txt");
    int count = 0;
    string line;
    while (getline(fin, line))
    {
        string f[10];
        if (splitLine(line, f, 10) == 4)
        {
            count++;
        }
    }
    fin.close();
    return count;
}
void loadDoctors()
{
    delete[] doctors;
    doctors = NULL;
    doctorCount = countDoctorLines();
    if (doctorCount == 0)
    {
        return;
    }
    doctors = new Doctor[doctorCount];
    ifstream fin("doctors.txt");
    string line;
    int index = 0;
    while (getline(fin, line) && index < doctorCount)
    {
        string f[10];
        if (splitLine(line, f, 10) == 4)
        {
            doctors[index].doc_id = stringToInt(f[0]);
            doctors[index].name = f[1];
            doctors[index].specialty = f[2];
            doctors[index].experience = stringToInt(f[3]);
            index++;
        }
    }
    doctorCount = index;
    fin.close();
}
void cleanAppointmentsFile()
{
    ifstream fin("appointments.txt");
    Appointment* temp = NULL;
    int tempCount = 0;
    string line;
    while (getline(fin, line))
    {
        line = trim(line);
        if (line == "")
        {
            continue;
        }
        string f[10];
        int count = splitLine(line, f, 10);
        if (count == 4 && isWholeNumber(f[0]) && isWholeNumber(f[1]))
        {
            int patientId = stringToInt(f[0]);
            int doctorId = stringToInt(f[1]);
            string date = fixDate(f[2]);
            string time = fixTime(f[3]);
            if (patientExists(patientId) && doctorExists(doctorId) && date != "" && time != "")
            {
                Appointment a;
                a.patientId = patientId;
                a.doctorId = doctorId;
                copyToCharArray(a.date, date, 11);
                copyToCharArray(a.time, time, 10);
                appendTempAppointment(temp, tempCount, a);
            }
        }
    }
    fin.close();
    ofstream fout("appointments.txt");
    for (int i = 0; i < tempCount; i++)
    {
        fout << temp[i].patientId << "#" << temp[i].doctorId << "#" << temp[i].date << "#" << temp[i].time << endl;
    }
    fout.close();
    delete[] temp;
}
void cleanTreatmentsFile()
{
    ifstream fin("treatments.txt");
    Treatment* temp = NULL;
    int tempCount = 0;
    string line;
    while (getline(fin, line))
    {
        line = trim(line);
        if (line == "")
        {
            continue;
        }
        string f[10];
        int count = splitLine(line, f, 10);
        if (count == 4 && isWholeNumber(f[0]) && f[1] != "" && isDecimalNumber(f[2]) && patientExists(stringToInt(f[0])))
        {
            string paidText = toUpperText(trim(f[3]));
            if (paidText == "TRUE" || paidText == "FALSE" || paidText == "PAID" || paidText == "UNPAID")
            {
                Treatment t;
                t.patientId = stringToInt(f[0]);
                t.description = f[1];
                t.cost = stringToDouble(f[2]);
                t.paid = paidText == "TRUE" || paidText == "PAID";
                appendTempTreatment(temp, tempCount, t);
            }
        }
    }
    fin.close();
    ofstream fout("treatments.txt");
    for (int i = 0; i < tempCount; i++)
    {
        fout << temp[i].patientId << "#" << temp[i].description << "#" << doubleToString(temp[i].cost) << "#" << (temp[i].paid ? "true" : "false") << endl;
    }
    fout.close();
    delete[] temp;
}
void cleanBillsFile()
{
    ifstream fin("bills.txt");
    Bill* temp = NULL;
    int tempCount = 0;
    string line;
    while (getline(fin, line))
    {
        line = trim(line);
        if (line == "")
        {
            continue;
        }
        string f[10];
        int count = splitLine(line, f, 10);
        if (count == 3 && isWholeNumber(f[0]) && isDecimalNumber(f[1]) && patientExists(stringToInt(f[0])))
        {
            string status = toUpperText(trim(f[2]));
            if (status == "PAID" || status == "UNPAID")
            {
                Bill b;
                b.patientId = stringToInt(f[0]);
                b.cost = stringToDouble(f[1]);
                b.status = status == "PAID" ? "Paid" : "Unpaid";
                appendTempBill(temp, tempCount, b);
            }
        }
    }
    fin.close();
    ofstream fout("bills.txt");
    for (int i = 0; i < tempCount; i++)
    {
        fout << temp[i].patientId << "#" << doubleToString(temp[i].cost) << "#" << temp[i].status << endl;
    }
    fout.close();
    delete[] temp;
}
int countAppointmentLines()
{
    ifstream fin("appointments.txt");
    int count = 0;
    string line;
    while (getline(fin, line))
    {
        string f[10];
        if (splitLine(line, f, 10) == 4)
        {
            count++;
        }
    }
    fin.close();
    return count;
}
void loadAppointments()
{
    delete[] appointments;
    appointments = NULL;
    appointmentCount = countAppointmentLines();
    if (appointmentCount == 0)
    {
        return;
    }
    appointments = new Appointment[appointmentCount];
    ifstream fin("appointments.txt");
    string line;
    int index = 0;
    while (getline(fin, line) && index < appointmentCount)
    {
        string f[10];
        if (splitLine(line, f, 10) == 4)
        {
            appointments[index].patientId = stringToInt(f[0]);
            appointments[index].doctorId = stringToInt(f[1]);
            copyToCharArray(appointments[index].date, f[2], 11);
            copyToCharArray(appointments[index].time, f[3], 10);
            index++;
        }
    }
    appointmentCount = index;
    fin.close();
}
int countTreatmentLines()
{
    ifstream fin("treatments.txt");
    int count = 0;
    string line;
    while (getline(fin, line))
    {
        string f[10];
        if (splitLine(line, f, 10) == 4)
        {
            count++;
        }
    }
    fin.close();
    return count;
}
void loadTreatments()
{
    delete[] treatments;
    treatments = NULL;
    treatmentCount = countTreatmentLines();
    if (treatmentCount == 0)
    {
        return;
    }
    treatments = new Treatment[treatmentCount];
    ifstream fin("treatments.txt");
    string line;
    int index = 0;
    while (getline(fin, line) && index < treatmentCount)
    {
        string f[10];
        if (splitLine(line, f, 10) == 4)
        {
            treatments[index].patientId = stringToInt(f[0]);
            treatments[index].description = f[1];
            treatments[index].cost = stringToDouble(f[2]);
            treatments[index].paid = toUpperText(f[3]) == "TRUE";
            index++;
        }
    }
    treatmentCount = index;
    fin.close();
}
int countBillLines()
{
    ifstream fin("bills.txt");
    int count = 0;
    string line;
    while (getline(fin, line))
    {
        string f[10];
        if (splitLine(line, f, 10) == 3)
        {
            count++;
        }
    }
    fin.close();
    return count;
}
void loadBills()
{
    delete[] bills;
    bills = NULL;
    billCount = countBillLines();
    if (billCount == 0)
    {
        return;
    }
    bills = new Bill[billCount];
    ifstream fin("bills.txt");
    string line;
    int index = 0;
    while (getline(fin, line) && index < billCount)
    {
        string f[10];
        if (splitLine(line, f, 10) == 3)
        {
            bills[index].patientId = stringToInt(f[0]);
            bills[index].cost = stringToDouble(f[1]);
            bills[index].status = f[2];
            index++;
        }
    }
    billCount = index;
    fin.close();
}
// Startup cleaner and loader
void cleanAndLoadAllFiles()
{
    cleanPatientsFile();
    cleanDoctorsFile();
    loadPatients();
    loadDoctors();
    cleanAppointmentsFile();
    cleanTreatmentsFile();
    cleanBillsFile();
    loadAppointments();
    loadTreatments();
    loadBills();
}
// Employee login
bool employeeLogin()
{
    int id;
    string password;
    cout << "=========================================\n";
    cout << "        HOSPITAL MANAGEMENT SYSTEM\n";
    cout << "=========================================\n";
    cout << "Please login as Employee\n";
    cout << "Enter Employee ID: ";
    cin >> id;
    for (int z=0;z<3;z++)
    {
    cout << "Enter Password: ";
    cin >> password; 
    if (id == EMPLOYEE_ID && password == EMPLOYEE_PASSWORD)
    {
        cout << "Login Successful!\n";
        break;
    }
    cout << "Login Failed! Try again. Attempts left: "<<2-z<<endl;
    }
    if (id == EMPLOYEE_ID && password == EMPLOYEE_PASSWORD)
    return true;
    else
    return false;
}
// Patient management
void addPatient()
{
    Patient p;
    cout << "Enter Patient ID: ";
    cin >> p.patientId;
    cin.ignore();
    if (patientExists(p.patientId))
    {
        cout << "Patient ID already exists.\n";
        return;
    }
    cout << "Enter Name: ";
    getline(cin, p.name);
    cout << "Enter Age: ";
    cin >> p.age;
    cin.ignore();
    cout << "Enter Gender (Male/Female/M/F): ";
    getline(cin, p.gender);
    p.gender = fixGender(p.gender);
    cout << "Enter Contact Number (11 digits): ";
    getline(cin, p.contact);
    cout << "Enter Balance: ";
    cin >> p.balance;
    if (p.patientId <= 0 || p.name == "" || !hasAlphabet(p.name) || p.age <= 0 || p.gender == "" || !isValidPhone(p.contact) || p.balance < 0)
    {
        cout << "Invalid patient record. Patient not added.\n";
        return;
    }
    appendTempPatient(patients, patientCount, p);
    savePatients();
    cout << "Patient added successfully.\n";
}
void updatePatient()
{
    int id;
    cout << "Enter Patient ID to update: ";
    cin >> id;
    int index = findPatientIndex(id);
    if (index == -1)
    {
        cout << "Patient not found.\n";
        return;
    }
    Patient old = patients[index];
    cin.ignore();
    cout << "Enter New Name: ";
    getline(cin, patients[index].name);
    cout << "Enter New Age: ";
    cin >> patients[index].age;
    cin.ignore();
    cout << "Enter New Gender (Male/Female/M/F): ";
    getline(cin, patients[index].gender);
    patients[index].gender = fixGender(patients[index].gender);
    cout << "Enter New Contact Number (11 digits): ";
    getline(cin, patients[index].contact);
    cout << "Enter New Balance: ";
    cin >> patients[index].balance;
    if (patients[index].name == "" || !hasAlphabet(patients[index].name) || patients[index].age <= 0 || patients[index].gender == "" || !isValidPhone(patients[index].contact) || patients[index].balance < 0)
    {
        patients[index] = old;
        cout << "Invalid update data. Update cancelled.\n";
        return;
    }
    savePatients();
    cout << "Patient updated successfully.\n";
}
void deletePatient()
{
    int id;
    cout << "Enter Patient ID to delete: ";
    cin >> id;
    int index = findPatientIndex(id);
    if (index == -1)
    {
        cout << "Patient not found.\n";
        return;
    }
    Patient* newArr = NULL;
    if (patientCount - 1 > 0)
    {
        newArr = new Patient[patientCount - 1];
    }
    int k = 0;
    for (int i = 0; i < patientCount; i++)
    {
        if (i != index)
        {
            newArr[k] = patients[i];
            k++;
        }
    }
    delete[] patients;
    patients = newArr;
    patientCount--;
    savePatients();
    cout << "Patient deleted successfully.\n";
}
void viewPatients()
{
    if (patientCount == 0)
    {
        cout << "No patients found.\n";
        return;
    }
    cout << left << setw(8) << "ID" << setw(25) << "Name" << setw(8) << "Age" << setw(10) << "Gender" << setw(15) << "Contact" << setw(10) << "Balance" << endl;
    for (int i = 0; i < patientCount; i++)
    {
        cout << left << setw(8) << patients[i].patientId << setw(25) << patients[i].name << setw(8) << patients[i].age << setw(10) << patients[i].gender << setw(15) << patients[i].contact << setw(10) << patients[i].balance << endl;
    }
}
// Doctor management
void addDoctor()
{
    Doctor d;
    cout << "Enter Doctor ID: ";
    cin >> d.doc_id;
    cin.ignore();
    if (doctorExists(d.doc_id))
    {
        cout << "Doctor ID already exists.\n";
        return;
    }
    cout << "Enter Doctor Name: ";
    getline(cin, d.name);
    cout << "Enter Specialty: ";
    getline(cin, d.specialty);
    cout << "Enter Experience: ";
    cin >> d.experience;
    if (d.doc_id <= 0 || d.name == "" || d.specialty == "" || d.experience < 0)
    {
        cout << "Invalid doctor record.\n";
        return;
    }
    appendTempDoctor(doctors, doctorCount, d);
    saveDoctors();
    cout << "Doctor added successfully.\n";
}
void updateDoctor()
{
    int id;
    cout << "Enter Doctor ID to update: ";
    cin >> id;
    int index = findDoctorIndex(id);
    if (index == -1)
    {
        cout << "Doctor not found.\n";
        return;
    }
    Doctor old = doctors[index];
    cin.ignore();
    cout << "Enter New Name: ";
    getline(cin, doctors[index].name);
    cout << "Enter New Specialty: ";
    getline(cin, doctors[index].specialty);
    cout << "Enter New Experience: ";
    cin >> doctors[index].experience;
    if (doctors[index].name == "" || doctors[index].specialty == "" || doctors[index].experience < 0)
    {
        doctors[index] = old;
        cout << "Invalid update data. Update cancelled.\n";
        return;
    }
    saveDoctors();
    cout << "Doctor updated successfully.\n";
}
void deleteDoctor()
{
    int id;
    cout << "Enter Doctor ID to delete: ";
    cin >> id;
    int index = findDoctorIndex(id);
    if (index == -1)
    {
        cout << "Doctor not found.\n";
        return;
    }
    Doctor* newArr = NULL;
    if (doctorCount - 1 > 0)
    {
        newArr = new Doctor[doctorCount - 1];
    }
    int k = 0;
    for (int i = 0; i < doctorCount; i++)
    {
        if (i != index)
        {
            newArr[k] = doctors[i];
            k++;
        }
    }
    delete[] doctors;
    doctors = newArr;
    doctorCount--;
    saveDoctors();
    cout << "Doctor deleted successfully.\n";
}
void viewDoctors()
{
    if (doctorCount == 0)
    {
        cout << "No doctors found.\n";
        return;
    }
    cout << left << setw(8) << "ID" << setw(28) << "Name" << setw(25) << "Specialty" << setw(12) << "Experience" << endl;
    for (int i = 0; i < doctorCount; i++)
    {
        cout << left << setw(8) << doctors[i].doc_id << setw(28) << doctors[i].name << setw(25) << doctors[i].specialty << setw(12) << doctors[i].experience << endl;
    }
}
// Appointment management
void scheduleAppointment()
{
    int patientId;
    int doctorId;
    string date;
    int slotChoice;
    string description;
    double cost;
    cout << "Enter Patient ID: ";
    cin >> patientId;
    cout << "Enter Doctor ID: ";
    cin >> doctorId;
    cin.ignore();
    if (!patientExists(patientId))
    {
        cout << "Patient not found.\n";
        return;
    }
    if (!doctorExists(doctorId))
    {
        cout << "Doctor not found.\n";
        return;
    }
    if (hasPendingBill(patientId))
    {
        cout << "Patient has pending unpaid bill. Clear old bill first.\n";
        return;
    }
    cout << "Enter Appointment Date (DD-MM-YYYY or YYYY-MM-DD): ";
    getline(cin, date);
    date = fixDate(date);
    if (date == "")
    {
        cout << "Invalid date.\n";
        return;
    }
    cout << "Available Slots for " << date << ":\n";
    for (int i = 0; i < SLOT_COUNT; i++)
    {
        cout << i + 1 << ". " << weeklySlots[i] << " - ";
        if (isSlotBooked(doctorId, date, weeklySlots[i]))
        {
            cout << "Booked\n";
        }
        else
        {
            cout << "Available\n";
        }
    }
    cout << "Choose Slot Number: ";
    cin >> slotChoice;
    cin.ignore();
    if (slotChoice < 1 || slotChoice > SLOT_COUNT)
    {
        cout << "Invalid slot choice.\n";
        return;
    }
    cout << "Enter Treatment Description: ";
    getline(cin, description);
    cout << "Enter Treatment Cost: ";
    cin >> cost;
    int patientIndex = findPatientIndex(patientId);
    if (description == "" || cost <= 0)
    {
        cout << "Invalid treatment details.\n";
        return;
    }
    if (patients[patientIndex].balance < cost)
    {
        cout << "Insufficient balance. Appointment denied.\n";
        return;
    }
    string requestedTime = weeklySlots[slotChoice - 1];
    string finalDate = date;
    string finalTime = requestedTime;
    if (isSlotBooked(doctorId, date, requestedTime))
    {
        cout << "Selected slot is already booked.\n";
        cout << "Checking later slots on the same day first...\n";
        if (!findLaterSlotSameDay(doctorId, date, slotChoice, finalDate, finalTime))
        {
            cout << "No more available slots accepted for today.\n";
            cout << "Now checking your requested time " << requestedTime << " on next days of the same week...\n";
            if (!findSameSlotNextDays(doctorId, date, requestedTime, 0, finalDate, finalTime))
            {
                cout << "No available slot for this doctor this week.\n";
                return;
            }
        }
    }
    patients[patientIndex].balance = patients[patientIndex].balance - cost;
    Appointment a;
    a.patientId = patientId;
    a.doctorId = doctorId;
    copyToCharArray(a.date, finalDate, 11);
    copyToCharArray(a.time, finalTime, 10);
    Treatment t;
    t.patientId = patientId;
    t.description = description;
    t.cost = cost;
    t.paid = true;
    Bill b;
    b.patientId = patientId;
    b.cost = cost;
    b.status = "Paid";
    appendTempAppointment(appointments, appointmentCount, a);
    appendTempTreatment(treatments, treatmentCount, t);
    appendTempBill(bills, billCount, b);
    savePatients();
    saveAppointments();
    saveTreatments();
    saveBills();
    cout << "Appointment booked for " << finalDate << " at " << finalTime << ".\n";
    cout << "Treatment added, bill paid, and balance deducted successfully.\n";
}
void viewAppointments()
{
    if (appointmentCount == 0)
    {
        cout << "No appointments found.\n";
        return;
    }
    cout << left << setw(12) << "Patient ID" << setw(12) << "Doctor ID" << setw(15) << "Date" << setw(12) << "Time" << endl;
    for (int i = 0; i < appointmentCount; i++)
    {   
        cout << left << setw(12) << appointments[i].patientId << setw(12) << appointments[i].doctorId << setw(15) << appointments[i].date << setw(12) << appointments[i].time << endl;
    }
    cout<<"Total appointments booked so far: "<<appointmentCount<<endl;
}
void cancelAppointment()
{
    int patientId;
    int doctorId;
    string date;
    string time;
    cout << "Enter Patient ID: ";
    cin >> patientId;
    cout << "Enter Doctor ID: ";
    cin >> doctorId;
    cin.ignore();
    cout << "Enter Date (DD-MM-YYYY or YYYY-MM-DD): ";
    getline(cin, date);
    cout << "Enter Time (examples: 01:00 PM, 1 PM, 13:00): ";
    getline(cin, time);
    date = fixDate(date);
    time = fixTime(time);
    if (date == "" || time == "")
    {
        cout << "Invalid date or time format.\n";
        return;
    }
    int index = -1;
    for (int i = 0; i < appointmentCount; i++)
    {
        if (appointments[i].patientId == patientId && appointments[i].doctorId == doctorId && string(appointments[i].date) == date && string(appointments[i].time) == time)
        {
            index = i;
        }
    }
    if (index == -1)
    {
        cout << "Appointment not found.\n";
        return;
    }
    Appointment* newArr = NULL;
    if (appointmentCount - 1 > 0)
    {
        newArr = new Appointment[appointmentCount - 1];
    }
    int k = 0;
    for (int i = 0; i < appointmentCount; i++)
    {
        if (i != index)
        {
            newArr[k] = appointments[i];
            k++;
        }
    }
    delete[] appointments;
    appointments = newArr;
    appointmentCount--;
    saveAppointments();
    cout << "Appointment cancelled successfully.\n";
}
void displayWeeklySchedule()
{
    int doctorId;
    string startDate;
    cout << "Enter Doctor ID: ";
    cin >> doctorId;
    cin.ignore();
    if (!doctorExists(doctorId))
    {
        cout << "Doctor not found.\n";
        return;
    }
    cout << "Enter Week Start Date (DD-MM-YYYY or YYYY-MM-DD): ";
    getline(cin, startDate);
    startDate = fixDate(startDate);
    if (startDate == "")
    {
        cout << "Invalid date.\n";
        return;
    }
    cout << "\nDoctor Weekly Schedule\n";
    cout << left << setw(15) << "Date";
    for (int s = 0; s < SLOT_COUNT; s++)
    {
        cout << setw(12) << weeklySlots[s];
    }
    cout << endl;
    string currentDate = startDate;
    for (int d = 0; d < 7; d++)
    {
        cout << left << setw(15) << currentDate;
        for (int s = 0; s < SLOT_COUNT; s++)
        {
            if (isSlotBooked(doctorId, currentDate, weeklySlots[s]))
            {
                cout << setw(12) << "Booked";
            }
            else
            {
                cout << setw(12) << "Free";
            }
        }
        cout << endl;
        currentDate = addOneDay(currentDate);
    }
}
// Treatments and billing
void addTreatment()
{
    int patientId;
    string description;
    double cost;
    cout << "Enter Patient ID: ";
    cin >> patientId;
    cin.ignore();
    if (!patientExists(patientId))
    {
        cout << "Patient not found.\n";
        return;
    }
    if (hasPendingBill(patientId))
    {
        cout << "Patient has pending unpaid bill. Cannot add new treatment.\n";
        return;
    }
    cout << "Enter Treatment Description: ";
    getline(cin, description);
    cout << "Enter Treatment Cost: ";
    cin >> cost;
    int patientIndex = findPatientIndex(patientId);
    if (description == "" || cost <= 0)
    {
        cout << "Invalid treatment details.\n";
        return;
    }
    if (patients[patientIndex].balance < cost)
    {
        cout << "Insufficient balance. Treatment denied.\n";
        return;
    }
    patients[patientIndex].balance = patients[patientIndex].balance - cost;
    Treatment t;
    t.patientId = patientId;
    t.description = description;
    t.cost = cost;
    t.paid = true;
    Bill b;
    b.patientId = patientId;
    b.cost = cost;
    b.status = "Paid";
    appendTempTreatment(treatments, treatmentCount, t);
    appendTempBill(bills, billCount, b);
    savePatients();
    saveTreatments();
    saveBills();
    cout << "Treatment added and bill paid successfully.\n";
}
void viewTreatments()
{
    if (treatmentCount == 0)
    {
        cout << "No treatments found.\n";
        return;
    }
    cout << left << setw(12) << "Patient ID" << setw(35) << "Description" << setw(12) << "Cost" << setw(10) << "Paid" << endl;
    for (int i = 0; i < treatmentCount; i++)
    {
        cout << left << setw(12) << treatments[i].patientId << setw(35) << treatments[i].description << setw(12) << treatments[i].cost << setw(10) << (treatments[i].paid ? "Yes" : "No") << endl;
    }
}
void updatePayment()
{
    int patientId;
    double totalUnpaid = 0;
    cout << "Enter Patient ID: ";
    cin >> patientId;
    int patientIndex = findPatientIndex(patientId);
    if (patientIndex == -1)
    {
        cout << "Patient not found.\n";
        return;
    }
    for (int i = 0; i < billCount; i++)
    {
        if (bills[i].patientId == patientId && bills[i].status == "Unpaid")
        {
            totalUnpaid = totalUnpaid + bills[i].cost;
        }
    }
    if (totalUnpaid == 0)
    {
        cout << "No unpaid bill found for this patient.\n";
        return;
    }
    cout << "Total unpaid amount: " << totalUnpaid << endl;
    cout << "Current patient balance: " << patients[patientIndex].balance << endl;
    if (patients[patientIndex].balance < totalUnpaid)
    {
        cout << "Insufficient balance. Payment cannot be completed.\n";
        return;
    }
    if (!askYesNo("Do you want to deduct this amount and mark payment as paid? (Y/N): "))
    {
        cout << "Payment update cancelled.\n";
        return;
    }
    patients[patientIndex].balance = patients[patientIndex].balance - totalUnpaid;
    for (int i = 0; i < billCount; i++)
    {
        if (bills[i].patientId == patientId && bills[i].status == "Unpaid")
        {
            bills[i].status = "Paid";
        }
    }
    for (int i = 0; i < treatmentCount; i++)
    {
        if (treatments[i].patientId == patientId && treatments[i].paid == false)
        {
            treatments[i].paid = true;
        }
    }
    savePatients();
    saveBills();
    saveTreatments();
    cout << "Payment completed successfully.\n";
    cout << "New patient balance: " << patients[patientIndex].balance << endl;
}
void generateBill()
{
    int patientId;
    double total = 0;
    cout << "Enter Patient ID: ";
    cin >> patientId;
    if (!patientExists(patientId))
    {
        cout << "Patient not found.\n";
        return;
    }
    cout << "\nBill Report for Patient ID: " << patientId << endl;
    cout << left << setw(35) << "Treatment" << setw(12) << "Cost" << setw(10) << "Paid" << endl;
    for (int i = 0; i < treatmentCount; i++)
    {
        if (treatments[i].patientId == patientId)
        {
            cout << left << setw(35) << treatments[i].description << setw(12) << treatments[i].cost << setw(10) << (treatments[i].paid ? "Paid" : "Unpaid") << endl;
            total = total + treatments[i].cost;
        }
    }
    cout << "Total Treatment Cost: " << total << endl;
    cout << "Remaining Patient Balance: " << patients[findPatientIndex(patientId)].balance << endl;
}
// Search and reports
void searchPatients()
{
    int choice;
    cout << "1. Search by ID\n";
    cout << "2. Search by Name\n";
    cout << "Enter choice: ";
    cin >> choice;
    if (choice == 1)
    {
        int id;
        cout << "Enter Patient ID: ";
        cin >> id;
        int index = findPatientIndex(id);
        if (index == -1)
        {
            cout << "Patient not found.\n";
        }
        else
        {
            cout << patients[index].patientId << " " << patients[index].name << " " << patients[index].age << " " << patients[index].gender << " " << patients[index].contact << " " << patients[index].balance << endl;
        }
    }
    else if (choice == 2)
    {
        string name;
        cin.ignore();
        cout << "Enter Patient Name: ";
        getline(cin, name);
        bool found = false;
        for (int i = 0; i < patientCount; i++)
        {
            if (patients[i].name == name)
            {
                cout << patients[i].patientId << " " << patients[i].name << " " << patients[i].age << " " << patients[i].gender << " " << patients[i].contact << " " << patients[i].balance << endl;
                found = true;
            }
        }
        if (!found)
        {
            cout << "Patient not found.\n";
        }
    }
}
void searchDoctors()
{
    int choice;
    cout << "1. Search by ID\n";
    cout << "2. Search by Specialty\n";
    cout << "Enter choice: ";
    cin >> choice;
    if (choice == 1)
    {
        int id;
        cout << "Enter Doctor ID: ";
        cin >> id;
        int index = findDoctorIndex(id);
        if (index == -1)
        {
            cout << "Doctor not found.\n";
        }
        else
        {
            cout << doctors[index].doc_id << " " << doctors[index].name << " " << doctors[index].specialty << " " << doctors[index].experience << endl;
        }
    }
    else if (choice == 2)
    {
        string specialty;
        cin.ignore();
        cout << "Enter Specialty: ";
        getline(cin, specialty);
        bool found = false;
        for (int i = 0; i < doctorCount; i++)
        {
            if (doctors[i].specialty == specialty)
            {
                cout << doctors[i].doc_id << " " << doctors[i].name << " " << doctors[i].specialty << " " << doctors[i].experience << endl;
                found = true;
            }
        }
        if (!found)
        {
            cout << "No doctor found in this specialty.\n";
        }
    }
}
void viewTreatmentsByDoctor()
{
    int doctorId;
    cout << "Enter Doctor ID: ";
    cin >> doctorId;
    if (!doctorExists(doctorId))
    {
        cout << "Doctor not found.\n";
        return;
    }
    bool found = false;
    cout << left << setw(12) << "Patient ID" << setw(35) << "Treatment" << setw(12) << "Cost" << endl;
    for (int i = 0; i < appointmentCount; i++)
    {
        if (appointments[i].doctorId == doctorId)
        {
            for (int j = 0; j < treatmentCount; j++)
            {
                if (treatments[j].patientId == appointments[i].patientId)
                {
                    cout << left << setw(12) << treatments[j].patientId << setw(35) << treatments[j].description << setw(12) << treatments[j].cost << endl;
                    found = true;
                }
            }
        }
    }
    if (!found)
    {
        cout << "No treatments found for this doctor.\n";
    }
}
void sortDoctorsByExperience()
{
    if (doctorCount == 0)
    {
        cout << "No doctors found.\n";
        return;
    }
    for (int i = 0; i < doctorCount - 1; i++)
    {
        for (int j = 0; j < doctorCount - i - 1; j++)
        {
            if (doctors[j].experience > doctors[j + 1].experience)
            {
                Doctor temp = doctors[j];
                doctors[j] = doctors[j + 1];
                doctors[j + 1] = temp;
            }
        }
    }
    saveDoctors();
    cout << "Doctors sorted by experience successfully.\n";
    viewDoctors();
}
// Menus
void patientMenu()
{
    int choice;
    do
    {
        cout << "\n========== Patient Management ==========\n";
        cout << "1. Add Patient\n";
        cout << "2. Update Patient\n";
        cout << "3. Delete Patient\n";
        cout << "4. View All Patients\n";
        cout << "5. Back\n";
        cout << "Enter choice: ";
        cin >> choice;
        if (choice == 1)
        {
            addPatient();
        }
        else if (choice == 2)
        {
            updatePatient();
        }
        else if (choice == 3)
        {
            deletePatient();
        }
        else if (choice == 4)
        {
            viewPatients();
        }
    } while (choice != 5);
}
void doctorMenu()
{
    int choice;
    do
    {
        cout << "\n========== Doctor Management ==========\n";
        cout << "1. Add Doctor\n";
        cout << "2. Update Doctor\n";
        cout << "3. Delete Doctor\n";
        cout << "4. View All Doctors\n";
        cout << "5. Back\n";
        cout << "Enter choice: ";
        cin >> choice;
        if (choice == 1)
        {
            addDoctor();
        }
        else if (choice == 2)
        {
            updateDoctor();
        }
        else if (choice == 3)
        {
            deleteDoctor();
        }
        else if (choice == 4)
        {
            viewDoctors();
        }
    } while (choice != 5);
}
void appointmentMenu()
{
    int choice;
    do
    {
        cout << "\n========== Appointments ==========\n";
        cout << "1. Schedule Appointment\n";
        cout << "2. View Appointments\n";
        cout << "3. Cancel Appointment\n";
        cout << "4. Display Doctor Weekly Schedule\n";
        cout << "5. Back\n";
        cout << "Enter choice: ";
        cin >> choice;
        if (choice == 1)
        {
            scheduleAppointment();
        }
        else if (choice == 2)
        {
            viewAppointments();
        }
        else if (choice == 3)
        {
            cancelAppointment();
        }
        else if (choice == 4)
        {
            displayWeeklySchedule();
        }
    } while (choice != 5);
}
void treatmentBillingMenu()
{
    int choice;
    do
    {
        cout << "\n========== Treatments & Billing ==========\n";
        cout << "1. Add Treatment Record\n";
        cout << "2. View Treatments\n";
        cout << "3. Update Payment Status\n";
        cout << "4. Generate Bill\n";
        cout << "5. Back\n";
        cout << "Enter choice: ";
        cin >> choice;
        if (choice == 1)
        {
            addTreatment();
        }
        else if (choice == 2)
        {
            viewTreatments();
        }
        else if (choice == 3)
        {
            updatePayment();
        }
        else if (choice == 4)
        {
            generateBill();
        }
    } while (choice != 5);
}
void searchReportMenu()
{
    int choice;
    do
    {
        cout << "\n========== Search / Reports ==========\n";
        cout << "1. Search Patients by ID or Name\n";
        cout << "2. Search Doctors by ID or Specialty\n";
        cout << "3. View Treatments by Doctor ID\n";
        cout << "4. Sort Doctors by Experience\n";
        cout << "5. Generate Patient Bill Report\n";
        cout << "6. Back\n";
        cout << "Enter choice: ";
        cin >> choice;
        if (choice == 1)
        {
            searchPatients();
        }
        else if (choice == 2)
        {
            searchDoctors();
        }
        else if (choice == 3)
        {
            viewTreatmentsByDoctor();
        }
        else if (choice == 4)
        {
            sortDoctorsByExperience();
        }
        else if (choice == 5)
        {
            generateBill();
        }
    } while (choice != 6);
}
// Memory cleanup
void freeMemory()
{
    delete[] patients;
    delete[] doctors;
    delete[] appointments;
    delete[] treatments;
    delete[] bills;
    patients = NULL;
    doctors = NULL;
    appointments = NULL;
    treatments = NULL;
    bills = NULL;
}
// Main program
int main()
{
    cleanAndLoadAllFiles();
    if (!employeeLogin())
    {
        system("pause");
        return 0;
    }
    int choice;
    do
    {
        cout << "\n================ Main Menu ================\n";
        cout << "1. Patient Management\n";
        cout << "2. Doctor Management\n";
        cout << "3. Appointments\n";
        cout << "4. Treatments & Billing\n";
        cout << "5. Search / Reports\n";
        cout << "6. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;
        if (choice == 1)
        {
            patientMenu();
        }
        else if (choice == 2)
        {
            doctorMenu();
        }
        else if (choice == 3)
        {
            appointmentMenu();
        }
        else if (choice == 4)
        {
            treatmentBillingMenu();
        }
        else if (choice == 5)
        {
            searchReportMenu();
        }
        else if (choice == 6)
        {
            cout << "Exiting program...\n";
        }
        else
        {
            cout << "Invalid choice. Try again.\n";
        }
    } while (choice != 6);
    freeMemory();
    return 0;
}
