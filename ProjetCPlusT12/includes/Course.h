#ifndef COURSE_H
#define COURSE_H

#include <set>

#include "Event.h"

using namespace std;

namespace planning{

	class Course : public Event{

	friend ostream& operator<<(ostream& os, const Course& c);
	friend istream& operator>>(istream& is, Course& c);

	private:
		int professorId;
		int classroomId;
		set<int> groupsIds;

	public:
		Course();
		Course(const char* title, int profId, int classId);
		Course(const Course& c);
		~Course();


	    void setProfessorId(int id);
	    void setClassroomId(int id);

	    int getProfessorId() const;
	    int getClassroomId() const;
	    const set<int>& getGroupsIds() const;

	    void addGroupId(int id);
	    bool isGroupIdPresent(int id) const;

	    bool operator<(const Course& c) const;
		bool operator>(const Course& c) const;
		bool operator==(const Course& c) const;
	};
}

#endif