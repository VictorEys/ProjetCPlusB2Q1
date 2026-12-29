#include "Timetable.h"
#include "Exception.h"

#include <iostream>
#include <iterator>

using namespace std;

Timetable Timetable::instance;

Timetable::Timetable(){}

Timetable::~Timetable(){}

Timetable& Timetable::getInstance(){
	return instance;
}


set<Classroom> Timetable::getClassrooms() const{
	return classrooms;
}

void Timetable::addClassroom(const string& name, int seatingCapacity){
	Classroom classroom(name, seatingCapacity);

	classrooms.insert(classroom);
}

void Timetable::displayClassrooms() const{
	set<Classroom>::const_iterator it;

	for(it = classrooms.begin(); it != classrooms.end(); it++)
	{
		cout << it->toString() << endl;
	}
}

Classroom Timetable::findClassroomById(int id) const{
	set<Classroom>::const_iterator it;

	for(it = classrooms.begin(); it != classrooms.end(); it++)
	{
		if(it->getId() == id)
			return *it;
	}

	throw Exception("Classroom Id : " + to_string(id) + " not found.");
}

Classroom Timetable::findClassroomByIndex(int index) const{
	set<Classroom>::const_iterator it;

	if(index < 0 || index >= classrooms.size())
		throw Exception("Invalid Index");

	it = classrooms.begin();
	advance(it, index);
	return *it;
}

void Timetable::deleteClassroomById(int id){
	set<Classroom>::iterator it;

	for(it = classrooms.begin(); it != classrooms.end(); it++)
	{
		if(it->getId() == id)
		{
			classrooms.erase(it);
			return;
		}
	}

	throw Exception("Classroom Id : " + to_string(id) + " not found.");
}

void Timetable::deleteClassroomByIndex(int index){
	set<Classroom>::iterator it;

	if(index < 0 || index >= classrooms.size())
		throw Exception("Invalid Index");

	it = classrooms.begin();
	advance(it, index);
	classrooms.erase(it);
}




set<Professor> Timetable::getProfessors() const{
	return professors;
}

void Timetable::addProfessor(const string& lastName, const string& firstName){
	Professor professor(lastName, firstName);

	professors.insert(professor);
}

void Timetable::displayProfessors() const{
	set<Professor>::const_iterator it;

	for(it = professors.begin(); it != professors.end(); it++)
	{
		cout << it->toString() << endl;
	}
}

Professor Timetable::findProfessorById(int id) const{
	set<Professor>::const_iterator it;

	for(it = professors.begin(); it != professors.end(); it++)
	{
		if(it->getId() == id)
			return *it;
	}

	throw Exception("Professor Id : " + to_string(id) + " not found.");
}

Professor Timetable::findProfessorByIndex(int index) const{
	set<Professor>::const_iterator it;

	if(index < 0 || index >= professors.size())
		throw Exception("Invalid Index");

	it = professors.begin();
	advance(it, index);
	return *it;
}

void Timetable::deleteProfessorById(int id){
	set<Professor>::iterator it;

	for(it = professors.begin(); it != professors.end(); it++)
	{
		if(it->getId() == id)
		{
			professors.erase(it);
			return;
		}
	}

	throw Exception("Professor Id : " + to_string(id) + " not found.");
}

void Timetable::deleteProfessorByIndex(int index){
	set<Professor>::iterator it;

	if(index < 0 || index >= professors.size())
		throw Exception("Index invalide !");

	it = professors.begin();
	advance(it, index);
	professors.erase(it);
}



set<Group> Timetable::getGroups() const{
	return groups;
}

void Timetable::addGroup(const string& name){
	Group group(name);

	groups.insert(group);
}

void Timetable::displayGroups() const{
	set<Group>::const_iterator it;

	for(it = groups.begin(); it != groups.end(); it++)
	{
		cout << it->toString() << endl;
	}
}

Group Timetable::findGroupById(int id) const{
	set<Group>::const_iterator it;

	for(it = groups.begin(); it != groups.end(); it++)
	{
		if(it->getId() == id)
			return *it;
	}

	throw Exception("Group Id : " + to_string(id) + " not found.");
}

Group Timetable::findGroupByIndex(int index) const{
	set<Group>::const_iterator it;

	if(index < 0 || index >= groups.size())
		throw Exception("Invalid Index");

	it = groups.begin();
	advance(it, index);
	return *it;
}

void Timetable::deleteGroupById(int id){
	set<Group>::iterator it;

	for(it = groups.begin(); it != groups.end(); it++)
	{
		if(it->getId() == id)
		{
			groups.erase(it);
			return;
		}
	}

	throw Exception("Group Id : " + to_string(id) + " not found.");
}

void Timetable::deleteGroupByIndex(int index){
	set<Group>::iterator it;

	if(index < 0 || index >= groups.size())
		throw Exception("Invalid Index");

	it = groups.begin();
	advance(it, index);
	groups.erase(it);
}