#include <iostream>
#include <sstream>
#include <iterator>

#include "Course.h"

using namespace std;

namespace planning{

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