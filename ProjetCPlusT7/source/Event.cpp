#include "Event.h"
#include <iostream>
#include <cstring>
#include <sstream>
using namespace std;

namespace planning{

	int Event::currentCode = 1;

	istream& operator>>(istream& is, Event& e){
		string isCode, isTitle, tag;

		getline(is, tag);
		getline(is, tag);
		getline(is, isCode);
		getline(is, tag);
		getline(is, tag);
		getline(is, isTitle);
		getline(is, tag);
		getline(is, tag);
		if(tag == "<timing>"){
			e.timing = new Timing();
			is >> *e.timing;
			getline(is, tag);
			getline(is, tag);
		}

		e.setCode(stoi(isCode));
		e.setTitle(isTitle.c_str());

		return is;
	}

	ostream& operator<<(ostream& os, const Event& e){
		os << "<Event>" << endl;
		os << "<code>" << endl; 
		os << e.code << endl;
		os << "</code>" << endl;
		os << "<title>" << endl;
		os << e.title << endl; 
		os << "</title>" << endl;
		if(e.timing != nullptr){
			os << "<timing>" << endl;
			os << *e.timing << endl;
			os << "</timing>" << endl;			
		}

		os << "</Event>";

		return os;
	}
	  
	Event::Event(){
		code = currentCode;
		title = new char[10];
		strcpy(title, "Sans titre");
		timing = nullptr;

		#ifdef DEBUG
		cout << "--- constructeur par defaut Event---" << endl;
		#endif
	}

	Event::Event(int c, const char* t){
		code = c;
		title = new char[strlen(t) + 1];
		strcpy(title, t);
		timing = nullptr;

		#ifdef DEBUG
		cout << "--- Constructeur d'initialisation Event---" << endl;
		#endif
	}

	Event::Event(int c, const char* t, Timing a){
		code = c;
		title = new char[strlen(t) + 1];
		strcpy(title, t);
		timing = new Timing(a);

		#ifdef DEBUG
		cout << "--- Constructeur d'initialisation Event---" << endl;
		#endif
	}

	Event::Event(const Event& event2){
		code = event2.code;
		title = new char[strlen(event2.title) + 1];
		strcpy(title, event2.title);
		if(event2.timing != nullptr)
			timing = new Timing(*event2.timing);
		else
			timing = nullptr;

		#ifdef DEBUG
		cout << "--- Constucteur de copie Event---" << endl;
		#endif
	}

	Event::~Event(){
		#ifdef DEBUG
		cout << "--- Destructeur d'Event ---" << endl;
		#endif
		delete[] title;
		delete timing;
	}


	void Event::setCode(int c){
		if(c <= 0) return;
		code = c;
	}

	void Event::setTitle(const char*t){
		if(strlen(t) == 0) return;
		if(strlen(t) != strlen(title))
		{
	  		delete[] title;
	  		title = new char[strlen(t) + 1];
		}
		strcpy(title, t);
	}

	void Event::setTiming(const Timing& a){
		if(timing != nullptr) delete timing;
		
		timing = new Timing(a);
	}

	int Event::getCode() const{
		return code;
	}

	const char* Event::getTitle() const{
		return title;
	}

	Timing Event::getTiming() const{
		if(timing != nullptr) return *timing;

		throw TimingException("Aucun Timing défini pour cet Event", TimingException::NO_TIMING);
	}


	void Event::display() const{
		cout << "Code : " << code << endl;
		cout << "Title : " << title << endl;
		cout << "Timing :";
		if(timing == nullptr) 
			cout << "---Pas de timing défini---" << endl;
		else
			timing->display(cout);
	}

	std::string Event::toString() const {
	    std::stringstream ss;

	    ss << "Event " << code << " - " << title << "\n";

	    if (timing != nullptr) {
	        ss << timing->toString();
	    }

	    return ss.str();
	}
}