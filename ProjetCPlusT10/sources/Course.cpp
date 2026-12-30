#include <iostream>
#include <sstream>
#include <iterator>

#include "Course.h"

using namespace std;

namespace planning{

	ostream& operator<<(ostream& os, const Course& c){
		os << "<Course>" << endl;
		os << "<code>" << endl;
		os << c.getCode() << endl;
		os << "</code>" << endl;
		os << "<title>" << endl;
		os << c.getTitle() << endl;
		os << "</title>" << endl;
		os << "<timing>" << endl;
		os << c.getTiming() << endl;
		os << "</timing>" << endl;
		os << "<professorId>" << endl;
		os << c.professorId << endl;
		os << "</professorId>" << endl;
		os << "<classroomId>" << endl;
		os << c.classroomId << endl;
		os << "</classroomId>" << endl;
		os << "<groupsIds>" << endl;

		set<int>::const_iterator it;
		for(it = c.groupsIds.begin(); it != c.groupsIds.end(); it++)
		{
			os << "<groupId>" << endl;
			os << *it << endl;
			os << "</groupId>" << endl;
		}
		os << "</groupsIds>" << endl;
		os << "</Course>" << endl;

		return os;
	}

	istream& operator>>(istream& is, Course& c){
	    string ligne;

	    getline(is, ligne);
	    getline(is, ligne);
	    getline(is, ligne);
	    c.setCode(stoi(ligne));

	    getline(is, ligne);
	    getline(is, ligne);
	    getline(is, ligne);
	    c.setTitle(ligne.c_str());

	    getline(is, ligne);
	    getline(is, ligne);

	    Timing t;
	    is >> t;
	    c.setTiming(t);

	    getline(is, ligne);
	    getline(is, ligne);
	    getline(is, ligne);
	    c.professorId = stoi(ligne);

	    getline(is, ligne);
	    getline(is, ligne);
	    getline(is, ligne);
	    c.classroomId = stoi(ligne);

	    getline(is, ligne);

	    c.groupsIds.clear();

	    while(getline(is, ligne) && ligne != "</groupsIds>")
	    {
	        if(ligne == "<groupId>")
	        {
	            getline(is, ligne);
	            c.addGroupId(stoi(ligne));
	            getline(is, ligne);
	        }
	    }

	    getline(is, ligne);

	    return is;
	}


	Course::Course() : Event()
	{
	    professorId = 0;
	    classroomId = 0;
	}


	Course::Course(const char* title, int profId, int classId) : Event(title){
		professorId = profId;
		classroomId = classId;
	}

	Course::Course(const Course& c) : Event(c){
		professorId = c.professorId;
	    classroomId = c.classroomId;
	    groupsIds = c.groupsIds;
	}

	Course::~Course(){}

	void Course::setProfessorId(int id){
		professorId = id;
	}

	void Course::setClassroomId(int id){
	    classroomId = id;
	}


	int Course::getProfessorId() const{
	    return professorId;
	}

	int Course::getClassroomId() const{
	    return classroomId;
	}

	const set<int>& Course::getGroupsIds() const{
	    return groupsIds;
	}


	void Course::addGroupId(int id){
		groupsIds.insert(id);
	}

	bool Course::isGroupIdPresent(int id) const{
	    if(groupsIds.find(id) == groupsIds.end())
	    	return false;

	    return true;
	}


	bool Course::operator<(const Course& c) const{
		return getTiming() < c.getTiming();
	}

	bool Course::operator>(const Course& c) const{
		return getTiming() > c.getTiming();
	}

	bool Course::operator==(const Course& c) const{
		return getTiming() == c.getTiming();
	}
}