#include "Group.h"
#include <iostream>
#include <string>

using namespace std;

ostream& operator<<(ostream& os, const Group& g){
	os << "<Group>" << endl;
	os << "<id>" << endl;
	os << g.id << endl;
	os << "</id>" << endl;
	os << "<name>" << endl;
	os << g.name << endl;
	os << "</name>" << endl;
	os << "</Group>";

	return os;
}

istream& operator>>(istream& is, Group& g){

 	string isId, isName, tag;
 	getline(is, tag);
 	getline(is, tag);
 	getline(is, isId);
 	getline(is, tag);
 	getline(is, tag);
 	getline(is, isName);
 	getline(is, tag);
 	getline(is, tag);

 	g.setId(stoi(isId));
 	g.setName(isName);

 	return is;
 }

Group::Group() : Schedulable(){
	name = "---";

	#ifdef DEBUG
	cout << "---constructeur par défaut Group---" << endl;
	#endif
}

Group::Group(int id, const string& t) : Schedulable(id){
	name = t;

	#ifdef DEBUG
	cout << "---constructeur d'initialisation Group---" << endl;
	#endif
}

Group::Group(const string& t) : Schedulable(){
	name = t;

	#ifdef DEBUG
	cout << "---constructeur d'initialisation Group---" << endl;
	#endif
}

Group::Group(const Group& group2) : Schedulable(group2.id){
	name = group2.name;

	#ifdef DEBUG
	cout << "---constructeur de copie Group---" << endl;
	#endif
}

Group::~Group(){
	#ifdef DEBUG
	cout << "---destructeur de Group---" << endl;
	#endif
}

void Group::setName(const string t){
	name = t;
}

const string& Group::getName() const{
	return name;
}

string Group::toString() const{
	return name;
}

string Group::tuple() const{
	return Schedulable::tuple() + name;
}

Group& Group::operator=(const Group& g){
	id = g.id;
	name = g.name;

	return (*this);
}

bool Group::operator<(const Group& g) const{
    return name < g.name;
}

bool Group::operator>(const Group& g) const{
    return g < *this;
}