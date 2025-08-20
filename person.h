#ifndef BINARY_TREE_PERSON_H
#define BINARY_TREE_PERSON_H

#include <ctime>
#include <string>

struct PersonID 
{
    long value;
    PersonID(long id = 0) : value(id) {} 
    bool operator==(const PersonID& other) const { return value == other.value; }
    bool operator<(const PersonID other) const { return value < other.value; }
};

class Person 
{
protected:
    PersonID id;
    std::string firstName;
    std::string middleName;
    std::string lastName;
    time_t birthDate;

public:
    Person() = default;
    Person(PersonID id, const char* fname, const char* mname, const char* lname, time_t bdate): id(id), birthDate(bdate)
    {
        if (fname) 
        {
            firstName = fname;
        } 
        else 
        {

            firstName = "";
        }
        
        if (mname) 
        {
            middleName = mname;
        } 
        else 
        {
            middleName = "";
        }
        
        if (lname) 
        {
            lastName = lname;
        } 
        else 
        {
            lastName = "";
        }
    }

    virtual ~Person() = default;

    PersonID GetID() const { return id; }
    const std::string& GetFirstName() const { return firstName; }
    const std::string& GetMiddleName() const { return middleName; }
    const std::string& GetLastName() const { return lastName; }
    time_t GetBirthDate() const { return birthDate; }

    bool operator==(const Person& other) const { return id == other.id; }
    bool operator<(const Person& other) const { return id < other.id; }
};

class Student : public Person 
{
private:
    std::string faculty;
    int course;

public:
    Student() = default;
    Student(PersonID id, const char* fname, const char* mname, const char* lname, time_t bdate, const char* fac, int crs): Person(id, fname, mname, lname, bdate), course(crs)
    {
        if (fac) 
        {
            faculty = fac;
        } 
        else 
        {
            faculty = "";
        }
    }

    const std::string& GetFaculty() const { return faculty; }
    int GetCourse() const { return course; }
};

class Teacher : public Person 
{
private:
    std::string department;
    std::string position;

public:
    Teacher() = default;
    Teacher(PersonID id, const char* fname, const char* mname, const char* lname, time_t bdate, const char* dept, const char* pos): Person(id, fname, mname, lname, bdate)
    {
        if (dept) 
        {
            department = dept;
        }
        else 
        {
            department = "";
        }
        
        if (pos) 
        {
            position = pos;
        } 
        else 
        {
            position = "";
        }
    }

    const std::string& GetDepartment() const { return department; }
    const std::string& GetPosition() const { return position; }
};

#endif