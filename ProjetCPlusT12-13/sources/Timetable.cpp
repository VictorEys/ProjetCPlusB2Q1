#include "Timetable.h"
#include "Exception.h"
#include "TimingException.h"
#include "TimeException.h"
#include "XmlFileSerializer.hpp"

#include <iostream>
#include <iterator>
#include <fstream>
#include <sstream>
#include <iomanip>

using namespace std;

Timetable Timetable::instance;

Timetable::Timetable(){}

string Timetable::getGroupsNames(const Course& c){
	string names = "";

	set<int>::const_iterator it;
	for(it = c.getGroupsIds().begin(); it != c.getGroupsIds().end(); it++)
	{
		if(names != "")
			names = names + ",";

		names = names + findGroupById(*it).getName();
	}

	return names;
}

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

bool Timetable::isClassroomAvailable(int id, const Timing& timing){
	list<Course>::const_iterator it;

	for(it = courses.begin(); it != courses.end(); it++)
	{
		if(id == it->getClassroomId())
		{
			if(timing.intersect(it->getTiming()) == true)
				return false;
		}
	}

	return true;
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

bool Timetable::isProfessorAvailable(int id, const Timing& timing){
	list<Course>::const_iterator it;

	for(it = courses.begin(); it != courses.end(); it++)
	{
		if(it->getProfessorId() == id)
		{
			if(timing.intersect(it->getTiming()) == true)
				return false;
		}
	}

	return true;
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

bool Timetable::isGroupAvailable(int id, const Timing& timing){
	list<Course>::const_iterator it;

	for(it = courses.begin(); it != courses.end(); it++)
	{
		if(it->isGroupIdPresent(id) == true)
		{
			if(timing.intersect(it->getTiming()) == true)
				return false;
		}
	}

	return true;
}



void Timetable::schedule(Course& c, const Timing& t){

	if(!isProfessorAvailable(c.getProfessorId(), t))
		throw TimingException("Prof non disponible !", TimingException::NO_TIMING);

	if(!isClassroomAvailable(c.getClassroomId(), t))
		throw TimingException("Local non disponible !", TimingException::NO_TIMING);

	set<int>::const_iterator it;
	for(it = c.getGroupsIds().begin(); it != c.getGroupsIds().end(); it++)
	{
		if(!isGroupAvailable(*it, t))
			throw TimingException("Group " + to_string(*it) + " non disponible ! ", TimingException::NO_TIMING);
	}

	c.setTiming(t);
	c.setCode(Event::currentCode);
	Event::currentCode++;

	courses.push_back(c);
	courses.sort();
}



string Timetable::tuple(const Course& c){
	ostringstream oss;

	oss << c.getCode() << ';'
		<< c.getTiming().getDay() << ';'
		<< c.getTiming().getStart().toString() << ';'
		<< c.getTiming().getDuration().toString() << ';'
		<< findClassroomById(c.getClassroomId()).getName() << ';'
		<< c.getTitle() << ';'
		<< findProfessorById(c.getProfessorId()).getLastName() << ' '
		<< findProfessorById(c.getProfessorId()).getFirstName() << ';';

	set<int>::const_iterator it;
	for(it = c.getGroupsIds().begin(); it != c.getGroupsIds().end(); it++)
	{
		oss << findGroupById(*it).getName() << ", ";
	}


	return oss.str(); 
}


list<Course> Timetable::getCourses() const{
	return courses;
}


void Timetable::deleteCourse(int code){
	list<Course>::iterator it;

    for(it = courses.begin(); it != courses.end(); it++)
    {
        if(it->getCode() == code)
        {
            courses.erase(it);
            return;
        }
    }

    throw Exception("Cours introuvable !");
}


void Timetable::clear(){
	classrooms.clear();
	professors.clear();
	groups.clear();
	courses.clear();

}

void Timetable::save(const string& timetableName){
	string fileProfessors = timetableName + "_professors.xml";
	string fileGroups = timetableName + "_groups.xml";
	string fileClassrooms = timetableName + "_classrooms.xml";
	string fileConfig = timetableName + "_config.dat";
	string fileCourses = timetableName + "_courses.xml";

	ofstream config(fileConfig, ios::out);
	config.write((char*)&Schedulable::currentId, sizeof(int));
	config.write((char*)&Event::currentCode, sizeof(int));
	config.close();

	XmlFileSerializer<Professor> fsProfessors(fileProfessors, XmlFileSerializer<Professor>::WRITE, "professors");
	set<Professor>::const_iterator itP;
	for(itP = professors.begin(); itP != professors.end(); itP++)
	{
		fsProfessors.write(*itP);
	}

	XmlFileSerializer<Group> fsGroups(fileGroups, XmlFileSerializer<Group>::WRITE, "groups");
	set<Group>::const_iterator itG;
	for(itG = groups.begin(); itG != groups.end(); itG++)
	{
		fsGroups.write(*itG);
	}

	XmlFileSerializer<Classroom> fsClassrooms(fileClassrooms, XmlFileSerializer<Classroom>::WRITE, "classrooms");
	set<Classroom>::const_iterator itC;
	for(itC = classrooms.begin(); itC != classrooms.end(); itC++)
	{
		fsClassrooms.write(*itC);
	}

	XmlFileSerializer<Course> fsCourses(fileCourses, XmlFileSerializer<Course>::WRITE, "courses");
	list<Course>::const_iterator itCo;
	for(itCo = courses.begin(); itCo != courses.end(); itCo++)
	{
		fsCourses.write(*itCo);
	}
}

void Timetable::load(const string& timetableName){
	string fileProfessors = timetableName + "_professors.xml";
	string fileGroups = timetableName + "_groups.xml";
	string fileClassrooms = timetableName + "_classrooms.xml";
	string fileConfig = timetableName + "_config.dat";
	string fileCourses = timetableName + "_courses.xml";

	clear();

	XmlFileSerializer<Professor> fsProfessors(fileProfessors, XmlFileSerializer<Professor>::READ);
	bool fin = false;
	while(!fin)
	{
		try
		{
			professors.insert(fsProfessors.read());
		}
		catch(XmlFileSerializerException& e)
		{
			fin = true;
		}
	}

	XmlFileSerializer<Group> fsGroups(fileGroups, XmlFileSerializer<Group>::READ);
	fin = false;
	while(!fin)
	{
		try
		{
			groups.insert(fsGroups.read());
		}
		catch(XmlFileSerializerException& e)
		{
			fin = true;
		}
	}

	XmlFileSerializer<Classroom> fsClassrooms(fileClassrooms, XmlFileSerializer<Classroom>::READ);
	fin = false;
	while(!fin)
	{
		try
		{
			classrooms.insert(fsClassrooms.read());
		}
		catch(XmlFileSerializerException& e)
		{
			fin = true;
		}
	}

	XmlFileSerializer<Course> fsCourses(fileCourses, XmlFileSerializer<Course>::READ);
	fin = false;
	while(!fin)
	{
		try
		{
			courses.push_back(fsCourses.read());
		}
		catch(XmlFileSerializerException& e)
		{
			fin = true;
		}
	}

	ifstream config(fileConfig, ios::in);
	config.read((char*)&Schedulable::currentId, sizeof(int));
	config.read((char*)&Event::currentCode, sizeof(int));
	config.close();
}

void Timetable::importProfessorsFromCsv(const string& filename){
	ifstream file(filename, ios::in);
	if(!file)
		throw Exception("Impossible d'ouvrir le fichier " + filename);

	string line;
	while(getline(file, line))
	{
		if(line.empty() == false && line != "\r")
		{
			istringstream iss(line);
			string lastName, firstName;

			getline(iss, lastName, ';');
			getline(iss, firstName, ';');

			addProfessor(lastName, firstName);
		}
	}

	file.close();
}

void Timetable::importGroupsFromCsv(const string& filename){
	ifstream file(filename, ios::in);
	if(!file)
		throw Exception("Impossible d'ouvrir le fichier " + filename);

	string line;
	while(getline(file, line))
	{
		if(line.empty() == false && line != "\r")
		{
			istringstream iss(line);
			string name;

			getline(iss, name, ';');

			addGroup(name);
		}
	}

	file.close();
}

void Timetable::importClassroomsFromCsv(const string& filename){
	ifstream file(filename, ios::in);
	if(!file)
		throw Exception("Impossible d'ouvrir le fichier " + filename);

	string line;
	while(getline(file, line))
	{
		if(line.empty() == false && line != "\r")
		{
			istringstream iss(line);
			string name, seatingCapacity;

			getline(iss, name, ';');
			getline(iss, seatingCapacity, ';');

			addClassroom(name, stoi(seatingCapacity));
		}
	}

	file.close();
}



void Timetable::exportProfessorTimetable(int id){
	Professor p = findProfessorById(id);

	string filename = p.getLastName() + "_" + p.getFirstName() + ".hor";
	ofstream file(filename, ios::out);

	file << "Horaire de " << p.getLastName() << " " << p.getFirstName() << " :" << endl;
	file << endl;

	list<Course>::const_iterator it;
	for(it = courses.begin(); it != courses.end(); it++)
	{
		if(it->getProfessorId() == id)
		{
			file << left;
			file << setw(12) << it->getTiming().getDay();
			file << setw(8) << it->getTiming().getStart().toString();
			file << setw(8) << it->getTiming().getDuration().toString();
			file << setw(8) << findClassroomById(it->getClassroomId()).getName();
			file << setw(22) << it->getTitle();
			file << getGroupsNames(*it) << endl;
		}
	}

	file.close();
}

void Timetable::exportGroupTimetable(int id){
	Group g = findGroupById(id);

	string filename = g.getName() + ".hor";
	ofstream file(filename, ios::out);

	file << "Horaire de " << g.getName() << " :" << endl;
	file << endl;

	list<Course>::const_iterator it;
	for(it = courses.begin(); it != courses.end(); it++)
	{
		if(it->isGroupIdPresent(id) == true)
		{
			Professor p = findProfessorById(it->getProfessorId());

			file << left;
			file << setw(12) << it->getTiming().getDay();
			file << setw(8) << it->getTiming().getStart().toString();
			file << setw(8) << it->getTiming().getDuration().toString();
			file << setw(8) << findClassroomById(it->getClassroomId()).getName();
			file << setw(22) << it->getTitle();
			file << p.getLastName() << " " << p.getFirstName() << endl;
		}
	}

	file.close();
}

void Timetable::exportClassroomTimetable(int id){
	Classroom c = findClassroomById(id);

	string filename = c.getName() + ".hor";
	ofstream file(filename, ios::out);

	file << "Horaire de " << c.getName() << " :" << endl;
	file << endl;

	list<Course>::const_iterator it;
	for(it = courses.begin(); it != courses.end(); it++)
	{
		if(it->getClassroomId() == id)
		{
			Professor p = findProfessorById(it->getProfessorId());

			file << left;
			file << setw(12) << it->getTiming().getDay();
			file << setw(8) << it->getTiming().getStart().toString();
			file << setw(8) << it->getTiming().getDuration().toString();
			file << setw(22) << it->getTitle();
			file << setw(22) << (p.getLastName() + " " + p.getFirstName());
			file << getGroupsNames(*it) << endl;
		}
	}

	file.close();
}