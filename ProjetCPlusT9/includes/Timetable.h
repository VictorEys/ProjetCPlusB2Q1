#ifndef TIMETABLE_H
#define TIMETABLE_H

#include <set>

#include"Classroom.h"
#include"Professor.h"
#include"Group.h"

using namespace std;

class Timetable{
private:
	static Timetable instance;

	set<Classroom> classrooms;
	set<Professor> professors;
	set<Group> groups;

	Timetable();
	Timetable(const Timetable&) = delete;
	Timetable& operator=(const Timetable&) = delete;


public:

 	~Timetable();

 	static Timetable& getInstance();

	void addClassroom(const string& name,int seatingCapacity);
	void displayClassrooms() const;
	Classroom findClassroomById(int id) const;
	Classroom findClassroomByIndex(int index) const;
	void deleteClassroomByIndex(int index);
	void deleteClassroomById(int id);

	void addProfessor(const string& lastName,const string& firstName);
	void displayProfessors() const;
	Professor findProfessorById(int id) const;
	Professor findProfessorByIndex(int index) const;
	void deleteProfessorByIndex(int index);
	void deleteProfessorById(int id);

	void addGroup(const string& name);
	void displayGroups() const;
	Group findGroupById(int id) const;
	Group findGroupByIndex(int index) const;
	void deleteGroupByIndex(int index);
	void deleteGroupById(int id);
};


#endif