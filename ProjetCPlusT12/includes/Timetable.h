#ifndef TIMETABLE_H
#define TIMETABLE_H

#include <set>
#include <list>

#include "Classroom.h"
#include "Professor.h"
#include "Group.h"
#include "Course.h"

using namespace std;
using namespace planning;

class Timetable{
private:
	static Timetable instance;

	set<Classroom> classrooms;
	set<Professor> professors;
	set<Group> groups;
	list<Course> courses;

	string getGroupsNames(const Course& c);

	Timetable();
	Timetable(const Timetable&) = delete;
	Timetable& operator=(const Timetable&) = delete;


public:

 	~Timetable();

 	static Timetable& getInstance();

 	set<Classroom> getClassrooms() const;
	void addClassroom(const string& name,int seatingCapacity);
	void displayClassrooms() const;
	Classroom findClassroomById(int id) const;
	Classroom findClassroomByIndex(int index) const;
	void deleteClassroomByIndex(int index);
	void deleteClassroomById(int id);
	bool isClassroomAvailable(int id, const Timing& timing);

	set<Professor> getProfessors() const;
	void addProfessor(const string& lastName,const string& firstName);
	void displayProfessors() const;
	Professor findProfessorById(int id) const;
	Professor findProfessorByIndex(int index) const;
	void deleteProfessorByIndex(int index);
	void deleteProfessorById(int id);
	bool isProfessorAvailable(int id, const Timing& timing);

	set<Group> getGroups() const;
	void addGroup(const string& name);
	void displayGroups() const;
	Group findGroupById(int id) const;
	Group findGroupByIndex(int index) const;
	void deleteGroupByIndex(int index);
	void deleteGroupById(int id);
	bool isGroupAvailable(int id, const Timing& timing);

	void schedule(Course& c, const Timing& t);

	string tuple(const Course& c);

	list<Course> getCourses() const;
	void deleteCourse(int code);

	void clear();
	void save(const string& timetableName);
	void load(const string& timetableName);

	void importProfessorsFromCsv(const string& filename);
	void importGroupsFromCsv(const string& filename);
	void importClassroomsFromCsv(const string& filename);

	void exportProfessorTimetable(int id);
	void exportGroupTimetable(int id);
	void exportClassroomTimetable(int id);
};


#endif